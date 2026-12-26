<?php
#
# Nom du fichier: routes.php
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2026
#

# Loading config file
require_once __DIR__ . '/inc/config/config.inc';

# Loading routes file
require_once __DIR__ . '/inc/config/routes.inc';

$PATH='./'; # Document root
$FUNC='';   # Second element in the URL path

// Requested path, without query string
$path = parse_url($_SERVER['REQUEST_URI'] ?? '/', PHP_URL_PATH) ?: '/';
$path = rawurldecode($path);

// Remove any installation subdirectory 
$base = rtrim(str_replace('\\', '/', dirname($_SERVER['SCRIPT_NAME'])), '/');
if ($base !== '' && str_starts_with($path, $base)) {
    $path = substr($path, strlen($base));
}

// Breakdown: the first segment is the route; the subsequent segments are parameters.
$urloptions = explode('/', trim($path, '/'));
$route = array_shift($urloptions);

# Path info
if (count($urloptions)>0) {
	$PATH='../';                        # Document root
	$FUNC =  array_shift($urloptions);  # Second element in the URL path
}

if (isset($routes[$route])) {
    require __DIR__ . '/' . $routes[$route];
} else {
    http_response_code(404);
    echo '404 - Page not found';
}
exit;

?>
