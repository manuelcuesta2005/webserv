*This project has been created as part of the 42 curriculum by enogueir, mcuesta-.*

<div align="center">

# 🌐 webserv

**An HTTP/1.1 web server written from scratch in C++98: one `epoll` loop, many clients, static files, uploads, CGI and sessions**

![C++98](https://img.shields.io/badge/C%2B%2B-98-4F86B0?style=flat-square&logo=cplusplus&logoColor=white)
![HTTP/1.1](https://img.shields.io/badge/HTTP-1.1-7BAFD4?style=flat-square)
![epoll](https://img.shields.io/badge/I%2FO-epoll%20non--blocking-7BAFD4?style=flat-square)
![CGI](https://img.shields.io/badge/CGI-Python%20%C2%B7%20PHP%20%C2%B7%20Bash-7BAFD4?style=flat-square)
![Linux](https://img.shields.io/badge/Linux-only-1f2630?style=flat-square&logo=linux&logoColor=white)
![42 Madrid](https://img.shields.io/badge/42-Madrid-4F86B0?style=flat-square)

<img src="assets/summary.svg" alt="Animation: a browser, curl and siege send requests at the same time; one epoll loop routes each one to static files, uploads, CGI or redirects and answers 200, 201, 301, 404 or 504" width="880" />

[✨ Features](#-features) · [🚀 Usage](#-usage) · [🎬 In action](#-in-action) · [🧠 How it works](#-how-it-works) · [⚙️ Configuration](#️-configuration) · [📚 Resources](#-resources)

</div>

---

## ✨ Features

| | |
|---|---|
| ⚡ **Non-blocking I/O** | a single `epoll` loop serves every client; no threads, no blocking calls |
| 🖥️ **Virtual servers** | several servers on different ports from one configuration file |
| 📄 **Static files** | MIME types, `index` files, directory listing (`autoindex`) and custom error pages |
| 📤 **Uploads** | `POST` to save files, `DELETE` to remove them, size limit per server or location |
| ⚙️ **CGI** | Python, PHP and Bash scripts, with `GET` query strings, `POST` bodies and a timeout (`504`) |
| 🍪 **Sessions (bonus)** | login with cookies; protected locations redirect to `/login` |
| ↪️ **Redirects** | `return 301 /new` and friends |
| 📦 **Chunked bodies** | `Transfer-Encoding: chunked` requests are put back together |
| 🛡️ **Strict config parser** | every mistake is reported with its line and column |

---

## 🚀 Usage

> [!NOTE]
> webserv uses `epoll`, so it runs on **Linux**. On macOS you can use Docker.

```bash
git clone https://github.com/manuelcuesta2005/webserv.git
cd webserv
make
./webserv conf/webserv.conf       # or ./webserv for the default configuration
```

Then open **http://localhost:8080**. The sample configuration starts three servers:

| Port | Server | What's there |
|---|---|---|
| `8080` | main site | static pages, `/uploads`, `/cgi-bin`, redirect `/old → /new` |
| `8081` | admin | control panel behind a login (session cookie) |
| `127.0.0.1:9090` | internal | only reachable from the machine itself |

### 🎛️ Control panel

Open **http://localhost:8081** and log in with the demo user `admin` / `1234`. The panel checks the three servers, sends requests, uploads and deletes files, runs CGI scripts and shows the error pages, all from the browser.

It works from whatever address you open it with (`localhost`, an IP on your network, a Docker host…). The internal server on `9090` shows as *solo local* when you are not on the same machine, which is expected.

<details>
<summary><b>🐳 Run it on macOS with Docker</b></summary>
<br/>

```bash
docker run --rm -it -p 8080:8080 -p 8081:8081 -v "$PWD":/src -w /src debian:bookworm-slim \
  bash -c "apt-get update -qq && apt-get install -y -qq g++ make python3 >/dev/null && make && ./webserv conf/webserv.conf"
```

Then open http://localhost:8080 for the site and http://localhost:8081 for the control panel.
</details>

---

## 🎬 In action

Real output of `curl` against the server, recorded on Linux:

<div align="center">
<img src="assets/demo.svg" alt="Terminal: GET returns 200, a missing page 404, DELETE on / 405, /old redirects 301 to /new, a file is uploaded (201), read and deleted, the CGI script receives the query string, the admin server redirects to /login, and 200 parallel requests all return 200" width="880" />
</div>

And the pages it serves:

<div align="center">
<img src="assets/page-dashboard.jpg" alt="Control panel on port 8081: ports 8080 and 8081 answer 200 OK, 9090 is internal" width="880" />
<br/><sub>Control panel · <code>:8081</code></sub>
</div>
<br/>

<table>
<tr>
<td width="33%"><img src="assets/page-index.jpg" alt="Home page served by webserv" /></td>
<td width="33%"><img src="assets/page-login.jpg" alt="Login page of the admin server" /></td>
<td width="33%"><img src="assets/page-e404.jpg" alt="Custom 404 error page" /></td>
</tr>
<tr>
<td align="center"><sub>Home page · <code>:8080</code></sub></td>
<td align="center"><sub>Admin login · <code>:8081</code></sub></td>
<td align="center"><sub>Custom error page</sub></td>
</tr>
</table>

---

## 🧠 How it works

<details open>
<summary><b>1️⃣ One loop for every connection</b></summary>
<br/>

All listening sockets and client sockets are **non-blocking** and registered in one `epoll` instance. The loop waits until some socket is ready, does a little work on it (accept, read a piece, write a piece) and moves on. A slow client never stops the others: in the test above, 200 requests from 50 parallel clients were all answered with `200`.
</details>

<details>
<summary><b>2️⃣ Parse the request, piece by piece</b></summary>
<br/>

Data arrives in chunks, so the request parser keeps its state between reads: request line, headers, then the body, using `Content-Length` or `Transfer-Encoding: chunked`. A body bigger than `client_max_body_size` is answered with `413`.
</details>

<details>
<summary><b>3️⃣ Route it to the right location</b></summary>
<br/>

The router finds the server for that port and the **longest matching `location`**, checks that the method is allowed (`405` if not), and picks what to do: serve a file, list a directory, save an upload, redirect, or run a CGI script.
</details>

<details>
<summary><b>4️⃣ Run CGI scripts without blocking</b></summary>
<br/>

For `.py`, `.php` or `.sh` files, the server forks the interpreter, passes the request in CGI environment variables (`REQUEST_METHOD`, `QUERY_STRING`, `CONTENT_LENGTH`…) and the body through a pipe. The pipes are watched by the same `epoll` loop. A script that stops sending output is killed and the client gets `504`.
</details>

<details>
<summary><b>5️⃣ Build the response</b></summary>
<br/>

Status line, headers (`Content-Type`, `Content-Length`, `Location`, `Set-Cookie`…) and body, written back as the socket accepts it. Errors use the custom pages from the configuration.
</details>

---

## ⚙️ Configuration

The configuration file uses an NGINX-like syntax. A shortened example from [`conf/webserv.conf`](conf/webserv.conf):

```nginx
server {
    listen      0.0.0.0:8080;
    server_name localhost;
    client_max_body_size 10485760;            # bytes

    error_page  404 ./www/errors/404.html;

    location / {
        root    ./www/html;
        index   index.html;
        methods GET POST;
    }

    location /uploads {
        root          ./www/html/uploads;
        methods       GET POST DELETE;
        autoindex     on;
        upload_store  ./www/html/uploads;
    }

    location /cgi-bin {
        root          ./www/cgi-bin;
        methods       GET POST;
        cgi_extension .py /usr/bin/python3;
    }

    location /old {
        return 301 /new;
    }
}
```

Several `server` blocks can share the same `host:port`: they use a single listening socket and the first one is the default.

Mistakes are caught before the server starts, with the exact line and column ([`conf/tests/`](conf/tests) has one file per case):

<div align="center">
<img src="assets/config.svg" alt="Terminal: broken configuration files are rejected with messages such as line 5:5: expected ';' after 'listen' value, and line 8:21: unknown HTTP method 'BREW'" width="880" />
</div>

---

## 🗂️ Project structure

```text
webserv/
├── src/
│   ├── main.cpp
│   ├── config/      # tokenizer, parser and validator of the configuration file
│   ├── core/        # sockets, epoll loop (Monitor), methods, CGI handler
│   ├── http/        # request parser, request and response
│   └── router/      # picks the server and location for each request
├── include/
├── conf/            # sample configuration + test cases
└── www/             # pages, error pages, CGI scripts, admin dashboard
```

---

## 📚 Resources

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

---

## 👥 Authors

<div align="center">

<a href="https://github.com/manuelcuesta2005"><img src="assets/author-manuelcuesta2005.svg" alt="Manuel Cuesta (@manuelcuesta2005)" width="400" /></a>
<a href="https://github.com/Dardo95"><img src="assets/author-Dardo95.svg" alt="@Dardo95" width="400" /></a>

Made at **42 Madrid**.

</div>
