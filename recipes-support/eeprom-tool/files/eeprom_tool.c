// SPDX-License-Identifier: MIT
// PICO-M700 baseboard layout shared with the Android EEPROM tool.
#include "at24.h"
#include <ctype.h>
#include <err.h>
#include <errno.h>
#include <getopt.h>
#include <net/if.h>
#include <net/if_arp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

enum { ETH0 = 86, ETH1 = 92, CRC = 158, HEADER_SIZE = 160 };
enum kind { TEXT, MAC, VERSION, CONFIG };
struct field {
    char key;
    unsigned offset, size;
    enum kind kind;
    const char *value;
    bool selected;
};

static struct field fields[] = {
    { 'n',   6, 32, TEXT,    NULL, false },
    { 'm',  54, 32, TEXT,    NULL, false },
    { 's',  38, 16, TEXT,    NULL, false },
    { 'u', 122,  8, TEXT,    NULL, false },
    { '0', ETH0, 6, MAC,     NULL, false },
    { '1', ETH1, 6, MAC,     NULL, false },
    { 'b',  98,  6, MAC,     NULL, false },
    { 'w', 104,  6, MAC,     NULL, false },
    { 'g', 112,  4, CONFIG,  NULL, false },
    { 'c', 118,  4, CONFIG,  NULL, false },
    { 'r', 110,  2, VERSION, NULL, false },
    { 'e', 116,  2, VERSION, NULL, false },
    { 0 }
};

static const struct option options[] = {
    { "name", optional_argument, NULL, 'n' },
    { "manu", optional_argument, NULL, 'm' },
    { "sn", optional_argument, NULL, 's' },
    { "uptime", optional_argument, NULL, 'u' },
    { "eth0", optional_argument, NULL, '0' },
    { "eth1", optional_argument, NULL, '1' },
    { "bt", optional_argument, NULL, 'b' },
    { "wlan", optional_argument, NULL, 'w' },
    { "hwcfg", optional_argument, NULL, 'g' },
    { "swcfg", optional_argument, NULL, 'c' },
    { "hwrev", optional_argument, NULL, 'r' },
    { "swver", optional_argument, NULL, 'e' },
    { "aeth0", required_argument, NULL, 'A' },
    { "aeth1", required_argument, NULL, 'B' },
    { "beth1", required_argument, NULL, 'B' },
    { "xeth0", required_argument, NULL, 'X' },
    { "yeth1", required_argument, NULL, 'Y' },
    { "jsum", no_argument, NULL, 'j' },
    { "ksum", no_argument, NULL, 'k' },
    { "psum", no_argument, NULL, 'p' },
    { "dump", no_argument, NULL, 'd' },
    { "setmac", required_argument, NULL, 'M' },
    { "verbose", no_argument, NULL, 'v' },
    { "help", no_argument, NULL, 'h' },
    { 0 }
};

static void usage(void)
{
    puts("PICO-M700 eeprom_tool [options]\n"
         "Fields: omit VALUE to read, supply VALUE to write (-s VALUE or --sn=VALUE).\n"
         "  -n name (32 bytes)  -m manufacturer (32)  -s serial (16)  -u uptime (8)\n"
         "  -r HW revision (2)  -e SW version (2)  -g HW config / -c SW config (uint32)\n"
         "  -0 eth0  -1 eth1  -b Bluetooth  -w WLAN (12 hex digits or colon-separated)\n"
         "  -A/-B SUFFIX   write eth0/eth1 with 000732 prefix and 6 hex digits\n"
         "  -X/-Y MAC      write full eth0/eth1 MAC\n"
         "  -j write MAC CRC16  -k read stored CRC16  -p calculate CRC16\n"
         "  -d dump 160-byte header  -M IFACE apply eth0 MAC to interface only\n"
         "  -v verbose  -h help");
}

static bool valid_mac(const uint8_t *p)
{
    static const uint8_t zero[6];
    return !(p[0] & 1) && memcmp(p, zero, 6);
}

static void parse_mac(const char *s, uint8_t *p)
{
    size_t len = strlen(s);
    if (len != 12 && len != 17)
        errx(2, "MAC needs six hexadecimal octets");
    for (int i = 0; i < 6; i++) {
        if (i && len == 17 && *s++ != ':')
            errx(2, "invalid MAC separator");
        if (!isxdigit((unsigned char)s[0]) || !isxdigit((unsigned char)s[1]))
            errx(2, "invalid MAC digit");
        char hex[] = { s[0], s[1], 0 };
        p[i] = strtoul(hex, NULL, 16);
        s += 2;
    }
}

static void encode(const struct field *f, uint8_t *p)
{
    const char *s = f->value;
    size_t len = strlen(s);
    if (!len)
        errx(2, "empty value for -%c", f->key);
    switch (f->kind) {
    case MAC:
        parse_mac(s, p);
        break;
    case VERSION:
    case TEXT:
        if (len > f->size || (f->kind == VERSION && len != 2))
            errx(2, "invalid length for -%c (%u-byte field)", f->key, f->size);
        memset(p, 0, f->size);
        memcpy(p, s, len);
        break;
    case CONFIG: {
        char *end;
        errno = 0;
        unsigned long v = strtoul(s, &end, 0);
        if (!isdigit((unsigned char)*s) || *end || errno || v > UINT32_MAX)
            errx(2, "invalid 32-bit configuration");
        for (unsigned i = 0; i < 4; i++)
            p[i] = v >> (8 * i);
        break;
    }
    }
}

