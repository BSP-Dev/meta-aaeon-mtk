DESCRIPTION:pico-m700 = "PICO-M700 Customer Image"
DESCRIPTION:pico-m510 = "PICO-M510 Customer Image"

IMAGE_INSTALL:remove:aaeon-pico = "packagegroup-rity-debug"
IMAGE_INSTALL:append:aaeon-pico = " \
    pico-eeprom-mac \
    kernel-module-option \
    kernel-module-qmi-wwan \
    libgpiod-tools \
    os-release \
    ${@bb.utils.contains('DISTRO_FEATURES', 'sysvinit', 'pico-power-button', '', d)} \
"
IMAGE_FEATURES:append:aaeon-pico = " weston"
