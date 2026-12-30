#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Use: sudo %s /dev/input/eventX\n", argv[0]);
        return 1;
    }

    // argv[1] = /dev/input/eventX
    const char *DEVICE_PATH = argv[1];

    int file_descriptor = open(DEVICE_PATH, O_RDONLY);
    // -1 = error, 0 = stdin (keyboard), 1 = stdout (monitor), 2 = stderr
    if (file_descriptor == -1) {
        // errno (hidden global variable) = error code
        // perror prints your message followed by ": {errno human-readable translation}"
        perror("Unable to correctly open the device (did you use sudo?)\nSystem error");
        return 1;
    }

    printf("\nListening on %s... (Press ESC to quit)\n\n", DEVICE_PATH);

    struct input_event event;

    while (1) {

        // -1 = read error
        ssize_t bytes = read(file_descriptor, &event, sizeof(event));

        if (bytes == -1) {
            perror("Read error!");
            close(file_descriptor);
            return 1;
        }

        // if we get less bytes than the full size of an input event, we may be reading memory garbage
        if (bytes != sizeof(event)) {
            fprintf(stderr, "Unvalid/incomplete read: %zd byte\n", bytes);
            continue;
        }

        // EV_KEY = button event
        if (event.type == EV_KEY) {
            char *state;
            if (event.value == 1) {
                state = "PRESS";
            } else if (event.value == 0) {
                state = "RELEASE";
            } else {
                state = "REPEAT";
            }

            // esc = code 1
            if (event.code == 1) {
                break;
            }

            printf("[%ld.%06ld] EV_KEY | code: %3u | %s\n", event.time.tv_sec, event.time.tv_usec, event.code, state);
        }
    }

    close(file_descriptor);
    return 0;
}