<?php
#
# Nom du fichier: routes.inc
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2026
#

// Allowed routes: URL => script
$routes = [
  # Home page
    ''           => 'inc/home.inc',
  # Metadata input
    'entry'      => 'inc/entry/entry.inc',
    'send'       => 'inc/entry/send.inc',

  # Dataset research
    'search'     => 'inc/search/search.inc',
    'view'       => 'inc/search/view.inc',
    'metadata'   => 'inc/search/metadata.inc',

  # Data repositories 
    'dataverse'  => 'inc/dataverse/dataverse.inc',
    'zenodo'     => 'inc/zenodo/zenodo.inc',

  # Dictionaries
    'dictionary' => 'inc/dictionary/dictionary.inc',
    'save'       => 'inc/dictionary/save.inc',

  # Configuration
    'config'     => 'inc/convert/config.inc',
    'copy'       => 'inc/convert/copy.inc',
    'viewconf'   => 'inc/convert/viewconf.inc',
 
  # Documentation
    'doc'        => 'inc/doc/doc.inc',

  # Private access
    'access'     => 'inc/access/access.inc',

  # Check some information
    'check'      => 'inc/functions/check.inc',

  # OAI-PMH
    'oai'        => 'inc/oaipmh/oai.inc',

  # bloxberg
    'bloxberg'   => 'inc/bloxberg/bloxberg.inc',
];

?>