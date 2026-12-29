# Testprotokoll

## Was am Fahrzeug lief

Wir haben auf einem QD003 V2 mit iOS getestet. Das Kamerafenster, die Farbverfolgung und die IR-Spur wurden im Alltag ausprobiert. Die letzte Überprüfung lief auf dem ESP32 mit gesperrtem Antrieb. Dabei haben wir die App-Befehle über ihren TCP-Eingang nachgebildet. Der Test deckt die Verarbeitung von Befehlen ab, keine komplette iOS-Sitzung.

| Prüfung | Beobachtung |
|---|---|
| Start und Stopp bei Schildern, QR, Barcode, Ziffer, Objekt, Kameraspur, Spur 1 und 2 | Acht Starts und acht Stopps im Stand protokolliert |
| K210 über das vierpolige Kabel, HTTP-Port 82 | 32 JPEGs in 7,548 Sekunden, rund 4,2 Bilder/s in diesem Aufbau |
| Bodenstreifen links, mittig und rechts | 129 aufgezeichnete Messungen in beiden klassischen Modi aus allen acht vorherigen Sensorzuständen geprüft |
| Eine Geradeaus-Karte | 34 frühere Meldungen, darunter eine Pause von 1,679 Sekunden. Die Wiedergabe erzeugt einen Start. |

Die öffentliche Version verwendet einen neutralen Dateinamen für das Kameramodul. Die Arduino-Dateien wurden mit dem englischen Tutorial neu erzeugt und mit Core 2.0.17 kompiliert. Die Messwerte stammen vom Familienfahrzeug. Reichweite, Reflexionen, Drehwinkel, andere Druckfarben und die tatsächliche Servobewegung unter Last sind nicht garantiert. Die reale Schildererkennung wurde nicht neu trainiert.

## Selbst prüfen

Nach `prepare.py` aus dem Projektordner auf macOS oder Linux mit Bash, clang++, C++17 und zlib ausführen.

```sh
bash tests/pruefung.sh
```

Die Tests laufen ohne angeschlossenes Fahrzeug mit AddressSanitizer und UndefinedBehaviorSanitizer. Sie prüfen unter anderem Paketgrenzen, ungültige Daten, Kurven, Zielverlust, Zeitüberlauf, Kalibrierung, Rücksetzen und Bildtransport. Die Testdaten enthalten nur Messzahlen und Schildnamen.

## Standtest über USB

App schließen. Den ESP32 anschließen, die Räder frei halten und im seriellen Monitor 115200 Baud ohne Zeilenende auswählen. Nach dem Start **X** senden und **Test ohne Fahrt** abwarten. Erst danach mit P und Q die klassischen Spurtasten simulieren. H sendet Stopp, ! beendet die Sitzung. Die Diagnose gilt bis zum Neustart. Der Servo kann beim Start trotzdem seine Mitte anfahren. Im Normalbetrieb zuerst auf freiem Boden Stopp und die manuelle Steuerung prüfen.

## v1.1 · Prüfung der Änderungen

Siehe [Funktionsprüfung](REVIEW.md) für die einzelnen Betriebsarten. Die Tests für den Empfänger speisen simulierte Flanken in den Interrupt-Puffer ein. Sie brauchen keine IR-Hardware. Mit `python3 tests/testkamera.py` lassen sich zusätzlich Startdatei, Geräteauswahl, Farbprofilwechsel, Statuszeile, Datenrahmen und das zweite JPEG-Qualitätsniveau prüfen. Dabei werden nur die Hardwaremodule durch Testimplementierungen ersetzt.

Der ESP32 wurde aus einem frisch erzeugten Projekt kompiliert und der Upload per Hash bestätigt. Im Stand hat er elf Testfolgen über die App-Schnittstelle mit jeweils anschließendem Stopp verarbeitet. Zu den acht oben genannten Fällen kamen Farberkennung sowie rote und blaue Verfolgung hinzu. Der Videotest lieferte 32 echte JPEGs in 7,465 Sekunden. Die simulierten App-Reglerwerte 180, 0 und 94 ergaben bei gesperrtem Servo die Sollwerte 150°, 30° und 90°. Eine körperliche Bewegung wurde dabei nicht geprüft.

## v1.2 · Mehrsprachige Webseite

Der Browser-Test verwendet simulierte Messwerte. Im Projektordner mit installiertem Chrome und Node.js zuerst `npm install --no-save --package-lock=false playwright-core` und dann `node tests/dashboard.cjs` ausführen. Er prüft fünf Sprachen bei 320 Pixel Breite, die Sprachwahl nach dem Neuladen, die angeforderte Sprache der Sprachausgabe, Sensordaten, Bedienelemente und Wiederverbindung. Welche Stimmen auf einem iPhone tatsächlich installiert sind, kann dieser Test nicht feststellen.

Am ESP32 über USB im Modus „Test ohne Fahrt“ prüft ein kleines `w` den komprimierten Seiteninhalt über HTTP gegen die eingebetteten Daten und fragt danach `/state` ab. Beim Test der Version 1.2 stimmten alle 9.890 Bytes überein. Das große `W` ruft weiterhin die deutsche Diagnose unter `/wert` ab.
