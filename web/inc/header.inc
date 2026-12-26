<?php
#
# Nom du fichier: header.inc
# Auteur(s): D.JACOB 
# Copyright: (c) INRAE - 2022-2026
#

$TITLE = $MAINTITLE;

#------------------------

# HEAD section

$HEAD1 = '
	<meta http-equiv="Content-Type" content="text/html;charset=utf-8" />
	<link rel="icon" href="'.$PATH.'favicon.ico" />
	<!-- Font -->
	<link rel="preconnect" href="https://fonts.googleapis.com">
	<link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
	<link href="https://fonts.googleapis.com/css2?family=Roboto+Flex:wght@400&display=swap" rel="stylesheet">
';

$HEAD2 = '
	<!-- CSS Bootstrap -->
	<link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@5.0.2/dist/css/bootstrap.min.css">
	<!-- CSS Bootstrap Font Icon  -->
	<link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap-icons@1.10.5/font/bootstrap-icons.css">
';

$HEAD3 = '
	<!-- Bootstrap JS Bundle -->
	<script src="https://cdn.jsdelivr.net/npm/bootstrap@5.0.2/dist/js/bootstrap.bundle.min.js"></script>
';

#---

$HEAD = $HEAD1.$HEAD2.'
	<!-- CSS Maggot -->
	<link rel="stylesheet" href="'.$PATH.'css/style.css">
	<!-- jQuery -->
	<script src="'.$PATH.'js/jquery/jquery.min.js"></script>
	<script src="'.$PATH.'js/formutils.js"></script>
'.$HEAD3;

#---

$HEADMAIN = $HEAD1.'
	<!-- CSS jQuery UI -->
	<!--link rel="stylesheet" href="'.$PATH.'css/jquery/jquery-ui.min.css"-->
	<link rel="stylesheet" href="https://code.jquery.com/ui/1.13.2/themes/base/jquery-ui.min.css">
'.$HEAD2.'
	<!-- CSS Maggot -->
	<link rel="stylesheet" href="'.$PATH.'css/jquery.autocomplete.css">
	<link rel="stylesheet" href="'.$PATH.'css/style.css">
	<link rel="stylesheet" href="'.$PATH.'css/ror-widget.css">
	<!-- jQuery -->
	<!--script src="'.$PATH.'js/jquery/jquery.min.js"></script-->
	<script src="https://code.jquery.com/jquery-3.6.0.min.js"></script>
	<!-- jQuery UI -->
	<!--script src="'.$PATH.'js/jquery/jquery-ui.min.js"></script-->
	<script src="https://code.jquery.com/ui/1.13.2/jquery-ui.min.js"></script>
'.$HEAD3.'
	<!-- JS Maggot -->
	<script src="'.$PATH.'js/formutils.js"></script>
	<script src="'.$PATH.'js/typeahead.min.js"></script>
';

#------------------------

# Get Authentication information
$DEVJS = '';
include ('inc/functions/auth.inc');

# Login information
$infolog = '';

# Authentication information if applicable
if (! is_null($AUTH_TOKEN)) {
	$ROLES = '';
	if (count($AUTH_ROLES)>0)
		$ROLES = implode(', ',$AUTH_ROLES);
	$infolog = '<div style="position: absolute; top: -1px; left: 10px;"><font size="-1">
	            <i>&nbsp;<b>'.$AUTH_TOKEN['name']."</b> ( ".$ROLES.' ) - 
	            <a href="'.$PATH.'logout">Logout</a></i></font></div>';
}

# Put authentication information in the console 
if (strlen($DEVJS))
    $infolog .= '<script>'.$DEVJS.'</script>';

#------------------------

# Minimalist header

$header_open='<div class="entete"><table width="100%"><tr>
<td align="left"><img src="'.$PATH.'img/maggot-icon.png" height="32" width="35">&nbsp;<a class="entete" href="'.$PATH.'">'.$TITLE.'</a></td><td>&nbsp;</td><td align="right">';

$header_close='</td></tr></table></div>';

#------------------------

# Header for Home page / Publish data / Dictionaries / bloxberg / ...

$headder_btn_home = '<div class="btn-group btn-group-lg align-to-right" role="group"><i class="bi bi-house" style="color:grey;"></i><a href="'.$PATH.'" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">Home</button></a></div>';

$header_title = $infolog.$header_open.$headder_btn_home.$header_close;

#------------------------

# Header for Entry / Search

if( ! isset( $_GET['extern'] ) && ! $EXTERN )
{
	$menu_com = '<div class="btn-group btn-group-lg align-to-right" role="group">
	<i class="bi bi-filetype-json" style="color:grey;"></i><a href="'.$PATH.'entry" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off" name="btn-input">Metadata input</button></a>&nbsp;&nbsp;&nbsp;
	<i class="bi bi-search" style="color:grey;"></i><a href="'.$PATH.'search" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off" name="btn-search">Dataset research</button></a>&nbsp;&nbsp;&nbsp;';

	$menu1 = $menu_com . '<i class="bi bi-question-octagon-fill" style="color:grey;"></i><a href="./doc/about" class="search_data">
	<button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">About</button></a>
	</div>';

	$menu2 = $menu_com . '<i class="bi bi-house" style="color:grey;"></i><a href="'.$PATH.'" class="search_data">
	<button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">Home</button></a>
	</div>';
}

if( isset( $_GET['extern'] ) || $EXTERN )
{
	$menu1 = '<div class="btn-group btn-group-lg align-to-right" role="group"><i class="bi bi-question-octagon-fill" style="color:grey;"></i><a href="./doc/about" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">About</button></a></div>';

	$menu2 = '<div class="btn-group btn-group-lg align-to-right" role="group"><i class="bi bi-house" style="color:grey;"></i><a href="'.$PATH.'" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">Home</button></a></div>';
}

$header_main = $infolog.$header_open.$menu2.$header_close;

#------------------------

# Header for Metadata
$header_meta = $infolog.$header_open.$menu2.$header_close;

#------------------------

# Header for Documentation

$header_doc = $header_open.'<div class="btn-group btn-group-lg" role="group">
	<i class="bi bi-eye" style="color:grey;"><a href="'.$PATH.'" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off" name="btn-about">Home</button></a>'.$header_close;

#------------------------

# Header for Configuration

if ($USER == $ADMINGROUP)
	$header_config = $infolog.$header_open.'<div class="btn-group btn-group-lg" role="group">
	<i class="bi bi-eye" style="color:grey;"><a href="'.$PATH.'viewconf" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off" name="btn-conv2">View config.</button></a>
	<i class="bi bi-filetype-json" style="color:grey;"><a href="'.$PATH.'config?terms" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off" name="btn-conv1">Terminlogy</button></a>
	<i class="bi bi-filetype-md" style="color:grey;"><a href="'.$PATH.'config?docs" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off" name="btn-conv3">Documentation</button></a>
	<i class="bi bi-question-octagon-fill" style="color:grey;"></i><a href="'.$maggot_doc_url.'configuration/" class="search_data" target="_blank"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">Help</button></a>
	</div>'.$header_close;
else
	$header_config = $infolog.$header_open.'<div class="btn-group btn-group-lg" role="group">
	<i class="bi bi-house" style="color:grey;"></i><a href="'.$PATH.'" class="search_data"><button type="button" class="btn btn-primary" data-toggle="button" aria-pressed="false" autocomplete="off">Home</button></a>
	</div>'.$header_close;

?>