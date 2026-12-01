# Filterbank

Breiter Stereo-Filter mit Distortion (macOS Apple Silicon, VST3, Audio Unit, CLAP). Von Dani Koenig.

Signalfluss von links nach rechts: Input mit Drive, Filter 1, Serial/Parallel-Blend, Filter 2, Saturation, Mix und Output.

- Zwei Filter, je von Lowpass ueber Bandpass bis Highpass, mit Resonanz
- Serial/Parallel-Regler und Stereo-Spread (linker und rechter Kanal werden gegeneinander verstimmt)
- Saturation mit vier Typen (Soft, Tube, Fold, Hard)
- LFO mit Host-Tempo-Sync, Envelope Follower, je mit Amount auf beide Filter
- No-Input-Modus: internes Rauschen (Off / Auto / On) plus Feedback vom Ausgang zum Eingang

- ADSR (Trigger: Eingangspegel oder LFO) und Mod-Matrix mit 6 Slots
- 2x Oversampling

**Manual (PDF):** [English](https://github.com/danikoenig/Filterbank/releases/latest/download/Filterbank-Manual-EN.pdf) | [Deutsch](https://github.com/danikoenig/Filterbank/releases/latest/download/Filterbank-Manual-DE.pdf)

Installation: siehe INSTALL.txt. Build: GitHub Actions (siehe .github/workflows/build.yml).

Test des DSP-Kerns: `g++ -std=c++17 -O2 -I Source -o enginetest tests/EngineTest.cpp && ./enginetest`
