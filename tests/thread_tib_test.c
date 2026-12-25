/* A new thread's block must not inherit the creator's raised IRQL (fs:[0x24]);
 * everything else stays as the runtime copied it. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint8_t mem[0x80];
ptrdiff_t g_xbox_mem_offset;
static uint32_t answer;
uint32_t xbox_AllocThreadTib(void) { return answer; }
uint32_t amped2_AllocThreadTib(void);

int main(void)
{
    int i, fails = 0;
    g_xbox_mem_offset = (ptrdiff_t)((uintptr_t)mem - 0x1000);
    memset(mem, 2, sizeof mem);
    if (amped2_AllocThreadTib() != 0) { fprintf(stderr, "no block: not passed on\n"); fails++; }
    answer = 0x1000;
    if (amped2_AllocThreadTib() != 0x1000) { fprintf(stderr, "wrong block\n"); fails++; }
    for (i = 0; i < (int)sizeof mem; i++)
        if (mem[i] != (i == 0x24 ? 0 : 2)) { fprintf(stderr, "byte 0x%X is %d\n", i, mem[i]); fails++; }
    return fails != 0;
}
