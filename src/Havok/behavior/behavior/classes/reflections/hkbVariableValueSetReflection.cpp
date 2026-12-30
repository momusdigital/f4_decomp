// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4400  Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection.cpp:72
namespace ns_finishLoadedObjecthkbVariableValueSet {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbVariableValueSet_vftable;

void finishLoadedObjecthkbVariableValueSet(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbVariableValueSet_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbVariableValueSet

// @f4 0x1419b4420  Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection.cpp:78
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbVariableValueSet(Object* apArg1)
{
    apArg1->vf0(0);
}

// @f4 0x1419b4430  Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection.cpp:82
extern unsigned char hkbVariableValueSet_vftable[];

void* getVtablehkbVariableValueSet()
{
    return hkbVariableValueSet_vftable;
}

// @f4 0x1419b4440  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x1419b4440
struct hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor
{
    hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor();
};

hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor::hkArray_hkbVariableValue_hkContainerHeapAllocator_ctor()
{
}

// @f4 0x1419b4450  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x1419b4450  hkArray<hkbVariableValue,hkContainerHeapAllocator>::hkArray<hkbVariableValue,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbVariableValue_ctor
{
    hkArrayBase_hkbVariableValue_ctor();
};

hkArrayBase_hkbVariableValue_ctor::hkArrayBase_hkbVariableValue_ctor()
{
}

// @f4 0x1419b4460  Havok/behavior/behavior/variables/hkbVariableValueSet.h:107
namespace ns_hkbVariableValueSet_ctor {
struct hkbVariableValueSet;

struct hkbVariableValueSet
{
    void* m0; // +0x0
};

extern unsigned char hkbVariableValueSet_vftable[];

hkbVariableValueSet* hkbVariableValueSet_ctor(hkbVariableValueSet* apArg1)
{
    apArg1->m0 = hkbVariableValueSet_vftable;
    return apArg1;
}
}   // namespace ns_hkbVariableValueSet_ctor

// @f4 0x1419b4470  Havok/behavior/behavior/variables/hkbVariableValueSet.h:23
// src: PC_PDB_2019 0x1419b4470  static void* hkbVariableValueSet::operator new(unsigned __int64, void* p)
void* hkbVariableValueSet_operator_new_hkbVariableValueSetReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae51c0  Havok/behavior/behavior/classes/reflections/hkbVariableValueSetReflection.cpp:62
extern unsigned char hkbVariableValueSet_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbVariableValueSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableValueSetClass()
{
    hkClass_ctor(hkbVariableValueSetClass, "hkbVariableValueSet", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hkbVariableValueSet_Members, 3, 0, 0, 0, 1);
}
