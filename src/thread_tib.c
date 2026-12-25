/* The per-thread block (KPCR/TIB) of a new guest thread starts at PASSIVE_LEVEL.
 *
 * The runtime's xbox_AllocThreadTib copies the main thread's block, including
 * KPCR.Irql (fs:[0x24]). When the main thread is at DISPATCH_LEVEL at that
 * moment - inside DirectSound or XACT - the new thread reads 2 there until its
 * own level changes, and DirectSound's lock (raise only when fs:[0x24] < 2)
 * then never raises on it: the thread programs voices without the lock. In
 * Amped 2 that is the music streamer; its and the game's "select voice, write
 * registers" sequences mixed, and the song took over a sound effect's pitch,
 * volume and buffers (wrong speed, stutter, loops, silence).
 * CMakeLists.txt compiles the runtime files that create threads against this. */
#include <stddef.h>
#include <stdint.h>

extern uint32_t xbox_AllocThreadTib(void);
extern ptrdiff_t g_xbox_mem_offset;

#define KPCR_IRQL 0x24

uint32_t amped2_AllocThreadTib(void)
{
    uint32_t tib = xbox_AllocThreadTib();
    if (tib)
        *(volatile uint8_t *)((uintptr_t)g_xbox_mem_offset + tib + KPCR_IRQL) = 0;
    return tib;
}
