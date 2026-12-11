/* Cache geometry and policy inference through the public probe API only. */
#include "solver.h"

/* Return whether all n distinct blocks survive. A second scan cannot
   all hit when n exceeds the capacity of the addressed set(s). */
static int survives(int n, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < n; ++i) cache_load((uint32_t)i * stride);
    for (int i = 0; i < n; ++i)
        if (!cache_load((uint32_t)i * stride)) return 0;
    return 1;
}

void solve(void)
{
    int b = 0, s = 1, E = 1;
    cache_flush();
    cache_load(0);
    while (b < 7 && cache_load(UINT32_C(1) << b)) ++b;

    /* s <= 9, hence this stride always selects one and the same set. */
    uint32_t stride = UINT32_C(1) << (b + 9);
    while (E < 16 && survives(E + 1, stride)) ++E;

    /* Below the true s, E+1 blocks occupy >=2 sets and all fit.
       At the true s they compete for E lines and cannot all survive. */
    while (s < 9 && survives(E + 1, UINT32_C(1) << (b + s))) ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = POLICY_LRU;
    if (E > 1) {
        int saw_hit = 0, saw_miss = 0;
        for (int trial = 0; trial < 512; ++trial) {
            cache_flush();
            for (int i = 0; i < E; ++i) cache_load((uint32_t)i * stride);
            cache_load(0);              /* Refresh oldest block for LRU. */
            cache_load((uint32_t)E * stride);
            if (cache_load(0)) saw_hit = 1;  /* LRU keeps 0; FIFO evicts it. */
            else saw_miss = 1;
            if (saw_hit && saw_miss) break;
        }
        policy = saw_hit && saw_miss ? POLICY_RANDOM :
                 saw_hit ? POLICY_LRU : POLICY_FIFO;
    }
    report(b, s, E, policy, write_allocate);
}
