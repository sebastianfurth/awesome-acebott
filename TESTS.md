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
