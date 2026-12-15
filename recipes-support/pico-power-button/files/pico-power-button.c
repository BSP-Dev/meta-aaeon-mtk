// SPDX-License-Identifier: MIT

#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <stdbool.h>
#include <stdlib.h>
#include <syslog.h>
#include <unistd.h>

int main(void)
{
    const char *device = "/dev/input/pico-power-button";
    struct input_event event;
    bool pressed = false;
    bool dropped = false;
    ssize_t size;
    int fd;

    openlog("pico-power-button", LOG_PID, LOG_DAEMON);
    fd = open(device, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        syslog(LOG_ERR, "Cannot open %s: %m", device);
        return EXIT_FAILURE;
    }

    for (;;) {
        size = read(fd, &event, sizeof(event));
        if (size < 0 && errno == EINTR)
            continue;
        if (size != (ssize_t)sizeof(event)) {
            if (size < 0)
                syslog(LOG_ERR, "Cannot read %s: %m", device);
            else
                syslog(LOG_ERR, "Incomplete input event from %s", device);
            return EXIT_FAILURE;
        }

        if (event.type == EV_SYN && event.code == SYN_DROPPED) {
            dropped = true;
            pressed = false;
        } else if (event.type == EV_SYN && event.code == SYN_REPORT) {
            dropped = false;
        } else if (!dropped && event.type == EV_KEY && event.code == KEY_POWER) {
            if (event.value == 1)
                pressed = true;
            // Wait for release so a held button can trigger the PMIC reset.
            if (event.value == 0 && pressed) {
                syslog(LOG_NOTICE, "Power button pressed, requesting shutdown");
                execl("/sbin/poweroff", "poweroff", (char *)NULL);
                syslog(LOG_ERR, "Cannot run /sbin/poweroff: %m");
                return EXIT_FAILURE;
            }
        }
    }
}
