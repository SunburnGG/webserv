#!/usr/bin/php-cgi
<?php

echo "Content-Type: text/html\r\n\r\n";

echo "<html>";
echo "<head><title>CGI Test</title></head>";
echo "<body>";
echo "<h1>PHP CGI fonctionne !</h1>";

echo "<p>Bonjour depuis PHP.</p>";

echo "<h2>Informations serveur</h2>";
echo "<ul>";
echo "<li>Method: " . $_SERVER['REQUEST_METHOD'] . "</li>";
echo "<li>Script: " . $_SERVER['SCRIPT_NAME'] . "</li>";
echo "<li>Query: " . $_SERVER['QUERY_STRING'] . "</li>";
echo "</ul>";

echo "</body>";
echo "</html>";

?>