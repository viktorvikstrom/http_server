http_server: http_server.c
	gcc -Wall -std=gnu11 -o http_server http_server.c

clean:
	rm -f http_server

.PHONY: clean