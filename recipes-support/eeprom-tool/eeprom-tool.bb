SUMMARY = "AAEON PICO-M700 baseboard EEPROM provisioning and MAC utility"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"
COMPATIBLE_MACHINE = "^pico-m700$"
PACKAGE_ARCH = "${MACHINE_ARCH}"

SRC_URI = "file://eeprom_tool.c file://at24.c file://at24.h"
S = "${WORKDIR}"

do_compile() {
    ${CC} ${CPPFLAGS} ${CFLAGS} -Wall -Wextra eeprom_tool.c at24.c ${LDFLAGS} -o eeprom_tool
}

do_install() {
    install -D -m 0755 eeprom_tool ${D}${bindir}/eeprom_tool
}
