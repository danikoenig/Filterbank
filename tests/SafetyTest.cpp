#include "../Source/Safety.h"
#include <cstdio>
int main()
{
    int fails = 0;
    for (float x = -0.89f; x <= 0.89f; x += 0.001f) if (safety::process (x) != x) { ++fails; break; }
    std::printf ("%s unter -1 dBFS unveraendert\n", fails ? "FAIL" : "ok  ");
    float mx = 0; bool mono = true, odd = true, prev = 0;
    float last = 0;
    for (float x = 0.0f; x <= 1000.0f; x += 0.01f) { float y = safety::process (x); if (y > mx) mx = y; if (y < last) mono = false; last = y; if (safety::process (-x) != -y) odd = false; }
    std::printf ("%s Maximum %.6f (<= 1.0)\n", mx <= 1.0f ? "ok  " : "FAIL", mx);
    std::printf ("%s monoton\n%s symmetrisch\n", mono ? "ok  " : "FAIL", odd ? "ok  " : "FAIL");
    std::printf ("%s NaN/Inf -> 0\n", (safety::process (NAN) == 0.0f && safety::process (INFINITY) == 0.0f) ? "ok  " : "FAIL");
    (void) prev;
    return (fails || mx > 1.0f || ! mono || ! odd) ? 1 : 0;
}
