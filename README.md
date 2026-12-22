# AAEON MTK Manifest README
- This repo is dedicated to the MTK modules. Here you can find the Yocto BSP recipes for AAEON.
- You can follow the same steps to build your own customized BSP based on your interests.
## Install the `repo` utility:
- To use this manifest repo, the `repo` tool must be installed first.
```bash
mkdir ~/bin
curl http://commondatastorage.googleapis.com/git-repo-downloads/repo  > ~/bin/repo
chmod a+x ~/bin/repo
PATH=${PATH}:~/bin
```
## Install essential host packages
- Please ensure you have setup the build environment on a Linux host computer before continuing with this guide.
    - [Build-Host-Environment](https://genio.mediatek.com/doc/iot-yocto/latest/sw/yocto/get-started/env-setup/build-env-linux.html)

## Create the Yocto Project
### Support Devices

| Machine  | DDR  |
| -------- | ---- |
|uCOM-M510 |  8G  |
|uCOM-M700 |  8G  |
|PICO-M700 |  8G  |
|PICO-M510 |  8G  |

### Download the Recipes
- (1)	Download Yocto BSP with kernel 6.6 (Based on MediaTek IoT Yocto version v26.0)
    ```bash!
    $ mkdir imx-yocto-bsp
    $ cd imx-yocto-bsp
    $ export PROJ_ROOT=`pwd`
    $ repo init -u git@github.com:BSP-Dev/aaeon-manifest.git -b scarthgap -m aaeon-mtk-scarthgap-v260.xml
    $ repo sync
    ```
- (2)	Configure Build Environment
    ```bash!
    $ export TEMPLATECONF=$PROJ_ROOT/src/meta-aaeon-mtk/conf/templates/default/
    $ source src/poky/oe-init-build-env ucom-mtk-build
	$ export BUILD_DIR=`pwd`
    ```
    - Initially, the build directory structure should look like this:
        ```bash!
        $BUILD_DIR
            └── conf
                    ├── bblayers.conf
                    ├── local.conf
                    └── templateconf.cfg
        ```
    - By default the IoT Yocto will be built only with packages that are publicly available on Internet. To build IoT Yocto with MediaTek proprietary packages, access to private repositories under MediaTek Git01 service is required.
        ```bash!
        $ echo 'NDA_BUILD = "1"' >> $BUILD_DIR/conf/site.conf
        ```
    - If you have already built IoT Yocto before, you might notice there are two folders `downloads` and `sstate-cache` created during the build process. ([Reference](https://genio.mediatek.com/doc/iot-yocto/latest/sw/yocto/get-started/build-code.html#setup-dl-dir-and-sstate-dir))
        ```bash!
        $ echo 'DL_DIR = "${TOPDIR}/../downloads"' >> $BUILD_DIR/conf/site.conf
        $ echo 'SSTATE_DIR = "${TOPDIR}/../sstate-cache"' >> $BUILD_DIR/conf/site.conf
        ```
- (3)	Fetch and Build the Packages
    #### uCOM-M510 (8G DDR)
	```bash!
    $ export MACHINE=mtk-ucom-m510
    $ bitbake rity-demo-image -k
    ```
	#### uCOM-M700 (8G DDR)
	```bash!
    $ export MACHINE=mtk-ucom-m700
    $ bitbake rity-demo-image -k
    ```
- Note: (1)	If FetchError,then change git branch=master => branch=main

## Flash image to Board
- In order to write the on-board storage with Genio Tools, you need to set the Genio SoC in download mode, which allows Genio Tools to transfer a download agent binary to the SRAM of SoC.
- Make sure you have install the latest Genio Tools on your [Linux](https://genio.mediatek.com/doc/iot-yocto/latest/sw/yocto/get-started/env-setup/flash-env-linux.html) or [Windows](https://genio.mediatek.com/doc/iot-yocto/latest/sw/yocto/get-started/env-setup/flash-env-windows.html) host before continuing the process.

### uCOM-M510
```bash!
$ cd $BUILD_DIR/tmp/deploy/images/mtk-ucom-m510
```
### uCOM-M700
```bash!
$ cd $BUILD_DIR/tmp/deploy/images/mtk-ucom-m700
```

To use the default configuration, run the following commands:
```bash!
$ genio-flash -i rity-demo-image
```
- The dtbo overlays included by default are: `video.dtbo apusys.dtbo display-hdmi.dtbo`

### List of Display Device Tree Overlay:
- Display Device Tree Overlay

    | dtbo | Description|
    |----- | ---------- |
    | display-aaeon-dsi.dtbo | DSI |
    | display-aaeon-edp.dtbo | eDP |
    | display-hdmi.dtbo | HDMI |
    | display-dp.dtbo | DP |

- To enable display as the connector, load the overlay file DTBO file during flashing process.
    ```bash!
    $ genio-flash -i rity-demo-image --load-dtbo display-xxx.dtbo
    ```
- If you do not need `display-hdmi.dtbo`, use the unload-dtbo option to remove the default DTBO.
    ```bash!
    $ genio-flash -i rity-demo-image --unload-dtbo display-hdmi.dtbo
    ```
- After boot into the console you can use `modeprint mediatek` command to check if display has been properly configured.
    ```bash!
    root@mtk-ucom-m510:~# modeprint mediatek
    ```
    [Ref: Display Interface on Genio 510/700-EVK](https://genio.mediatek.com/doc/iot-yocto/latest/sw/yocto/app-dev/display/display-g700-evk.html#)

    [Ref: MediaTek Display Page](https://genio.mediatek.com/doc/iot-yocto/latest/sw/yocto/app-dev/display/display-common.html#display-page)

## PICO-M700

Use the shared MediaTek IoT Yocto v26.0 manifest and the PICO-M700 build template from a fresh checkout.

```sh
repo init -u https://github.com/BSP-Dev/aaeon-manifest.git -b scarthgap -m aaeon-mtk-scarthgap-v260.xml
repo sync
export TEMPLATECONF="$PWD/src/meta-aaeon-mtk/conf/templates/pico-m700"
source src/poky/oe-init-build-env build-pico-m700
```

Set `PICO_M700_DISPLAY` in `conf/local.conf` before building. The build uses the same setting to select the device tree in the kernel FIT image and the U-Boot boot configuration.

| `PICO_M700_DISPLAY` | Connections and reference panel |
| --- | --- |
| `hdmi-dp` (default) | HDMI and DisplayPort |
| `lvds` | CN26 data and CN25 backlight, Innolux G156HCE-L01 |
| `edp` | CN1, AUO G116HAN01.0 |

The LVDS profile includes the reference panel's timing. The eDP profile reads timing from EDID. For a custom device tree in your own layer, set `PICO_M700_DTB` to the compiled DTB filename under `mediatek/`.

For example, add this line to `build-pico-m700/conf/local.conf` for the eDP image.

```bitbake
PICO_M700_DISPLAY = "edp"
```

Build from `build-pico-m700`, then put the board in Download Mode and flash the image.

```sh
bitbake rity-bringup-image
genio-flash -P tmp/deploy/images/pico-m700 -i rity-bringup-image
```

Configure your product's login credentials in your own Yocto layer before deploying the image. When building several display profiles, use separate build directories to keep their images distinct.

## PICO-M510

Sync the shared v26.0 manifest as shown above, then run these commands from
the checkout root to build the MT8370 image.

```sh
export TEMPLATECONF="$PWD/src/meta-aaeon-mtk/conf/templates/pico-m510"
source src/poky/oe-init-build-env build-pico-m510
bitbake rity-bringup-image
```

The template defaults to `PICO_M510_DISPLAY = "hdmi-dp"`. To build the LVDS
and eDP profile, set `PICO_M510_DISPLAY = "lvds-edp"` in that build directory's
`conf/local.conf` before building. Use separate build directories to keep the
images for each profile. Hardware validation of both PICO-M510 profiles is
pending.

Enter Download Mode before flashing.

```sh
genio-flash -P tmp/deploy/images/pico-m510 -i rity-bringup-image
```

Configure your product's login credentials in your own Yocto layer before
deploying the image.

## Documentations:

* [MTK BSP documentation](https://mediatek.gitlab.io/aiot/rity/meta-mediatek-bsp)
* [RITY documentation](https://mediatek.gitlab.io/aiot/rity/meta-rity)
* [AIoT tools documentation](https://mediatek.gitlab.io/aiot/bsp/aiot-tools)

## Shared PICO-M510 and PICO-M700 features

The customer images include MT7921 Wi-Fi and Bluetooth support, `iw`,
BlueZ, `pciutils`, `libqmi`, and the ALSA tools `aplay`, `arecord`,
`amixer` and `speaker-test`. NetworkManager manages `wlan0`. The board
DHCP script still handles `eth0`.

Both boards use the [EEPROM utility](recipes-support/eeprom-tool/README.md)
to apply the Ethernet MAC at boot. The RTL8211F activity LED is yellow.
The speed LED is orange at 1 Gbit/s, green at 100 Mbit/s and off at 10 Mbit/s.

Only the `hdmi-dp` profiles reserve the external display path for DP so
that HDMI can connect first.
