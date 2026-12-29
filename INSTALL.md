# Vom Original zum ersten Kamerabild

## Erst lesen, dann schrauben

Dieses Projekt ist für den QD001 mit **ESP32-Car-Shield V2.0**, QD003 V2, K210 mit GC2145 und SD-Karte gedacht. Wir haben die Arduino-Variante des englischen Tutorials V1.2 verwendet. Für andere Versionen bitte erst die Unterschiede prüfen. Kein Universal-Image einspielen.

- App schließen. Auto ausschalten, USB abziehen, Kamerakopf frei halten. Kabel und SD-Karte nur stromlos wechseln. Auf unserem Modell sitzen die Bodensensoren links, mittig und rechts an GPIO 35, 36 und 39, der Kameraservo an **26**. Das Original nennt **25**. Am eigenen Anschluss orientieren und bei Bedarf vor dem Kompilieren `Yservo_PIN` im erzeugten Sketch anpassen.
- Die K210 bleibt über das vierpolige Kabel mit dem Auto verbunden (ESP32 RX 21 und TX 22). Zum Programmieren des ESP32 nur dessen USB-Datenkabel verwenden. Für die Kamera reicht ein SD-Kartenleser.
- Vorher die **komplette SD-Karte** inklusive `main.py` und `KPU` in einen eigenen Ordner sichern. Auch das bisher funktionierende ESP32-Projekt samt Bibliotheken aufheben. Wenn ihr dessen Herkunft nicht kennt, vor dem Überschreiben einen Rückweg klären. Der Upload ersetzt das laufende Programm.
- Die beiden Teile gehören zusammen. Die neue Kameraverbindung arbeitet mit 460800 Baud und einem eigenen Paketformat. Ein Mischbetrieb mit dem unveränderten Beispiel liefert keine zuverlässigen KI-Daten.

## Geht das mit ACECode?

