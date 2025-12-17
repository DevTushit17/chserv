//Contains some utility functions for now
//TODO: Make it more organized

#ifndef UTILS_H
#define UTILS_H

typedef enum
{
	GET,
	POST,
	PUT,
	PATCH,
	DELETE,
	INVALID
} req_type;

const char* get_mime_type(const char *path);

req_type get_req_type(const char *request);

int get_req_path(const char *request, char *out);

#endif