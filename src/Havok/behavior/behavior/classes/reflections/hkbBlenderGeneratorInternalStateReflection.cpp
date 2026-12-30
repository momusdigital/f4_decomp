// Functions of Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de04d0  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection.cpp:76
namespace ns_finishLoadedObjecthkbBlenderGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBlenderGeneratorInternalState_vftable;

void finishLoadedObjecthkbBlenderGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBlenderGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBlenderGeneratorInternalState

// @f4 0x141de04f0  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection.cpp:82
namespace ns_cleanupLoadedObjecthkbBlenderGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBlenderGeneratorInternalState;

struct hkbBlenderGeneratorInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlenderGeneratorInternalState(hkbBlenderGeneratorInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlenderGeneratorInternalState

// @f4 0x141de0500  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection.cpp:86
extern unsigned char hkbBlenderGeneratorInternalState_vftable[];

void* getVtablehkbBlenderGeneratorInternalState()
{
    return hkbBlenderGeneratorInternalState_vftable;
}

// @f4 0x141de0510  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141de0510
struct hkArray_ctor_hkbBlenderGenerator
{
    hkArray_ctor_hkbBlenderGenerator();
};

hkArray_ctor_hkbBlenderGenerator::hkArray_ctor_hkbBlenderGenerator()
{
}

// @f4 0x141de0520  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141de0520  hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>::hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor
{
    hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor();
};

hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor::hkArrayBase_hkbBlenderGenerator_ChildInternalState_ctor()
{
}

// @f4 0x141de0530  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.h:31
namespace ns_hkbBlenderGeneratorInternalState_ctor {
struct hkbBlenderGeneratorInternalState;

struct hkbBlenderGeneratorInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbBlenderGeneratorInternalState_vftable[];

hkbBlenderGeneratorInternalState* hkbBlenderGeneratorInternalState_ctor(hkbBlenderGeneratorInternalState* apArg1)
{
    apArg1->m0 = hkbBlenderGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbBlenderGeneratorInternalState_ctor

// @f4 0x141de0540  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.h:24
// src: PC_PDB_2019 0x141de0540  static void* hkbBlenderGeneratorInternalState::operator new(unsigned __int64, void* p)
void* hkbBlenderGeneratorInternalState_operator_new_hkbBlenderGeneratorInternalStateReflecti(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142af9d90  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection.cpp:66
extern unsigned char hkbBlenderGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBlenderGeneratorInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBlenderGeneratorInternalStateClass()
{
    hkClass_ctor(hkbBlenderGeneratorInternalStateClass, "hkbBlenderGeneratorInternalState", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkbBlenderGeneratorInternalStateClass_Members, 8, 0, 0, 0, 0);
}

// @f4 0x142af9e00  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorInternalStateReflection.cpp:108
namespace ns_init_hkbBlenderGeneratorInternalStateTypeInfo {
extern const char* hkbBlenderGeneratorInternalStateTypeInfo;
extern const char* hkbBlenderGeneratorInternalStateTypeInfo_m_scopedName;
extern void* hkbBlenderGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlenderGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlenderGeneratorInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbBlenderGeneratorInternalStateTypeInfo_m_size;
void* getVtablehkbBlenderGeneratorInternalState();
void finishLoadedObjecthkbBlenderGeneratorInternalState(void* apObject);
void cleanupLoadedObjecthkbBlenderGeneratorInternalState(void* apObject);

void init_hkbBlenderGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlenderGeneratorInternalState();
	hkbBlenderGeneratorInternalStateTypeInfo = "hkbBlenderGeneratorInternalState";
	hkbBlenderGeneratorInternalStateTypeInfo_m_scopedName = "!hkbBlenderGeneratorInternalState";
	hkbBlenderGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlenderGeneratorInternalState;
	hkbBlenderGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlenderGeneratorInternalState;
	hkbBlenderGeneratorInternalStateTypeInfo_m_vtable = pType;
	hkbBlenderGeneratorInternalStateTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbBlenderGeneratorInternalStateTypeInfo
