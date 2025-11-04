#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static volatile sig_atomic_t got_alarm = 0;

void handle_alarm(int sig) {
    (void)sig; // unused
    printf("Hello World!\n");
    fflush(stdout);
    got_alarm = 1;  // let main() know the handler ran
}

int main(void) {
    // Register the SIGALRM handler
    if (signal(SIGALRM, handle_alarm) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    // Deliver SIGALRM in 5 seconds
    alarm(5);

    // Busy-wait until the handler runs
    while (!got_alarm) {
        // spin
    }

    // Extra line printed from main() after handler returns
    printf("Turing was right!\n");
    fflush(stdout);

    return 0;
}
