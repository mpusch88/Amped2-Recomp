/* A millisecond clock that advances every millisecond on Windows.
 * GetTickCount64 steps by 15.6 ms there, and the runtime's 60 Hz vblank
 * (kernel_bridge.c) is timed with it: frames came out 15 and 31 ms apart at an
 * average of 60 fps. CMakeLists.txt compiles that file against this clock. */
#ifndef AMPED2_HOST_CLOCK_H
#define AMPED2_HOST_CLOCK_H
#ifdef _WIN32
/* Once, early: 1 ms waits, also while another window covers the game. */
void amped2_host_clock_init(void);
unsigned long long __stdcall amped2_TickCount64(void);
#endif
#endif
