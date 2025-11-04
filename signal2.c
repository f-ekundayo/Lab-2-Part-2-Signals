#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

static volatile sig_atomic_t got_alarm = 0;

void handle_alarm(int sig) {
    (void)sig;
    printf("Hello World!\n");
    fflush(stdout);
    got_alarm = 1;
}

int main(void) {
    if (signal(SIGALRM, handle_alarm) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    // Repeat forever: every 5 seconds print from handler, then from main
    for (;;) {
        got_alarm = 0;
        alarm(5);

        // Busy-wait until the handler fires
        while (!got_alarm) {
            // spin
        }

        // Printed by main after the handler has run
        printf("Turing was right!\n");
        fflush(stdout);
    }

    return 0;
}
