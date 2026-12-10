/* 

Main C file for the http server implementation

This http server is UNIX ONLY. Windows is not supported.

Made by smegasberla~ 

*/

#define _GNU_SOURCE

#include <stdlib.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include "argparse.h"
#include "networking/net.h"
#include "http/http.h"
#include "dyn/dyn.h"
#include <memory.h>
#include <string.h>
#include <stddef.h>
#include <errno.h>

int main(int argc, char *argv[]) {
  
  // Creating main CLI arg parser called serve
  ap_parser *cli = ap_parser_new("serve");
  
  // Creating a new parser for the run subcommand
  ap_parser *run = ap_add_subcommand(cli, "run", NULL);
  
  // Creating a --port flag that takes a value 
  ap_takes_value_flag(ap_flag_short(run, "port", 'p'), true);
  ap_takes_value_flag(ap_flag_short(run, "backlog", 'b'), true);
  
  /*
  
  Creaating 2 flags:
    - --server: starts serve in server mode
    - --client: starts serve in client mode
  
  */
  
  ap_flag_short(cli, "server", 's');
  ap_flag_short(cli, "client", 'c');
  ap_flag_short(cli, "help", 'h');
  
  // 1. Parse first (handles errors, usage printing, and exits automatically if invalid)
  int parse_status = ap_parse_or_exit(cli, argc, (const char *const *)argv, stderr);
  if (parse_status != 0) {
    ap_parser_free(cli);
    return parse_status;
  }
  
  bool server = ap_flag_bool(cli, "server");
  bool client = ap_flag_bool(cli, "client");

  bool mode = true;
 
  /*
  
  Keeping this as an usage comment example, we dont need this for the --port
     
  if (ap_flag_seen(cli, "port")) { 
    printf("Port flag specified: %ld\n", port);
  } else {
    printf("Using default port: %ld\n", port);
  }
  
  */
  
  if(server) {
    
    mode = true;
    
  } else if (client) {
    
    mode = false;
    
  }
  
  if (ap_flag_bool(cli, "help")) {
    const ap_parser *shown = ap_chosen_subcommand(cli);
    ap_print_help(shown ? shown : cli, stdout);
    ap_parser_free(cli);
    return 0;
  }
  
  const ap_parser *sub = ap_chosen_subcommand(cli);
  
  if (sub) {
    
    if (sub == ap_subcommand(cli, "run")) {
      
      long port = ap_flag_int(sub, "port", 8080);
      long backlog = ap_flag_int(sub, "backlog", 3);
      
      if(mode) {
        
        // Create the socket and set the options
        int fd = createSocket();
        socketOptions(fd);
        
        // Clears the screen and moves the cursor to the top-left
        printf("\033[H\033[J");
        fflush(stdout); // Always flush after writing escape sequences
        printf("Socket with fd %i has been created!\n", fd);
        
        // Creating the struct
        struct sockaddr_in server_addr;

        // Binding + checking result
        int bind_rel = socketBind(fd, &server_addr, port);
        
        if (bind_rel < 0) {
          
          return -1;
          
        }
        
        printf("Binded successfully on port %li on socket with fd %i\n", port, fd);
        
        // Now we listen + check for results
        int listen_rel = socketListen(fd, backlog);
        
        if (listen_rel < 0) {
          
          return -1;
          
        }
        
        printf("Successfully listening on socket with fd %i and a backlog of %li\n", fd, backlog);
        
        // Entering main infinite loop to accpet requests
        while(1) {
          
          struct sockaddr_in client_addr;
          socklen_t client_len = sizeof(client_addr);
          
          // Pass the server fd and the address pointers into your function
          int client_fd = socketAccept(fd, (struct sockaddr *)&client_addr, &client_len);
          
          if (client_fd < 0) {
            continue; // If accept failed, just skip to the next iteration
          }
          
          printf("Accepted a new client connection! (fd: %i)\n", client_fd);
          
          // Creating buffer plus initial setting
          DynArray *buf = malloc(sizeof(DynArray));
          buf->array = NULL;
          buf->size = 0;
          buf->capacity = 0;
          
          char chunk[4096];
          
          while (true) {
            // We receive the bytes into the chunk array
            ssize_t bytes = socketReceive(client_fd, chunk, 4096, 0);
            
            // If the bytes are 0 we break, if less than 0 the function returned an error, we return -1
            if (bytes == 0) {
              break;
            }
            if (bytes < 0) {
              if (errno == EINTR) {
                continue;
              }
              return -1;
            }
          
              // We push the raw bytes into the buf array
              dyn_array_push_bytes(buf, chunk, bytes);
          
              void *marker = memmem(buf->array,buf->size , "\r\n\r\n", 4);
              if (marker != NULL) {
                size_t header_len = (size_t)(((char *)marker - (char *)buf->array));
                
                void *first_line_end = memmem(buf->array, header_len, "\r\n", 2);
                   
                size_t req_len = (size_t)(((char *)first_line_end - (char *)buf->array));
                http_request_line *req_line = parse_request_line((char *)buf->array, req_len);
                
                if (req_line == NULL) {
                  
                  const char *bad_request_response =
                    "HTTP/1.1 400 Bad Request\r\n"
                    "Content-Length: 0\r\n"
                    "Connection: close\r\n"
                    "\r\n";
                  
                  socketSend(client_fd, bad_request_response, strlen(bad_request_response), 0);
                  
                  socketClose(client_fd);
                  free(buf->array);
                  free(buf);
                  
                  continue;
                  
                      
                }
                
                // Creating a dynamic arry containing all the headers
                DynArray *headers = dyn_array_new();
                
                // Parsing all the other headers
                size_t pos = req_len - header_len;
                while (pos < header_len) {
                  
                  // Getting the end of the header line
                  void *line_end = memmem((char *)buf->array + pos, header_len - pos, "\r\n", 2);
                  if (line_end == NULL) {
                    
                    const char *bad_request_response =
                    "HTTP/1.1 400 Bad Request\r\n"
                    "Content-Length: 0\r\n"
                    "Connection: close\r\n"
                    "\r\n";
                  
                    socketSend(client_fd, bad_request_response, strlen(bad_request_response), 0);
                    
                    socketClose(client_fd);
                    free(buf->array);
                    free(buf);
                    
                    continue;
                    
                  }
                  
                  // Parsing the header
                  http_header *header = parse_header((char *)buf->array + pos, (size_t)(((char *)line_end - (char *)(buf->array + pos))));
                  
                  // If the header returns null we return a 400 Bad Request status code
                  if (header == NULL) {
                    
                    const char *bad_request_response =
                    "HTTP/1.1 400 Bad Request\r\n"
                    "Content-Length: 0\r\n"
                    "Connection: close\r\n"
                    "\r\n";
                  
                    socketSend(client_fd, bad_request_response, strlen(bad_request_response), 0);
                    
                    socketClose(client_fd);
                    free(buf->array);
                    free(buf);
                    
                    break;
                    
                  }
                  
                  // Push the header to the dynamic array
                  dyn_array_push(headers, header);
                  
                  // Getting the end of the line offset and updating the position correctly
                  size_t line_end_offset = (size_t)(((char *)line_end - (char *)buf->array));
                  pos = line_end_offset + 2;
                  
                }
                
                for(size_t i = 0; i < headers->size; i++) {
                  
                  void *ele = dyn_array_get(headers, i);
                  http_header *elem = (http_header *)ele;
                  
                  free(elem->key);
                  free(elem->value);
                  
                  free(elem);
                  
                }
                
                free(req_line->method);
                free(req_line->path);
                free(req_line->version);
                free(req_line);
                
                free(buf->array);
                free(buf);
                
                dyn_array_free(headers);
                
                const char *success_request_response =
                    "HTTP/1.1 200 Success\r\n"
                    "Content-Length: 0\r\n"
                    "Connection: close\r\n"
                    "\r\n";
                  
                socketSend(client_fd, success_request_response, strlen(success_request_response), 0);
                
                socketClose(client_fd);
                break;
                  
              }
              // otherwise: loop back around, read more
          }
          
          
        }
       
         
      } else {
        
        // Client mode here, will come later
        
      }
      
    }
  } else {

    // No subcommand was given at all — show help instead of exiting silently
    ap_print_help(cli, stdout);
    ap_parser_free(cli);
    return 0;

  }
  
  ap_parser_free(cli);
  return 0;
}


    
