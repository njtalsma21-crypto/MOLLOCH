# MOLLOCH - Stand 28.12.2026

Ambient-E-Gitarre in C-Standard mit leichtem Drive. Technik von LUFTGITARRE (dort HANDOFF.md lesen). Auf `main` liegen Ablaeufe, Lizenz, Notizen; die Klangmaschine liegt auf dem Zweig `engine` (noch kein PR: ohne CMakeLists.txt wird der Build rot). Es fehlen: Aufnahmen, Huelle (JUCE); die Oberflaeche ist gerendert, aber noch nicht im Plugin.

## Offen
- Markenregister zum Namen nicht geprueft.
- Von ihm fehlen: Tempo (BPM) im GP-180-Preset, Wert im Block Volume, vier Nahfotos (Schlagbrett, Bruecke, Knoepfe + Schalter, Hals am 12. Bund).

## Entscheidungen
- Name MOLLOCH (Moll + Moloch), gewaehlt am 28.12.2026. NACHTSCHICHT verworfen: es gibt schon ein VST3/AU mit dem Namen. Websuche zu MOLLOCH und Moloch: kein Plugin, Amp oder Pedal gefunden.
- Klangziel: Ambient, duester, melancholisch; leichter Drive, kein Fuzz.
- Stimmung C F A# D# G C = MIDI 36 41 46 51 55 60, 22 Buende (am Foto gezaehlt). Kein Drop C, keine Powerchords, keine Flageoletts, kein Tremolo-Picking.
- Umschalttasten: genau die Oktave unter dem tiefen C (MIDI 24-35), an denselben Stellen wie bei LUFTGITARRE; auf D0/D#0 (dort Flageolett und Tremolo-Picking) liegen jetzt Hals und Steg. Nur die vier Muster-Tasten lagen auf dem tiefen C, sie sind auf 19-22.
- Hals und Steg gleich wichtig, beide echt aufgenommen: Hals fuer einzelne Toene, Steg fuer Akkorde und tiefe einzelne Toene (Kernsound). Mitte berechnen. Umschalten per Schalter und Taste; AUTO (einzeln = Hals, Akkord = Steg) als Option, erst testen.
- Wichtig sind ihm: Slides, Palm Mutes, Akkorde. Akkorde entstehen aus einzelnen Saiten.
- Tremolo wie das Stereo-Vibrato in NACHTEULE (`src/Preamp.h`: RATE 0.1-20 Hz, DEPTH, WAVE), ab Werk auf dem Mod-Rad (Tiefe). DEPTH startet auf 0. Sitz: nach dem Amp, vor Delay und Hall. Schalter STEREO/MONO, ab Werk STEREO. Finger-Vibrato auf eigenen Regler, Aftertouch, MPE.
- Sonst gilt die Regel aus LUFTGITARRE: nichts wandert von selbst zwischen links und rechts.

## Klangvorbild: Preset auf dem Valeton GP-180
- Gate: Threshold 30 (entfaellt). Green OD (Bauart TS-808): Gain 40, Tone 70, Volume 50.
- Amp (NAM, britischer 30-Watt-Amp von 1964 mit Top Boost, kurz vor der Zerre): Gain 40, Vol 50, Bass 29, Middle 40, Treble 36, Presence 25. Original stand auf Volume 2, Treble 7.5, Bass 8.7, Cut 8; Box 2x12 Alnico; zwei Baendchen- und ein Kondensatormikrofon.
- Delay (Rack der 80er, leicht reduzierte Aufloesung): Mix 20, 1/2T mit Sync, Feedback 50, Mod 63, Tone 13. Plate: Mix 25, Decay 40, High Damp 77.
- Die NAM-Datei gehoert AmalgamAudio (TONE3000): nie ins Repo oder ins Plugin. Eigenen Amp bauen; Ladeplatz fuer eigene NAM-Dateien als spaetere Idee.

