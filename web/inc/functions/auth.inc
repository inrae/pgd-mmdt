<?php

# Nom du fichier: auth.inc
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2025-2026
#

/*
 * Get key value in header
 */
function getHeader($key)
{
    $headers = null;
    if (isset($_SERVER[$key])) {
        $headers = trim($_SERVER[$key]);
    } else if (isset($_SERVER['HTTP_'.strtoupper($key)])) { //Nginx or fast CGI
        $headers = trim($_SERVER['HTTP_'.strtoupper($key)]);
    } elseif (function_exists('apache_request_headers')) {
        $requestHeaders = apache_request_headers();
        $requestHeaders = array_combine(array_map('ucwords', array_keys($requestHeaders)), array_values($requestHeaders));
        if (isset($requestHeaders[$key])) {
            $headers = trim($requestHeaders[$key]);
        }
    }
    return $headers;
}

/*
 * get access token from header
 */
function getBearerToken()
{
    global $DEV;
    $headers = getHeader('Authorization');
    if (!empty($headers)) {
        if (preg_match('/Bearer\s((.*)\.(.*)\.(.*))/', $headers, $matches)) {
            $payload = $matches[3];
            $jsondata = base64_decode($payload);
            if ($DEV) $GLOBALS['DEVJS'] .=  "console.log(".$jsondata.");";
            $data = json_decode($jsondata, true);
            return $data;
        }
    }
    return null;
}

/**
 * Calls the OpenID Connect userinfo endpoint with a Bearer token.
 * Returns the JSON as output, or null in case of failure.
 */
function get_userinfo($access_token, $userinfo_endpoint)
{
    $ch = curl_init($userinfo_endpoint);
    curl_setopt_array($ch, [
        CURLOPT_HTTPGET        => true,
        CURLOPT_RETURNTRANSFER => true,
        CURLOPT_HTTPHEADER     => [
            'Authorization: Bearer ' . $access_token,
            'Accept: application/json',
        ],
        CURLOPT_CONNECTTIMEOUT => 10,
        CURLOPT_TIMEOUT        => 30,
        CURLOPT_FOLLOWLOCATION => false,
        CURLOPT_SSL_VERIFYPEER => true,
        CURLOPT_SSL_VERIFYHOST => 2,
    ]);

    $output    = curl_exec($ch);
    $http_code = curl_getinfo($ch, CURLINFO_HTTP_CODE);
    curl_close($ch);

    if ($output === false || $http_code !== 200)
        return null;

    return $output;
}

/*
 *  populate some global variables relative to access rigths
 *  $AUTH_TOKEN : payload from the JWT as an array
 *  $AUTH_USER : login name
 *  $AUTH_ROLES : array of roles 
 *  $USER : login name depending on how the user logs in. If it belongs to the admin group, then populate as admin.
 *  $DEVJS : Messages for the browser console - JavaScript
 */
