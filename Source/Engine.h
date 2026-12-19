#pragma once
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdint>

// DSP-Kern ohne JUCE-Abhaengigkeit (testbar). Signalfluss wie die Oberflaeche, von links nach rechts:
// Input-Drive -> Filter 1 -> (seriell / parallel) -> Filter 2 -> Saturation -> Mix / Output
namespace fb
{
    struct Params
    {
        float driveDb = 0.0f;                 // Input-Drive, 0..36 dB
        float f1 = 800.0f, r1 = 0.3f, s1 = 0.0f;   // Frequenz Hz, Resonanz 0..1, Form 0 = LP, 0.5 = BP, 1 = HP
        float f2 = 2000.0f, r2 = 0.3f, s2 = 0.0f;
        float route = 0.0f;                   // 0 = seriell, 1 = parallel
        float spreadOct = 0.0f;               // Stereo-Spreizung der Filterfrequenzen in Oktaven (L tiefer, R hoeher)
        int   satType = 0;                    // 0 Soft, 1 Tube, 2 Fold, 3 Hard
        float satAmt = 0.0f;                  // 0..1
        float outDb = 0.0f;
        float mix = 1.0f;
        float noise = 0.0f;                   // Pegel des internen Rauschens (0..1), schon mit Auto-Erkennung verrechnet
        float feedback = 0.0f;                // Rueckkopplung vom Ausgang der Filter/Saturation zum Eingang, 0..1
        // Modulation der Filterfrequenzen (-1..1, 1 = 4 Oktaven), vom Prozessor aus LFO, Envelope, ADSR und Matrix summiert
        float mod1 = 0.0f, mod2 = 0.0f;
    };

    // TPT-Zustandsvariablenfilter (Zavalishin) mit weicher Saettigung im Band-Zustand
    struct SVF
    {
        float ic1 = 0.0f, ic2 = 0.0f;
        void reset() { ic1 = ic2 = 0.0f; }

        static float softClip (float x) { return x / std::sqrt (1.0f + 0.1f * x * x); }

        // shape: 0 = LP, 0.5 = BP, 1 = HP (Ueberblendung)
        inline float process (float x, float g, float k, float shape)
        {
            const float a1 = 1.0f / (1.0f + g * (g + k));
            const float a2 = g * a1;
            const float a3 = g * a2;
            const float v3 = x - ic2;
            float v1 = a1 * ic1 + a2 * v3;
            const float v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * softClip (v1) - ic1;
            ic2 = 2.0f * v2 - ic2;
            const float lp = v2, bp = v1 * k, hp = x - k * v1 - v2;
            const float wl = std::max (0.0f, 1.0f - 2.0f * shape);
            const float wh = std::max (0.0f, 2.0f * shape - 1.0f);
            const float wb = 1.0f - wl - wh;
            return wl * lp + wb * bp + wh * hp;
        }
    };

    inline float saturate (int type, float x)
    {
        switch (type)
        {
            case 1:  return std::tanh (x + 0.25f) - std::tanh (0.25f);           // Tube: asymmetrisch
            case 2:  return std::sin (x * 1.5708f);                        // Fold
            case 3:  return std::max (-1.0f, std::min (1.0f, x));                 // Hard
            default: return std::tanh (x);                                        // Soft
        }
    }

    class Engine
    {
    public:
        void prepare (double sampleRate)
        {
            sr = (float) sampleRate;
            ch[0].rng = 22222u; ch[1].rng = 987654321u;
            reset();
        }
        void reset()
        {
            for (auto& c : ch) { c.a.reset(); c.b.reset(); c.b2.reset(); c.dc = 0.0f; c.fb = 0.0f; }
        }

        // Verarbeitet einen Block (1 oder 2 Kanaele), in-place
        void process (float* const* data, int numCh, int n, const Params& p)
        {
            const float drive = std::pow (10.0f, p.driveDb / 20.0f);
            const float driveComp = 1.0f / (1.0f + (drive - 1.0f) * 0.2f);
            const float out = std::pow (10.0f, p.outDb / 20.0f);
            const float satGain = 1.0f + p.satAmt * 14.0f;
            const float satComp = 1.0f / (1.0f + (satGain - 1.0f) * 0.12f);
            const float k1 = 2.0f * (1.0f - 0.995f * p.r1), k2 = 2.0f * (1.0f - 0.995f * p.r2);

            for (int c = 0; c < numCh; ++c)
            {
                auto& st = ch[(size_t) c];
                const float side = numCh > 1 ? (c == 0 ? -0.5f : 0.5f) : 0.0f;
                const float oct1 = side * p.spreadOct + 4.0f * p.mod1;
                const float oct2 = side * p.spreadOct + 4.0f * p.mod2;
                const float g1 = coeff (p.f1 * std::exp2 (oct1));
                const float g2 = coeff (p.f2 * std::exp2 (oct2));

                float* x = data[c];
                for (int i = 0; i < n; ++i)
                {
                    float dry = x[i];
                    if (! std::isfinite (dry)) dry = 0.0f;   // NaN/Inf wuerde Filter und Rueckkopplung dauerhaft vergiften
                    const float dAmt = std::min (1.0f, p.driveDb / 6.0f);          // bei 0 dB Drive voellig sauber, ab 6 dB voll gesaettigt
                    float s = (1.0f - dAmt) * dry + dAmt * std::tanh (dry * drive) * driveComp;
                    s += p.noise * 0.5f * st.white();                       // internes Rauschen (Sherman ohne Input)
                    s += p.feedback * 1.1f * std::tanh (st.fb);              // Rueckkopplung, begrenzt

                    const float y1 = st.a.process (s, g1, k1, p.s1);
                    const float ySer = st.b.process (y1, g2, k2, p.s2);
                    const float yPar2 = st.b2.process (s, g2, k2, p.s2);
                    float y = (1.0f - p.route) * ySer + p.route * 0.5f * (y1 + yPar2);

                    if (p.satAmt > 0.0001f)
                    {
                        const float sat = saturate (p.satType, y * satGain) * satComp;
                        y = y + p.satAmt * (sat - y);
                    }

                    // DC entfernen (Tube-Asymmetrie, hohe Resonanz)
                    st.dc += 0.0005f * (y - st.dc);
                    y -= st.dc;
                    st.fb = y;

                    x[i] = (dry * (1.0f - p.mix) + y * p.mix) * out;
                }
            }
        }

    private:
        struct Chan { SVF a, b, b2; float dc = 0.0f, fb = 0.0f; uint32_t rng = 22222u;
            float white() { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return (float) (int32_t) rng * 4.6566129e-10f; } };
        std::array<Chan, 2> ch {};
        float sr = 44100.0f;

        float coeff (float f) const
        {
            f = std::max (15.0f, std::min (f, 0.45f * sr));
            return std::tan (3.14159265f * f / sr);
        }
    };
}
