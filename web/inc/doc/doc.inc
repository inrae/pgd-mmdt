<?php

# Nom du fichier: doc
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2022-2026
#
# Loading config file

$meta_file='docs/doc.md';

include ('inc/parsedown/Parsedown.inc');
include ('inc/parsedown/ParsedownExtra.inc');

include ('inc/header.inc');

if ($FUNC=='about' || isset($_GET['about'])) {
	include ('inc/doc/about.inc');
} elseif ($FUNC=='meta' || isset($_GET['meta'])) {
	include ('inc/doc/meta.inc');
}

include ('inc/footer.inc');

?>
