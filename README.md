*This project has been created as part of the 42 curriculum by dkittaya, mlaurent.*

## Description

Webserv is a HTTP server written in C++98, developed as part of the 42 curriculum.
The goal of this project is to understand how web servers work internally by implementing a simplified version of an HTTP server similar to NGINX.

The server is capable of:

* Handling multiple clients simultaneously using non-blocking I/O.
* Parsing HTTP requests and generating valid HTTP responses.
* Serving static files.
* Executing CGI scripts.
* Supporting configurable server blocks and locations through a configuration file.

The project focuses on system programming concepts such as:

* Sockets
* TCP/IP networking
* Event-driven architecture
* Process management
* HTTP protocol fundamentals

The server is designed to be efficient by using poll() to manage multiple file descriptors without blocking the execution.

---

# Features

* HTTP/1.1 request parsing
* Static file serving
* Multiple server blocks
* Location-based routing
* CGI execution
* File upload handling
* Custom error pages
* Method restrictions (GET / POST / DELETE)
* Directory indexing 
* Non-blocking client handling using poll()

---

# Project Structure

```
├── config
├── Makefile
├── README.md
├── srcs
│   ├── CGI
│   ├── client
│   ├── errors
│   ├── main.cpp
│   ├── Parsing
│   ├── request
│   ├── response
│   ├── server
│   └── webserv.hpp
├── test_files
└── www
    ├── cgi-bin
    ├── errors
    ├── index
    └── list
```

---

# Instructions

## Requirements

* Linux
* C++ compiler supporting C++98
* make

---

## Compilation

Clone the repository and compile the project:

bash
git clone https://github.com/SunburnGG/webserv.git webserv
cd webserv
make


This will produce the executable:

./webserv

---

## Running the Server

Run the server with a configuration file:

bash
./webserv config.conf

The server will start listening on the ports defined in the configuration file.

---

## Example Request

Open a browser and navigate to:


http://localhost:8080


Or test using curl:

bash
curl http://localhost:8080


---

# Configuration File

The server behavior is defined through a configuration file inspired by NGINX syntax.

Example:

server {

	listen 8080;
	root ./www/index/;
	error_page 404 ./www/errors/404_custom.html;

	location / { 
		root ./www/index/;
		index index.html;
	}

	location /youtube.com {
		return 301 https://www.youtube.com;
	}

	location /errors {
		allow_methods GET POST DELETE;
	}

	location /cgi-bin {
        allow_methods GET POST;
        cgi_pass .py ./usr/bin/python3;
    }
}

Supported directives include:

* listen
* root
* index
* methods
* redirect
* autoindex
* client_max_body_size
* error_page
* cgi

---

# Usage Examples

### GET Request

bash
curl http://localhost:1234/index.html


### POST Request

bash
curl -X POST http://localhost:1234/upload -d "Hello server"


### File Upload

bash
curl -X POST http://localhost:1234/upload -F "file=@example.txt"


### CGI Execution

bash
curl -X POST http://localhost:1234/test.bla


---

# Technical Choices

### Event Loop

The server uses poll() to handle multiple client connections simultaneously.

Advantages:

* Efficient handling of many clients
* No thread overhead
* Scalable event-driven architecture

---

### Client State Machine

Each client connection follows a state machine:


READING → PROCESSING → WRITING → CLOSED


This allows the server to correctly handle partial reads/writes and non-blocking sockets.

---

### Memory Management

The server carefully manages:

* Socket file descriptors
* Client objects
* Poll file descriptor arrays

Tools used for validation:

* valgrind
* lsof
* custom debugging logs

---

# Resources

## HTTP Protocol

* RFC 7230 — Hypertext Transfer Protocol
* https://developer.mozilla.org/en-US/docs/Web/HTTP
* https://httpwg.org/specs/

---

## Networking & System Programming

* Beej's Guide to Network Programming
  https://beej.us/guide/bgnet/

* Linux poll() documentation
  https://man7.org/linux/man-pages/man2/poll.2.html


---

## Web Server Architecture

* NGINX documentation
  https://nginx.org/en/docs/


---

## CGI

* CGI specification
  https://www.rfc-editor.org/rfc/rfc3875

---

# AI Usage

AI tools were used as a learning and documentation aid, but not to automatically generate the final project code.

AI assistance was used for:

* Understanding HTTP protocol concepts
* Learning about poll-based event loops
* Clarifying socket programming behavior
* Debugging specific issues (memory leaks, edge cases)
* Generating examples for documentation and testing

All architectural decisions, implementation, debugging, and testing were performed manually by the project authors.

---

# Authors

Denis Kittayaso
Marc Laurent

---

# License

This project was developed as part of the 42 School curriculum and is intended for educational purposes.
