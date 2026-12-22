// SPDX-License-Identifier: MIT
#include "at24.h"
#include <err.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <string.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <unistd.h>

enum { ADDRESS = 0x57 };
static int fd;
static bool raw;

void at24_open(bool writable)
{
    int mode = writable ? O_RDWR : O_RDONLY;

    fd = open("/sys/bus/i2c/devices/6-0057/eeprom", mode);
    if (fd < 0 && errno == ENOENT) {
        /* Only fall back for a missing at24 binding. Never force a busy slave. */
        raw = true;
        fd = open("/dev/i2c-6", mode);
        if (fd >= 0 && ioctl(fd, I2C_SLAVE, ADDRESS) < 0)
            err(1, "select 6-0057");
    }
    if (fd < 0)
        err(1, "open 6-0057");
    if (flock(fd, writable ? LOCK_EX : LOCK_SH) < 0)
        err(1, "lock EEPROM");
}

static void transfer(struct i2c_msg *msgs, unsigned count)
{
    struct i2c_rdwr_ioctl_data request = { .msgs = msgs, .nmsgs = count };
    int done = ioctl(fd, I2C_RDWR, &request);
    if (done < 0)
        err(1, "I2C transfer at 6-0057");
    if ((unsigned)done != count)
        errx(1, "incomplete I2C transfer");
}

void at24_read(uint8_t *data)
{
    if (!raw) {
        ssize_t n = pread(fd, data, EEPROM_SIZE, 0);
        if (n < 0)
            err(1, "read EEPROM");
        if (n != EEPROM_SIZE)
            errx(1, "short EEPROM read (%zd bytes)", n);
        return;
    }
    uint8_t offset = 0;
    struct i2c_msg msgs[] = {
        { ADDRESS, 0, 1, &offset },
        { ADDRESS, I2C_M_RD, EEPROM_SIZE, data },
    };
    transfer(msgs, 2);
}

void at24_update(const uint8_t *before, const uint8_t *after)
{
    uint8_t check[EEPROM_SIZE];
    if (!memcmp(before, after, EEPROM_SIZE))
        return;

    /* Byte writes cannot wrap the eight-byte pages. Write CRC last. */
    for (unsigned i = 0; i < EEPROM_SIZE; i++) {
        if (before[i] == after[i])
            continue;
        if (raw) {
            uint8_t pair[] = { i, after[i] };
            struct i2c_msg msg = { ADDRESS, 0, sizeof(pair), pair };
            transfer(&msg, 1);
            usleep(18000);
        } else {
            ssize_t n = pwrite(fd, after + i, 1, i);
            if (n < 0)
                err(1, "write EEPROM at 0x%02x", i);
            if (n != 1)
                errx(1, "short write at 0x%02x", i);
        }
    }
    at24_read(check);
    for (unsigned i = 0; i < EEPROM_SIZE; i++)
        if (after[i] != check[i])
            errx(1, "EEPROM verification failed at 0x%02x", i);
}
