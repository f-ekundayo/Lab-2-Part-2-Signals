#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

static volatile sig_atomic_t ticks = 0;        // number of SIGALRM deliveries
static time_t start_time = 0;

void handle_alarm(int sig) {
    (void)sig;
    ++ticks;         // count each second
    alarm(1);        // schedule the next one to keep it periodic
}

void handle_sigint(int sig) {
    (void)sig;
    time_t end = time(NULL);
    long elapsed = (long)(end - start_time);

    // Report totals, then exit immediately
    printf("\nExiting via Ctrl-C (SIGINT)\n");
    printf("Total alarms (seconds counted): %d\n", (int)ticks);
    printf("Total wall-clock seconds: %ld\n", elapsed);
    fflush(stdout);
    _exit(0);  // async-signal-safe exit from a handler
}

int main(void) {
    start_time = time(NULL);

    if (signal(SIGALRM, handle_alarm) == SIG_ERR) {
        perror("signal SIGALRM");
        return 1;
    }
    if (signal(SIGINT, handle_sigint) == SIG_ERR) {
        perror("signal SIGINT");
        return 1;
    }

    alarm(1);   // start 1-second periodic timer

    // Sit idle; signals preempt this
    for (;;) {
        pause();    // sleep until any signal arrives
    }

    return 0;
}
