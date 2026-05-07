#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main( int argc, char* argv[]){

  int fd;

  struct stat s;

  fd = open( "myfile.bin", O_RDONLY);
  if( fd == -1){
    perror("Error opening file");
    exit( -1);
  }
  if (fstat(fd, &s) == -1) {
    perror("Error getting file status (fstat)");
    close(fd);
    exit(-1);
  }

  off_t tam_archivo = s.st_size;

  if (tam_archivo == 0) {
      printf("El archivo está vacío.\n");
      close(fd);
      return 0;
  }

  int num_elements = tam_archivo / sizeof(int);
  int *myarray = (int *)malloc(tam_archivo);

  if (myarray == NULL) {
      perror("Error allocating memory");
      close(fd);
      exit(-1);
  }

  ssize_t bytes_read = read(fd, myarray, tam_archivo);

  if (bytes_read != tam_archivo) {
      perror("Error al leer el archivo completo");
      free(myarray);
      close(fd);
      exit(-1);
  }

  printf("Contenido leído (%d enteros):\n", num_elements);
  for (int i = 0; i < num_elements; i++) {
    printf("%d ", myarray[i]);
  }
  free(myarray);
  close(fd);

  return 0;
}

