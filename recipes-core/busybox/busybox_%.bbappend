FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append:class-target:pico-m700 = " file://pico-wwan-route-metric.patch;apply=no"
PACKAGE_ARCH:class-target:pico-m700 = "${MACHINE_ARCH}"

do_install:append:class-target:pico-m700() {
    patch --batch --fuzz=0 -p1 -d "${D}${sysconfdir}/udhcpc.d" \
        <"${WORKDIR}/pico-wwan-route-metric.patch"
}
