#include "http_server.h"

#define MAX_WAITING_CLIENTS 5
#define DIRECTORY_INDEX "index.html"

int main(int argc, char *argv[])
{
    int sockfd, port_numb;
    int *connection_fd;
    struct sockaddr_in servaddr, clientaddr;

    if (argc <= 1)
    {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    port_numb = atoi(argv[1]);

    // Check if valid port.
    if (port_numb < 1 || port_numb > 65535)
    {
        fprintf(stderr, "Invalid port number: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Create TCP socket with port_numb.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        fprintf(stderr, "Failed to create socket.");
        return EXIT_FAILURE;
    }

    // Assign port number and IP.
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port_numb);

    // Bind socket.
    if ((bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr))) != 0)
    {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Set socket i listen mode.
    if ((listen(sockfd, MAX_WAITING_CLIENTS)) != 0)
    {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    while (1)
    {
        socklen_t len = sizeof(clientaddr);
        connection_fd = malloc(sizeof(int));

        // Socket should now be able to retrieve data.
        *connection_fd = accept(sockfd, (struct sockaddr *)&clientaddr, &len);
        if (connection_fd < 0)
        {
            perror("accept");
            close(sockfd);
            free(connection_fd);
            return EXIT_FAILURE;
        }

        printf("Client connected!\n");

        // Create thread for each client.
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, thread_handle_client, connection_fd) < 0)
        {
            perror("pthread_create");
            close(sockfd);
            free(connection_fd);
            return EXIT_FAILURE;
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}

void *thread_handle_client(void *arg)
{
    int connection_fd = *(int *)arg;
    free(arg);
    char buffer[4096];

    // Retrieve data from client.
    ssize_t bytes = recv(connection_fd, buffer, sizeof(buffer), 0);
    if (bytes < 0)
    {
        perror("recv");
        return NULL;
    }

    buffer[bytes] = '\0';

    // Decide what to do. GET? POST?
    if (strncmp(buffer, "GET", 3) == 0)
     {
        if (handle_get(connection_fd, buffer) > 0) 
        {
            fprintf(stderr, "handle_get");
        }
    } else if (strncmp(buffer, "POST", 4) == 0)
    {
        if (handle_post(connection_fd, buffer) > 0) 
        {
            fprintf(stderr, "handle_post");
        }
    }

    return NULL;
}

int handle_get(int connection_fd, char *client_data)
{
    // Parse the GET-REQ.
    char method[16], path[256], version[16];
    sscanf(client_data, "%s %s %s", method, path, version);

    // If path is root open directory index.
    char filepath[512];
    if (strcmp(path, "/") == 0) 
    {
        strcpy(filepath, DIRECTORY_INDEX);
    } 
    else // else remove leading slash and copy search path.
    {
        snprintf(filepath, sizeof(filepath), ".%s", path);
    }

    // Retrieve content of given file.
    char *dir_index = read_file(filepath);
    if (dir_index == NULL) 
    {
        send_not_found(connection_fd);
        return EXIT_FAILURE;
    }

    // Retrieve size of the content file.
    long dir_index_size = get_file_size(filepath);
    if (dir_index_size == -1) 
    {
        send_not_found(connection_fd);
        return EXIT_FAILURE;
    }

    // Create header with the size of directory index.
    char header[256];
    snprintf(header, sizeof(header),
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "Content-Length: %ld\r\n"
    "\r\n", dir_index_size);

    send(connection_fd, header, strlen(header), 0);
    send(connection_fd, dir_index, dir_index_size, 0);

    free(dir_index);

    return EXIT_SUCCESS;
}

int handle_post(int connection_fd, char *client_data)
{
    char *body = strstr(client_data, "\r\n\r\n");
    if (body) body += 4;
    
    // Save POST data in submissions.txt
    FILE *f = fopen("submissions.txt", "a");
    if (f) {
        fprintf(f, "--- New submission ---\n%s\n\n", body);
        fclose(f);
    }
    
    printf("POST data received: %s\n", body);
    
    char *response = "HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n\r\n"
                    "<html><body><h1>Tack!</h1>"
                    "<p>Your data have been received!</p></body></html>";
    send(connection_fd, response, strlen(response), 0);
    
    return EXIT_SUCCESS;
}

long get_file_size(const char *filename) 
{
    // Return size in bytes of given file.
    struct stat st;
    if (stat(filename, &st) == 0) {
        return st.st_size;
    }
    return -1;
}

char* read_file(const char *filename) 
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        return NULL;
    }
    
    // Retrieve file size.
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char *content = malloc(file_size + 1);
    if (content == NULL) {
        perror("malloc");
        fclose(file);
        return NULL;
    }
    
    // Read the file.
    size_t bytes_read = fread(content, 1, file_size, file);
    content[bytes_read] = '\0';
    
    fclose(file);
    return content;
}

void send_not_found(int sock)
{
    // Send 404 Not Found to socket.
    char *not_found = "HTTP/1.1 404 Not Found\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: 13\r\n"
                    "\r\n"
                    "404 Not Found";
    send(sock, not_found, strlen(not_found), 0);
}