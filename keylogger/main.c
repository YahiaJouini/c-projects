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

    /*
    struct timeval time; // timestamp of when event happened
    unsigned short type; // EV_KEY for keypress or EV_REL for relative mouse movement etc
    unsigned short code; // REL_X or KEY_BACKSPACE etc..
    int value; // value 1 is press, value 0 is release
   */
    struct input_event event;

    // enable terminal RAW mode
    if (tcgetattr(STDIN_FILENO, &original_attr) == -1) {
        fprintf(stderr, "tcgetatt failed to get attributes \n");
        return EXIT_FAILURE;
    }

    struct termios raw = original_attr;
    // set flags that ensures raw usage;
    raw.c_lflag &= ~(ICANON | ECHO);

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) {
        fprintf(stderr, "tcsetatt failed to set attributes \n");
        return EXIT_FAILURE;
    }

    while (1) {
        ssize_t bytes_read = read(fd, &event, sizeof(event));
        if (bytes_read < 0) {
            fprintf(stderr, "An error occured\n");
            break;
        }

        // only press keyboard events
        if (event.type != EV_KEY || event.value != 1) continue;

        printf("The code is %d \n", event.code);
    }

    close(fd);
    return 0;
}
