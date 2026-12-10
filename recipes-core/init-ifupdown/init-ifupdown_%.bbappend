FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append:aaeon-pico = " file://pico-interfaces file://pico-eth0-dhcp"
RDEPENDS:${PN}:append:aaeon-pico = " busybox busybox-udhcpc iproute2-ip"

do_install:append:aaeon-pico() {
    install -m 0644 "${WORKDIR}/pico-interfaces" "${D}${sysconfdir}/network/interfaces"
    install -m 0755 "${WORKDIR}/pico-eth0-dhcp" "${D}${sysconfdir}/network/"
}
