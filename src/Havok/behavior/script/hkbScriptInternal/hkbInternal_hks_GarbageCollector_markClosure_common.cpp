#include "f4_common.h"

namespace hkbInternal {
struct HksObject;
namespace hks {
class GarbageCollector;
struct HashTable;
struct HksClosure;
struct Method;
struct VisitData_Closure;
struct VisitData_Header;
}
}
namespace hkbInternal {
namespace hks {
class GarbageCollector {
private:
    static int markMethod(::hkbInternal::hks::Method *);
    void markTable_extend(::hkbInternal::hks::HashTable *, ::hkbInternal::hks::VisitData_Header *, unsigned __int64);
    void markClosure_common(::hkbInternal::hks::HksClosure * c, ::hkbInternal::hks::VisitData_Closure * visitData, unsigned __int64 depthCount);
    void markTObject(::hkbInternal::HksObject *, ::hkbInternal::hks::VisitData_Header *, unsigned __int64);
};
}
}

// src: PC_PDB_2019 0x141a08fb0
void hkbInternal::hks::GarbageCollector::markClosure_common(::hkbInternal::hks::HksClosure * c, ::hkbInternal::hks::VisitData_Closure * visitData, unsigned __int64 depthCount)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)c;
    uint8_t * a2 = (uint8_t *)visitData;
    uint64_t *v1;
    int v2;
    uint32_t v3;
    uint8_t *v4;

    v3 = *(uint32_t *)(a2 + 0x18);
    if (v3 == 0xfffffffe) {
        *(uint32_t *)(a2 + 0x18) = 0xffffffff;
        if (*(uint8_t **)(a1 + 0x18) != (uint8_t *)0x0) {
            ((::hkbInternal::hks::GarbageCollector *)(self))->markTable_extend((::hkbInternal::hks::HashTable *)(*(uint8_t **)(a1 + 0x18)), (::hkbInternal::hks::VisitData_Header *)(a2), depthCount - 1) ;
        }
    }
    else if (v3 != 0xffffffff) goto LAB;
    v3 = (uint32_t)*(uint16_t *)(*(int64_t *)(a1 + 0x10) + 0x10);
    *(uint32_t *)(a2 + 0x18) = v3;
LAB:
    if (0 < (int)v3) {
        v4 = a1 + ((int64_t)(int)v3 + 7) * 8;
        do {
            v3 = v3 - 1;
            v4 = v4 + -8;
            *(uint32_t *)(a2 + 0x18) = v3;
            v1 = *(uint64_t **)v4;
            if (v1 != (uint64_t *)0x0) {
                *v1 = *v1 | 1;
                *(int *)(self + 4) = *(int *)(self + 4) - *(int *)(self + 0x20);
                ((::hkbInternal::hks::GarbageCollector *)(self))->markTObject((::hkbInternal::HksObject *)(v1[4]), (::hkbInternal::hks::VisitData_Header *)(a2), depthCount - 2);
            }
        } while (v3 != 0);
    }
    if (((uint8_t)**(uint8_t **)(a1 + 0x10) & 1) == 0) {
        v2 = ::hkbInternal::hks::GarbageCollector::markMethod((::hkbInternal::hks::Method *)(*(uint8_t **)(a1 + 0x10)));
        *(int *)(self + 4) = *(int *)(self + 4) - *(int *)(self + 0x20) * v2;
    }
    return;
}
