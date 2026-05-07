#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

long in = 0, out = 0, i = 0;

// Manejador para salida final
void handle_exit(int sig) {
    double piq = (double)in / (double)(in + out);
    if (sig == SIGALRM) printf("\nFinished by timeout after %ld iterations.\n", i);
    else if (sig == SIGINT) printf("\nFinished by interruption.\n");
    printf("Calculated value: %lf\n", 4 * piq);
    exit(0);
}

// Manejador para información parcial (SIGUSR1)
void handle_usr1(int sig, siginfo_t *info, void *context) {
    double piq = (double)in / (double)(in + out);
    printf("\nPartial result requested (SIGUSR1 from %d).\n", info->si_pid);
    printf("Current calculated value: %lf\n", 4 * piq);
}

int main(int argc, char *argv[]) {
    if (argc != 3) { exit(-1); }
    long niter = atol(argv[1]);
    int timeout = atoi(argv[2]);

    printf("Process launched (PID=%d)\n", getpid());

    // Configurar señales de salida
    struct sigaction sa_exit;
    sa_exit.sa_handler = handle_exit;
    sigemptyset(&sa_exit.sa_mask);
    sa_exit.sa_flags = 0;
    sigaction(SIGALRM, &sa_exit, NULL);
    sigaction(SIGINT, &sa_exit, NULL);

    // Configurar señal SIGUSR1 con SA_SIGINFO
    struct sigaction sa_info;
    sa_info.sa_sigaction = handle_usr1;
    sigemptyset(&sa_info.sa_mask);
    sa_info.sa_flags = SA_SIGINFO; // Necesario para acceder a info->si_pid
    sigaction(SIGUSR1, &sa_info, NULL);

    alarm(timeout);
    srand48(time(NULL));

    for (i = 0; i < niter; i++) {
        double xdelta = drand48() - 0.5;
        double ydelta = drand48() - 0.5;
        if (xdelta * xdelta + ydelta * ydelta <= 0.25) in++;
        else out++;
    }

    double piq = (double)in / (double)(in + out);
    printf("Finished after %ld iterations.\n", niter);
    printf("Calculated value: %lf\n", 4 * piq);

    return 0;
}
