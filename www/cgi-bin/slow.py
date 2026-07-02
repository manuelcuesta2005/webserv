#!/usr/bin/env python3
import time
import sys
print("Content-Type: text/html\r")
print("\r")
sys.stdout.flush()
for i in range(10):
    print("<p>chunk " + str(i) + "</p>\r")
    sys.stdout.flush()
    time.sleep(1)
