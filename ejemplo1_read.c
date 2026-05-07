#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <signal.h>

#define SHM_NAME "/my_shm"
#define SHM_STRBUF_SIZE 80

void manejador_alarma(int n);
char * var;

int main( int argc, char* argv[]){

  int fd; 
  char * strbuf;

  struct sigaction a;

  a.sa_handler = manejador_alarma;
  sigemptyset(&a.sa_mask);
  a.sa_flags = 0;

  sigaction(SIGALRM, &a, NULL);
  
  fd = shm_open( SHM_NAME, O_RDONLY, 0); 
  if( fd == -1){
    perror( "Error opening shared memory object");
    exit( -1);
  }
 
  strbuf = (char *) mmap( NULL, SHM_STRBUF_SIZE, PROT_READ, 
                          MAP_SHARED, fd, 0); 
  if( strbuf == MAP_FAILED){
    perror( "Error mapping shared memory object");
    exit( -1);
  }
  
  var = strbuf;
   
  alarm(1);
  while(1); 
  return 0;
}

void manejador_alarma(int n){

  printf("%s\n", var);
  alarm(1);
}

