#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkDataClassImpl.h"

// Element of the data class member table; its constructor clears all four pointer-sized slots.
struct hkDataClass_MemberInfo
{
    void* name;
    hkDataClassImpl* type;
    void* defaultValue;
    void* extra;

    hkDataClass_MemberInfo() : name(0), type(0), defaultValue(0), extra(0) {}
};

// src: PC_PDB_2019 0x1417ccf90
template hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator>::hkArray(int n);
