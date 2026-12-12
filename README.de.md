# 3D-Druckmonitor

Die 1×1-Kachel zeigt Druckstatus, Prozentwert und Fortschrittsbalken. Mit mehr Platz kommen geschätzte Restzeit, Druckdatei, Schicht und Temperaturen hinzu. Die Ganzseitenansicht bietet Platz für das Bett, vier Druckköpfe und den Bauraum.

## Einrichtung

1. Den Drucker in Home Assistant einrichten und prüfen, ob Status und Fortschritt Werte liefern. Für Creator 5 und Creator 5 Pro die [FlashForge Creator 5 Integration](https://github.com/Jabbada-x/ha-flashforge-creator5) verwenden.
2. In Tessera unter **Plugins** den **3D-Druckmonitor** auswählen, zum Display hinzufügen und den Firmware-Bau sowie die Installation abwarten.
3. Im Layout die Kachel **3D-Drucker** hinzufügen und die Sensoren für **Druckstatus** und **Druckfortschritt** auswählen.
4. Die Kachel bei Bedarf vergrößern und weitere Sensoren zuweisen. Beim Creator 5 stehen Druckdatei, Restzeit, Bett und vier Druckköpfe zur Auswahl. Beim Pro kommt der Bauraum hinzu. Felder ohne passenden Sensor können leer bleiben.
5. Für einen weiteren Drucker eine zweite Kachel mit dessen eigenen Sensoren anlegen.

## Installation über GitHub oder einen lokalen Ordner

Unter **Plugins** lässt sich das [GitHub-Repository](https://github.com/Jabbada-x/tessera-printer-monitor) auch per Link hinzufügen. Für eine lokale Installation diesen Ordner unter `tessera-plugins/printer_monitor/` im Home-Assistant-Konfigurationsordner ablegen und in Tessera auswählen.

## Kameravorschau

In den Tessera-Plugin-Details **Branch testen** auswählen und `camera-preview` eintragen. Nach dem Firmware-Bau in **Layout** die Druckerkachel öffnen und unter **Entität** die Druckerkamera auswählen. Die FlashForge-Integration stellt sie in [v0.1.4](https://github.com/Jabbada-x/ha-flashforge-creator5/releases/tag/v0.1.4) als **Druckerkamera** bzw. **Printer Camera** bereit. Layout speichern und auf die Kachel tippen, um ein Standbild zu öffnen. Mit Zurück schließt sich die Karte. Erneutes Öffnen fragt ein neues Bild an. Die Kamerazuordnung ist optional.

## Andere Drucker

OctoPrint liefert beispielsweise Druckerstatus, Fortschritt, Dateiname sowie aktuelle Bett- und Düsentemperaturen. Für die Restzeit lässt sich aus dem geschätzten Endzeitpunkt per Home-Assistant-Template ein Dauer-Sensor ableiten. [OctoPrint-Integration](https://www.home-assistant.io/integrations/octoprint/#sensor)

| Messwert | Erwarteter Home-Assistant-Sensor |
| --- | --- |
| Status | Text. Bekannte Zustände werden übersetzt, weitere erscheinen im Original. |
| Fortschritt | Zahlenwert von 0 bis 100 mit `%` oder ohne Einheit. Quellen von 0 bis 1 per Template-Sensor auf Prozent umrechnen. |
| Restzeit | Zahlenwert in `s`, `min` oder `h`. |
| Datei | Datei- oder Auftragsname als Text. |
| Temperaturen | Zahlenwerte in °C, °F oder K. Die kleinen Balken haben eine gemeinsame Skala von 0 bis 300 °C. |
| Schicht | Optionale Zahlensensoren für aktuelle Schicht und Gesamtzahl. |

Fehlt der Fortschritt, zeigt die Kachel einen Strich und einen leeren Balken. Die Restzeit folgt der zuletzt gemeldeten Schätzung. Tessera liefert jeder Kachel die ausgewählten Sensorwerte. Die Drucker-Zugangsdaten bleiben in der Home-Assistant-Integration.

Version 0.1.2 wurde erfolgreich auf Tessera-Displays mit 4, 7 und 10 Zoll getestet.

[Validierung und Store-Veröffentlichung](VALIDATION.md)
