/* The clock the 60 Hz vblank is timed with: never backwards, steps of at most
 * 2 ms while polled, in the era of GetTickCount64, and Sleep(1) stays short. */
#include "host_clock.h"
#include <windows.h>
#include <stdio.h>

int main(void)
{
    unsigned long long first, last, now, step = 0;
    long long apart;
    int i, fails = 0;

    amped2_host_clock_init();
    first = last = amped2_TickCount64();
    while (last - first < 200) {
        now = amped2_TickCount64();
        if (now < last) { fprintf(stderr, "went backwards\n"); return 1; }
        if (now - last > step) step = now - last;
        last = now;
    }
    if (step > 2) { fprintf(stderr, "step %llu ms\n", step); fails++; }
    apart = (long long)(amped2_TickCount64() - GetTickCount64());
    if (apart < -40 || apart > 40) { fprintf(stderr, "%lld ms from GetTickCount64\n", apart); fails++; }
    first = amped2_TickCount64();
    for (i = 0; i < 50; i++) Sleep(1);
    if (amped2_TickCount64() - first > 250) { fprintf(stderr, "Sleep(1) is coarse\n"); fails++; }
    return fails != 0;
}
