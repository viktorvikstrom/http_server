# Introduction

A simple multithreaded HTTP-server written in C.
The server can handle GET and POST.

## How to run
```bash
# To compile the program.
make

# This will make server use port 4444 (choose port as you like)
./http_server 4444
```

## Client example (Curl)
```bash
# This will retrieve directory index. (index.html)
curl http://localhost:4444/

# This will retrieve content of file: notindex.html
curl http://localhost:4444/notindex.html

# This will run POST-request. The request will be saved in 'submissions.txt'
curl -X POST http://localhost:4444/

# The client should retrieve 404 Not Found.
curl http://localhost:4444/pagedonotexist.html
```