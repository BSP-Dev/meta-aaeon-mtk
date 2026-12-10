# Use the general system tools without the debug transport and hardware tests.
RDEPENDS:${PN}:remove:aaeon-pico = "android-tools-adbd evtest fio iozone3 libdrm-tests serialcheck spidev-test"

# Scope the changed packagegroup metadata to this machine.
PACKAGE_ARCH:aaeon-pico = "${MACHINE_ARCH}"
PACKAGE_ARCH_EXPANDED:aaeon-pico = "${MACHINE_ARCH}"
