# Firmware reference

[Project home](../README.md) · [Installation](../EN.md) · [Driving guide](../docs/usage.md)

## What we changed

Compared with the English QD003 V2 Arduino example `8.APP_Control` from tutorial V1.2.

A small startup extension on the **K210 SD card** lets the original recognition program run and sends a small JPEG when asked. The **ESP32** handles app commands, motor decisions, the remote, video streaming and a local dashboard. That is why a first installation needs both parts.

| Area | Original app lesson | Awesome ACEBOTT |
| --- | --- | --- |
| App and Wi-Fi | Each uploaded lesson takes the place of the previous program | One sketch starts the access point and accepts joystick, tracking and camera commands. Stop takes priority. |
| Camera transport | Recognition data at 115200 baud | Checksummed image and recognition packets at 460800 baud, plus 160 × 120 MJPEG over Wi-Fi |
| Line tracking | Shared threshold of 2000, two or three sensors by mode | Three filtered readings, per-sensor calibration, separate entry and exit thresholds, different gap handling |
| Card following | Direct response to camera detections | Two hits to start, smoother steering and a brief starting boost. The ESP32 also looks for red and blue cards and stops after about 320 ms without a target. |
| Lighting | Standard camera profile | Indoor GC2145 profile, automatic white balance and LED-off requests to reduce reflections |
| Sign handling | Blocking movement delays | Two matching reports within 1.05 s confirm an arrow. The same arrow stays blocked until it has been absent for more than 2.3 s. No-entry takes priority. |
| Camera line mode | Fixed requested tilt and short movement pulses | Steering hysteresis and stop after about 320 ms without camera data. Manual tilt exits camera tracking. |
| Tilt | GPIO 25 and direct angle writes | GPIO 26 on our build, gradual movement, 30–150° range and a centre zone |
| Recognition | QR, barcode, digits, objects, faces and learned classes | Short-code handling, packet length checks and translated reports for known labels. Models remain unchanged. |
| Handheld remote | Separate QD001 lesson | Six keys on GPIO 4, hold to drive, stop on signal loss. The app takes priority. |
| Speed control | The motor library maps inputs 102–104 to zero output | The sketch maps those three inputs to 105 before sending a manual drive command. |
| Feedback | Recognition results on the K210 | Live sensor readings, calibration and spoken results in five languages on the local dashboard |

### What we could verify

In the finished setup the ESP32 serves the K210 picture to the app’s camera window. A bench test delivered 32 JPEGs in about 7.5 seconds. We also replayed [129 floor readings](../tests/messungen.txt) through both tracking modes. The [34 reports from the straight-ahead card](../tests/schilder.txt) produced one start in the replay.

We tested the **handheld remote** with simulated pulses. We still need to try the physical handset and check the **servo’s return travel** with charged batteries. The camera models are unchanged. Better handling of a sign after detection cannot make the K210 recognise every distant card. The combined junction mode remains experimental.

## Development

The ESP32 receives app commands on TCP 100. It requests images over UART and serves the dashboard on HTTP 80 and video on 82 or 81. The K210 continues running the original recognition program. The ESP32 uses the frames for optional card detection and forwards the live image to the viewer.

| Path | Purpose |
| --- | --- |
| [prepare.py](../prepare.py) and [patches/](../patches/) | Validate the vendor files and apply line-based edits to generate the sketchbook |
| [QD003/](../QD003/) | Motion, IR, camera transport, HTTP and diagnostics |
| [K210/](../K210/) | SD-card startup and camera extension |
| [web/](../web/) | Offline HTML and translations, compressed into Web.h during preparation |
| [tests/](../tests/) | C++ regression tests, sample readings, K210 simulation and browser checks |

After preparation, run the host tests from the project root. C++ tests use Bash, clang++, C++17 and zlib. The camera simulation uses Python 3. The dashboard check uses Node.js, Playwright Core and an installed Chrome browser.

```sh
bash tests/pruefung.sh
python3 tests/testkamera.py
npm install --no-save --package-lock=false playwright-core
node tests/dashboard.cjs
```

The tests replay 129 floor readings and 34 sign reports. One stationary stream test delivered 32 real JPEGs in about 7.5 seconds. Scene detail and active recognition mode affect performance. Software tests cannot verify steering on your floor, servo clearance or the camera's detection range.

## Contributing

[Open an issue](https://github.com/sebastianfurth/awesome-acebott/issues/new) with your shield version, app version, firmware tag, mode and steps to reproduce. For tracking problems, include left, centre and right readings on both surfaces. Please omit private camera frames, QR contents, passwords and device identifiers.

Translation fixes are welcome. Edit [web/strings.txt](../web/strings.txt), keep every column in the header order, regenerate the sketchbook and run the dashboard check. For a new language also add its selector option and speech locale in [web/index.html](../web/index.html).

## Credits and further reading

Based on [ACEBOTT's QD003 V2 app example and QD001 V2 remote lesson](https://acebott.com/tutorial/). The original tutorials, camera models and third-party libraries remain with their respective providers. This repository distributes the project additions and edits. It is independent of ACEBOTT.

More detail in German · [Setup and recovery](../INSTALL.md) · [Function review](../REVIEW.md) · [Test notes](../TESTS.md)
