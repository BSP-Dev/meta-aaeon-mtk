
# ============================================================
# MediaTek UCOM M510 / M700 U-Boot Customization
# ============================================================

# ============================================================
# File Search Paths
# ============================================================

FILESEXTRAPATHS:prepend := "${THISDIR}/files/ucom-m510:"

# ============================================================
# UCOM M510 - MT8370
# ============================================================

# Update U-Boot Device Tree Memory Node for 8GB DRAM
SRC_URI:append:mtk-ucom-m510 = " \
    file://genio-510-evk-common-8gddr.patch \
"

# ============================================================
# UCOM M700 - MT8390
# ============================================================

# Currently inherits original Genio 700 EVK U-Boot settings.
# Add M700-specific patches here when needed.

# PICO-M700 board support
FILESEXTRAPATHS:prepend:pico-m700 := "${THISDIR}/files/pico-m700:"

SRC_URI:append:pico-m700 = " file://0001-mediatek-add-PICO8390-u-boot-device-tree.patch"

FILESEXTRAPATHS:prepend:pico-m510 := "${THISDIR}/files/pico-m510:"

SRC_URI:append:pico-m510 = " file://0001-mediatek-add-PICO-M510-u-boot-device-tree.patch"

# Rity's install and deploy tasks share boot.script.bin and its temporary file.
AAEON_PICO_UBOOT_DEPLOY_DEPS = ""
AAEON_PICO_UBOOT_DEPLOY_DEPS:aaeon-pico = "${PN}:do_install"
do_deploy[depends] += "${AAEON_PICO_UBOOT_DEPLOY_DEPS}"
