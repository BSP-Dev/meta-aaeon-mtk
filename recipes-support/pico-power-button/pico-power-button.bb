SUMMARY = "Shut down the AAEON PICO from its PMIC power button"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://pico-power-button.c \
           file://pico-power-button.init \
           file://70-pico-power-button.rules"
S = "${WORKDIR}"

PACKAGE_ARCH = "${MACHINE_ARCH}"
COMPATIBLE_MACHINE = "^aaeon-pico$"
RDEPENDS:${PN} = "sysvinit"

inherit features_check update-rc.d

REQUIRED_DISTRO_FEATURES = "sysvinit"
INITSCRIPT_NAME = "pico-power-button"
INITSCRIPT_PARAMS = "start 90 2 3 4 5 . stop 10 0 1 6 ."

do_compile() {
    ${CC} ${CPPFLAGS} ${CFLAGS} ${LDFLAGS} pico-power-button.c -o pico-power-button
}

do_install() {
    install -D -m 0755 pico-power-button ${D}${sbindir}/pico-power-button
    install -D -m 0755 pico-power-button.init ${D}${sysconfdir}/init.d/pico-power-button
    install -D -m 0644 70-pico-power-button.rules ${D}${nonarch_base_libdir}/udev/rules.d/70-pico-power-button.rules
}

FILES:${PN} += "${nonarch_base_libdir}/udev/rules.d/70-pico-power-button.rules"
