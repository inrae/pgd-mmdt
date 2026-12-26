<?php

# Nom du fichier: check.inc
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2022-2026
#
include ('inc/functions/functions.inc');

# DEV mode can't be set externally
$DEV = isset($_GET['debug']) ? 0 : $DEV;

do {

   // Functions called via JavaScript

   if (isset($_GET['json'])) {
      $json = base64_decode($_GET['json']);
      echo isJSONValid($json);
      break;
   }
   if (isset($_GET['file'])) {
      if (is_file($_GET['file'])) { echo "1"; } else { echo "0"; }
      break;
   }
   if (isset($_GET['redirect'])) {
      header("Location: ".dirname($_SERVER['HTTP_REFERER']));
      break;
   }

   // Features requested by users from their browser

   if (isset($_GET['encodekey']) && strlen($_GET['encodekey'])) {
      $apiKey = $_GET['encodekey'];
      $cryptKey =  genKEY().genKEY();
      $payload2 = encrypt_text($apiKey, $cryptKey)."\n";
      echo "<pre>".$payload2.' - '.$cryptKey.' - '.decrypt_payload($payload2, $cryptKey)."</pre>";
      echo "<pre>".base64_encode($payload2)."\n".base64_encode($cryptKey)."</pre>";
      break;
   }
   if (isset($_GET['biomedicalCV'])) {
      $schema = file_get_contents($dataverse_urls[0]."/api/v1/metadatablocks/biomedical");
      if ($schema) {
         $json = json_decode($schema);
         $arrfields = (array)$json->data->fields;
         $fields = array_keys($arrfields);
         #echo '<pre>'; print_r($fields); echo '</pre><br>';
         foreach($fields as $field) {
             $arr = (array)$arrfields[$field];
             if (empty($arr['isControlledVocabulary'])) continue;
             $field = str_replace('study','', str_replace('Assay','', $field));
             echo "---- $field ----<br>";
             foreach($arr['controlledVocabularyValues'] as $str) echo "<pre>$str</pre>";
             echo "<br>";
         }
         break;
      }
   }

   // Debugging information

   if ($DEV && isset($_GET['header'])) {
      echo "HTTP_X_APP_NAME = ".$_SERVER['HTTP_X_APP_NAME'].'<br>';
      echo "HTTP_HOST = ".$_SERVER['HTTP_HOST'].'<br>';
      echo "HTTP_X_FORWARDED_HOST = ".$_SERVER['HTTP_X_FORWARDED_HOST'].'<br>';
      echo "HTTP_X_REAL_IP = ".$_SERVER['HTTP_X_REAL_IP'].'<br>';
      echo "HTTP_X_FORWARDED_FOR = ".$_SERVER['HTTP_X_FORWARDED_FOR'].'<br>';
      break;
   }
   if ($DEV && isset($_GET['lookup'])) {
      echo '<pre>'; print_r(dns_get_record($_GET['lookup'], DNS_NS)); echo '</pre><br>';
      echo '<pre>'; print_r(dns_get_record($_GET['lookup'], DNS_A)); echo '</pre><br>';
      break;
   }
   if ($DEV && isset($_GET['phpinfo'])) {
      echo phpinfo();
      break;
   }
   if ($DEV && isset($_GET['token']) && ! is_null($AUTH_TOKEN)) {
      print("<pre>"); print_r($AUTH_TOKEN); print("</pre><br>");
      break;
   }
   echo "$APPURL";
} while(0);

?>
