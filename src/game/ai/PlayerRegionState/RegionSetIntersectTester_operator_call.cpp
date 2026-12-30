#include "f4_common.h"
#include "types/TESRegionPoint.h"
#include "types/TESRegionPointList.h"

bool RegionSetIntersectTester_operator_call(uint64_t *a1,int64_t a2);

inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }

bool RegionSetIntersectTester_operator_call(uint64_t *a1,int64_t apRegion)
{
    bool v1;
    int64_t *v2;

    if ((!bit_5(*(uint32_t *)(apRegion + 0x10))) && (v2 = *(int64_t **)(apRegion + 0x28), *(char *)(a1 + 1) == '\0')) {
        do {
            if ((v2 == (int64_t *)0x0) || ((v2[1] == 0 && (*v2 == 0)))) break;
            v1 = ((::TESRegionPointList *)((uint8_t *)*v2))->IsInsideRegion((::TESRegionPoint const *)((uint8_t *)*a1));
            *(bool *)(a1 + 1) = v1;
            v2 = (int64_t *)v2[1];
        } while (!v1);
    }
    return *(char *)(a1 + 1) == '\0';
}
