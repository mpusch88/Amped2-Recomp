/* See host_clock.h. */
#include "host_clock.h"
#ifdef _WIN32
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00                /* SetProcessInformation */
#include <windows.h>
#include <mmsystem.h>

static INIT_ONCE s_once = INIT_ONCE_STATIC_INIT;
static LONGLONG s_freq, s_start;
static ULONGLONG s_base;

static BOOL CALLBACK start(PINIT_ONCE once, PVOID param, PVOID *context)
{
    LARGE_INTEGER v;
    (void)once; (void)param; (void)context;
    QueryPerformanceFrequency(&v);
    s_freq = v.QuadPart;
    QueryPerformanceCounter(&v);
    s_start = v.QuadPart;
    s_base = GetTickCount64();             /* the same era as the plain clock */
    return TRUE;
}

unsigned long long __stdcall amped2_TickCount64(void)
{
    LARGE_INTEGER v;
    LONGLONG t;
    InitOnceExecuteOnce(&s_once, start, NULL, NULL);
    QueryPerformanceCounter(&v);
    t = v.QuadPart - s_start;
    return s_base + (ULONGLONG)(t / s_freq * 1000 + t % s_freq * 1000 / s_freq);
}

void amped2_host_clock_init(void)
{
    PROCESS_POWER_THROTTLING_STATE st;
    timeBeginPeriod(1);
    /* Windows 11 ignores the line above for a covered or minimised window
     * unless told not to (a no-op on older versions). */
    ZeroMemory(&st, sizeof st);
    st.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
    st.ControlMask = 0x4;                   /* ..._IGNORE_TIMER_RESOLUTION, off */
    SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &st, sizeof st);
}
#endif
