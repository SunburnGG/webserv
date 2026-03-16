#!/usr/bin/env python3

import os
import sys
import urllib.parse

# import time
# time.sleep(200)

print("Content-Type: text/html")
print()

method = os.environ.get("REQUEST_METHOD", "GET")

params = {}

# GET parameters
query_string = os.environ.get("QUERY_STRING", "")
if query_string:
    params.update(urllib.parse.parse_qs(query_string))

# POST parameters
if method == "POST":
    length = int(os.environ.get("CONTENT_LENGTH", 0))
    post_data = sys.stdin.read(length)
    params.update(urllib.parse.parse_qs(post_data))

print("<html><body>")
print("<h1>CGI Test OK</h1>")

print("<h2>Method</h2>")
print(f"<p>{method}</p>")

print("<h2>Parameters</h2>")
for key, value in params.items():
    print(f"<p>{key} = {value}</p>")

print("</body></html>")