static void display(const struct field *f, const uint8_t *p)
{
    switch (f->kind) {
    case MAC:
        printf("%02X:%02X:%02X:%02X:%02X:%02X\n", p[0], p[1], p[2], p[3], p[4], p[5]);
        break;
    case CONFIG:
        printf("%s:0x%02X%02X%02X%02X\n", f->key == 'g' ? "HwCfg" : "SwCfg",
               p[3], p[2], p[1], p[0]);
        break;
    case VERSION:
    case TEXT:
        if (f->kind == VERSION)
            printf("%s:", f->key == 'r' ? "HwRev" : "SwVer");
        for (unsigned i = 0; i < f->size && p[i] && p[i] != 0xff; i++)
            putchar(iscntrl(p[i]) ? '.' : p[i]);
        putchar('\n');
        break;
    }
}

static uint16_t mac_crc(const uint8_t *data)
{
    uint16_t crc = 0;
    for (int i = ETH0; i < ETH1 + 6; i++) {
        crc ^= data[i] << 8;
        for (int bit = 0; bit < 8; bit++)
            crc = (crc << 1) ^ ((crc & 0x8000) ? 0x1021 : 0);
    }
    return crc;
}

static void dump_header(const uint8_t *data)
{
    for (int row = 0; row < HEADER_SIZE; row += 16) {
        printf("%04x ", row);
        for (int i = 0; i < 16; i++)
            printf("%02x ", data[row + i]);
        printf(" | ");
        for (int i = 0; i < 16; i++)
            putchar(isprint(data[row + i]) ? data[row + i] : '.');
        putchar('\n');
    }
}

static void apply_mac(const char *iface, const uint8_t *mac)
{
    struct ifreq req = { 0 };
    if (!valid_mac(mac))
        errx(1, "invalid EEPROM MAC, keeping kernel address");
    if (!*iface || strlen(iface) >= IFNAMSIZ)
        errx(2, "invalid interface name");
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
        err(1, "socket");
    strcpy(req.ifr_name, iface);
    if (ioctl(sock, SIOCGIFHWADDR, &req) < 0)
        err(1, "get address on %s", iface);
    if (req.ifr_hwaddr.sa_family != ARPHRD_ETHER)
        errx(1, "%s is not an Ethernet interface", iface);
    if (memcmp(req.ifr_hwaddr.sa_data, mac, 6)) {
        memcpy(req.ifr_hwaddr.sa_data, mac, 6);
        if (ioctl(sock, SIOCSIFHWADDR, &req) < 0)
            err(1, "apply MAC to %s", iface);
    }
    close(sock);
}

int main(int argc, char **argv)
{
    uint8_t before[EEPROM_SIZE], data[EEPROM_SIZE];
    bool write_crc = false, stored = false, calc = false, dump = false;
    bool write_fields = false, verbose = false, query = false;
    const char *iface = NULL;
    char prefixed[2][13];
    int key;

    while ((key = getopt_long(argc, argv, "+n::m::s::u::0::1::b::w::g::c::r::e::A:B:X:Y:jkpdM:vh",
                              options, NULL)) != -1) {
        const char *value = optarg;
        switch (key) {
        case 'h': usage(); return 0;
        case 'v': verbose = true; continue;
        case 'd': dump = true; continue;
        case 'j': write_crc = true; continue;
        case 'k': stored = true; continue;
        case 'p': calc = true; continue;
        case 'M':
            if (iface)
                errx(2, "duplicate interface");
            iface = value;
            continue;
        case 'A':
        case 'B': {
            int port = key == 'B';
            if (strlen(value) != 6)
                errx(2, "expected six hex digits after -%c", key);
            memcpy(prefixed[port], "000732", 6);
            memcpy(prefixed[port] + 6, value, 7);
            value = prefixed[port];
            key = '0' + port;
            break;
        }
        case 'X': key = '0'; break;
        case 'Y': key = '1'; break;
        case '?': return 2;
        default:
            if (!value && optind < argc && argv[optind][0] != '-')
                value = argv[optind++];
        }
        struct field *f = fields;
        while (f->key && f->key != key)
            f++;
        if (!f->key || f->selected)
            errx(2, "unknown or repeated field -%c", key);
        f->selected = true;
        f->value = value;
        query = true;
        if (value)
            write_fields = true;
    }

    if (optind != argc)
        errx(2, "unexpected argument: %s", argv[optind]);
    if (!query && !dump && !write_crc && !stored && !calc) {
        if (!iface) {
            usage();
            return 0;
        }
    } else if (iface) {
        errx(2, "-M must be used alone");
    }

    at24_open(write_fields || write_crc);
    at24_read(before);
    if (iface) {
        apply_mac(iface, before + ETH0);
        return 0;
    }
    memcpy(data, before, sizeof(data));
    for (struct field *f = fields; f->key; f++)
        if (f->value)
            encode(f, data + f->offset);

    uint16_t crc = mac_crc(data);
    if (write_crc) {
        if (!valid_mac(data + ETH0) && !valid_mac(data + ETH1))
            errx(2, "no valid LAN MAC for CRC");
        data[CRC] = crc >> 8;
        data[CRC + 1] = crc;
    }
    if (write_fields || write_crc) {
        at24_update(before, data);
        if (verbose)
            fprintf(stderr, "EEPROM %s\n", memcmp(before, data, sizeof(data)) ?
                    "written and verified" : "unchanged");
    }
    for (struct field *f = fields; f->key; f++)
        if (f->selected)
            display(f, data + f->offset);
    if (write_crc)
        printf("crc16 check sum : %04x\n", crc);
    if (stored)
        printf("%02x%02x\n", data[CRC], data[CRC + 1]);
    if (calc)
        printf("%04x\n", crc);
    if (dump)
        dump_header(data);
    return 0;
}
