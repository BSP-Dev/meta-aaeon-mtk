FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append:pico-m700 = " file://pico-m700-interfaces file://pico-eth0-dhcp"
RDEPENDS:${PN}:append:pico-m700 = " busybox busybox-udhcpc iproute2-ip"

do_install:append:pico-m700() {
    install -m 0644 "${WORKDIR}/pico-m700-interfaces" "${D}${sysconfdir}/network/interfaces"
    install -m 0755 "${WORKDIR}/pico-eth0-dhcp" "${D}${sysconfdir}/network/"
}
