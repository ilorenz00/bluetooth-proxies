# ESPHome Bluetooth Proxies

This repo hosts YAML configurations for a curated selection of known, tested devices that can serve as Bluetooth proxies for Home Assistant.

If a device is not included here it may have a suitable configuration in the [ESPHome Device Configuration Repository](https://devices.esphome.io/).

We only add configurations for devices that we have tested in-house, are happy to recommend, and that are readily available for consumers to buy.

## Installation

Flash the firmware directly from your browser via USB using the web installer on the [ESPHome Projects page](https://esphome.io/projects/).

## Updates

Installed devices receive over-the-air updates through their firmware `update` entity, which checks the production channel manifest at `https://firmware.esphome.io/bluetooth-proxy/<device>/manifest.json`.

Releases are versioned using CalVer (`YY.M.N`) and published from this repository. Every published release is promoted to the beta channel first; releases that are not marked as a prerelease are also promoted to the production channel. To follow the beta channel, point the `update` component's `source` at `manifest-beta.json` instead of `manifest.json` in your device configuration.

## Custom: ESP32-S3 DevKitC-1 N16R8

`esp32-s3-devkitc-1-n16r8.yaml` is a configuration of this fork for the diymore ESP32-S3 DevKitC-1 N16R8 (16 MB flash). It acts as a Bluetooth proxy with active connections.

1. Copy `secrets.yaml.example` to `secrets.yaml` and fill in your values. `secrets.yaml` is ignored by git.
2. Flash via USB: `esphome run esp32-s3-devkitc-1-n16r8.yaml`

For additional gateways, override the substitutions:

```sh
esphome -s name ble-gateway-2 -s friendly_name "BLE Gateway 2" run esp32-s3-devkitc-1-n16r8.yaml
```

On Windows, run ESPHome from PowerShell, because ESP-IDF does not support Git Bash.

### Beurer BM 54 blood pressure monitor

`devices/beurer-bm54.yaml` lets the gateway read a Beurer BM 54 directly over the standard Bluetooth Blood Pressure Service and publish systolic, diastolic, pulse, measurement time and status for the memories M1 and M2 to Home Assistant.

- Add `bm54_mac` to `secrets.yaml` and keep the `packages:` entry in the gateway config.
- First pairing: start the Bluetooth transfer on the monitor and enter the PIN it shows in the `BM54 PIN` entity in Home Assistant within about 30 seconds. After that, the bond is stored and no PIN is needed.
- The monitor resends its whole memory on every transfer. Only newer records are published; `BM54 alle Messungen erneut senden` resets this.
- Set the monitor's clock, since the measurement times come from it.

### Contour Next One glucose meter

`devices/contour-next-one.yaml` reads an Ascensia Contour Next One over the standard Bluetooth Glucose Service and publishes the glucose value in mg/dL and the measurement time.

- Add `contour_mac` to `secrets.yaml` and keep the `packages:` entry (listed last, so its `max_connections: 5` wins).
- First pairing: put the meter in pairing mode and enter its PIN in the `Contour PIN` entity within about 30 seconds.
- The meter sends a new measurement when Bluetooth is on after measuring. `Contour Messungen abrufen` asks for stored records. Records are deduplicated by their timestamp, and `Contour alle Messungen erneut senden` resets this.
- The meal marker chosen on the meter (Glucose Measurement Context) is published as `Blutzucker Mahlzeit` for the latest record.

### Xiaomi Body Composition Scale S400

`devices/xiaomi-s400.yaml` decrypts the scale's MiBeacon broadcasts (weight, impedance at 50 and 250 kHz, heart rate, profile). It only listens and uses no connection slot.

- Add `s400_mac` and `s400_bindkey` to `secrets.yaml`. `tools/xiaomi-token-extractor/run.ps1` fetches the bindkey from the Xiaomi cloud and writes it there.
- The scale only broadcasts measurements after it was set up in Xiaomi Home and a first weigh-in was done through the app. While the app is connected during a weigh-in, nothing is broadcast.
- Body composition (fat, muscle, ...) can be calculated in Home Assistant, e.g. with the bodymiscale integration.

### MITM check for paired devices

`devices/ble_auth_guard.h` is included by the gateway config. BM 54 and Contour data are accepted only over a link that was authenticated with a passkey (MITM protection); a "Just Works" link from a device spoofing the MAC is disconnected.
