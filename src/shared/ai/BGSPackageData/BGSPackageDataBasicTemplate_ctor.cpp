#include "f4_common.h"

extern const void* const BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern const void* const BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern const void* const BGSPackageDataBasicTemplate_vftable_IAIWorldLocationHandle[];
extern const void* const BGSPackageDataBasicTemplate_vftable_IAITarget_BSPointerHandle[];

struct Part
{
    uint64_t initialized;
};

struct LocalObject
{
    const void* const* primary;
    const void* const* secondary;
    Part part;
    uint32_t state;
};

extern "C" void BSFixedString_ctor(void* part);

// src: PC_PDB_2019 0x1406ab0b0
// BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR>, kPackageDataRefTypeName, 0>
// constructor (Shared/AI/BGSPackageData.cpp)
template <class TTarget, class TRefHandle, class TName, int N>
struct BGSPackageDataBasicTemplate
{
    BGSPackageDataBasicTemplate();
};

template <class TTarget, class TRefHandle, class TName, int N>
BGSPackageDataBasicTemplate<TTarget, TRefHandle, TName, N>::BGSPackageDataBasicTemplate()
{
    LocalObject* object = (LocalObject*)this;
    const void* const* first = BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
    uintptr_t baseAddr = (uintptr_t)object + 0x10;
    Part* base = (Part*)baseAddr;
    ((LocalObject*)((uintptr_t)base - 0x10))->primary = first;
    base->initialized = 1;
    ((LocalObject*)((uintptr_t)base - 0x10))->secondary = BGSNamedPackageData_IAITarget_vftable_IPackageData;
    void* pv = (void*)((char*)object + 0x10);
    if (pv)
        BSFixedString_ctor((Part*)pv);
    object->primary = BGSPackageDataBasicTemplate_vftable_IAIWorldLocationHandle;
    (&object->secondary)[0] = BGSPackageDataBasicTemplate_vftable_IAITarget_BSPointerHandle;
    object->state = 0;
}

template struct BGSPackageDataBasicTemplate<void, void, void, 0>;