do {

   $AUTH_ROLES = array();
   $USER = '';

   // Get JWT payload
   $AUTH_TOKEN=getBearerToken();
   if (is_null($AUTH_TOKEN)) {
       $USER = isset($_SERVER['PHP_AUTH_USER']) ? $_SERVER['PHP_AUTH_USER'] : '';
       if ($DEV) $DEVJS .= "console.log('USER = ".$USER." - ADMINGROUP = ".$ADMINGROUP."');";
       break;
   }

   // Get IP Name
   $AUTH_IP_NAME = getHeader('IP_NAME');
   if (empty($AUTH_IP_NAME)) {
       if ($DEV) $DEVJS .= "console.log('No IP_NAME - ADMINGROUP = ".$ADMINGROUP."');";
       break;
   }
   
   // Get Access Token
   $AUTH_ID_TOKEN = getHeader('ID_Token');
   if ($DEV) $DEVJS .= "console.log('".$AUTH_IP_NAME." : ".$AUTH_ID_TOKEN."');";

   //---------------------------
   // Local IdP via Keycloak or External IdP via Broker  
   //---------------------------
   if ($AUTH_IP_NAME == "KEYCLOAK") {
      // Get role defined into the JWT payload
      $AUTH_USER = $AUTH_TOKEN['preferred_username'];
      if (array_key_exists('resource_access', $AUTH_TOKEN) &&
         array_key_exists($AUTH_TOKEN['azp'], $AUTH_TOKEN['resource_access']) &&
         array_key_exists('roles', $AUTH_TOKEN['resource_access'][$AUTH_TOKEN['azp']]))
         $AUTH_ROLES = $AUTH_TOKEN['resource_access'][$AUTH_TOKEN['azp']]['roles'];
      // If Role defined into the JWT payload XOR 'preferred_username' included in ADMINUSERS
      // Then role = ADMINGROUP
      $USER = in_array($ADMINGROUP, $AUTH_ROLES) || in_array($AUTH_USER, $ADMINUSERS) ? $ADMINGROUP : $AUTH_USER;
      if ($DEV) $DEVJS .= "console.log('USER = ".$USER."');";
      // If no role defined Then Access Forbidden (403)
      if (count($AUTH_ROLES)==0) {
          echo "<center>";
          echo "<br><img src=\"$PATH"."img/logo2.svg\" width=\"12%\"><br><br>";
          echo "<br>Welcome <b>".$AUTH_TOKEN['name']."</b><br><br>";
          echo "<b>HTTP ERROR 403 : Acces refused</b><br>";
          echo "<br>Your account is registred but you must contact the administrator that will assign you a role<br>";
          echo "<br><a href=\"logout\">Logout</a><br><br>";
          echo "</center>";
          if ($DEV) echo "<script>".$DEVJS."</script>";
          exit;
      }
      break;
   }

   //---------------------------
   // External IdP without going through Keycloak
   //---------------------------
   if (! is_null($AUTH_IP) && isset($AUTH_IP[$AUTH_IP_NAME])) {
      $INFOS = $AUTH_IP[$AUTH_IP_NAME];
      if (count($INFOS)<3) break;

      // Get Userinfo
      $USERINFO_ENDPOINT =  $INFOS[0];
      $output_js = get_userinfo($AUTH_ID_TOKEN, $USERINFO_ENDPOINT);
      if (is_null($output_js) || ! $output_js) {
          echo "<center>";
          echo "<br><img src=\"$PATH"."img/logo2.svg\" width=\"12%\"><br><br>";
          echo "<b>Userinfo Endpoint</b> : $USERINFO_ENDPOINT<br><br>";
          echo "<b>ERROR : Failed to get user information from the IdP</b><br>";
          echo "</center>";
          if ($DEV) echo "<script>".$DEVJS."</script>";
          exit;
      }

      // In the event that a JWT is returned instead of a JSON object
      if ($output_js[0] !== '{' && preg_match('/^((.*)\.(.*)\.(.*))/', $output_js, $matches))
          $output_js = base64_decode($matches[3]);

      if ($DEV) $DEVJS .= "console.log(".$output_js.");";

      // Merge Openid and Userinfo in the array
      $output_arr = json_decode($output_js, true);
      if (!is_null($output_arr))
          $AUTH_TOKEN = array_merge($AUTH_TOKEN, $output_arr);

      // Get 'name' and 'family_name'
      if (!isset($AUTH_TOKEN['family_name']) && isset($AUTH_TOKEN['usual_name']))
          $AUTH_TOKEN['family_name'] = $AUTH_TOKEN['usual_name'];
      $AUTH_TOKEN['name'] = $AUTH_TOKEN['given_name'].' '.$AUTH_TOKEN['family_name'];

      // Get attributes defined by the scope in AUTH_IP (2nd parameter)
      if (!isset($AUTH_TOKEN[$INFOS[1]])) {
          echo "<center>";
          echo "<br><img src=\"$PATH"."img/logo2.svg\" width=\"12%\"><br><br>";
          echo "<br>Welcome <b>".$AUTH_TOKEN['name']."</b><br><br>";
          echo "<b>ERROR 403 : Acces refused</b><br>";
          echo "<br>The scope <i>".$INFOS[1]."</i> is not defined in user information returned by the IdP<br>Please, contact the Administrator <br>";
          echo "</center>";
          if ($DEV) echo "<script>".$DEVJS."</script>";
          exit;
      }

      if (is_array($AUTH_TOKEN[$INFOS[1]])) {
          $AUTH_ROLES = $AUTH_TOKEN[$INFOS[1]];
      } else {
          $AUTH_ROLES = array($AUTH_TOKEN[$INFOS[1]]);
      }

      // Check if some items restrict access in AUTH_IP (3rd parameter)
      if (count($INFOS)>2 && is_array($INFOS[2]) && count($INFOS[2])>0 && count(array_intersect($INFOS[2], $AUTH_ROLES))==0) {
          echo "<center>";
          echo "<br><img src=\"$PATH"."img/logo2.svg\" width=\"12%\"><br><br>";
          echo "<br>Welcome <b>".$AUTH_TOKEN['name']."</b><br><br>";
          echo "<b>HTTP ERROR 403 : Acces refused</b><br>";
          echo "<br>You are not authorised to access to this application.<br>Please, contact the Administrator <br>";
          echo "</center>";
          if ($DEV) echo "<script>".$DEVJS."</script>";
          exit;
      }

      // Set the appropriate attribute to check whether the user is in ADMINUSERS. If so, then role = ADMINGROUP.
      if (count($INFOS)>3 && isset($AUTH_TOKEN[$INFOS[3]])) {
          $userattrib = $INFOS[3];
      } else {
          $userattrib = 'preferred_username';
      }
      $AUTH_USER = $AUTH_TOKEN[$userattrib];
      $USER = in_array($AUTH_USER, $ADMINUSERS) ? $ADMINGROUP : $AUTH_USER;
      if ($DEV) $DEVJS .= "console.log('USER = ".$USER." based on the ".$userattrib." attribute');";
      break;
   }

   break;

} while(0);

?>