#include <string.h>
#include <stddef.h>
#include <signal.h>
#include <time.h>

typedef struct notify_request {
    char reserved[45];
    char message[3075];
} notify_request_t;

int sceKernelSendNotificationRequest(
    int,
    notify_request_t *,
    size_t,
    int
);

static volatile sig_atomic_t running = 1;

static void stop_payload(int signal_number) {
    (void)signal_number;
    running = 0;
}

static void notify(const char *message) {
    notify_request_t req;
    memset(&req, 0, sizeof(req));
    strncpy(req.message, message, sizeof(req.message) - 1);
    sceKernelSendNotificationRequest(0, &req, sizeof(req), 0);
}

int main(void) {
    signal(SIGTERM, stop_payload);
    signal(SIGINT, stop_payload);

    notify("VAPOPS5 est actif en arriere-plan");

    const struct timespec delay = {
        .tv_sec = 1,
        .tv_nsec = 0
    };

    while (running) {
        nanosleep(&delay, NULL);
    }

    return 0;
}
