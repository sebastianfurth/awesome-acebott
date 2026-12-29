# Awesome ACEBOTT · QD003

Wir wollten mit dem iPhone sehen, wie unser Roboter eine rote Karte erkennt und ihr durchs Zimmer folgt. Nach dem Aufspielen einer Kameralektion war plötzlich das WLAN des Autos weg. Jetzt ging nicht einmal mehr der Joystick.

[English README](README.md) · [Einrichtung und Rückbau](INSTALL.md) · [Tests](TESTS.md) · [Funktionsprüfung](REVIEW.md) · [Teststrecke zum Drucken](Strecke.html)

## Unser Aufbau

Getestet haben wir im Zimmer bei normaler Beleuchtung. Dafür brauchten wir einen schwarzen Streifen auf weißem Papier, farbige Karten zum Verfolgen und die mitgelieferten Verkehrszeichen.

- Das [ACEBOTT QD001 Basiskit](https://acebott.com/stem-kits/explorer-series/acebott-omni-wheel-car-robot-starter-kit-collection/) mit ESP32-Car-Shield V2.0 steuert die Räder und den Kameraservo. Drei IR-Sensoren unter dem Auto lesen die Spur. Ein separater Empfänger nimmt die Signale der Fernbedienung auf.
- Die [QD003 AI Vision Erweiterung](https://acebott.com/stem-kits/explorer-series/qd003-steam-ai-vision-car-for-kids/) hat bei uns eine K210 mit GC2145-Sensor, Display und SD-Karte. Sie erkennt Objekte selbst und meldet das Ergebnis über ein vierpoliges Kabel an den ESP32. Die [Aufbauvideos von ACEBOTT](https://acebott.com/assembly-videos/) zeigen auch die separate QD002-Kamera. Die brauchen wir für dieses Projekt nicht.
- Auf dem iPhone verwenden wir **Smart Car** in der [ACEBOTT-App](https://acebott.com/software/). Ausgangspunkt waren [ACECode](https://acebott.com/acecode/) und die [Herstellerlektionen für das V2-Board](https://acebott.com/tutorial/). Andere Modelle und Android haben wir nicht getestet.

## Was bei uns schiefging

Diese Beobachtungen stammen aus der ersten Einrichtung und unseren späteren Testversionen. Auch das Licht, das Papier und die Stromversorgung spielten eine Rolle.

1. **WLAN und App verschwanden.** Beim Hochladen ersetzt eine Lektion das bisherige ESP32-Programm. Ohne ein Programm, das WLAN und App-Steuerung startet, findet das iPhone den Bot nicht mehr.
2. **Das Kamerafenster blieb weiß.** Auf der K210 war ein Bild zu sehen. Das App-Beispiel bekam aber nur Erkennungsdaten. Unser erstes Fadenkreuz zeigte, dass die App einen Stream anzeigen konnte. Als später auch Display und Betriebs-LED dunkel waren, half es, das Kabel stromlos neu anzuschließen.
3. **Der Rahmen blieb, das Auto stand.** Manuell fuhr der Bot kräftig. Bei der Verfolgung summten die Motoren manchmal nur, oder er fuhr wenige Zentimeter. Im Raumlicht hatte das Bild teils einen Grünstich. Blau wirkte grau, Grün blieb ohne Rahmen. Bei Rot verfolgte die Kamera gelegentlich den Reflex ihrer eigenen LED. Ohne LED erfasste der Rahmen die ganze Karte.
4. **Spur und Schilder waren unzuverlässig.** Beide Spurtasten schienen zeitweise wirkungslos. Manche Druckertinte lieferte fast dieselben IR-Werte wie weißes Papier. Bei einer einzigen Geradeaus-Karte lag zwischen zwei Meldungen eine Pause von 1,679 Sekunden. Unsere frühe Wiederholsperre endete schon nach 1,6 Sekunden.
5. **Servo, Fernbedienung und Tempo überraschten uns.** Der Kopf kam unter USB kaum wieder hoch. Er steckte an GPIO 26, das Beispiel nutzte 25. Die Fernbedienung hatte eine eigene Lektion und fehlte im App-Programm. Drei Werte am Geschwindigkeitsregler rechnete die Motorbibliothek auf Stillstand um.
6. **Für Kinder fehlte die Rückmeldung.** Wir wollten sehen, welcher Sensor die Linie findet, und hören, was die Kamera erkennt.

## Was ändert sich gegenüber ACEBOTT?

Verglichen mit dem englischen Arduino-Beispiel `8.APP_Control` aus **QD003 Vision Module Car V2 Tutorial V1.2**. Einzelne andere ACEBOTT-Lektionen haben eigene Funktionen, die beim Hochladen das App-Programm ersetzen.

| Bereich | Originalbeispiel | In diesem Projekt |
|---|---|---|
| Bedienung | WLAN, App, Joystick und einzelne KI-Modi | Dieselbe App, dazu eine lokale Webseite mit Meldungen in fünf Sprachen, optionaler Browserstimme und Sensortest |
| Tempo | Motorbibliothek setzt die Reglerwerte 102–104 auf null | Der ESP32 übergibt für diese Werte 105. |
| Handfernbedienung | Eigene Lektion des Basiskits | Sechs Fahrbefehle mit Zeitlimit bei getrennter App |
| Bild | Die K210 überträgt Erkennungsdaten. Der Sketch liefert kein K210-Video an das Kamerafenster. | JPEG-Bilder mit 160 × 120 Pixeln, IR-Anzeige und Sollwinkel. Bei Bildausfall erscheint eine Ersatzgrafik. |
| Bodensensoren | Gemeinsamer Grenzwert 2000, je nach Modus zwei oder drei Sensoren | Alle drei Sensoren, getrennte Schaltpunkte für hell und dunkel, Medianfilter, sanftere Kurven und speicherbare Kalibrierung |
| Farbverfolgung | Direkte Reaktion auf Kameradaten, Halt nach rund 200 ms ohne Treffer | Zwei Treffer zum Start, geglättete Zielposition, kurzer Anfahrimpuls, Halt nach rund 320 ms ohne Ziel. Zusätzlich sucht der ESP32 nach zusammenhängenden roten oder blauen Karten. |
| Licht | Standardprofil der Kamera | Innenraumprofil für GC2145, automatischer Weißabgleich und Ausschaltbefehle an die Kamera-LED gegen Spiegelungen |
| Verkehrszeichen | Zeitgesteuerte Bewegungen mit blockierenden Wartezeiten | Zwei passende Meldungen bestätigen einen Pfeil. Eine sichtbare Karte löst die Aktion nur einmal aus. Ein Verbot stoppt sofort bei Erkennung. Optional kombiniert mit Spur 2. |
| Kameraspur | Fester Kamerawinkel, kurze Fahrimpulse | Lenkschwellen mit Hysterese, Halt bei ausbleibenden Daten. Der Schieber beendet die Kameraspur. |
| Servo | GPIO 25, Winkel direkt geschrieben | GPIO 26 bei unserem Aufbau, schrittweise Bewegung, 30–150° und eine Mittelzone. Mechanische Endlagen am eigenen Modell prüfen. |
| Sonstige KI | QR, Barcode, Ziffern, Objekte, Gesichter, Lernmodus | Prüfung der Paketlängen, Unterstützung kurzer Codes, übersetzte Bezeichnungen für viele Objekte. Modelle und Trainingsdaten bleiben bei ACEBOTT. |
| Verbindung | UART mit 115200 Baud, teils wartende Lesezugriffe | 460800 Baud, getrennte Daten- und Bildpakete mit Prüfsumme, Videostream in eigener Aufgabe, Stopp beim Trennen der App |

## Was wir prüfen konnten

Der ESP32 lieferte im Stand 32 Kamerabilder in rund 7,5 Sekunden. Wir haben [129 Messungen der Bodensensoren](tests/messungen.txt) in beiden Spurmodi durchgespielt. Die [34 Meldungen einer Geradeaus-Karte](tests/schilder.txt) lösten dabei genau eine Fahrt aus. Wie weit entfernt die Kamera ein Schild erkennt, hängt weiterhin vom ursprünglichen Kameramodell und vom Licht ab. Den Handsender und die Rückbewegung des Servos mit geladenen Akkus müssen wir noch praktisch prüfen.

## Installation

Der ESP32 übernimmt App, Antrieb und Webseite. Auf der SD-Karte ergänzt ein kleines Startskript das vorhandene Kameraprogramm um die Bildübertragung. Bei der ersten Einrichtung gehören beide Schritte zusammen.

> **Vorab für Eltern**<br>
> Prüft zuerst Board, Kamera, Stecker und Sicherung. Der Kamerakopf kann sich schon beim Einschalten bewegen. Ein Erwachsener sollte die Einrichtung übernehmen. Für die ersten Fahrten braucht ihr freie Bodenfläche, Abstand zu Treppen und Platz hinter dem Auto. Das Livebild kommt mit Verzögerung.

[Zur Anleitung mit Sicherung, Upload und Rückbau](INSTALL.md) · [Aktuelle Version herunterladen](https://github.com/sebastianfurth/awesome-acebott/releases/latest)

## Sprache und Stimme

Unter [192.168.4.1](http://192.168.4.1/) wählt die Seite die erste unterstützte Browsersprache. Oben rechts kannst du zwischen Deutsch, Englisch, Französisch, Spanisch und Italienisch wechseln. Die Auswahl wird im jeweiligen Browser gespeichert, sofern dieser lokalen Speicher erlaubt. Ohne passende Sprache startet die Seite auf Englisch.

„Stimme einschalten“ verwendet die Sprachsynthese des Browsers. Für die Nutzung ohne Internet muss auf dem Gerät eine passende Stimme verfügbar sein. Kameramenü und die direkt ins Videobild gezeichnete Beschriftung bleiben unverändert. Für das Update von v1.0 oder v1.1 genügt es, das ESP32-Projekt neu zu erzeugen und hochzuladen.

## Drei Versuche nach der Installation

1. **Was sieht der Bot?** Mit dem WLAN `ESP32_QD003` verbinden (Werkseinstellung `12345678`). In der App *Smart Car* und dann die Kamera öffnen. Eine Hand vor der Linse bewegen. Die Zahl unten ist der angeforderte Winkel. Sie verrät nicht, ob der Servo ihn erreicht hat.
2. **Wer findet die Linie?** App schließen, im Bot-WLAN [die Sensoranzeige öffnen](http://192.168.4.1/). Den Streifen langsam unter den drei Sensoren verschieben. Wandert der ausgefüllte Punkt mit? Für die erste Fahrt den Streifen längs unter den mittleren Sensor legen. In der App **Spur 2** starten. Mit **Stopp** beenden.
3. **Folge der Karte.** Kamera waagerecht ausrichten. Eine matte rote Karte etwa 20–25 cm entfernt mittig zeigen. Rote Farbverfolgung wählen, Karte langsam wegziehen. Der Bot kann auch rückwärts fahren. Mit Stopp beenden und mit Blau wiederholen.

## Mit der mitgelieferten IR-Fernbedienung fahren

**Experimentell ab v1.1.** Das QD003-App-Beispiel wertet die Handfernbedienung nicht aus. Die drei IR-Sensoren am Boden sehen nur den Untergrund. Als Vorlage für den separaten Empfänger an GPIO 4 dient die Lektion 4.2.1 des [QD001-V2-Tutorials](https://acebott.com/tutorial/).

1. Auf freier Bodenfläche mit Akkus testen. App vollständig trennen, Farbtest und Kalibrierung beenden. Das iPhone darf im WLAN bleiben.
2. Auf den IR-Empfänger des Autos zielen und eine Taste **gedrückt halten**. Ein kurzer einzelner Impuls genügt absichtlich nicht.
3. Zum Halten loslassen. Ohne gültige Wiederholung sendet der ESP32 nach etwa 190 ms Stopp. Dazu kommt der mechanische Bremsweg. Andere Fernbedienungen mit denselben Codes können das Auto ebenfalls steuern.

| Taste | Bewegung |
|---|---|
| ↑ / ↓ | vorwärts / rückwärts |
| ← / → | auf der Stelle links / rechts drehen |
| 1 / 3 | seitwärts links / rechts fahren |

Die App hat Vorrang. Beim Verbinden stoppt eine laufende Fernbedienungsfahrt. Die Fernbedienung ist kein Not-Aus für App-Fahrten. Die Webseite zeigt bei einer erkannten Fahrt die Richtung. Wenn nichts passiert, Empfänger und Sichtlinie prüfen. Die Signalcodes wurden simuliert. Ein Fahrtest mit dem echten Handsender steht noch aus.

## Wenn etwas hakt

- **Linie wird übersehen.** Bei geschlossener App [Sensoren kalibrieren](http://192.168.4.1/). Erst alle drei auf das helle Papier, dann alle quer auf das dunkle Material. Bei zu wenig Kontrast behält der Bot die bisherigen Werte. Manche Druckertinte sieht für IR fast weiß aus. Mattes schwarzes Klebeband ausprobieren. Die Standardwerte lassen sich wiederherstellen.
- **Spur 1 oder 2?** Spur 2 wartet auf eine Linie und überbrückt knapp 85 ms. Spur 1 sucht anfangs bis zu 700 ms geradeaus und überbrückt später bis zu 420 ms. Beide halten bei zwei dunklen Außenfeldern. Zum Beenden immer Stopp drücken.
- **Verkehrszeichen.** Eine Karte ruhig und frontal zeigen. Zwei Treffer innerhalb von 1,05 s bestätigen den Pfeil. Für eine Wiederholung dieselbe Karte drei Sekunden wegnehmen. Nach „Durchfahrt verboten“ Stopp drücken und den Modus neu wählen. Die Drehung ist zeitgesteuert und hängt von Akku und Boden ab.
- **Kreuzung mit Schild.** Bei geschlossener App auf der Webseite „Spur 2 · Schilder“ einschalten. Dann Spur 2 starten. Eine breite Querlinie unter allen drei Sensoren markiert die Kreuzung. Einen Pfeil kurz davor oder beim Halt zeigen. Nach Neustart ist die Kombination aus. Experimentell.
- **Fadenkreuz statt Video.** Browserstream schließen, bevor die App das Bild öffnet. Es gibt nur einen Stream. Bei dauerhafter Ersatzgrafik [beide Installationsschritte prüfen](INSTALL.md). Der [direkte Stream](http://192.168.4.1:82/stream) funktioniert nur im Bot-WLAN.
- **Kopf hängt.** USB allein reichte bei uns nicht zum Anheben. Bei Brummen ohne Bewegung sofort ausschalten und Kabelführung sowie Halterung prüfen. Den Kopf nicht von Hand gegen den Servo drücken.

## Mitmachen

Im [Issue](https://github.com/sebastianfurth/awesome-acebott/issues/new) helfen Board-Version, App-Version, Modus, erwartete und beobachtete Reaktion. Bei Spurproblemen bitte die drei Werte auf hell und dunkel ergänzen. Keine Kinderfotos, privaten QR-Codes, Gerätekennungen oder kompletten Sicherungen posten.

Die Originaldateien, KI-Modelle und Fremdbibliotheken verbleiben bei ihren jeweiligen Anbietern. Das Repository enthält die eigenen Ergänzungen und Änderungen am Beispiel. [Quellen und Aufbau](INSTALL.md#quellen).
