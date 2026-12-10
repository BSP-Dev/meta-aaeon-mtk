# Use the general system tools without the debug transport and hardware tests.
RDEPENDS:${PN}:remove:pico-m700 = "android-tools-adbd evtest fio iozone3 libdrm-tests serialcheck spidev-test"

# Scope the changed packagegroup metadata to this machine.
PACKAGE_ARCH:pico-m700 = "${MACHINE_ARCH}"
PACKAGE_ARCH_EXPANDED:pico-m700 = "${MACHINE_ARCH}"
