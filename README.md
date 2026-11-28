# Adafruit Bluetooth DFU entry for ZMK

A local key chord starts the Adafruit Bluetooth DFU bootloader on nRF52840.
Each half of a split keyboard handles its own chord, so a peripheral can
enter DFU while disconnected from the central.

## Requirements

ZMK on nRF52840 with an installed Adafruit bootloader that supports Bluetooth
DFU entry through `GPREGRET` value `0xA8`.

## Configuration

Add this repository to your west manifest or include its checkout in
`ZMK_EXTRA_MODULES`. Add one node to the devicetree overlay for your build:

```dts
/ {
    adafruit_ble_dfu {
        compatible = "nxtkb,adafruit-ble-dfu";
        key-positions = <0 1 2>;
        peripheral-key-positions = <7 8 9>;
    };
};
```

Replace the example values with transformed key positions for your layout.
`key-positions` applies by default. The optional
`peripheral-key-positions` overrides it on a split peripheral.

Hold all configured keys for two seconds to enter DFU. Set `hold-ms` to
change the hold time.
