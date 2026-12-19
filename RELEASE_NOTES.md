# Filterbank v1.1.2

- **Output safety:** nothing leaves the plug-in above 0 dBFS any more. Below -1 dBFS the signal is untouched (bit-identical); above that it is pushed softly toward 0 dBFS, with no latency. Protects ears and speakers when resonance, drive or feedback run away

---

Vorher (v1.1.1):

- **Fix:** NaN or Inf at the input no longer poisons the plug-in permanently (it was silent until a restart or Erase). Such samples are now treated as silence
- **Fix:** no memory allocation in the audio thread any more (could cause rare dropouts at small buffer sizes)

---

Vorher (v1.1.0):

Fenster laesst sich jetzt vergroessern (Ecke ziehen), nie unter die Startgroesse. Alles waechst proportional mit, die Grösse wird im Projekt gespeichert.

# Filterbank v1.0.1

Neutraler Init-Zustand: beide Filter ganz offen (Filter 1 Lowpass 20 kHz, Filter 2 Highpass 20 Hz), Drive 0 dB laesst das Signal unveraendert durch, No Input steht auf Off. Die Filter bleiben bei niedrigen Pegeln sauber (sanftere Saettigung im Filterkern).

Breiter Stereo-Filter mit Distortion. Signalfluss von links nach rechts: Input (Drive, Noise, Feedback), Filter 1, Serial/Parallel, Filter 2, Saturation, Output.

- Zwei Filter (LP bis HP, Resonanz), Serial/Parallel-Blend, Stereo-Spread
- Saturation: Soft, Tube, Fold, Hard (2x Oversampling)
- No-Input-Modus (Off / Auto / On): internes Rauschen und Feedback
- LFO mit Tempo-Sync, Envelope Follower, ADSR
- Mod-Matrix mit 6 Slots (Frequenz, Resonanz, Shape, Drive, Saturation, Route, Spread, Output, Mix)
- Manuals auf Deutsch und Englisch (PDF)

Installation: Filterbank-Installer.pkg laden (siehe INSTALL.txt). Apple Silicon, macOS 11 oder neuer.
