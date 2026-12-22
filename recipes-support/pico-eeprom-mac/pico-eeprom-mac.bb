SUMMARY = "Apply the PICO baseboard EEPROM MAC before network startup"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://pico-eeprom-mac"
PACKAGE_ARCH = "${MACHINE_ARCH}"
COMPATIBLE_MACHINE = "^aaeon-pico$"
RDEPENDS:${PN} = "i2c-tools iproute2-ip"

inherit update-rc.d

INITSCRIPT_NAME = "pico-eeprom-mac"
INITSCRIPT_PARAMS = "start 42 S ."

do_install() {
    install -D -m 0755 ${WORKDIR}/pico-eeprom-mac ${D}${sysconfdir}/init.d/pico-eeprom-mac
}

# PICO-M700 uses the board utility for the same MAC checks at boot and at runtime.
RDEPENDS:${PN}:append:pico-m700 = " eeprom-tool"
do_install:append:pico-m700() {
    sed -i 's|@BINDIR@|${bindir}|g' ${D}${sysconfdir}/init.d/pico-eeprom-mac
}
