# Awesome ACEBOTT

Alternative Firmware für den **[ACEBOTT QD001](https://acebott.com/stem-kits/explorer-series/acebott-omni-wheel-car-robot-starter-kit-collection/) mit ESP32-Car-Shield V2.0 und [QD003 AI Vision](https://acebott.com/stem-kits/explorer-series/qd003-steam-ai-vision-car-for-kids/)**. Sie zeigt das Livebild der K210 in der ACEBOTT-App für iOS. Zwischen manuellem Fahren, Spurverfolgung und Farbverfolgung wechselst du direkt in der App.

**[Download](https://github.com/sebastianfurth/awesome-acebott/releases/latest)** · **[Installation](INSTALL.md)** · [English](README.md)

## Schnellstart

1. Lade das Quellcode-ZIP und das [V2-Tutorial von ACEBOTT](https://acebott.com/tutorial/) herunter. Du brauchst den englischen Ordner für QD003 V1.2.
2. Folge der [Installationsanleitung](INSTALL.md). Sichere den bisherigen Stand, lade das Programm auf den ESP32 und kopiere zwei Dateien auf die SD-Karte der Kamera.
3. Verbinde dein iPhone mit `ESP32_QD003` (Standardpasswort `12345678`). Öffne in der [ACEBOTT-App](https://acebott.com/software/) **Smart Car → Kamera** für das Livebild.

**Schon installiert?** Öffne im WLAN des Autos [192.168.4.1](http://192.168.4.1/). Dort kannst du die drei Spursensoren kalibrieren, Farben testen und die Sprachausgabe in fünf Sprachen einschalten.

## Dokumentation

- [Bedienung](docs/usage.de.md) · Spurverfolgung, Verkehrszeichen und experimentelle IR-Fernbedienung
- [Fehlersuche](docs/usage.de.md#wenn-etwas-hakt) · Kamera, Servo und Sensoren
- [Funktionsübersicht](REVIEW.md) · [Testergebnisse](TESTS.md)