[ACECode im Browser](https://acebott.com/acecode/) eignet sich für die mitgelieferten Blockprojekte. Laut [ACEBOTT-Anleitung](https://acebott.com/docs/getting-started-with-acecode/) wählt ihr den ESP32, verbindet den seriellen Port, öffnet das gewünschte Blockprojekt, wählt den Upload-Modus mit dem Programmstart-Block und ladet es hoch. Wartet auf 100 %. Der Online-Modus dient zum Debuggen.

Das Originalprojekt für die App findet ihr im englischen QD003-Paket unter `ACECode(Beginner)/3.Program/8.APP_Control.sb3`. In ACECode über das Dateimenü vom Computer öffnen. Dies ist ein Rückweg zur Herstellerlektion mit originaler Kamera-Startdatei. Prüft die Servobelegung in den Blöcken vor dem Upload. In der Online-Ansicht eventuell angebotene Firmware-Updates sind für das Projekt nicht nötig.

**Für dieses Projekt verwenden wir Arduino.** Der in ACECode dokumentierte Upload erzeugt Code aus Blöcken. Für den Import unseres mehrteiligen Sketches mit geänderter Kamerabibliothek haben wir dort keinen bestätigten Weg gefunden. Eine einzelne INO-Datei oder das Umbenennen in SB3 reicht dafür nicht. Auch die Funktion zum Wiederherstellen der ACECode-Online-Firmware installiert ein anderes Programm. Nach einer Blocklektion müsst ihr den Sketch erneut laden. Für Original-Kameralektionen vorher auch die originale Startdatei der SD-Karte zurückspielen.

## 1 · Projekt vorbereiten

1. Auf GitHub **Code → Download ZIP** wählen und entpacken. Unter [ACEBOTT Tutorials](https://acebott.com/tutorial/) das Erweiterungspaket für **ESP32-Car-Shield V2.0** herunterladen. Darin auch das QD003-Archiv entpacken. Der gesuchte Ordner heißt bei uns `ACEBOTT QD003 Vision Module Car V2 Tutorial V1.2/English`. Er enthält unter Arduino sowohl `3.Program/8.APP_Control/8.APP_Control.ino` als auch `4.library/ACB_CanMV.zip`. Die Bibliothek als ZIP belassen.
2. [Python 3](https://www.python.org/downloads/) installieren. Ein Terminal im entpackten GitHub-Projekt öffnen. Im Befehl den Beispielpfad durch den eigenen Pfad zum English-Ordner ersetzen. Auf dem Mac könnt ihr den Ordner nach dem Leerzeichen in das Terminal ziehen.

macOS oder Linux

```sh
python3 prepare.py --download "/Pfad/zum/QD003/English"
```

Windows PowerShell

```powershell
py -3 prepare.py --download "C:\Pfad\zum\QD003\English"
```

Das Skript prüft den Inhalt der Originaldateien per SHA-256, erzeugt einen neuen Sketchbook-Ordner `build` und lädt drei festgelegte Bibliotheken mit Prüfsummen herunter. Es verändert weder das Tutorial noch den Bot. Bei abweichender Version bricht es ab. Einen vorhandenen build-Ordner erst sichern und umbenennen. Ohne `--download` könnt ihr die Bibliotheken aus den unten genannten Quellen selbst unter `build/libraries` ablegen.

## 2 · ESP32 mit der Arduino IDE programmieren

1. [Arduino IDE](https://www.arduino.cc/en/software/) installieren. In den Einstellungen den bisherigen Sketchbook-Pfad notieren und vorübergehend den erzeugten **build**-Ordner als Sketchbook auswählen. Dadurch findet die IDE die vier Bibliotheken in `build/libraries`. Die IDE neu starten. ACECode und andere Programme schließen, die denselben USB-Port benutzen.
2. In den Einstellungen bei den zusätzlichen Boardverwalter-URLs bei Bedarf `https://espressif.github.io/arduino-esp32/package_esp32_index.json` ergänzen. Im Boardverwalter **esp32 von Espressif Systems 2.0.17** installieren. Wir haben diesen Stand mit der CLI kompiliert. Core 3.x ist nicht getestet.
3. `build/QD003/QD003.ino` öffnen. **ESP32 Dev Module**, Flash-Modus **DIO**, 4 MB, Standardpartition wählen. Erst **Überprüfen**. Bei mehrfach gefundenen Bibliotheken prüfen, ob ACB_CanMV aus dem erzeugten Sketchbook verwendet wird.
4. Auto ausgeschaltet lassen, Räder frei und Kopf beweglich halten. ESP32 per USB-Datenkabel verbinden, passenden seriellen Port auswählen und **Hochladen**. Nach Abschluss USB wieder abziehen. Den bisher verwendeten Sketchbook-Pfad könnt ihr später zurückstellen.

Alternativ in einer eingerichteten Arduino CLI mit installiertem ESP32-Core 2.0.17 aus dem Projektordner kompilieren und nach Prüfung des Ports hochladen.

```sh
arduino-cli board list
arduino-cli compile --fqbn esp32:esp32:esp32:FlashMode=dio --libraries ./build/libraries ./build/QD003
arduino-cli upload -p PORT --fqbn esp32:esp32:esp32:FlashMode=dio ./build/QD003
```

`PORT` durch den eigenen ESP32-Port ersetzen. Niemals den Port der K210 angeben.

## 3 · Kamera mit dem SD-Kartenleser einrichten

1. Am stromlosen Bot die SD-Karte entnehmen. Prüfen, ob im Hauptverzeichnis der Ordner `KPU` und eine `main.py` mit dem Startaufruf `import main_app` liegen. Bei uns bestand sie nur aus diesem Aufruf. Bei abweichender Startlogik oder fehlender Sicherung hier anhalten.
2. Die **beiden Dateien** [main.py](K210/main.py) und [car_video.py](K210/car_video.py) aus dem entpackten GitHub-Ordner K210 direkt ins Hauptverzeichnis der Karte kopieren. Die gesicherte ursprüngliche main.py darf auf der Karte ersetzt werden. Auf die Endung .py achten. Den Ordner KPU und alle Modelle unverändert lassen. Keine BIN-Datei auf die Kamera schreiben.
3. Karte sicher auswerfen, wieder einsetzen, vierpoliges Kamerakabel auf korrekte Orientierung und festen Sitz prüfen. Erst dann einschalten. Die Ergänzung startet vor dem vorhandenen ACEBOTT-Programm, zeichnet den Status ins kleine Videobild und regelt das Innenraumprofil. Die K210-Firmware bleibt erhalten.

## 4 · Prüfen und zurückbauen

Im WLAN `ESP32_QD003` mit der App oder dem [Browser](http://192.168.4.1/) ein bewegtes Bild prüfen. Immer nur ein Videofenster öffnen. Das Standardpasswort ist öffentlich bekannt. Für ein eigenes Passwort vor dem Upload `password` im Sketch ändern und das WLAN auf dem Handy neu verbinden. Andere Geräte im Bot-WLAN können auf das lokale Bild und die Steuerung zugreifen. Das Netz nur zum Spielen einschalten.

**Rückbau** bei ausgeschaltetem, stromlosem Fahrzeug. Die eigene gesicherte main.py wieder auf die SD-Karte kopieren und die hinzugefügte car_video.py entfernen. Das gesicherte ESP32-Projekt mit seinen ursprünglichen Bibliotheken und dem zum Stecker passenden Servo-Pin wieder hochladen. Bei Bedarf zuvor auf der Bot-Webseite die IR-Standardwerte wiederherstellen. Der Originalsketch nutzt die neuen Kalibrierwerte nicht.

## Quellen

- [ACEBOTT Tutorials](https://acebott.com/tutorial/) für QD003 V2 und QD001 V2. Die Dateien in `patches` beschreiben die Änderungen relativ zum Original. Jede Zeile `@@ Start Anzahl` ersetzt ab der angegebenen Originalzeile die angegebene Zahl von Zeilen durch die folgenden Zeilen bis zur nächsten Markierung.
- [ACB_SmartCar_V2 und EspSoftwareSerial 8.1.0](https://github.com/pepeangell5/SMART-CAR-QD001/tree/be0bd4d28a84f0203f86ad3067589b38bc9e4d1e/Archivo%20de%20Librerias%20arduinoIDE), [ESP32Servo 1.2.1](https://downloads.arduino.cc/libraries/github.com/madhephaestus/ESP32Servo-1.2.1.zip). Die Downloadadressen und Prüfsummen stehen in [prepare.py](prepare.py).
- [ESP32 Arduino](https://github.com/espressif/arduino-esp32/tree/2.0.17) und [GC2145-Registerreferenz](https://github.com/espressif/esp-video-components/blob/master/esp_cam_sensor/sensors/gc2145/gc2145.c).
