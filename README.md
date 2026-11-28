# Adafruit Bluetooth DFU entry for ZMK

A local key chord starts the Adafruit Bluetooth DFU bootloader on nRF52840.
The peripheral handles its own keys, so it can enter DFU independently of
the central. The existing USB bootloader behavior remains available.

Include this module in `ZMK_EXTRA_MODULES` and add an overlay with
`EXTRA_DTC_OVERLAY_FILE`. The `nxtkb,adafruit-ble-dfu` binding takes
transformed `key-positions`, optional `peripheral-key-positions`, and
optional `hold-ms` (default 2000).

Sweep Pro and Ferris Sweep provide their overlays in `config/sweep.overlay`
and `config/cradio.overlay`, respectively.
On their factory layouts, hold the physical Q/W/E positions on the left,
or I/O/P on the right.

Use the firmware CI artifacts from the matching version tag for a release.
The tagged build checks that every application variant enables this module.
Publish the UF2 files under their canonical names.
