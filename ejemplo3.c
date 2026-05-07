#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define START_VAL 100000000

void mysigaction( int n, siginfo_t * info, void * context);

int main( int argc, char* argv[]){

    long i, j;

    struct sigaction a;

    a.sa_sigaction = mysigaction;
    sigemptyset( &a.sa_mask);
    a.sa_flags = SA_SIGINFO;

    sigaction( SIGINT, &a, NULL);


    for( i = START_VAL; ; i++){
      for( j = 2 ; j < i; j++)
        if ((i % j) == 0)
          break;
      if( j == i)
        printf("%ld\n", i); 
    }   

    return 0;
}

void mysigaction( int n, siginfo_t * info, void * context){

    printf("It is a good day to die... but the day is not yet over.\n");
    signal( SIGINT, SIG_DFL);

    printf("El PID del proceso: %d \n", info->si_pid);
}  
