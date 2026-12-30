# Driving and troubleshooting

[Project home](../README.md) · [Installation](../EN.md) · [Deutsch](../docs/usage.de.md)

Test on a clear floor away from stairs. Leave space behind the car and watch it directly because the video lags.

## First drive

1. Join **ESP32_QD003** on your phone. The default password is `12345678`. Stay connected if the phone reports no Internet. Other devices on this network can view the camera and send commands. Use a private password and power down after play.
2. Open **Smart Car** in the ACEBOTT app. Open the camera and wave a hand in front of the lens. Close the video before opening it in a browser. The ESP32 serves one viewer at a time.
3. On an open floor, try the joystick and **Stop** first. Then centre the car over a dark stripe, choose **Track 2** and be ready to press Stop.
4. For colour following, point the camera forward. Hold a matte red card near the centre of the frame, roughly 20–25 cm away. Choose red tracking and slowly move the card away. Repeat with blue.

### Reading the line sensors

Open [Strecke.html](../Strecke.html) from the extracted ZIP, print the straight and curved sections at actual size on A4 and tape them together on the floor.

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

<img src="dashboard.png" width="238" align="right" alt="English dashboard preview with simulated readings. The camera reports red and only the centre sensor sees the dark line.">

The preview shows simulated readings with only the centre sensor over the dark stripe.

Open **[http://192.168.4.1/](http://192.168.4.1/)** on the car Wi-Fi. The page, translations and controls are stored on the ESP32. No account, external scripts or Internet connection are required for the page.

- **Language** follows the first supported browser preference and falls back to English. Select English, German, French, Spanish or Italian at the top. Each browser remembers its own choice when local storage is available.
- **Enable voice** requests a voice in the selected language. Availability and offline speech depend on the device. For spoken results during app play, leave the dashboard open on a second device.
- **Start colour test** runs a stationary 30-second test. Close the app first. Try red, green and blue under even lighting.
- **Live view** uses the [same stream as the app](http://192.168.4.1:82/stream). The angle shows the requested position. The servo provides no position feedback. The K210 draws its own menu and overlay into the image. Changing the page language affects the dashboard and browser speech only.

<br clear="right">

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
