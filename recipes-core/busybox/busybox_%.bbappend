FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append:class-target:aaeon-pico = " file://pico-wwan-route-metric.patch;apply=no"
PACKAGE_ARCH:class-target:aaeon-pico = "${MACHINE_ARCH}"

do_install:append:class-target:aaeon-pico() {
    patch --batch --fuzz=0 -p1 -d "${D}${sysconfdir}/udhcpc.d" \
        <"${WORKDIR}/pico-wwan-route-metric.patch"
}
