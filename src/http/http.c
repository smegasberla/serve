/*

HTTP Parsing implementation in C

Made by smegasberla~

*/

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <memory.h>
#include <stdlib.h>
#include "http.h"

const char *dup_string(const char *line, size_t lenght) {
    
    // Allocate enough memory for the lenght + 1 counting the terminator
    char *r = (char *)malloc(lenght + 1);
    if (!r) abort();
    // We memcpy only if lenght is not 0
    if(lenght) memcpy(r, line, lenght);
    // Assign the terminator
    r[lenght] = '\0';
    
    // Return the new string
    return r;
    
}

http_header *parse_header(const char *header, size_t lenght) {
    
    // We use memchr to find the first colon in the string
    void *colon = memchr(header, ':', lenght);
    if(colon == NULL) {
        
        return NULL;
        
    }
    
    // We declare a http_header
    http_header *head = malloc(sizeof(http_header));
    if (!head) abort();
    
    // Calculate the sizes
    // If we do later - earlier in an array we get the distance beetween the 2 
    size_t key_len = (size_t)(((char*)colon - (char *)header));
    // We get the starting position of the value
    size_t value_len = lenght - key_len - 1;
    
    // Save the results
    head->key = dup_string(header, key_len);
    head->value = dup_string(colon + 1, value_len);
    
    // Return
    return head;
    
}

http_request_line *parse_request_line(const char *line, size_t length) {
    
    // We use memchr to find the first space in the line (ends the method)
    void *space = memchr(line, ' ', length);
    if(space == NULL) {
        
        return NULL;
        
    }
    
    // If we do later - earlier in an array we get the distance beetween the 2
    size_t method_len = (size_t)(((char*)space - (char *)line));
    
    // How many bytes are left after the method and the first space,
    // for the second memchr to search through
    size_t sec_len =  length - method_len - 1;
    // We search for the second space starting right after the first one,
    // not from the start of the line again (ends the path)
    void *sec_space = memchr(space + 1, ' ', sec_len);
    if(sec_space == NULL) {
        
        return NULL;
        
    }
    
    // We declare a http_request_line
    http_request_line *req_line = malloc(sizeof(http_request_line));
    if (!req_line) abort(); 
    
    // Path runs from right after the first space to the second space
    size_t path_len = (char*)sec_space - (char *)space - 1;
    // Version is whatever's left: total length minus method, path, and both spaces
    size_t ver_len = length - (path_len + method_len) - 2;
    
    // Save the results
    req_line->method = dup_string(line, method_len);
    req_line->path = dup_string(space + 1, path_len);
    req_line->version = dup_string(sec_space + 1, ver_len);
    
    // Return
    return req_line;
}
