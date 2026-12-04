/*

C Networking Library header for this http server
Made from scratch to learn how to do net programming in C.

Made by smegasberla~

*/

#include "../os-check.h"
#include <sys/socket.h>
#include <netinet/in.h> 
#include <sys/types.h>

/*
    
We create a new socket, using IPv4 using TCP and default protocol based on the choises:
AF_INET -> IPv4,
SOCK_STREAM -> TCP,
0 -> Default protocol based on the first 2 choises
    
*/
int createSocket(void);

/*

Binding: attaches the socket to an IP (127.0.0.1) and a port (default is 8080)

Socket binding implementation using syscalls
Parameters: 
  int fd -> file descriptor of the socket (returned from createSocket())
  struct sockaddr_in* addr -> struct designed to hold IPv4 addresses
  int port -> port where to bind the socket

This function binds an IPv4 socket on any incoming IP

*/
int socketBind(int fd, struct sockaddr_in* addr, int port);

/*

Listening C implementation.
Parameters:
    - fd: File descriptor of the socket
    - backlog: maximum number of pending client connection requests that the operating system can hold in a queue while waiting for your server to accept them.

This function listens to any connections incoming
*/
int socketListen(int fd, int backlog);

/*

Socket accepting implementation using syscalls
Parameters: 
  int server_fd -> file descriptor of the main listening socket
  struct sockaddr *client_addr -> pointer to hold the connecting client's address info
  socklen_t *addrlen -> pointer to the size of the client address structure

This function blocks execution until a client connects, accepts the connection, and returns a new dedicated socket file descriptor for that client
It returns a NEW file descriptor of the specific client

*/
int socketAccept(int server_fd, struct sockaddr *client_addr, socklen_t *addrlen);

/* 

Socket options configuration implementation using syscalls
Parameters: 
  int fd -> file descriptor of the socket

This function sets socket options (specifically SO_REUSEADDR) to allow immediate reuse of local addresses, preventing "Address already in use" errors upon restarting the server

*/
int socketOptions(int fd);

/*

Socket sending implementation using syscalls
Parameters: 
  int client_fd -> file descriptor of the connected client socket
  const char *buffer -> pointer to the data buffer to be sent
  size_t length -> number of bytes to send
  int flags -> transmission flags (typically 0)

This function transmits data through the client socket file descriptor and returns the number of bytes successfully sent
Returns -1 on errors when something bad happened

*/
ssize_t socketSend(int client_fd, const char *buffer, size_t length, int flags);

/*

Socket receiving implementation using syscalls
Parameters: 
  int client_fd -> file descriptor of the connected client socket
  char *buffer -> pointer to the destination buffer where incoming bytes are stored
  size_t length -> maximum number of bytes to read (buffer size)
  int flags -> reception flags (typically 0)

Returns:
  > 0 -> Number of bytes successfully read
  == 0 -> Client closed the connection gracefully
  -1 -> An error occurred

*/
ssize_t socketReceive(int client_fd, char *buffer, size_t length, int flags);

/* 
Socket closure implementation using system calls
Parameters: 
  int fd -> file descriptor or socket handle to close

This function safely closes an active socket connection (using close() on POSIX or closesocket() on Windows) and returns 0 on success or -1 on error.
*/

int socketClose(int fd);
