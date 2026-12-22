# PICO-M510 and PICO-M700 EEPROM utility

The customer image installs `/usr/bin/eeprom_tool` as a dependency of
`pico-eeprom-mac`. It accesses the baseboard 24C02 on I²C bus 6 at 0x57.
The tool uses the AT24 sysfs file when present. If that file is missing,
it tries the I²C adapter directly without forcing a bound address.

## Read the board

Run these commands as root. They do not write EEPROM data.

```sh
eeprom_tool -d
eeprom_tool -n -m -s -r -e
eeprom_tool -0
eeprom_tool -k
eeprom_tool -p
```

The dump covers the first 160 bytes of the 256-byte device. The last two
commands print the stored and calculated CRC, respectively. These can differ
on blank boards and on boards provisioned without the CRC step.

## Provision a board

Supply a value to write a field. Use the assigned serial number and MAC for
the board. A MAC change takes effect at the next boot. The following example
requires both environment variables to be set.

```sh
eeprom_tool --sn="${SERIAL:?}" -X "${ETH0_MAC:?}" -j
eeprom_tool -s -0
test "$(eeprom_tool -k)" = "$(eeprom_tool -p)"
```

| Option | Field | Offset | Bytes |
| --- | --- | --- | --- |
| -n | Board name | 0x06 | 32 |
| -s | Serial number | 0x26 | 16 |
| -m | Manufacturer | 0x36 | 32 |
| -0 | Ethernet 0 | 0x56 | 6 |
| -1 | Ethernet 1 | 0x5c | 6 |
| -b | Bluetooth | 0x62 | 6 |
| -w | WLAN | 0x68 | 6 |
| -r | Hardware revision | 0x6e | 2 |
| -g | Hardware configuration | 0x70 | 4 |
| -e | Software version | 0x74 | 2 |
| -c | Software configuration | 0x76 | 4 |
| -u | Uptime string | 0x7a | 8 |
| -j | MAC CRC16 | 0x9e | 2 |

Use `-A` or `-B` with the last six hex digits of an assigned 00:07:32
address, or `-X` or `-Y` with the complete Ethernet 0 or 1 address.
Configuration words are little-endian. Use `-j` to store CRC16/XMODEM
over both Ethernet fields (12 bytes) in big-endian order. On single-port
boards leave Ethernet 1 as provisioned. MAC writes alone leave the CRC intact.

Only changed bytes are written. The utility reads back all 256 bytes and
returns a failure status on a mismatch. Writes are not atomic. Keep power
connected and check the contents again after any I/O error.

## Boot behavior

Before networking starts, the init script uses `eeprom_tool -M IFACE` on
the onboard Ethernet controller, with up to three attempts. This reads the
Ethernet 0 field and changes only the interface address. It skips matching
addresses and rejects zero and multicast addresses, including broadcast.
The script keeps the kernel address on failure. Legacy boards can use a
valid address without a stored CRC. The utility never takes a live link
down. If the driver rejects a live change, reboot to apply the stored MAC.
