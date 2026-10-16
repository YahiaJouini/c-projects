#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

int fd = -1;  // keyboard input events file descriptor
struct termios original_attr;  // original attributes of our terminal

static void handle_sigint(int signo) {
    if (fd >= 0) close(fd);
    // do something with it so the compiler doesn't complain
    (void)signo;
    tcsetattr(STDIN_FILENO, TCSANOW, &original_attr);
    write(STDERR_FILENO, "\nSIGINT caught, cleaned up\n", 27);
    _exit(128 + SIGINT);
}

int main(void) {
    struct sigaction sa = {.sa_handler = handle_sigint, .sa_flags = SA_RESTART};
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);

    char* device = "/dev/input/event3";
    fd = open(device, O_RDONLY);

    if (fd < 0) {
        fprintf(stderr, "Failed to open input device : %s\n", device);
        return EXIT_FAILURE;
    }

    close(fd);
    return 0;
}
