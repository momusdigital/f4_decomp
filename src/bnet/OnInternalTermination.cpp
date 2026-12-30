// Functions of bnet/OnInternalTermination in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>

// @f4 0x1426b64d0
struct TargetStruct {
    unsigned char pad0[0x1a5c8];
    std::atomic<uint32_t> flag;
    unsigned char pad1[0x1a658 - 0x1a5c8 - 4];
    uint64_t threshold;
    unsigned char pad2[0x1a668 - 0x1a658 - 8];
    std::atomic<uint32_t> counter;
};

void bnet_OnInternalTermination_operator_call(TargetStruct** pp)
{
    TargetStruct* p = *pp;
    if (!p)
        return;
    p->counter.fetch_add(1);
    const uint32_t value = p->counter.load();
    if (static_cast<uint64_t>(value) < p->threshold)
        return;
    p->flag.store(1);
}
