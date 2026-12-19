#pragma once
#include <cmath>

// Ausgangs-Sicherung: Unterhalb von -1 dBFS bleibt das Signal unveraendert (bit-identisch).
// Darueber wird weich in Richtung 0 dBFS gedrueckt (tanh), nie darueber. Ohne Lookahead, keine Latenz.
// Schuetzt Ohren und Lautsprecher, wenn Resonanz, Drive oder Feedback ausreissen.
namespace safety
{
    inline float process (float x)
    {
        constexpr float t = 0.8912509f;   // -1 dBFS
        constexpr float r = 1.0f - t;
        if (! std::isfinite (x)) return 0.0f;
        const float a = std::fabs (x);
        if (a <= t) return x;
        const float y = t + r * std::tanh ((a - t) / r);
        return x < 0.0f ? -y : y;
    }
}
