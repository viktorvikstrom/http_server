#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h> 
#include <sys/types.h> 
#include <sys/stat.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

/**
 * Thread function to handle GET or POST requests.
 */
void *thread_handle_client(void *arg);

/**
 * Function that handles GET-request.
 * 
 * @param connection_fd The socket.
 * @param client_data The data recieved from the client.
 * 
 * @return -1 on error, else success.
 */
int handle_get(int connection_fd, char *client_data);

/**
 * Function to read and recieve content of given file.
 * 
 * @param filename The filepath.
 * 
 * @return The contents of the given file
 */
char* read_file(const char *filename);

/**
 * Help function to retrieve size of file in bytes.
 * 
 * @param filename The filepath.
 * 
 * @return -1 on error, else the size.
 */
long get_file_size(const char *filename);

 /**
  * Help function to send 404 Not found.
  * 
  * @param sock The socket.
  */
void send_not_found(int sock);

/**
 * Function to handle POST-requests.
 * 
 * @param connection_fd The socket.
 * @param client_data The data recieved from the client.
 * 
 * @return -1 on error, else success.
 */
int handle_post(int connection_fd, char *client_data);

#endif