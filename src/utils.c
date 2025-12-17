#include "utils.h"
#include <string.h>
#include <strings.h>
#include <assert.h>

struct mime_map
{
	const char *extension;
	const char *mime_type;
};

const struct mime_map mime_types[] = {
	{".html", "text/html"},
	{".css", "text/css"},
	{".js", "application/javascript"},
	{".json", "application/json"},
	{".png", "image/png"},
	{".jpg", "image/jpeg"},
	{".jpeg", "image/jpeg"},
	{".gif", "image/gif"},
	{".svg", "image/svg+xml"},
	{".ico", "image/x-icon"},
	{".txt", "text/plain"},
	{".pdf", "application/pdf"},
	{".zip", "application/zip"},
	{".mp4", "video/mp4"},
	{NULL, NULL} 	
};

const char* get_mime_type(const char *path)
{
	const char *dot = strrchr(path, '.');
	if (!dot)
		return "application/octet-stream"; // Default binary

	for (int i = 0; mime_types[i].extension != NULL; i++)
	{
		if (strcmp(dot, mime_types[i].extension) == 0)
		{
			return mime_types[i].mime_type;
		}
	}

	return "application/octet-stream"; 
}

//returns the type of request
req_type get_req_type(const char *request)
{
	assert(strlen(request) > 0);

	char *pos = strchr(request, ' ');
	char type[pos - request + 1];

	strncpy(type, request, pos - request);
	type[pos - request] = '\0';

	const char *types[] = {"GET", "POST", "PUT", "PATCH", "DELETE"};
	size_t num_types = sizeof(types) / sizeof(types[0]);

	for (size_t i = 0; i < num_types; i++)
	{
		if (strcasecmp(type, types[i]) == 0) return (req_type)i;
	}

	return INVALID;
}

// Puts the request URL in the out string and returns the length of the path, -1 if fails
int get_req_path(const char *request, char *out)
{
	assert(strlen(request) > 0);

	char *needle = " ";
	char *pos1 = strstr(request, needle);
	int i = 0;

	if (pos1 != NULL)
	{
		pos1++;
		char *pos2 = strstr(pos1, needle);

		if (pos2 != NULL)
		{
			while (pos1 != pos2)
			{
				out[i] = pos1[0];
				i++;
				pos1++;
			}
			out[i] = '\0';
			return i;
		}
	}
	return i ? i : -1;
}
