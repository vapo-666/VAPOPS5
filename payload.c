#include <string.h>
#include <stddef.h>
#include <unistd.h>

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

static void notify(const char *message) {
    notify_request_t req;
    memset(&req, 0, sizeof(req));
    strncpy(req.message, message, sizeof(req.message) - 1);

    sceKernelSendNotificationRequest(
        0, &req, sizeof(req), 0
    );
}

int main(void) {
    notify("VAPOPS5 : DEMARRE");

    while (1) {
        usleep(250000);
    }

    return 0;
}
