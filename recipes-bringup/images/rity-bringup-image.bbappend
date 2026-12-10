DESCRIPTION:pico-m700 = "PICO-M700 Customer Image"

IMAGE_INSTALL:remove:pico-m700 = "packagegroup-rity-debug"
IMAGE_INSTALL:append:pico-m700 = " \
    pico-eeprom-mac \
    kernel-module-option \
    kernel-module-qmi-wwan \
    libgpiod-tools \
    os-release \
    ${@bb.utils.contains('DISTRO_FEATURES', 'sysvinit', 'pico-power-button', '', d)} \
"
IMAGE_FEATURES:append:pico-m700 = " weston"
