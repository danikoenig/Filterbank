try:
    from lib import install_text
except ImportError:
    pass

CONTENT = {
"title": "FILTERBANK", "file": "Filterbank", "repo": "Filterbank",
"accent": "#ff7a2f", "accent2": "#4d8dff",
"en": {
 "subtitle": "Stereo filter with distortion",
 "kind": "Audio effect for macOS (Apple Silicon)  \xb7  VST3, Audio Unit, CLAP and Standalone",
 "by": "by Dani Koenig",
 "intro": ("Filterbank is a wide stereo filter with distortion. The window is laid out like the signal path: audio enters on the left, runs through Input (drive), Filter 1, the Serial/Parallel routing, Filter 2 and Saturation, and leaves on the right. "
           "Two filters that each sweep from lowpass to highpass, a drive stage and four kinds of saturation shape the sound. "
           "Below the signal path sit the modulation sources: an LFO with tempo sync, an envelope follower and an ADSR, plus a six-slot mod matrix. "
           "With no input signal the plugin can make its own noise and feed its output back to the input, for wild, self-playing sounds."),
 "note": "The processing runs at twice the sample rate (2x oversampling) to keep distortion clean. This adds a very small latency that the plugin reports to the DAW.",
 "blocks": [],
 "quick_title": "Quick start",
 "quick": [
   ("1. Insert", "Put Filterbank on a channel, or on a send with MIX at 100 %."),
   ("2. Filter", "Turn FREQ and RES of Filter 1. Set SHAPE to LP, BP or HP."),
   ("3. Add character", "Raise DRIVE at the input or AMOUNT in Saturation."),
   ("4. Move it", "Set the LFO or the envelope follower to a filter (the knobs marked FILTER 1 / FILTER 2)."),
 ],
 "first": "No input signal? Set the input mode to Auto or On, raise NOISE and FEEDBACK, and play with the filter frequencies.",
 "sections": [
  ("#ff7a2f", "INPUT", [
    ("DRIVE", "0 to 36 dB of gain into a soft saturator before the filters. The level is compensated, so driving it adds colour more than volume."),
    ("NOISE", "Level of the internal noise generator."),
    ("FEEDBACK", "Sends the output (after the saturation) back to the input. With high resonance this makes the filters sing and self-oscillate. The loop is limited, so it stays stable."),
    ("No Input menu", "<b>Off</b> (default): no noise. <b>Auto</b>: noise only while the input is silent (like pulling the cable on the hardware). <b>On</b>: noise is always added."),
  ]),
  ("#4d8dff", "FILTER 1 AND FILTER 2", [
    ("FREQ", "Cutoff or centre frequency, 20 Hz to 20 kHz."),
    ("RES", "Resonance. Near 100 % the filter rings and can self-oscillate."),
    ("SHAPE", "Sweeps from lowpass (LP) through bandpass (BP) to highpass (HP)."),
  ]),
  ("#3ddc84", "ROUTING, SATURATION, OUTPUT", [
    ("SER / PAR", "Serial: Filter 1 feeds Filter 2. Parallel: both filters hear the input and are mixed. In between you get a blend."),
    ("SPREAD", "Detunes left and right in opposite directions (up to plus or minus 2 octaves in total). With 0 both channels are the same."),
    ("Saturation type", "<b>Soft</b> (tanh), <b>Tube</b> (asymmetric, adds even harmonics), <b>Fold</b> (wavefolder), <b>Hard</b> (clipper)."),
    ("AMOUNT", "How much saturation, from clean to hard driven. The level is compensated."),
    ("MIX", "Dry/wet. Use 100 % on a send, less on an insert."),
    ("OUTPUT", "Output level, minus 24 to plus 12 dB."),
  ]),
  ("#e0a800", "MODULATION", [
    ("LFO", "Sine, Triangle, Saw, Square or Sample &amp; Hold. RATE in Hz, or SYNC to the host tempo with a note value (1/1 to 1/8 dotted and triplets). The two amount knobs send it to Filter 1 and Filter 2 (plus or minus 4 octaves)."),
    ("Envelope follower", "Follows the input level. ATTACK and RELEASE set how fast it reacts. The amount knobs send it to the filters, positive or negative."),
    ("ADSR", "Triggered when the input level goes above THRESHOLD (Trigger: Input) or on the positive half of the LFO (Trigger: LFO). Attack, Decay, Sustain, Release and amounts to the two filters."),
    ("Meters", "The thin bars at the right edge of each card show the live value of the LFO, the envelope and the ADSR."),
  ]),
  ("#c77dff", "MOD MATRIX", [
    ("6 slots", "Each slot has a source (LFO, Envelope, ADSR), a destination and an amount (plus or minus 100 %). Slots add up with the amounts above."),
    ("Destinations", "F1 Freq, F2 Freq, F1 Res, F2 Res, F1 Shape, F2 Shape, Drive, Saturation, Route, Spread, Output and Mix."),
    ("Range", "Frequency: 4 octaves. Drive: 18 dB. Spread: 2 octaves. Output: 12 dB. All others cover their full range."),
  ]),
 ],
 "extras": [],
 "recipes": [
   ("Dub echo wash", "Put it after a delay. Filter 1 BP, RES 60 %, LFO slow (1/2 sync) to Filter 1 at 30 %. MIX 50 %."),
   ("Talking bass", "Parallel routing, Filter 1 LP and Filter 2 BP, ADSR (Trigger: Input) to both filters."),
   ("Drum smash", "On a send: DRIVE 24 dB, Saturation Fold at 40 %, Filter 1 HP. Blend under the dry drums."),
   ("Self-playing noise", "No input. Mode On, NOISE 60 %, FEEDBACK 70 %, RES 90 % on both filters, LFO S&amp;H to Filter 1 and 2. Record the result and sample it."),
 ],
 "tips": [
   "Init is neutral: Filter 1 is a fully open lowpass (20 kHz), Filter 2 a fully open highpass (20 Hz), Drive 0 dB, Saturation 0, No Input off. The plugin passes the signal unchanged until you turn something. Start by raising DRIVE or lowering FREQ.",
   "All settings can be automated.",
   "On very high RES and FEEDBACK the sound gets loud. Check OUTPUT first.",
   "Double-click a knob to reset it to the default.",
   "Drag the corner to make the window bigger. It cannot get smaller than the start size, and everything grows with it, so the knobs stay easy to hit.",
 ],
 "install": install_text("en", "Filterbank", "Filterbank", "Filterbank"),
},
"de": {
 "subtitle": "Stereo-Filter mit Distortion",
 "kind": "Audio-Effekt für macOS (Apple Silicon)  \xb7  VST3, Audio Unit, CLAP und Standalone",
 "by": "von Dani Koenig",
 "intro": ("Filterbank ist ein breiter Stereo-Filter mit Distortion. Das Fenster ist wie der Signalweg aufgebaut: Das Audio kommt links rein, läuft durch Input (Drive), Filter 1, das Serial/Parallel-Routing, Filter 2 und Saturation und geht rechts raus. "
           "Zwei Filter, die je von Lowpass bis Highpass fahren, eine Drive-Stufe und vier Arten von Sättigung formen den Klang. "
           "Unter dem Signalweg liegen die Modulationsquellen: ein LFO mit Tempo-Sync, ein Envelope Follower und ein ADSR, dazu eine Mod-Matrix mit sechs Slots. "
           "Ohne Eingangssignal kann das Plugin eigenes Rauschen erzeugen und seinen Ausgang zurück an den Eingang schicken, für wilde, selbstspielende Sounds."),
 "note": "Die Verarbeitung läuft mit doppelter Abtastrate (2x Oversampling), damit die Distortion sauber bleibt. Das ergibt eine sehr kleine Latenz, die das Plugin der DAW meldet.",
 "blocks": [],
 "quick_title": "Schnellstart",
 "quick": [
   ("1. Einfügen", "Filterbank in einen Kanal legen, oder auf einen Send mit MIX auf 100 %."),
   ("2. Filtern", "FREQ und RES von Filter 1 drehen. SHAPE auf LP, BP oder HP stellen."),
   ("3. Charakter", "DRIVE am Input oder AMOUNT in der Saturation erhöhen."),
   ("4. Bewegen", "LFO oder Envelope Follower auf einen Filter schicken (die Knöpfe mit FILTER 1 / FILTER 2)."),
 ],
 "first": "Kein Eingangssignal? Den Input-Modus auf Auto oder On stellen, NOISE und FEEDBACK hochdrehen und die Filterfrequenzen bewegen.",
 "sections": [
  ("#ff7a2f", "INPUT", [
    ("DRIVE", "0 bis 36 dB Verstärkung in einen weichen Sättiger vor den Filtern. Der Pegel wird ausgeglichen, mehr Drive bringt also eher Farbe als Lautstärke."),
    ("NOISE", "Pegel des internen Rauschgenerators."),
    ("FEEDBACK", "Schickt den Ausgang (nach der Saturation) zurück an den Eingang. Bei hoher Resonanz fangen die Filter an zu singen und zu schwingen. Die Schleife ist begrenzt und bleibt stabil."),
    ("Menü No Input", "<b>Off</b> (Standard): kein Rauschen. <b>Auto</b>: Rauschen nur, solange der Eingang still ist (wie das Kabel ziehen bei der Hardware). <b>On</b>: Rauschen immer dazu."),
  ]),
  ("#4d8dff", "FILTER 1 UND FILTER 2", [
    ("FREQ", "Eck- oder Mittenfrequenz, 20 Hz bis 20 kHz."),
    ("RES", "Resonanz. Nahe 100 % klingelt der Filter und kann selbst schwingen."),
    ("SHAPE", "Fährt von Lowpass (LP) über Bandpass (BP) bis Highpass (HP)."),
  ]),
  ("#3ddc84", "ROUTING, SATURATION, OUTPUT", [
    ("SER / PAR", "Serial: Filter 1 speist Filter 2. Parallel: beide Filter hören den Eingang und werden gemischt. Dazwischen gibt es eine Überblendung."),
    ("SPREAD", "Verstimmt links und rechts in entgegengesetzte Richtungen (insgesamt bis plus/minus 2 Oktaven). Bei 0 sind beide Kanäle gleich."),
    ("Saturation-Typ", "<b>Soft</b> (tanh), <b>Tube</b> (asymmetrisch, bringt geradzahlige Obertöne), <b>Fold</b> (Wavefolder), <b>Hard</b> (Clipper)."),
    ("AMOUNT", "Wie viel Sättigung, von sauber bis hart gefahren. Der Pegel wird ausgeglichen."),
    ("MIX", "Dry/Wet. Auf einem Send 100 %, im Insert weniger."),
    ("OUTPUT", "Ausgangspegel, minus 24 bis plus 12 dB."),
  ]),
  ("#e0a800", "MODULATION", [
    ("LFO", "Sine, Triangle, Saw, Square oder Sample &amp; Hold. RATE in Hz, oder SYNC zum Host-Tempo mit Notenwert (1/1 bis 1/8 punktiert und Triolen). Die zwei Amount-Knöpfe schicken ihn an Filter 1 und Filter 2 (plus/minus 4 Oktaven)."),
    ("Envelope Follower", "Folgt dem Eingangspegel. ATTACK und RELEASE bestimmen, wie schnell er reagiert. Die Amount-Knöpfe schicken ihn an die Filter, positiv oder negativ."),
    ("ADSR", "Wird ausgelöst, wenn der Eingangspegel über THRESHOLD geht (Trigger: Input) oder in der positiven Hälfte des LFO (Trigger: LFO). Attack, Decay, Sustain, Release und Amounts zu den zwei Filtern."),
    ("Anzeigen", "Die feinen Balken am rechten Rand jeder Karte zeigen den aktuellen Wert von LFO, Envelope und ADSR."),
  ]),
  ("#c77dff", "MOD-MATRIX", [
    ("6 Slots", "Jeder Slot hat eine Quelle (LFO, Envelope, ADSR), ein Ziel und einen Amount (plus/minus 100 %). Die Slots addieren sich zu den Amounts oben."),
    ("Ziele", "F1 Freq, F2 Freq, F1 Res, F2 Res, F1 Shape, F2 Shape, Drive, Saturation, Route, Spread, Output und Mix."),
    ("Bereich", "Frequenz: 4 Oktaven. Drive: 18 dB. Spread: 2 Oktaven. Output: 12 dB. Alle anderen decken ihren ganzen Bereich ab."),
  ]),
 ],
 "extras": [],
 "recipes": [
   ("Dub-Echo-Wash", "Nach einem Delay einsetzen. Filter 1 BP, RES 60 %, LFO langsam (1/2 Sync) auf Filter 1 mit 30 %. MIX 50 %."),
   ("Sprechender Bass", "Parallel-Routing, Filter 1 LP und Filter 2 BP, ADSR (Trigger: Input) auf beide Filter."),
   ("Drum-Smash", "Auf einem Send: DRIVE 24 dB, Saturation Fold mit 40 %, Filter 1 HP. Unter die trockenen Drums mischen."),
   ("Selbstspielendes Rauschen", "Kein Input. Modus On, NOISE 60 %, FEEDBACK 70 %, RES 90 % bei beiden Filtern, LFO S&amp;H auf Filter 1 und 2. Das Ergebnis aufnehmen und sampeln."),
 ],
 "tips": [
   "Init ist neutral: Filter 1 ist ein ganz offener Lowpass (20 kHz), Filter 2 ein ganz offener Highpass (20 Hz), Drive 0 dB, Saturation 0, No Input aus. Das Plugin lässt das Signal unverändert durch, bis du etwas drehst. Fang mit DRIVE hoch oder FREQ runter an.",
   "Alle Einstellungen lassen sich automatisieren.",
   "Bei sehr hoher RES und hohem FEEDBACK wird der Sound laut. Zuerst OUTPUT prüfen.",
   "Doppelklick auf einen Knopf setzt ihn auf den Standardwert zurück.",
   "Zieh an der Ecke, um das Fenster zu vergrössern. Es wird nie kleiner als die Startgrösse, und alles wächst mit, so bleiben die Knöpfe gut greifbar.",
 ],
 "install": install_text("de", "Filterbank", "Filterbank", "Filterbank"),
},
}
