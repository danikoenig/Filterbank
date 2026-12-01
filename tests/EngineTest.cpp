// Test des DSP-Kerns ohne JUCE:  g++ -std=c++17 -O2 -I Source -o enginetest tests/EngineTest.cpp && ./enginetest
#include "Engine.h"
#include <cstdio>
#include <vector>

static float rmsOf (const std::vector<float>& v, size_t from)
{
    double s = 0; for (size_t i = from; i < v.size(); ++i) s += (double) v[i] * v[i];
    return (float) std::sqrt (s / (double) (v.size() - from));
}

int main()
{
    const double sr = 48000.0; const int n = 48000; int fails = 0;
    auto run = [&] (fb::Params p, float freq)
    {
        fb::Engine e; e.prepare (sr);
        std::vector<float> x ((size_t) n);
        for (int i = 0; i < n; ++i) x[(size_t) i] = 0.25f * std::sin (6.2831853f * freq * (float) i / (float) sr);
        float* d[1] = { x.data() };
        e.process (d, 1, n, p);
        return rmsOf (x, 12000);
    };
    auto check = [&] (const char* name, bool ok) { std::printf ("%-40s %s\n", name, ok ? "ok" : "FAIL"); if (! ok) ++fails; };

    fb::Params lp; lp.f1 = 1000; lp.r1 = 0.1f; lp.s1 = 0.0f; lp.f2 = 18000; lp.s2 = 0.0f; lp.r2 = 0.0f;
    check ("LP: 100 Hz passes, 10 kHz cut", run (lp, 100) > 10.0f * run (lp, 10000));
    fb::Params hp = lp; hp.s1 = 1.0f; hp.f1 = 1000;
    check ("HP: 10 kHz passes, 100 Hz cut", run (hp, 10000) > 10.0f * run (hp, 100));
    fb::Params bypass; bypass.mix = 0.0f;
    check ("Mix 0 = dry", std::abs (run (bypass, 440) - 0.25f / std::sqrt (2.0f)) < 0.01f);
    fb::Params res = lp; res.r1 = 0.99f; res.f1 = 1000;
    check ("Resonanz hebt die Eckfrequenz an", run (res, 1000) > run (lp, 1000));
    fb::Params sat = lp; sat.satAmt = 1.0f; sat.driveDb = 24.0f;
    float v = run (sat, 200);
    check ("Saturation bleibt endlich und begrenzt", std::isfinite (v) && v < 2.0f);
    for (int t = 0; t < 4; ++t) { fb::Params q = sat; q.satType = t; q.route = 0.5f; q.r2 = 0.95f; float r = run (q, 300); check ("Saturationstyp stabil", std::isfinite (r) && r < 4.0f); }
    // Init-Zustand ist neutral: Filter 1 LP offen, Filter 2 HP offen, Drive 0
    {
        fb::Params ini; ini.f1 = 20000; ini.r1 = 0.3f; ini.s1 = 0.0f; ini.f2 = 20; ini.r2 = 0.3f; ini.s2 = 1.0f;
        const float ref = 0.25f / std::sqrt (2.0f);
        for (float f : { 60.0f, 250.0f, 1000.0f, 5000.0f, 12000.0f })
        { float r = run (ini, f); std::printf ("init %6.0f Hz: %.2f dB\n", f, 20.0f * std::log10 (r / ref)); check ("Init neutral (+-1.0 dB)", std::abs (20.0f * std::log10 (r / ref)) < 1.0f); }
    }
    // No-Input: Rauschen erzeugt Signal bei stillem Eingang, Feedback bleibt stabil
    {
        fb::Params q; q.f1 = 1500; q.r1 = 0.9f; q.f2 = 3000; q.r2 = 0.9f; q.noise = 0.5f; q.s1 = 0.5f; q.s2 = 0.5f;
        auto runSilent = [&] (fb::Params pp) { fb::Engine e; e.prepare (sr); std::vector<float> x ((size_t) n, 0.0f); float* d[1] = { x.data() }; e.process (d, 1, n, pp);
            bool fin = true; float mx = 0; for (float v : x) { fin = fin && std::isfinite (v); mx = std::max (mx, std::abs (v)); } return std::pair<bool, float> (fin, mx); };
        auto a = runSilent (q);
        check ("Noise bei stillem Eingang hoerbar", a.first && a.second > 0.01f);
        q.feedback = 1.0f; auto b = runSilent (q);
        check ("Feedback 100 % stabil und begrenzt", b.first && b.second < 8.0f);
        q.noise = 0.0f; auto c = runSilent (q);
        check ("Ohne Noise und Eingang bleibt es still", c.first && c.second < 1e-6f);
    }
    return fails;
}
