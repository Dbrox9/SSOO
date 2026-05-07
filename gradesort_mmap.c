#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/mman.h>
#include "filesort.h"

int gradesort( int fd) 
{
  int i, j, nswaps = 0, nelem, swap;
  struct evaluation *pe, temp;
  struct stat s;

  /* TO-DO: Obtain file size */
if (fstat(fd, &s) == -1) {
    perror("Error getting file size");
    exit(-1);
  }

pe = (struct evaluation *) mmap(NULL, s.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  /* TO-DO: Map the file */
  if( pe == MAP_FAILED)
  {   
    perror("Error mapping file");
    exit( -1);
  }

  /* TO-DO: Calculate the number of items in the file */

  nelem = s.st_size / sizeof(struct evaluation);

  for( i=0; i < nelem-1 ; i++){
    swap = 0;
    for( j=0 ; j<nelem-i-1; j++)
      if( pe[j].avgrade < pe[j+1].avgrade)
      {   
        /* TO-DO: Swap the items */
	temp = pe[j];
        pe[j] = pe[j+1];
        pe[j+1] = temp;
        swap = 1;
        nswaps++;
      }   
    if( swap == 0)
      break;
  }
  
  /* TO-DO: Unmap the file */
  munmap(pe, s.st_size);
  return nswaps;
}

