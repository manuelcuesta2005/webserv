*This project has been created as part of the 42 curriculum by enogueir, mcuesta-.*

# webserv

## Description

webserv is an HTTP/1.1 compliant web server written in C++98. The goal of the project is to implement a fully functional HTTP server from scratch, capable of serving static websites, handling file uploads, executing CGI scripts, and managing multiple clients concurrently through non-blocking I/O.

The server is built around a single `epoll` event loop that handles all I/O operations asynchronously, supports multiple virtual servers on different ports, and is configurable through a custom NGINX-inspired configuration file.

## Instructions

### Requirements

- `g++` with C++98 support
- `make`
- Python 3 (for CGI scripts)
- `php-cgi` (optional, for PHP CGI support)

### Compilation

```bash
make
```

### Execution

```bash
./webserv [configuration_file]
```

If no configuration file is provided, the server loads a default configuration.

### Example

```bash
./webserv conf/webserv.conf
```

### Testing

```bash
# GET request
curl -v http://localhost:8080/

# POST upload
curl -v -X POST --data-binary "hello" http://localhost:8080/uploads/test.txt

# DELETE
curl -v -X DELETE http://localhost:8080/uploads/test.txt

# CGI
curl -v "http://localhost:8080/cgi-bin/script.py?key=value"

# Stress test
siege -b http://localhost:8080/
```

## Features

- Non-blocking I/O with a single `epoll` event loop
- Multiple servers on different ports from a single configuration file
- HTTP methods: GET, POST, DELETE
- Static file serving with MIME type detection
- Directory listing (autoindex)
- Custom error pages
- HTTP redirects
- File uploads with configurable storage location
- CGI execution (Python, PHP, Bash) with timeout handling
- Cookie and session management (bonus)
- Chunked transfer encoding support

## Configuration

The configuration file follows an NGINX-inspired syntax. Example:

```nginx
server {
    listen 0.0.0.0:8080;
    client_max_body_size 10M;

    error_page 404 ./www/errors/404.html;

    location / {
        root ./www/html;
        index index.html;
        allowed_methods GET;
    }

    location /uploads {
        root ./www/html/uploads;
        allowed_methods GET POST DELETE;
        upload_store ./www/html/uploads;
        upload_enabled on;
    }

    location /cgi-bin {
        root ./www/cgi-bin;
        allowed_methods GET POST;
        cgi_handler .py /usr/bin/python3;
    }
}
```

## Resources

### References

- [RFC 7230 - HTTP/1.1 Message Syntax and Routing](https://datatracker.ietf.org/doc/html/rfc7230)
- [RFC 7231 - HTTP/1.1 Semantics and Content](https://datatracker.ietf.org/doc/html/rfc7231)
- [RFC 3875 - The Common Gateway Interface (CGI)](https://datatracker.ietf.org/doc/html/rfc3875)
- [NGINX Documentation](https://nginx.org/en/docs/)
- [epoll man page](https://man7.org/linux/man-pages/man7/epoll.7.html)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)

### AI Usage

Claude (Anthropic) was used by enogueir for the following purposes:

- Designing and reviewing the architecture of the HTTP request parser, router, and response builder
- Debugging specific issues such as CGI environment variable typos, path resolution with `chdir`, and CGI output accumulation
- Implementing the cookie and session management system
- Reviewing the epoll event loop for correctness regarding non-blocking I/O requirements
- Identifying and fixing bugs in POST file upload filename extraction and CGI pipe handling
- Explaining C++98 constraints and suggesting compliant implementations

Gemini (Google) was used by mcuesta- for the following purposes:

- Designing and implementing the socket layer and epoll event loop
- Developing the POST handler and CGI execution engine
- Debugging CGI process management and pipe communication

All AI-generated content was reviewed, tested, and understood before being incorporated into the project.