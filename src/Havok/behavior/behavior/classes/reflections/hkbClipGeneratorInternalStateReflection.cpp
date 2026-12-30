// Functions of Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkTypeInfo.h"

// @f4 0x141de0c50  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection.cpp:77
namespace ns_finishLoadedObjecthkbClipGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbClipGeneratorInternalState_vftable;

void finishLoadedObjecthkbClipGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbClipGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbClipGeneratorInternalState

// @f4 0x141de0c70  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection.cpp:83
namespace ns_cleanupLoadedObjecthkbClipGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbClipGeneratorInternalState;

struct hkbClipGeneratorInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClipGeneratorInternalState(hkbClipGeneratorInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClipGeneratorInternalState

// @f4 0x141de0c80  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection.cpp:87
extern unsigned char hkbClipGeneratorInternalState_vftable[];

void* getVtablehkbClipGeneratorInternalState()
{
    return hkbClipGeneratorInternalState_vftable;
}

// @f4 0x141de0c90  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141de0c90
struct hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor
{
    hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor();
};

hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor::hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_ctor()
{
}

// @f4 0x141de0ca0  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141de0ca0  hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>::hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbClipGenerator_Echo_ctor
{
    hkArrayBase_hkbClipGenerator_Echo_ctor();
};

hkArrayBase_hkbClipGenerator_Echo_ctor::hkArrayBase_hkbClipGenerator_Echo_ctor()
{
}

// @f4 0x141de0cb0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState.h:30
namespace ns_hkbClipGeneratorInternalState_ctor {
struct hkbClipGeneratorInternalState;

struct hkbClipGeneratorInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbClipGeneratorInternalState_vftable[];

hkbClipGeneratorInternalState* hkbClipGeneratorInternalState_ctor(hkbClipGeneratorInternalState* apArg1)
{
    apArg1->m0 = hkbClipGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbClipGeneratorInternalState_ctor

// @f4 0x141de0cc0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState.h:24
// src: PC_PDB_2019 0x141de0cc0  static void* hkbClipGeneratorInternalState::operator new(unsigned __int64, void* p)
void* hkbClipGeneratorInternalState_operator_new_hkbClipGeneratorInternalStateReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142afa510  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection.cpp:67
extern unsigned char hkbClipGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbClipGeneratorInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbClipGeneratorInternalStateClass()
{
    hkClass_ctor(hkbClipGeneratorInternalStateClass, "hkbClipGeneratorInternalState", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkbClipGeneratorInternalStateClass_Members, 9, 0, 0, 0, 0);
}

// @f4 0x142afa580  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorInternalStateReflection.cpp:109
namespace ns_init_hkbClipGeneratorInternalStateTypeInfo {
extern hkTypeInfo hkbClipGeneratorInternalStateTypeInfo;
const void* getVtablehkbClipGeneratorInternalState();
void finishLoadedObjecthkbClipGeneratorInternalState(void* object, int finishing);
void cleanupLoadedObjecthkbClipGeneratorInternalState(void* object);

// src: string ("hkbClipGeneratorInternalState" type info registration)
void InitTypeInfo_hkbClipGeneratorInternalState()
{
    const void* vtable = getVtablehkbClipGeneratorInternalState();
    hkbClipGeneratorInternalStateTypeInfo.typeName = "hkbClipGeneratorInternalState";
    hkbClipGeneratorInternalStateTypeInfo.scopedName = "!hkbClipGeneratorInternalState";
    hkbClipGeneratorInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbClipGeneratorInternalState;
    hkbClipGeneratorInternalStateTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbClipGeneratorInternalState;
    hkbClipGeneratorInternalStateTypeInfo.vtable = vtable;
    hkbClipGeneratorInternalStateTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbClipGeneratorInternalStateTypeInfo
