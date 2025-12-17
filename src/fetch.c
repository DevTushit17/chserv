#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "fetch.h"
// #include <sys/socket.h>

//Maximum size of Request head is 4KBs
#define MAX_HEAD_SIZE 4096

//incomplete currently
int fetch_req(int client_fd, char* head_buff, int *head_len, char* body_buff, int *body_len) {
    head_buff = malloc(MAX_HEAD_SIZE);

    int head_res = fetch_req_head(client_fd, head_buff);
    if (head_res <= 0) return head_res;
    *head_len = head_res;

    //TODO: Need to parse the request head here itself, but just getting request type without full parsing right now
    //Assuming that requests received are always valid 
    int typelen = strchr(head_buff, ' ') - head_buff;
    char type[10];
    
    strncpy(type, head_buff, typelen);
    type[typelen] = '\0';

    if (strcmp(type, "PUSH") != 0 && strcmp(type, "PUT") != 0 && strcmp(type, "PATCH") != 0 ) {
        body_buff = NULL;
        body_len = 0;
    }
    return 1;
}

// > 0 : Length of request head
// 0 : connection closed by client
// -1 : Error
//-2 : Request head too large
int fetch_req_head(int client_fd, char* out_s) {
    int curr_len = 0;
    char * delimiter = "\r\n\r\n";

    while (curr_len < MAX_HEAD_SIZE-1) {
        ssize_t bytes_read = read(client_fd, out_s, MAX_HEAD_SIZE-1-curr_len);
        if (bytes_read == 0) return 0;
        if (bytes_read < 0) return -1;

        curr_len += bytes_read;
        out_s[curr_len] = '\0';

        char *end_ptr = strstr(out_s, delimiter);
        if (end_ptr) {
            out_s[end_ptr - out_s + 4] = '\0';
            return end_ptr - out_s + 4;
        }
    }

    return -2;
}

//Not working currently as intended, will probably remove it
int fetch_req_body(int client_fd, char* out_s, size_t body_len) {
    if (!body_len) return 0;
    size_t curr_len = 0;

    out_s = (char *)malloc(sizeof(char)*body_len);

    while( curr_len < body_len) {
        ssize_t bytes_read = read(client_fd, out_s+curr_len, body_len-curr_len);
        if (bytes_read <= 0) return -1;
        else {
            curr_len += bytes_read;
            out_s[curr_len] ='\0';
        }
    }
    return curr_len;
}