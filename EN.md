# Awesome ACEBOTT · quick start

An independent family project for the QD001 ESP32 Car Shield V2.0 with the QD003 V2 K210 camera, GC2145 sensor and SD card. The iOS Smart Car app gets a real 160 × 120 live view, line sensor indicators and a requested tilt angle. Other changes include calibrated line following, red and blue card detection, timed sign handling and an optional combined intersection mode. The offline dashboard offers English, German, French, Spanish and Italian, with optional browser speech. [Full guide and troubleshooting](README.md).

1. With power and USB disconnected, back up the entire camera SD card and keep your working ESP32 project and libraries. Check that the SD card has a KPU folder and main.py simply imports main_app. Stop if your hardware or boot process differs.
2. Download and unpack the [official V2 expansion tutorial](https://acebott.com/tutorial/) including QD003 V1.2 in English. From this repository run `python3 prepare.py --download "/path/to/QD003/English"`. This checks the original files and creates a local sketchbook. Original vendor assets are not included.
3. Use Arduino IDE with sketchbook set to the generated build folder, Espressif ESP32 core 2.0.17, ESP32 Dev Module, DIO, 4 MB, default partitions. Open build/QD003/QD003.ino. Verify the tilt connector matches GPIO 26 or change Yservo_PIN. Keep wheels and camera clear. Upload over USB to the ESP32 only. ACECode block uploads replace the running sketch. See [detailed setup and CLI commands](INSTALL.md).
4. With power disconnected, copy both files from K210 to the SD card root. Preserve the KPU folder. Reinsert the card and check the four-wire cable. Both halves must use the new protocol. To roll back, restore the original card and original ESP32 sketch with its matching libraries.
5. Connect to ESP32_QD003 (default 12345678, change before compiling if desired). Use Smart Car or [the local page](http://192.168.4.1/), one video stream at a time. Test on a clear floor with an adult. Watch the vehicle directly. It can reverse and the video lags. Start on a dark stripe with the middle sensor active and select track 2.

[Measurements and limitations](TESTS.md) · [Print a test track](Strecke.html) · [German guide](README.de.md)


### Infrared remote (experimental in v1.1)

With the app disconnected and no calibration or colour test running, aim the QD001 V2 remote at the receiver on GPIO 4. Hold an arrow to drive or rotate, or hold 1 / 3 to strafe left / right. Release to stop. A single packet cannot start motion. After about 190 ms without repeats the controller commands a stop. The app takes priority. Remotes with identical codes can also move the vehicle. Only simulated remote signals have been tested so far.
