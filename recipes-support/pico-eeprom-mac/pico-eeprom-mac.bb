SUMMARY = "Apply the PICO baseboard EEPROM MAC before network startup"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://pico-eeprom-mac"
PACKAGE_ARCH = "${MACHINE_ARCH}"
COMPATIBLE_MACHINE = "^aaeon-pico$"
RDEPENDS:${PN} = "eeprom-tool"

inherit update-rc.d

INITSCRIPT_NAME = "pico-eeprom-mac"
INITSCRIPT_PARAMS = "start 42 S ."

do_install() {
    install -D -m 0755 ${WORKDIR}/pico-eeprom-mac ${D}${sysconfdir}/init.d/pico-eeprom-mac
    sed -i 's|@BINDIR@|${bindir}|g' ${D}${sysconfdir}/init.d/pico-eeprom-mac
}
