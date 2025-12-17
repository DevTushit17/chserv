#ifndef FETCH_H
#define FETCH_H

#include <sys/types.h>

//Fetches the request head from the client socket, free out_s manually
//Returns -1 on failure, -2 if the request head is more than 4KB
int fetch_req_head(int client_fd, char* out_S);

//Fetches the body portion of a request of maximum length body_len
//To be called right after fetch_req_head() 
int fetch_req_body(int client_fd, char* out, size_t body_len);

#endif