#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define ARRAY_SIZE 10

int main( int argc, char* argv[]){

  int myarray[ ARRAY_SIZE];
  int num = 0; 
  int fd; 

  fd = open( "myfile.bin", O_RDWR);
  if( fd == -1){
    perror("Error opening file");
    exit( -1);
  }
  
  off_t offset = lseek(fd, -(off_t)sizeof(int), SEEK_END);

  if(offset != -1){
    read(fd, &num, sizeof(int));
  }else{
    num = 0;
  }

  for(int i = 0; i < ARRAY_SIZE; i++){
    myarray[i] = num + i + 1;
  }

  lseek(fd, 0, SEEK_END);
  write(fd, myarray, ARRAY_SIZE * sizeof(int));

  close(fd);

  return 0;
}

