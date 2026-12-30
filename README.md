# Awesome ACEBOTT

Community firmware for the **[ACEBOTT QD001](https://acebott.com/stem-kits/explorer-series/acebott-omni-wheel-car-robot-starter-kit-collection/) with ESP32-Car-Shield V2.0 and [QD003 AI Vision](https://acebott.com/stem-kits/explorer-series/qd003-steam-ai-vision-car-for-kids/)**. Stream the K210 camera to the ACEBOTT iOS app, follow a line or a coloured card, and switch modes without uploading another sketch.

**[Download](https://github.com/sebastianfurth/awesome-acebott/releases/latest)** · **[Installation](EN.md)** · [Deutsch](README.de.md)

## Quick start

1. Download the source ZIP and the [ACEBOTT V2 tutorial](https://acebott.com/tutorial/). Use the English QD003 V1.2 folder.
2. Follow the [installation guide](EN.md) to back up the car, upload the ESP32 sketch and copy two files to the camera SD card.
3. Join `ESP32_QD003` on your phone (default password `12345678`). Open **Smart Car → Camera** in the [ACEBOTT app](https://acebott.com/software/) to see the live feed.

**Already installed?** Open [192.168.4.1](http://192.168.4.1/) on the car’s Wi-Fi to calibrate the three line sensors, test colours or enable voice feedback in five languages.

## Documentation

- [Driving guide](docs/usage.md) · Line following, traffic signs and the experimental IR remote
- [Troubleshooting](docs/usage.md#troubleshooting) · Wi-Fi, camera, servo and sensor checks
- [Firmware reference](docs/technical.md) · Changes from stock, tests and contributing
