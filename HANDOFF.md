# MOLLOCH - Stand 28.12.2026

Ambient-E-Gitarre in C-Standard mit leichtem Drive, Look Film noir. Huelle, Klang und Oberflaeche sind zusammen; Look und Klang (clean) abgenommen. Zweig `plugin`, PR mit `test` + `hold`: Windows-Testversion zum Anhoeren.

## Offen
- Sein Urteil zur Testversion: DRIVE, die drei SIGNATURE-Klaenge, Lautstaerken, Muster.
- Unabhaengiger Pruefer lief am 28.12.: Funde behoben (Mitte klang wie der Steg, DRIVE-Text, Flageolett/Tremolo in der Host-Liste, Platz der Knoepfe). Vor dem Release: Zeichenzeit unter Windows, Markenregister zum Namen, Homepage-Karte, Manual, Discord (Sammeltext), Tempo seines Presets.
- Idee von ihm gut gefunden, noch nicht da: Frost, der mit HALL ueber die Gitarre waechst.

## Entscheidungen
- Name MOLLOCH (Moll + Moloch). NACHTSCHICHT verworfen: es gibt schon ein VST3/AU mit dem Namen.
- Stimmung C F A# D# G C = MIDI 36 41 46 51 55 60, 22 Buende. Kein Drop C, keine Powerchords, keine Flageoletts, kein Tremolo-Picking. Wichtig: Slides, Palm Mutes, Akkorde.
- Umschalttasten C0 bis B0 (24-35), D0/D#0 = Hals/Steg; Muster auf G-1 bis A#-1 (19-22); LOW KEYS schaltet alle ab.
- Hals fuer einzelne Toene, Steg fuer Akkorde und tiefe Toene; beide echt aufgenommen; Mitte aus dem Steg gerechnet (`MIDDLE` in voice.h), die Zwischenstellungen aus dem naeheren.
- Tremolo wie das Stereo-Vibrato in NACHTEULE, ab Werk nur auf dem Mod-Rad (DEPTH 0), hinter dem Amp, vor Delay und Hall. Aftertouch = Fingervibrato.
- Nichts wandert von selbst zwischen links und rechts (der Hall haelt beide Seiten gleich laut).
- DRIVE in der Mitte = seine eigene Einstellung (an seinen Aufnahmen mit Drive eingemessen, im Mittel 1 bis 2 dB je Terz daneben), links cleaner, rechts dreckiger.
- Fremde Dateien (Amps, Boxen, Klaenge) gehoeren nie ins Repo. In oeffentlichen Texten steht nichts zum Aufnahmeweg, und es wird kein bestimmter Amp behauptet.
- Farben: Raum schwarz-weiss, einzige Leuchtfarbe Glut, nur die Gitarre behaelt ihre Farben (Charcoal Frost, Schlagbrett leicht creme).

## Karte
- `dsp/`: `voice.h` Saiten, `band.h` Spielhand und Tasten, `board.h` Drive (`Front`), Amp, Tremolo (`Sway`), Delay und Hall (`Behind`), `patterns.h`. Wer `Amp::box` oder `hp` aendert, muss `AMP` in `tools/sound/bank.py` mit aendern (INIT klingt sonst nicht mehr wie die Aufnahme).
- `src/`: `PluginProcessor` (Parameter in DEF, Klaenge in presets), `PluginEditor` (alles in ml_ui; Glut der Regler: `Control::ember`), `Places.h` schreibt `assets.py`.
- `tools/sound/bank.py ORDNER` baut `res/tones/` (1 bis 2 Minuten; Rohaufnahmen auf seinem Desktop, MOLLOCH REC/CLEAN und DRIVE, nie ins Repo).
- `tools/design/`: Push auf `art/...` rechnet die Teile aus `now.txt` auf GitHub (`jobs.txt`: a dunkel, b hell, s Schalter, m/g Masken), dann `join.py`, `assets.py DIR res/gui`.

## Test
- `cmake -B build-t -G Ninja -DCMAKE_BUILD_TYPE=Release -DML_TOOLS=ON -DML_FORMATS=VST3`, Ziel `ml_test`, `xvfb-run ml_test shots` (Klang, Tasten, Bilder). `tools/engine_test.cpp BANK.bin STROKES.s16` nur die Engine.
- Stand: alles gruen. In einer echten DAW noch nicht geprueft.
