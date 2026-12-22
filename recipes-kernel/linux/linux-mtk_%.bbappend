
# ============================================================
# MediaTek UCOM M510 / M700 Kernel Customization
# ============================================================

FILESEXTRAPATHS:prepend := "${THISDIR}/files/common:${THISDIR}/files/ucom-m510:${THISDIR}/files/ucom-m700:"

# ============================================================
# Common Kernel Configuration & Patches
# ============================================================

UCOM_COMMON_KERNEL_FILES = " \
    file://mt8188-mt6359-aic3106.patch \
    file://mtk-ucom.cfg \
"

# ============================================================
# UCOM M510 - MT8370
# ============================================================

UCOM_KERNEL_DTS:mtk-ucom-m510 = "mt8370-genio-510-evk-ucom-m510"

SRC_URI:append:mtk-ucom-m510 = " \
    ${UCOM_COMMON_KERNEL_FILES} \
    file://mt8370-genio-510-evk-ucom-m510.dts \
"

# ============================================================
# UCOM M700 - MT8390
# ============================================================

UCOM_KERNEL_DTS:mtk-ucom-m700 = "mt8390-genio-700-evk-ucom-m700"

SRC_URI:append:mtk-ucom-m700 = " \
    ${UCOM_COMMON_KERNEL_FILES} \
    file://mt8390-genio-700-evk-ucom-m700.dts \
"

# ============================================================
# Common DTS Installation
# ============================================================

UCOM_KERNEL_DTS ?= ""

do_configure:prepend() {

    if [ -n "${UCOM_KERNEL_DTS}" ]; then

        dts_name="${UCOM_KERNEL_DTS}"
        dts_source="${WORKDIR}/${dts_name}.dts"
        dts_dir="${S}/arch/arm64/boot/dts/mediatek"
        makefile="${dts_dir}/Makefile"

        # Validate source DTS and Kernel paths
        if [ ! -f "${dts_source}" ]; then
            bbfatal "UCOM DTS not found: ${dts_source}"
        fi

        if [ ! -f "${makefile}" ]; then
            bbfatal "Kernel DTS Makefile not found: ${makefile}"
        fi

        # Copy custom DTS into Kernel source
        install -m 0644 \
            "${dts_source}" \
            "${dts_dir}/${dts_name}.dts"

        # Register the custom DTB in Makefile
        dtb_entry="dtb-\$(CONFIG_ARCH_MEDIATEK) += ${dts_name}.dtb"

        if ! grep -Fqx "${dtb_entry}" "${makefile}"; then
            printf '%s\n' "${dtb_entry}" >> "${makefile}"
        fi

    fi
}

# PICO-M700 board support
FILESEXTRAPATHS:prepend:pico-m700 := "${THISDIR}/files/pico-m700:"

SRC_URI:append:pico-m700 = " file://0001-arm64-dts-mediatek-add-AAEON-PICO8390.patch \
    file://0002-arm64-dts-mediatek-enable-PICO-M700-ethernet-usb.patch \
    file://0003-arm64-dts-mediatek-enable-PICO-M700-HDMI.patch \
    file://0004-arm64-dts-mediatek-enable-PICO-M700-DisplayPort.patch \
    file://0006-arm64-dts-mediatek-enable-PICO-M700-CN8.patch \
    file://0007-arm64-dts-mediatek-enable-PICO-M700-CN71.patch \
    file://0008-arm64-dts-mediatek-enable-PICO-M700-CN12-power.patch"

SRC_URI:append:pico-m700 = " file://0010-arm64-dts-mediatek-enable-PICO-M700-CN23-RS485.patch \
    file://0011-arm64-dts-mediatek-configure-PICO-M700-power-key.patch \
    file://0012-arm64-dts-mediatek-enable-PICO-M700-RTC.patch \
    file://0013-arm64-dts-mediatek-enable-PICO-M700-audio.patch \
    file://0009-arm64-dts-mediatek-enable-PICO-M700-M2E-PCIe.patch \
    file://pico-m700-wireless.cfg \
    file://0015-arm64-dts-mediatek-add-PICO-M700-LVDS.patch \
    file://0017-arm64-dts-mediatek-add-PICO-M700-eDP.patch"

# PICO-M510 board support
FILESEXTRAPATHS:prepend:pico-m510 := "${THISDIR}/files/pico-m510:${THISDIR}/files/pico-m700:"

SRC_URI:append:pico-m510 = " file://0001-arm64-dts-mediatek-add-PICO-M510.patch"

# Both PICO machines use the same bridge, panel and DP AUX drivers.
SRC_URI:append:aaeon-pico = " file://pico.cfg \
    file://0014-drm-bridge-add-PICO-M700-IT6122.patch \
    file://0016-drm-mediatek-handle-eDP-EDID-AUX-replies.patch"

SRC_URI:append:pico-m700 = " file://0018-arm64-dts-mediatek-reserve-PICO-M700-DP-path.patch"

SRC_URI:append:pico-m700 = " file://0019-net-phy-realtek-configure-PICO-M700-RJ45-LEDs.patch"
