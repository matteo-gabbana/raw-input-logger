#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include <signal.h>
#include <errno.h>

static const int valid_devices[] = {4, 5, 10, 19};
static const size_t number_valid_devices = sizeof (valid_devices) / sizeof (valid_devices[0]);

int contains(int event_number) {

    for (size_t i=0; i<number_valid_devices; i++) {
        if (valid_devices[i] == event_number) {
            return 0;
        }
    }
    return -1;
}

// sig_atomic_t can be modified atomically, so a signal can't arrive in the middle of the operation
static volatile sig_atomic_t running = 1;

void handle_signal_interruption(int signal) {

    (void) signal;
    running = 0;
}

int main(/* int argc, char *argv[] */ void) {

    // if (argc < 2) {
    //     fprintf(stderr, "Use: sudo %s /dev/input/eventX\n", argv[0]);
    //     return 1;
    // }

    // SIGINT = Ctrl+C
    signal(SIGINT, handle_signal_interruption);

    // argv[1] = /dev/input/eventX
    // const char *DEVICE_PATH = argv[1];

    char device_path[64];
    int event_number;

    printf("\nSelect the device you want to track:\n");
    printf("[4]  2.4g wireless keyboard\n");
    printf("[5]  2.4g wireless mouse\n");
    printf("[10] touchpad\n");
    printf("[19] pebble k380s bluetooth keyboard\n> ");

    if (scanf("%d", &event_number) != 1) {
        fprintf(stderr, "Invalid input!\n");
        return 1;
    }
    if (contains(event_number) != 0) {
        fprintf(stderr, "Invalid device!\n");
        return 1;
    }

    snprintf(device_path, sizeof(device_path), "/dev/input/event%d", event_number);

    int file_descriptor = open(device_path, O_RDONLY);
    // -1 = error, 0 = stdin (keyboard), 1 = stdout (monitor), 2 = stderr

    if (file_descriptor == -1) {
        // errno (hidden global variable) = error code
        // perror prints your message followed by ": {errno human-readable translation}"
        perror("Unable to correctly open the device (did you use sudo?)\nSystem error");
        return 1;
    }

    printf("\nListening on %s... (Press Ctrl+C to quit)\n\n", device_path);

    struct input_event event;

    // running being volatile stops the compiler from turning this into a while(1)
    while (running) {

        // -1 = read error
        ssize_t bytes = read(file_descriptor, &event, sizeof(event));

        if (bytes == -1) {
            // errno == EINTR means that read() was interrupted by Ctrl+C, so it must not be treated as a real error
            if (errno == EINTR) {
                continue;
            }
            perror("Read error!\n");
            close(file_descriptor);
            return 1;
        }

        // if we get less bytes than the full size of an input event, we may be reading memory garbage
        if (bytes != sizeof(event)) {
            fprintf(stderr, "Unvalid/incomplete read: %zd byte\n\n", bytes);
            continue;
        }

        switch (event_number) {

            // tastiera wireless vecchia
            // posso lasciare vuoto
            case 4:
                
                break;

            // mouse wireless
            case 5:

                switch (event.type) {

                    case EV_KEY:
                        char *state;
                        if (event.value == 1) {
                            state = "PRESS";
                        } else if (event.value == 0) {
                            state = "RELEASE";
                        } else {
                            state = "HOLD";
                        }
                        printf("[%ld.%06ld] EV_KEY | code: %3u | %s\n", event.time.tv_sec, event.time.tv_usec, event.code, state);
                        break;

                    case EV_REL:
                        char *direction;
                        if (event.code == REL_X) {
                            if (event.value > 0) {
                                direction = "RIGHT";
                            } else {
                                direction = "LEFT";
                            }
                            printf("[%ld.%06ld] EV_REL | X_MOVEMENT = %d %s\n", event.time.tv_sec, event.time.tv_usec, event.value, direction);
                        } else if (event.code == REL_Y) {
                            if (event.value < 0) {
                                direction = "UP";
                            } else {
                                direction = "DOWN";
                            }
                            printf("[%ld.%06ld] EV_REL | Y_MOVEMENT = %d %s\n", event.time.tv_sec, event.time.tv_usec, event.value, direction);
                        } else if (event.code == REL_WHEEL) {
                            if (event.value > 0) {
                                direction = "SCROLL UP";
                            } else {
                                direction = "SCROLL DOWN";
                            }
                            printf("[%ld.%06ld] EV_REL | SCROLL = %d %s\n", event.time.tv_sec, event.time.tv_usec, event.value, direction);
                        } else {
                            printf("[%ld.%06ld] EV_REL | code: %u | val: %d\n", event.time.tv_sec, event.time.tv_usec, event.code, event.value);
                        }
                
                        break;
                }
                
                break;

            // touchpad
            case 10:

                switch (event.type) {

                    case EV_KEY:
                        char *state;
                        if (event.value == 1) {
                            state = "PRESS";
                        } else if (event.value == 0) {
                            state = "RELEASE";
                        } else {
                            state = "HOLD";
                        }
                        printf("[%ld.%06ld] EV_KEY | code: %3u | %s\n", event.time.tv_sec, event.time.tv_usec, event.code, state);
                        break;

                    case EV_ABS:
                        if (event.code == ABS_X || event.code == ABS_MT_POSITION_X) {
                            printf("[%ld.%06ld] EV_ABS | X = %d\n", event.time.tv_sec, event.time.tv_usec, event.value);
                        } else if (event.code == ABS_Y || event.code == ABS_MT_POSITION_Y) {
                            printf("[%ld.%06ld] EV_ABS | Y = %d\n", event.time.tv_sec, event.time.tv_usec, event.value);
                        } else if (event.code == ABS_MT_TRACKING_ID) {
                            // -1 = the finger has been raised
                            printf("[%ld.%06ld] EV_ABS | TRACKING_ID = %d\n", event.time.tv_sec, event.time.tv_usec, event.value);
                        } else {
                            printf("[%ld.%06ld] EV_ABS | code: %u | val: %d\n", event.time.tv_sec, event.time.tv_usec, event.code, event.value);
                        }
                        break;
                }
                
                break;
                
            // pebble k380s
            case 19:

                switch (event.type) {
                    case EV_KEY:
                        char *state;
                        if (event.value == 1) {
                            state = "PRESS";
                        } else if (event.value == 0) {
                            state = "RELEASE";
                        } else {
                            state = "HOLD";
                        }
                        printf("[%ld.%06ld] EV_KEY | code: %3u | %s\n", event.time.tv_sec, event.time.tv_usec, event.code, state);

                        break;
                }

                break;
        }

    }

    printf("\nClean exit :) interrupting the device...\n\n");
    close(file_descriptor);
    return 0;
}