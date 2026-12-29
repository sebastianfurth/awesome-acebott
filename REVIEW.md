# Funktionsprüfung für v1.1

Die Prüfung bezieht sich auf den erzeugten ESP32-Sketch, die hier angepasste CanMV-Bibliothek und die Python-Erweiterung auf der SD-Karte. Das interne ACEBOTT-Programm der Kamera, die trainierten Modelle und die iOS-App selbst liegen nicht als Projektquelltext vor. Sie wurden von außen über ihre Schnittstellen geprüft.

| Funktion | Verhalten und Änderung | Grenze der Prüfung |
|---|---|---|
| Start, WLAN, App | Initialisiert Motoren mit Stopp, Kamera mit Sollwert 90°, lokale Dienste auf 80, 81, 82 und 100. Beim Trennen hält der Antrieb an. | Der Winkel wird nicht gemessen. Keine zweite App gleichzeitig verwenden. |
| App-Empfang | Prüft Telegrammlänge, trennt einzelne Lebenszeichen vom Nutzwert 200, verwirft angefangene Pakete nach mehr als 500 ms Pause. Stopp hat Vorrang. | TCP-Eingang am Board geprüft. Bluetooth wird nicht unterstützt. |
| Ausbleibende Daten | Nach dem ersten Lebenszeichen bleibt die Überwachung für die Sitzung aktiv. Auch bei manueller Fahrt ohne bekanntes Lebenszeichen gilt eine Grenze von drei Sekunden ohne gültiges Paket oder Lebenszeichen. | Ein aktives Telefon kann weiter Lebenszeichen senden. Eine unterbrochene Verbindung ist kein Ersatz für die Stopptaste. |
| Manuelles Fahren | Zehn Richtungen und Stopp. Der Reglerbereich 102–104 wird auf 105 angehoben, weil die verwendete Motorbibliothek genau 40 Prozent intern als 0 behandelt. | Alle 256 Reglerwerte rechnerisch geprüft. Der reale Anlaufpunkt hängt von Reibung und Akkus ab. |
| Fernbedienung | GPIO 4, sechs vollständige NEC-Codes. Wiederholung zum Start, Halt nach Signalausfall. Die App sperrt den Empfänger und verwirft alte Impulse. | Impulsfolgen, Wiederholungen, Zeitüberlauf, gekippte Bits, Pufferüberlauf und Übergabe an die App simuliert. Der Handsender ist noch nicht praktisch bestätigt. |
| Klassische Spur | Drei gefilterte ADC-Werte, zwei Lückenzeiten, getrennte Schaltpunkte. Die Kalibrierung läuft nach 90 Sekunden ab, wenn nur der helle Wert vorliegt. | Messreihen und simulierte Kontraste. Keine Garantie für beliebige Druckertinte. |
| Farbmodus 33 und Verfolgung 35 | Prüft Farbe, Größe, Zielwechsel, Bewegung und Abstand anhand der Rahmenhöhe. Bei verlorenem Ziel dürfen kleine Reflexe die ergänzende Kartensuche nicht dauerhaft verdrängen. | Die Höhe ist keine Entfernung in Zentimetern. Die ergänzende Suche erkennt rote und blaue Flächen, kein Grün. |
| Kameraspur 36 | Lenkt anhand der Winkelmeldung. Bei ungültigem Winkel oder 320 ms ohne Daten hält der Bot an. Manueller Servo-Eingriff beendet den Modus. | Kamerawinkel und Schatten beeinflussen die Erkennung. |
| Verkehrszeichen 37 | Zeitsteuerung für Geradeaus, Links, Rechts und Wenden. Verbot sperrt die Fahrt. Bei Spur 2 kann ein Pfeil die nächste markierte Kreuzung bestimmen. | Die Firmware wertet Meldungen aus. Ob ein Pfeil überhaupt erkannt wird, entscheidet die K210. Keine automatische Wegplanung. |
| QR 30 und Barcode 31 | Kurze Inhalte werden angenommen. Auf der Webseite erscheint eine Erkennungsmeldung. Inhalte werden weder als Steuerbefehle noch als Links behandelt. | Testpakete einschließlich kurzer und maximal langer Daten. |
| Ziffer 32, Objekte 34 | Werte und Objektbezeichnungen gehen an die lokale Anzeige. Alte Rechteckpakete werden nicht als Ziffer gelesen. | Keine neuen Modellklassen. |
| Lernen 38, Gesicht 39 | Klassen und Gesichts-IDs werden beschriftet. Unvollständige Gesichtsdaten werden verworfen. | Nur simulierte Pakete. Keine Gesichter erfasst, kein automatisches Training. |
| Servo, RGB und Ton | Schieberwerte werden vor der Ausgabe begrenzt. Die Lichtunterdrückung hat in den betroffenen Modi Vorrang. Der Tonablauf lässt die Hauptschleife weiterlaufen. | Brummen sofort durch Ausschalten beenden. Die K210 kann ihre eigene LED wieder aktivieren. Kein Hörtest oder mechanischer Belastungstest. |
| Kamera und Video | Prüfsumme, Paketgrenzen, Ersatzbild und JPEG-Verkleinerung. Unvollständige KI-Nachrichten werden nach langer Unterbrechung verworfen. Das Kamerabild bleibt lokal. | Bildrate abhängig von Szene und KI-Modus. Nur ein gleichzeitiger Videobetrachter. |
| Webseite und Sprachausgabe | Anzeigen für Sensoren, Fahrzustand und Erkennung. Die Stimme kommt aus dem Browser. Das Kameramenü bleibt in der Herstellersprache. | Sprachunterstützung hängt vom Endgerät ab. |
| USB-Diagnose | Trockentest sperrt den Antrieb bis zum Neustart. Diagnose und Kalibrierung sperren die Handfernbedienung. | Der Antriebsschutz betrifft nicht die Startbewegung des Kameraservos. |

## Für den nächsten Fahrtest

1. Freie Bodenfläche wählen. Prüfen, ob sich der Kamerakopf unter Akkustrom beim Start frei ausrichten kann.
2. App schließen. Eine Pfeiltaste kurz halten, loslassen und den Stillstand abwarten. Dann jede Richtung einzeln testen.
3. App verbinden. Bei stehendem Auto prüfen, dass der Handsender jetzt keine Fahrt startet.
4. Eine einfache Gerade und eine Kurve mit Spur 2 fahren. Bei Problemen erst die drei Sensorwerte vergleichen.
5. Die Pfeilkarte frontal zeigen, wegnehmen und Stopp testen. Beobachten, ob bereits der Rahmen auf der K210 fehlt oder erst die Fahrreaktion.
