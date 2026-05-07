#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

long in = 0, out = 0, i = 0;

void handle_timeout(int sig){
  double piq = (double)in / (double)(in + out);
  if (sig == SIGALRM) printf("\nFinished by timeout after %ld iterations.\n", i);
  if (sig == SIGINT) printf("\nFinished by interruption.\n");
  printf("Valor Calculado: %lf\n", 4 * piq);
  exit(0);
}

int main( int argc, char *argv[])
{
  double piq, xdelta, ydelta;
  long niter,timeout;

  if( argc != 3)
  {
    printf("Invalid number of arguments. Usage:\n");
    printf("%s <iterations>\n", argv[0]);
    exit( -1);
  }

  niter = atol( argv[1]);
  timeout = atoi( argv[2]);

  printf("Process launched (PID=%d)\n", getpid());


  struct sigaction sa;
  sa.sa_handler = handle_timeout;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGALRM, &sa, NULL);
  sigaction(SIGINT, &sa, NULL);

  alarm(timeout);

  srand48( time( NULL));

  for( i = 0; i < niter; i++)
  {
    xdelta = drand48()-0.5;
    ydelta = drand48()-0.5;

    if( xdelta*xdelta + ydelta*ydelta <= 0.25) /* 0.25 is 0.5^2 */
      in++;
    else
      out++;
  }
  piq=(double)in/(double)(in + out);

  printf("Finished after %ld iterations.\n", niter);
  printf("Calculated value: %lf\n", 4*piq);

  return 0;
}


