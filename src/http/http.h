/*

HTTP Request parsing header

Made by smegasberla~

*/

#include <stdio.h>

typedef struct {
    char *key;
    char *value;
    char *method;
    char *path;
    char *version; 
} http_header;

typedef struct {
    char *method;
    char *path;
    char *version;
} http_request_line;

/*

This function creates a fresh, null-terminated copy of a byte range that
isn't null-terminated on its own (a slice of a bigger buffer).

    Example: dup_string(line, 4) where line points at "Host: ..."
             -> returns a new string "Host"

    Parameters:
        const char *line -> pointer to the start of the bytes to copy
        size_t lenght -> how many bytes to copy

Returns a newly malloc'd, null-terminated string. Caller must free() it.

*/
const char *dup_string(const char *line, size_t lenght);

/*

This function parses an header, dividing it into key and value:
    Example: Host: localhost:8080 -> key = Host ; value = localhost:8080
    
    Parameters:
        const char *header -> string of a single header
        size_t lenght -> lenght of the header
        
Return the pointer to a http_header struct on success, return NULL on failure (in that case memchr failed)

*/
http_header *parse_header(const char *header, size_t lenght);

/*

This function parses the HTTP request line, dividing it into method,
path and version:
    Example: GET /hello HTTP/1.1 -> method = GET ; path = /hello ; version = HTTP/1.1

    Parameters:
        const char *line -> string of the request line
        size_t lenght -> lenght of the request line

Return the pointer to a http_request_line struct on success, return NULL
on failure (in that case one of the 2 memchr calls failed)

*/

http_request_line *parse_request_line(const char *line, size_t length);
