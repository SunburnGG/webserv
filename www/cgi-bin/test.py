#!/usr/bin/env python3

import cgi, cgitb

form = cgi.FieldStorage()

filename = form.getvalue("filename")
content = form.getvalue("content")

print("Content-type: text/html\r\n")

print("<html>")
print("<head>")
print("<title> MY FIRST CGI FILE </title>")
print("</head>")
print("<body>")
print("<h3> This is HTML's Body Section </h3>")
print(filename)
print(content)
print("</body>")
print("</html>")