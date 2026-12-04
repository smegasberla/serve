/* 

Main C file for the http server implementation

This http server is UNIX ONLY. Windows is not supported.

Made by smegasberla~ 

*/

#include <stdio.h>
#include <unistdio.h>
#include <sys/socket.h>
#include "networking/net.h"

int main(int argc, char *argv[]) {
  
  int fd = createSocket();

  printf("%i\n", fd);
  for (int i = 0; i < argc; i++) {
      
      printf("%s ", argv[i]);
    
  }
  
  printf("\n");
  return 0;
    
}


    
