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

# PICO-M700 M.2 Key E (MT7921) and CN12 MiniCard (EG25-G).
IMAGE_INSTALL:append:pico-m700 = " \
    linux-firmware-mt7961 kernel-module-mt7921e kernel-module-btusb \
    bluez5 iw pciutils libqmi \
"

# alsa-utils-aplay includes both aplay and arecord.
IMAGE_INSTALL:append:pico-m700 = " alsa-utils-aplay alsa-utils-amixer alsa-utils-speakertest"
