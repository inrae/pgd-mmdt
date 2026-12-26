<?php

# Nom du fichier: config
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2022-2025
#
# Loading config file
require_once('inc/config/config.inc');
require_once('inc/functions/functions.inc');
require_once('inc/convert/convtools.inc');

include ('inc/header.inc');

if (isset($_GET['terms'])) {
	include ('inc/convert/config_terms.inc');
} elseif (isset($_GET['docs'])) {
	include ('inc/convert/config_docs.inc');
} else {
	include ('inc/convert/tsv2view.inc');
}

include ('inc/footer.inc');

?>