## Aufnahmen (trocken, Mono, 48 kHz, 24 Bit, Spitzen um -10 dB; Desktop, Ordner CSTD)
- Je Saite eine Datei: tiefes C, F, A#, D#, G, hohes C. Buende 0 2 4 6 8 10 12, bei G und hohes C auch 15.
- STEG und HALS: 2x hart, 1x leise, je 15 s. MUTES FEST (Steg): 3x ab hart, 3x auf hart, 2x ab leise. SLIDES (Steg): 5-7, 7-5, 5-9, 9-5, 5-12, 12-5, je 2x.
- CHORDS: "alle chords" (jeder Akkord: ganz langsam, ab, auf; er kennt keine Namen, Toene auslesen) und "frei". NOISE: 10 s Steg, 10 s Hals.
- GP180: preset voll (Steg, dann Hals), ohne raum, nur hall, nur delay; moeglichst trocken parallel.
- `bank.py` aus LUFTGITARRE erwartet andere Saiten und Buende (0 3 7 12): anpassen.

## Oberflaeche (Zweig art/panel, baut auf engine auf; Bild: docs/panel.jpg dort, am 28.12.2026 gezeigt, Abnahme offen)
- Film noir: Licht durch Jalousie und nasses Fenster faellt auf seine Gitarre (Charcoal Frost, cremefarbenes Schlagbrett, Ahornhals mit schwarzen Punkten, Chrom; keine Kopfplatte, kein Markenname). Der Raum ist schwarz-weiss, einzige Leuchtfarbe Glut (rot-orange); nur die Gitarre behaelt ihre Farben (sein Wunsch), am Foto gemessen (sRGB, im Licht): Lack 88 96 99, Schlagbrett 234 229 216 (leicht creme), Kappen 241 235 227, Ahorn 230 190 157. VOLUME golden beschriftet.
- Name aus Stahl an der Wand, die beiden O sind Roehren mit Schlitz (Augen): im Plugin sollen sie mit dem Spiel heller werden. Filmstreifen: 5 Bilder = Patterns, 32 Loecher oben = Steps. Zwoelf Bakelit-Tasten C0 bis B0. Regler mit Heizspirale als Skala.
- 16 Regler: FRET NOISE VIBRATO | HUMAN SWING | RATE DEPTH WAVE (dazu SYNC, MONO) || DRIVE BASS MIDDLE TREBLE | REPEATS LEVEL (dazu Notenwert) | DECAY LEVEL. An der Gitarre VOLUME, TONE, MUTE und der Tonabnehmer-Schalter. Muster-Namen (LAST TRAIN, DEAD END, NO ALIBI, COLD COFFEE) sind Vorschlaege. SQUEEZE und CHORUS der LUFTGITARRE sind weggelassen.
- Technik: `tools/design/scene.py` (Blender), `maps.py` (Gemaltes), Push auf `art/...` rechnet die Teile aus `now.txt` auf GitHub (Ergebnisse 5 Tage da); dann `join.py DIR dark.exr a`, `join.py DIR lit.exr b`, `mask_m00.exr` als `mask.exr`, `gtr_g00.exr` als `gtr.exr`, `sel0..4.exr`, `smoke.py DIR/smoke.npy`, `assets.py DIR res/gui`; `mock.py DIR OUT 2` malt ein Bild, wie das Plugin aussehen soll. `Places.h` schreibt assets.py noch nicht.

## Klangmaschine (Zweig engine)
- `dsp/` aus LUFTGITARRE, Namensraum `ml`. Neu: Stimmung, `Sway` in `board.h` (Tremolo), `Voice::pick` (jede Saite behaelt den Tonabnehmer, mit dem sie angeschlagen wurde: Umschalten knackt nie).
- Test ohne JUCE: `tools/engine_test.cpp`, `engine_test BANK.bin STROKES.s16`; als Platzhalter dienen Bank und Toene der LUFTGITARRE (`ffmpeg -i strokes.ogg -f s16le -ac 1 -ar 48000`).
- Noch alt: Amp und Box (`board.h`) schneiden unter 72 Hz ab, das tiefe C hat 65 Hz. Tonabnehmer-Umrechnung geht noch vom mittleren aus. Beides mit den Aufnahmen neu.
- Start-Tonabnehmer: Steg (vorlaeufig).

## Naechster Schritt
1. Seine Antwort zum Bild abwarten, Aenderungen einbauen. 2. Huelle (JUCE) nach LUFTGITARRE: `CMakeLists.txt`, `src/`, Parameter wie oben, `swtd-card.json`, Icon. 3. Testaufnahmen pruefen (tiefes C aus STEG, HALS, MUTES FEST, dazu NOISE), dann `bank.py`, Amp, Box.
