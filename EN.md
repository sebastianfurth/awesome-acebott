# Installation

[Project home](README.md) · [Deutsch](INSTALL.md) · [Driving guide](docs/usage.md)

## Compatibility

Use the [QD001](https://acebott.com/stem-kits/explorer-series/acebott-omni-wheel-car-robot-starter-kit-collection/) with **ESP32-Car-Shield V2.0** and the [QD003 AI Vision expansion](https://acebott.com/stem-kits/explorer-series/qd003-steam-ai-vision-car-for-kids/) with K210, GC2145 sensor and SD card. The [assembly videos](https://acebott.com/assembly-videos/) show how to identify each module. The QD002 ESP32 Cam is a different expansion.

| Part | Tested configuration |
| --- | --- |
| Build tools | Python 3, Arduino ESP32 core **2.0.17**, ESP32 Dev Module, DIO, 4 MB, default partitions |
| Controls | ACEBOTT Smart Car on iOS, local browser dashboard, experimental QD001 V2 IR remote |
| Wiring on our car | Tilt servo GPIO **26**, line sensors 35 / 36 / 39, IR receiver 4, camera RX 21 / TX 22 on the ESP32 |

Check your hardware before installing. The manufacturer's Arduino example uses **GPIO 25** for tilt. Match `Yservo_PIN` to the connector you actually use. Android, V1 shields, other camera sensors and Arduino core 3.x are unverified.

> [!IMPORTANT]
> Have an adult handle setup. Power off and unplug USB before changing cables or removing the SD card. The head can move during boot. Keep the wheels clear while uploading. For driving, use an open floor away from stairs and leave room behind the car. It can reverse. Watch the robot directly because video lags.

## Before you start

**Upgrading from v1.0 or v1.1?** Keep your working SD card. Back up any local edits, prepare a fresh build and upload only the ESP32 sketch. Reapply your servo pin and custom Wi-Fi password before uploading.

**First installation?** Complete both the ESP32 and camera steps. The new firmware and the original camera startup script use different serial protocols.

## 1. Save a way back

Copy the entire camera SD card to your computer. Check that the root contains a `KPU` folder and a `main.py` that simply runs `import main_app`. If your startup file does more, stop and check your camera version. Keep the working ESP32 sketch and its original libraries as well. Uploading replaces the running program.

## 2. Prepare the Arduino project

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

## 3. Upload to the ESP32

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

## 4. Set up the K210 SD card

With the car off and USB disconnected, use a card reader. Copy [main.py](K210/main.py) and [car_video.py](K210/car_video.py) from the extracted K210 folder to the **root** of the card. Replace the backed-up main.py, leave KPU and the other original files in place, then eject and reinsert the card. Check the four-wire cable before powering up.

```text
SD card/
├── main.py         Starts the extension and the existing ACEBOTT app
├── car_video.py    Adds the camera profile, packet framing and live view
└── KPU/            Existing model files, unchanged
```

No K210 firmware flash is needed.

## 5. Check the connection

Reconnect the camera with power off, then start the car. Join `ESP32_QD003` and open [the dashboard](http://192.168.4.1/). Expand **Live view** and wave a hand in front of the camera. Close the stream before opening the [app](https://acebott.com/software/). Continue to the [first drive](docs/usage.md#first-drive).

## Rollback

Restore your SD card backup and re-upload your earlier ESP32 project with its matching libraries. Restore both sides together.
