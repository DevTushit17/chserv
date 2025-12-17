#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include <errno.h>

#include <unistd.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>

#include <netinet/in.h>
#include <netinet/ip.h>

#include <sys/time.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/sendfile.h>

#include "utils.h"
#include "fetch.h"

char * separator = "\n--------------------\n";

// int get_header(int client_fd, char *buffer, size_t buffsize)
// {
// 	char *delimiter = "\r\n\r\n";
// 	int total = 0;

// 	while (1)
// 	{
// 		ssize_t remaining = buffsize - total;
// 		if (remaining == 0) return -2;

// 		ssize_t bytes_read = read(client_fd, buffer + total, remaining);		
// 		if (bytes_read <= 0) return -1;
// 		else
// 		{
// 			total += bytes_read;
// 			buffer[total] = '\0';

// 			if (strstr(buffer, delimiter) != NULL) break;
// 		}	
// 	}

// 	return total ? total : -1;
// }

// Creates a socket, and binds it to a port number
int create_server()
{
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_fd == -1)
	{
		printf("Socket creation failed: %s...\n", strerror(errno));
		return -1;
	}

	int reuse = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
	{
		printf("SO_REUSEADDR failed: %s \n", strerror(errno));
		return -1;
	}

	struct sockaddr_in serv_addr = {
		.sin_family = AF_INET,
		.sin_port = htons(4221),
		.sin_addr = {htonl(INADDR_ANY)},
	};

	if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) != 0)
	{
		printf("Bind failed: %s \n", strerror(errno));
		return -1;
	}

	int connection_backlog = 5;
	if (listen(server_fd, connection_backlog) != 0)
	{
		printf("Listen failed: %s \n", strerror(errno));
		return -1;
	}
	return server_fd;
}

int run_server(int server_fd)
{
	unsigned int client_addr_len;
	struct sockaddr_in client_addr;
	client_addr_len = sizeof(client_addr);
	char *internal_error = "HTTP/1.1 500 SERVER ERROR\r\n\r\n";

	while (1)
	{
		int out_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
		if (out_fd < 0)
			continue;
		
		struct timeval tv;
		tv.tv_sec = 2;  
		tv.tv_usec = 0;
		setsockopt(out_fd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);

		printf("%s",separator);
		printf("\nClient connected, request received\n");

		size_t req_max_size = 4096;
		char req[req_max_size];
		int req_length = fetch_req_head(out_fd, req);
		printf("Request Head length : %d\n", req_length);
		printf("Request : \n%s", req);
		
		// char * out_s = NULL;
		// int req_body_length = fetch_req_body(out_fd, out_s, 5);
		// printf("Request Body : %s\n", out_s);
		// printf("Request Body Length : %d\n", req_body_length);
		

		if (req_length < 0)
		{
			if (req_length == -1) {
				send(out_fd, internal_error, strlen(internal_error), 0);
			}
			else{
				char* bad_request = "HTTP/1.1 400 BAD REQUEST\r\n\r\n";
				send(out_fd, bad_request, strlen(bad_request), 0);
			}
			close(out_fd);
			printf("Connection closed\n");
			continue;
		}

		char path[1024];
		if (get_req_path(req, path) == -1) {
			close(out_fd);
			printf("Path detection failed, closing connection");
			continue;
		}
		
		
		req_type type = get_req_type(req);
		printf("Request no. : %d\n", (int)type);
		printf("Path : %s\n", path);

		char *correctpath = "/";
		char *echo = "echo";
		char *content = "content";

		if (strcmp(path, correctpath) == 0)
		{
			char *res_head = "HTTP/1.1 200 OK\r\n\r\n";
			send(out_fd, res_head, strlen(res_head), 0);

			// send_text_res("HTTP/1.1 200 OK\r\n\r\n", "", 1);
		}
		else if (strstr(path, echo) != NULL)
		{
			char *ans = strchr(path + 1, '/') + 1;
			size_t ans_len = strlen(ans);
			char *res_head;
			char *res_body;

			if (asprintf(&res_head, "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: %zu\r\n\r\n", ans_len) == -1){
				send(out_fd, internal_error, strlen(internal_error), 0);
				printf("Response generation failed, closing connection");
				close(out_fd);
			}
			
			if (asprintf(&res_body, "%s", ans) == -1) {
				send(out_fd, internal_error, strlen(internal_error), 0);
				printf("Response generation failed, closing connection");
				close(out_fd);
			}

			send(out_fd, res_head, strlen(res_head), 0);
			send(out_fd, res_body, ans_len, 0);

			free(res_head);
			free(res_body);
			
		}
		else if (strstr(path, content) != NULL)
		{
			// If file is present
			if (access(path + 1, F_OK) != 0)
			{
				char *res_head = "HTTP/1.1 404 File Not Found\r\n\r\n";
				send(out_fd, res_head, strlen(res_head), 0);
			}
			else
			{
				int req_file = open(path + 1, O_RDONLY);
				struct stat req_file_stat = {0};
				fstat(req_file, &req_file_stat);

				const char *mime_type = get_mime_type(path);
				size_t req_file_size = req_file_stat.st_size;

				char *res_head;
				if (asprintf(&res_head, "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %zu\r\n\r\n", mime_type, req_file_size) == -1){
					send(out_fd, internal_error, strlen(internal_error), 0);
					printf("Response generation failed, closing connection");
					close(out_fd);
				}				

				send(out_fd, res_head, strlen(res_head), 0);
				sendfile(out_fd, req_file, 0, req_file_size);

				close(req_file);
				free(res_head);
			}
		}
		else
		{
			char *res_head = "HTTP/1.1 404 Not Found\r\n\r\n";
			send(out_fd, res_head, strlen(res_head), 0);
		}
		close(out_fd);
		printf("Connection closed\n");
	}
}



int main()
{
	setbuf(stdout, NULL);
	setbuf(stderr, NULL);

	int server_fd = create_server();

	if (server_fd == -1)
	{
		return 1;
	}

	printf("Server created & listening on port 4221 ...");
	run_server(server_fd);
	close(server_fd);

	return 0;
}