#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main(int argc, char* argv[]) {

  int fd;
  unsigned char buffer[26];
  
  fd = open("myfile.bin", O_RDONLY);
  if (fd == -1) {
    perror("Error al abrir el archivo");
    exit(-1);
  }

  lseek(fd, 65, SEEK_SET);

  read(fd, buffer, 26);

  for(int i = 0; i < 26; i++) {
    printf("%c", buffer[i]);
  }

  lseek(fd, 6, SEEK_CUR);

  read(fd, buffer, 26);

  for(int i = 0; i < 26; i++) {
    printf("%c", buffer[i]);
  }

  printf("\n");

  close(fd);

  return 0;
}
