#!/usr/bin/env python3
import os
print("Content-Type: text/html\r")
print("\r")
print("<html><body>")
print("<p>REQUEST_METHOD: " + os.environ.get("REQUEST_METHOD", "NOT SET") + "</p>")
print("<p>QUERY_STRING: " + os.environ.get("QUERY_STRING", "NOT SET") + "</p>")
print("<p>CONTENT_LENGTH: " + os.environ.get("CONTENT_LENGTH", "NOT SET") + "</p>")
print("<p>SCRIPT_FILENAME: " + os.environ.get("SCRIPT_FILENAME", "NOT SET") + "</p>")
print("</body></html>")
