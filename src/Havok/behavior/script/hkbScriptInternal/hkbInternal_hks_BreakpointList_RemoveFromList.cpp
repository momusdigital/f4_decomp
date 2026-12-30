#include "f4_common.h"

namespace hkbInternal {
namespace hks {
class Breakpoint;
class BreakpointList;
}
}
namespace hkbInternal {
namespace hks {
class BreakpointList {
private:
    int RemoveFromList(::hkbInternal::hks::Breakpoint * bp);
};
}
}

// src: PC_PDB_2019 0x141a11310
int hkbInternal::hks::BreakpointList::RemoveFromList(::hkbInternal::hks::Breakpoint * bp)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)bp;
    uint8_t *v1;
    struct { uint8_t *v; } w_v2;

    w_v2.v = *(uint8_t **)(self + 0x408);
    if (w_v2.v != (uint8_t *)0x0) {
        if (w_v2.v == a1) {
            *(uint64_t *)(self + 0x408) = *(uint64_t *)(a1 + 0x408);
            return 1;
        }
        do {
            v1 = *(uint8_t **)(w_v2.v + 0x408);
            if (v1 == a1) {
                *(uint64_t *)(w_v2.v + 0x408) = *(uint64_t *)(a1 + 0x408);
                return 1;
            }
            w_v2.v = v1;
        } while (v1 != (uint8_t *)0x0);
    }
    return 0;
}
