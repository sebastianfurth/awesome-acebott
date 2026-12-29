# Awesome ACEBOTT

**See what your QD003 sees.** Add a live K210 camera feed to the ACEBOTT iOS app, tune line following on your own floor, and drive with the infrared remote. One ESP32 sketch keeps those activities together, so switching from a colour game to a paper track takes a tap.

[Download the latest release](https://github.com/sebastianfurth/awesome-acebott/releases/latest) · [Deutsch](README.de.md) · [Quick start](EN.md) · [Report an issue](https://github.com/sebastianfurth/awesome-acebott/issues/new)

<img src="docs/dashboard.png" width="238" align="right" alt="English dashboard preview with simulated readings. The camera reports red and only the centre sensor sees the dark line.">

## What you can do

- **Watch the robot think.** Open the camera in Smart Car to see the K210 image, detection boxes, three floor indicators and requested camera angle.
- **Build a track.** Open [Strecke.html](Strecke.html) from the extracted ZIP, print the straight and curved sections at actual size on A4, tape them together and watch the sensor readings change as you slide the paper under the car.
- **Play follow-the-card.** Move a red or blue card slowly away. The ESP32 can find the card in a small copy of the image when the camera misses it.
- **Add a junction.** A wide stripe marks the crossing. Show an arrow to choose a direction in the experimental combined mode.
- **Listen to detections.** The offline dashboard supports English, Deutsch, Français, Español and Italiano. Voice output uses the browser on your phone or tablet.

The preview uses simulated readings. This independent family project was built around one QD003 V2 and the iOS app. The original camera models stay on the SD card.

<br clear="right">

[Compatibility](#compatibility) · [Installation](#installation) · [First drive](#first-drive) · [Dashboard](#dashboard) · [Changes from stock](#changes-from-stock) · [Troubleshooting](#troubleshooting) · [Development](#development)

## Compatibility

| Part | Tested configuration |
| --- | --- |
| Chassis and controller | ACEBOTT QD001 with ESP32-Car-Shield **V2.0** |
| Vision expansion | QD003 Vision Module Car V2, K210, GC2145 sensor, removable SD card |
| Original software | English **QD003 Vision Module Car V2 Tutorial V1.2**, Arduino example `8.APP_Control` |
| Build tools | Python 3, Arduino ESP32 core **2.0.17**, ESP32 Dev Module, DIO, 4 MB, default partitions |
| Controls | ACEBOTT Smart Car on iOS, local browser dashboard, experimental QD001 V2 IR remote |
| Wiring on our car | Tilt servo GPIO **26**, line sensors 35 / 36 / 39, IR receiver 4, camera RX 21 / TX 22 on the ESP32 |

Check your hardware before installing. The manufacturer's Arduino example uses **GPIO 25** for tilt. Match `Yservo_PIN` to the connector you actually use. Android, V1 shields, other camera sensors and Arduino core 3.x are unverified.

> [!IMPORTANT]
> Have an adult handle setup. Power off and unplug USB before changing cables or removing the SD card. The head can move during boot. Keep the wheels clear while uploading. For driving, use an open floor away from stairs and leave room behind the car. It can reverse. Watch the robot directly because video lags.

## Installation

**Upgrading from v1.0 or v1.1?** Keep your working SD card. Back up any local edits, prepare a fresh build and upload only the ESP32 sketch. Reapply your servo pin and custom Wi-Fi password before uploading.

**First installation?** Complete both the ESP32 and camera steps. The new firmware and the original camera startup script use different serial protocols.

### 1. Save a way back

Copy the entire camera SD card to your computer. Check that the root contains a `KPU` folder and a `main.py` that simply runs `import main_app`. If your startup file does more, stop and check your camera version. Keep the working ESP32 sketch and its original libraries as well. Uploading replaces the running program.

### 2. Prepare the Arduino project

Download and extract the [latest source ZIP](https://github.com/sebastianfurth/awesome-acebott/releases/latest). From [ACEBOTT Tutorials](https://acebott.com/tutorial/), get the expansion pack for **ESP32-Car-Shield V2.0**. Extract the QD003 archive inside it. In the English folder, look for these files under Arduino.

```text
3.Program/8.APP_Control/8.APP_Control.ino
4.library/ACB_CanMV.zip
```

Leave the library ZIP intact. Open a terminal in the folder containing `prepare.py` and substitute your own path to the English folder.

**macOS / Linux**

```sh
python3 prepare.py --download "/path/to/QD003/English"
```

**Windows PowerShell**

```powershell
py -3 prepare.py --download "C:\path\to\QD003\English"
```

The script verifies the three original source files, applies the changes, bundles the multilingual page and creates a local Arduino sketchbook under `build/`. It leaves the tutorial and robot untouched. It stops on a version mismatch or an existing build folder.

With `--download`, it retrieves checksum-pinned copies of [ACB_SmartCar_V2 and EspSoftwareSerial 8.1.0](https://github.com/pepeangell5/SMART-CAR-QD001/tree/be0bd4d28a84f0203f86ad3067589b38bc9e4d1e/Archivo%20de%20Librerias%20arduinoIDE) and [ESP32Servo 1.2.1](https://downloads.arduino.cc/libraries/github.com/madhephaestus/ESP32Servo-1.2.1.zip). For offline preparation, omit that flag and place the three unpacked libraries under `build/libraries/` yourself.

### 3. Upload to the ESP32

1. Install the [Arduino IDE](https://www.arduino.cc/en/software/). Note your current sketchbook location and temporarily set it to the generated **build** folder. Restart the IDE so it sees the bundled libraries.
2. In Boards Manager, install **esp32 by Espressif Systems 2.0.17**. If the package is missing, add `https://espressif.github.io/arduino-esp32/package_esp32_index.json` to Additional Boards Manager URLs in Settings.
3. Open `build/QD003/QD003.ino`. Check the tilt pin. Consider changing `password` since the default is public. Select **ESP32 Dev Module**, **DIO**, **4 MB** and the default partition scheme. Click **Verify**.
4. Close ACECode and other serial monitors. Connect a USB data cable to the **ESP32**, select its port and click **Upload**. After completion, unplug USB before handling the camera. You can restore the previous sketchbook setting.

<details>
<summary>Arduino CLI alternative</summary>

With core 2.0.17 installed, run these commands from the repository root. Replace PORT with the ESP32 port shown by the first command.

```sh
arduino-cli board list
arduino-cli compile --fqbn esp32:esp32:esp32:FlashMode=dio --libraries ./build/libraries ./build/QD003
arduino-cli upload -p PORT --fqbn esp32:esp32:esp32:FlashMode=dio ./build/QD003
```

</details>

<details>
<summary>Can I upload this through ACECode?</summary>

The [ACECode upload workflow](https://acebott.com/docs/getting-started-with-acecode/) builds a program from blocks. We have no verified way to import this multi-file Arduino sketch and its modified CanMV library there. Use Arduino for this firmware.

To run the **stock** app lesson, restore the original camera startup file, open `ACECode(Beginner)/3.Program/8.APP_Control.sb3` in [ACECode](https://acebott.com/acecode/), select ESP32, connect its serial port and use Upload mode. Check the servo pin first. An ACECode lesson replaces the ESP32 program. To return to this project, upload the prepared sketch and restore both camera files below.

</details>

### 4. Set up the K210 SD card

With the car off and USB disconnected, use a card reader. Copy [main.py](K210/main.py) and [car_video.py](K210/car_video.py) from the extracted K210 folder to the **root** of the card. Replace the backed-up main.py, leave KPU and the other original files in place, then eject and reinsert the card. Check the four-wire cable before powering up.

```text
SD card/
├── main.py         Starts the extension and the existing ACEBOTT app
├── car_video.py    Adds the camera profile, packet framing and live view
└── KPU/            Existing model files, unchanged
```

No K210 firmware flash is needed. **To roll back**, restore your SD card backup and re-upload your earlier ESP32 project with its matching libraries. Restore both sides together.

## First drive

1. Join **ESP32_QD003** on your phone. The default password is `12345678`. Stay connected if the phone reports no Internet. Other devices on this network can view the camera and send commands. Use a private password and power down after play.
2. Open **Smart Car** in the ACEBOTT app. Open the camera and wave a hand in front of the lens. Close the video before opening it in a browser. The ESP32 serves one viewer at a time.
3. On an open floor, try the joystick and **Stop** first. Then centre the car over a dark stripe, choose **Track 2** and be ready to press Stop.
4. For colour following, point the camera forward. Hold a matte red card near the centre of the frame, roughly 20–25 cm away. Choose red tracking and slowly move the card away. Repeat with blue.

### Reading the line sensors

Open [the dashboard](http://192.168.4.1/) while connected to the car. A highlighted tile means dark. Move the paper by hand while the car is stationary.

| Left | Centre | Right | Expected response during classic tracking |
| --- | --- | --- | --- |
| Light | Dark | Light | Straight ahead |
| Dark | Dark | Light | Curve left |
| Dark | Light | Light | Pivot left |
| Light | Dark | Dark | Curve right |
| Light | Light | Dark | Pivot right |
| Dark | Either | Dark | Hold until the line is clear again |
| Light | Light | Light | Brief gap handling, then stop |

**Track 2** waits for a detection before moving and bridges gaps shorter than about 85 ms. **Track 1** can move straight for up to 700 ms while searching at startup and bridge up to 420 ms later. Press **Stop** to leave either mode.

For a new surface, close the app and expand **Calibrate sensors**. Keep the car on its wheels. Measure the light background under all three sensors, then lay the stripe across all three and measure dark. Unstable or low-contrast samples leave the previous calibration intact. You can restore defaults from the same panel.

### Traffic signs and junctions

Show a single card straight on. Two matching readings within 1.05 seconds confirm an arrow. Remove it for three seconds before repeating. A recognised no-entry sign stops the car. Press Stop and reselect the mode to continue. Turns are timed, so battery level and floor friction affect the angle.

To try **Track 2 with signs**, close the app, switch signs on in the dashboard and select Track 2 in the app. A wide transverse stripe under all three sensors marks the junction. Show the arrow just before the crossing or while the car waits. Restarting restores sensor-only tracking. This combination is experimental.

### Infrared remote

Disconnect the app and finish any calibration or colour test. Aim at the IR receiver on GPIO 4. **Hold** a key to confirm motion and release it to stop. A single packet cannot start the car.

| Keys | Action |
| --- | --- |
| ↑ / ↓ | Drive forward / reverse |
| ← / → | Rotate left / right |
| 1 / 3 | Strafe left / right |

After about 190 ms without repeats the controller commands a stop. The app takes priority. The remote cannot stop an app-controlled drive. Identical IR codes from another handset can also trigger movement. The signal decoder has been tested with simulated pulses. Physical handset operation still needs confirmation.

## Dashboard

Open **[http://192.168.4.1/](http://192.168.4.1/)** on the car Wi-Fi. The page, translations and controls are stored on the ESP32. No account, external scripts or Internet connection are required for the page.

- **Language** follows the first supported browser preference and falls back to English. Select English, German, French, Spanish or Italian at the top. Each browser remembers its own choice when local storage is available.
- **Enable voice** requests a voice in the selected language. Availability and offline speech depend on the device. For spoken results during app play, leave the dashboard open on a second device.
- **Start colour test** runs a stationary 30-second test. Close the app first. Try red, green and blue under even lighting.
- **Live view** uses the [same stream as the app](http://192.168.4.1:82/stream). The angle shows the requested position. The servo provides no position feedback. The K210 draws its own menu and overlay into the image. Changing the page language affects the dashboard and browser speech only.

## Changes from stock

The baseline is the English QD003 V2 Arduino app lesson. Other manufacturer lessons cover some of these activities separately.

| Area | Original app lesson | Awesome ACEBOTT |
| --- | --- | --- |
| Camera transport | Recognition data at 115200 baud | Checksummed image and recognition packets at 460800 baud, plus 160 × 120 MJPEG over Wi-Fi |
| Line tracking | Shared threshold of 2000, two or three sensors by mode | Three filtered readings, per-sensor calibration, separate entry and exit thresholds, different gap handling |
| Card following | Direct response to camera detections | Two hits to start, smoother steering, brief starting boost and an extra red/blue card detector on the ESP32 |
| Lighting | Standard camera profile | Indoor GC2145 profile, automatic white balance and LED-off requests to reduce reflections |
| Sign handling | Blocking movement delays | Timed actions that keep processing commands, duplicate suppression and no-entry priority |
| Camera line mode | Fixed requested tilt and short movement pulses | Steering hysteresis and stop after about 320 ms without camera data. Manual tilt exits camera tracking. |
| Tilt | GPIO 25 and direct angle writes | GPIO 26 on our build, gradual movement, 30–150° range and a centre zone |
| Recognition | QR, barcode, digits, objects, faces and learned classes | Short-code handling, packet length checks and translated reports for known labels. Models remain unchanged. |
| Controls | Separate IR lesson, app interface | App priority, optional handset operation, browser diagnostics, calibration and voice |

## Troubleshooting

| Symptom | First check |
| --- | --- |
| No car Wi-Fi after a lesson | Verify the board and USB port. Upload the prepared ESP32 project again. |
| Crosshairs instead of video | Close other viewers. Check SD filenames, startup script and cable orientation with power off. Confirm both ends use the new protocol. |
| The track looks black but reads light | Some printed inks reflect infrared. Try matte black tape and compare the three readings before calibrating. |
| Camera points down despite a 90° display | Check GPIO 25 versus 26 and use charged batteries. USB alone could not lift our camera. Switch off immediately if the servo buzzes without moving. |
| A sign is ignored | Look for a box on the K210 screen. Without a camera detection the ESP32 has no direction to act on. Improve lighting and present one card at a time. |
| An unknown label stays in its original language | Unmapped camera labels pass through unchanged. Include the label and selected language in an issue. |
| Preparation stops | Check the English V1.2 files and keep ACB_CanMV.zip intact. Rename any existing build directory before regenerating. |

## Development

The ESP32 receives app commands on TCP 100. It requests images over UART and serves the dashboard on HTTP 80 and video on 82 or 81. The K210 continues running the original recognition program. The ESP32 uses the frames for optional card detection and forwards the live image to the viewer.

| Path | Purpose |
| --- | --- |
| [prepare.py](prepare.py) and [patches/](patches/) | Validate the vendor files and apply line-based edits to generate the sketchbook |
| [QD003/](QD003/) | Motion, IR, camera transport, HTTP and diagnostics |
| [K210/](K210/) | SD-card startup and camera extension |
| [web/](web/) | Offline HTML and translations, compressed into Web.h during preparation |
| [tests/](tests/) | C++ regression tests, sample readings, K210 simulation and browser checks |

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

Translation fixes are welcome. Edit [web/strings.txt](web/strings.txt), keep every column in the header order, regenerate the sketchbook and run the dashboard check. For a new language also add its selector option and speech locale in [web/index.html](web/index.html).

## Credits and further reading

Based on [ACEBOTT's QD003 V2 app example and QD001 V2 remote lesson](https://acebott.com/tutorial/). The original tutorials, camera models and third-party libraries remain with their respective providers. This repository distributes the project additions and edits. It is independent of ACEBOTT.

More detail in German · [Setup and recovery](INSTALL.md) · [Function review](REVIEW.md) · [Test notes](TESTS.md)
