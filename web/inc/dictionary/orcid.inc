<?php
#
# Nom du fichier: orcid.inc
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2026
#

// === Proxy serving as an ORCID API call ===

/**
 * Execute une requete cURL et retourne le corps de la reponse (string),
 * ou null en cas d'echec reseau ou de code HTTP hors 2xx.
 */
function orcid_http_request($url, array $headers = [], $post = null) {
	global $ORCID_MAX_TIME;

	$ch = curl_init($url);
	curl_setopt_array($ch, [
		CURLOPT_RETURNTRANSFER => true,
		CURLOPT_HTTPHEADER     => $headers,
		CURLOPT_CONNECTTIMEOUT => $ORCID_MAX_TIME,
		CURLOPT_TIMEOUT        => $ORCID_MAX_TIME,
	]);

	if ($post !== null) {
		curl_setopt($ch, CURLOPT_POST, true);
		curl_setopt($ch, CURLOPT_POSTFIELDS, $post);
	}

	$output    = curl_exec($ch);
	$http_code = curl_getinfo($ch, CURLINFO_HTTP_CODE);
	curl_close($ch);

	if ($output === false || $http_code < 200 || $http_code >= 300) {
		return null;
	}
	return $output;
}

// Retrieve a Token
function get_token_orcid() {
	global $ORCID_OAUTH_URL, $ORCID_CLIENT_ID;

	$ORCID_CLIENT_SECRET = get_apikey('orcid');
	if (is_null($ORCID_CLIENT_SECRET)) return array();

	$post = http_build_query([
		'client_id'     => $ORCID_CLIENT_ID,
		'client_secret' => $ORCID_CLIENT_SECRET,
		'grant_type'    => 'client_credentials',
		'scope'         => '/read-public',
	]);

	$output_js = orcid_http_request(
		$ORCID_OAUTH_URL . '/token',
		['Accept: application/json'],
		$post
	);
	if ($output_js === null) return array();

	$output_arr = json_decode($output_js, true);
	return is_array($output_arr) ? $output_arr : array();
}

// Send an API query
function get_orcid_query($token, $fn, $gn = null) {
	global $ORCID_API_URL;

	if (is_null($gn))
		$q = 'family-name:' . $fn;
	else
		$q = 'given-names:' . $gn . ' AND family-name:' . $fn;

	$qs = http_build_query([
		'q'  => $q,
		'fl' => 'orcid,given-names,family-name,email,current-institution-affiliation-name',
	], '', '&', PHP_QUERY_RFC3986);

	$csv = orcid_http_request(
		$ORCID_API_URL . '/?' . $qs,
		['Accept: text/csv', 'Authorization: Bearer ' . $token]
	);
	if ($csv === null) return '[]';

	return csv2json($csv);
}

// ORCID API call
if (isset($_GET['orcid']))
{
	// Defaut response
	$def = '"oricid":"","given-names":"Not found","family-name": "", "email":""';
	$inst1 = '"current-institution-affiliation-name": "maybe the name is misspelled"';
	$inst2 = '"current-institution-affiliation-name": "Wrong Client id/secret"';
	$json = '[{'.$def.','.$inst1.'}]';
	do {
		// Get Token
		$output_arr = get_token_orcid();
		if (! isset($output_arr['access_token'])) {
			$json = '[{'.$def.','.$inst2.'}]';
			break;
		}
		$token = $output_arr['access_token'];

		// Query
		$query = trim($_GET['orcid']);

		// First query : given-names+family-name
		$json_resp = '[]';
		if (is_string($query) && strpos($query, ',') !== false) {
			$req = explode(",", $query, 2);
			$json_resp = get_orcid_query($token, trim($req[0]), trim($req[1]));
			$query = trim($req[0]);
		}

		// Second query : family-name only
		if ($json_resp == '[]')
			$json_resp = get_orcid_query($token, $query);

		if ($json_resp !== '[]')
			$json = $json_resp;

	} while(0);

	// Send response
	header('Content-Type: application/json');
	echo $json;
	exit(0);
}