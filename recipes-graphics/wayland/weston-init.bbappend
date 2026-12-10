DEFAULTBACKEND:pico-m700 = "drm"
PACKAGECONFIG:append:pico-m700 = " use-pixman"

do_install:append:pico-m700() {
    if [ "${VIRTUAL-RUNTIME_init_manager}" != "systemd" ]; then
        # Rity's profile sets root's runtime directory before starting Weston.
        # Let weston-start create the runtime directory for the Weston user.
        sed -i '/WESTON_USER=weston weston-start/i\        unset XDG_RUNTIME_DIR' \
            ${D}${sysconfdir}/init.d/weston
    fi
}
