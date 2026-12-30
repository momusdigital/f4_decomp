#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"
#include "types/ExtraPromotedRef.h"
#include "TESForm.h"
typedef uint64_t vfunc_t(...);

class ExtraDataList;
class ExtraDataList {
public:
    ::BSExtraData * GetExtraData(unsigned char) const;
    bool RemovePromotedRefOwner(::TESForm * apOwner);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140098db0
bool ExtraDataList::RemovePromotedRefOwner(::TESForm * apOwner)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOwner;
    uint8_t *this_00;
    bool v2;
    uint8_t *v3;

    MemoryContextScope ctx0(0x5e);
    v3 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(0x8c)));
    if (v3 != (uint8_t *)0x0) {
        ((::ExtraPromotedRef *)(v3))->RemoveOwner((::TESForm *)(a1));
        if (*(int *)(v3 + 0x28) != 0) {
            v2 = false;
            goto LAB;
        }
        this_00 = (uint8_t *)(self + 0x20);
        ((::BSReadWriteLock *)(this_00))->LockForWrite();
        v3 = ((uint8_t *)(((::BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v3[0x12])));
        if (v3 != (uint8_t *)0x0) {
            (*(vfunc_t *)**(uint64_t **)v3)(v3,1);
        }
        if (this_00 != (uint8_t *)0x0) {
            ((::BSReadWriteLock *)(this_00))->UnlockWrite();
        }
    }
    v2 = true;
LAB:
    ;
    return v2;
}
