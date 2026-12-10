/*

C Networking Library implementation for this http server
Made from scratch to learn how to do net programming in C.

Made by smegasberla~

*/

#include "net.h"
#include "../os-check.h"
#include <errno.h>
#include <sys/types.h>
#include <unistdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h> 
#include <string.h>

int createSocket(void) {
    
    /*
    
    We create a new socket, using IPv4 using TCP and default protocol based on the choises
    AF_INET -> IPv4
    SOCK_STREAM -> TCP
    0 -> Default protocol
    
    */
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    
    // The fd(file descriptor) is -1 when its a failure
    if (fd < 0) {
        
        printf("The socket creation failed!\n");
        return -1;   
        
    }
    
    return fd;
    
}

/* 

Socket binding implementation using syscalls
Parameters: 
  int fd -> file descriptor of the socket (returned from createSocket())
  struct sockaddr_in* addr -> struct designed to hold IPv4 addresses
  int port -> port where to bind the socket

This function binds an IPv4 socket on any incoming IP

*/

int socketBind(int fd, struct sockaddr_in* addr, int port) {
    
    // Setting the family to IPv4
    addr->sin_family = AF_INET;
    // Setting the address to any incoming IPv4 address
    addr->sin_addr.s_addr = htonl(INADDR_ANY);
    
    // If port is less or equal than 0 we use the default 8080 port
    // Else we use the specified port parameter
    if (port <= 0) {
        
        addr->sin_port = htons(8080);
        
    } else {
        
        addr->sin_port = htons(port);
        
    }
    
    // Store the bind() result into a int variable
    int result = bind(fd, (struct sockaddr *)addr, sizeof(struct sockaddr_in));
    
    // If result < 0 something happened and we return -1 (bind returned an error)
    if (result < 0) {
        
        printf("Binding the socket with %i fd failed!\n", fd);
        return -1;
        
    }
    
    // Everything went correctly, we return 0
    return 0;
    
}

/*

Listening C implementation.
Parameters:
    - fd: File descriptor of the socket
    - backlog: maximum number of pending client connection requests that the operating system can hold in a queue while waiting for your server to accept them.

This function listens to any connections incoming
*/
int socketListen(int fd, int backlog) {
    
    // Use the listen() unix syscall with fd and backlog parameters
    int result = listen(fd, backlog);
    
    // If result < 0 something bad happened, we return -1 with a explaining log
    if (result < 0) {
        
        printf("Listening on the socket with fd %i failed!\n", fd);
        return -1;
        
    }
    
    // Everything went smoothly, we return 0
    return 0;
    
}

/*

Socket accepting implementation using syscalls
Parameters: 
  int server_fd -> file descriptor of the main listening socket
  struct sockaddr *client_addr -> pointer to hold the connecting client's address info
  socklen_t *addrlen -> pointer to the size of the client address structure

This function blocks execution until a client connects, accepts the connection, and returns a new dedicated socket file descriptor for that client
It returns a NEW file descriptor of the specific client, instead on error returns -1

*/

int socketAccept(int server_fd, struct sockaddr *client_addr, socklen_t *addrlen) {
    
    // We call the accept() unix syscall
    int result = accept(server_fd, (struct sockaddr *)client_addr, addrlen);
  
    // If result < 0, something went bad, we give a explaining log and return -1  
    if (result < 0) {
        
        printf("Accepting on server socket with fd %i failed!\n", server_fd);
        return -1;
        
    }  
    
    // Everything went smoothly, we return the NEW fd for the specific client accepting
    return result;
}

/* 

Socket options configuration implementation using syscalls
Parameters: 
  int fd -> file descriptor of the socket

This function sets socket options (specifically SO_REUSEADDR) to allow immediate reuse of local addresses, preventing "Address already in use" errors upon restarting the server

*/
int socketOptions(int fd) {
    int opt = 1;
    
    /* 
    setsockopt breakdown:
    
    The setsockopt function (short for set socket option) is a system call used in network programming to customize or change the behavior of a socket.
    function prototype: int setsockopt(int sockfd, int level, int optname, const void *optval, socklen_t optlen);
    
        sockfd: The socket you want to configure.
        level: The protocol layer you are targeting (like SOL_SOCKET for socket-level options).
        optname: The specific option you want to change (like SO_REUSEADDR).
        optval: A pointer to the value you want to apply (e.g., turning it on with 1).
        optlen: The size of that value in bytes.
        
    parameter breaakdown:      
        fd: The target socket file descriptor to configure.
        SOL_SOCKET: The protocol level (indicates we are setting an option at the socket layer itself).
        SO_REUSEADDR: The specific option name (allows the socket to bind to a port that is in a TIME_WAIT state).
        &opt: A pointer to the value we want to set (1 to enable the option, 0 to disable it).
        sizeof(opt): The size, in bytes, of the option value being passed.
    
    */
    int result = setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    if (result < 0) {
        printf("Setting socket options for fd %i failed!\n", fd);
        return -1;
    }
    
    return 0;
}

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

ssize_t socketSend(int client_fd, const char *buffer, size_t length, int flags) {
    
    // Calling the send() syscall to send data to a 
    ssize_t bytes = send(client_fd, buffer, length, flags);
    
    // If the number of bytes is -1 , something bad happened, we give log and return -1
    if (bytes < 0) {
        
        printf("Failed to send data to client with fd %i!\n", client_fd);
        return -1;
        
    }
    
    // Everyhting was successful, we return the number of bytes sent
    return bytes;
    
}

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

ssize_t socketReceive(int client_fd, char *buffer, size_t length, int flags) {
    
    // Call the recv() syscall to receive data
    ssize_t bytes = recv(client_fd, buffer, length, flags);
    int saved_errno = errno;
      
    // If bytes < 0, something bad happened, log + return -1
    // Else If bytes == 0 the client disconnected, log + return 0
    if (bytes < 0) {
        
        printf("Receiving data from client with fd %i failed!\n", client_fd);
        errno = saved_errno;
        return -1;
        
    } else if (bytes == 0) {
        
        printf("Client with fd %i disconnected.\n", client_fd);
        return 0;
        
    }
      
    // Everything went as it should, we return the number of bytes received
    return bytes;
}

/* 
Socket closure implementation using system calls
Parameters: 
  int fd -> file descriptor or socket handle to close

This function safely closes an active socket connection (using close() on POSIX or closesocket() on Windows) and returns 0 on success or -1 on error.
*/

int socketClose(int fd) {
    
    // Call the close() syscall
    int result = close(fd);
    
    // If the result < 0 , an error occured, give log + return -1
    if (result < 0) {
        
        printf("An error occured when closing socket with fd %i\n", fd);
        return -1;
        
    }
    
    // Everything went correctly, we return 0
    return 0;
    
}
