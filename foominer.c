#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <unistd.h>
#include "foominerlib.h"
#include <signal.h>

int contador = 0;
// Manejador para SIGUSR1: Muestra el estado del minero
void handle_sigusr1(int sig) {
    // Usamos la variable global 'hashes' expuesta en foominerlib.h
    printf("Miner (%d) working, %u hashes checked.\n", getpid(), hashes);
    fflush(stdout); // Aseguramos que se imprima al instante
}

// Manejador para SIGALRM: Cancela la terminación tras 2 segundos
void handle_sigalrm(int sig) {
    contador = 0; // Reiniciamos el estado
    printf("Termination cancelled.\n");
    fflush(stdout);
}

// Manejador para SIGINT (Ctrl+C): Gestiona la terminación en dos pasos
void handle_sigint(int sig) {
    if (contador == 0) {
        // Primera pulsación
        printf("\nRequesting miner status.\n");
        
        // Elevamos la señal SIGUSR1 para no duplicar código
        raise(SIGUSR1); 
        
        printf("Press Ctrl+C again within 2 seconds to terminate.\n");
        fflush(stdout);
        
        contador = 1; // Marcamos que ya se ha pulsado una vez
        alarm(2);           // Configuramos la alarma para que suene en 2 segundos
    } else {
        // Segunda pulsación dentro del margen de 2 segundos
        printf("\nTermination requested.\n");
        exit(0); // Finaliza el programa
    }
}

int main( int argc, char* argv[]){

  int difficulty;
  uint32_t nonce_start, nonce_end, nonce_sol;
  struct fooblock b;
  char * blockfile;

  signal(SIGUSR1, handle_sigusr1);
  signal(SIGINT, handle_sigint);
  signal(SIGALRM, handle_sigalrm);


  if( argc < 5){ 
    printf("Too few arguments.\nUsage:\n");
    printf("%s <block file> <difficulty> <nonce start> <nonce end>\n", argv[0]);
    return -1; 
  }

  blockfile = argv[1];
  difficulty = atoi( argv[2]);
  nonce_start = (uint32_t) atol( argv[3]);
  nonce_end = (uint32_t) atol( argv[4]);

  if( fooblock_load( blockfile, &b) == -1)
    return -1;
    
  if( fooblock_mine( &b, difficulty, nonce_start, nonce_end, &nonce_sol) == 0){
    printf("(%d) found nonce %u is valid.\n", getpid(), nonce_sol);
    fooblock_save_solved( blockfile, &b, nonce_sol);
    return 0;
  }
  printf("(%d) Nonce not found.\n", getpid());
  return 1;
}

