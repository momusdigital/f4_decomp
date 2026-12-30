// Functions of Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141a6b6b0  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection.cpp:115
namespace ns_finishLoadedObjecthkbBlenderGeneratorChild {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t hkbBlenderGeneratorChild_vftable[];

void finishLoadedObjecthkbBlenderGeneratorChild(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)p + 0x24) = 0x80000000;
    p[3] = 0;
    *(uint32_t *)(p + 4) = 0;
    *p = reinterpret_cast<uint64_t>(hkbBlenderGeneratorChild_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbBlenderGeneratorChild

// @f4 0x141a6b6e0  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection.cpp:121
namespace ns_cleanupLoadedObjecthkbBlenderGeneratorChild {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBlenderGeneratorChild;

struct hkbBlenderGeneratorChild
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlenderGeneratorChild(hkbBlenderGeneratorChild* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlenderGeneratorChild

// @f4 0x141a6b6f0  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection.cpp:125
namespace ns_getVtablehkbBlenderGeneratorChild {
extern unsigned char hkbBlenderGeneratorChild_vftable[];

void* getVtablehkbBlenderGeneratorChild()
{
    return hkbBlenderGeneratorChild_vftable;
}
}   // namespace ns_getVtablehkbBlenderGeneratorChild

// @f4 0x141a6b700  Havok/common/base/types/hkrefptr.inl:15
// src: PC_PDB_2019 0x141a6b700
struct hkRefPtr_hkbBoneWeightArray_ctor
{
    hkRefPtr_hkbBoneWeightArray_ctor();
};

hkRefPtr_hkbBoneWeightArray_ctor::hkRefPtr_hkbBoneWeightArray_ctor()
{
}

// @f4 0x141a6b710  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild.inl:43
namespace ns_hkbBlenderGeneratorChild_ctor_hkFinishLoadedObjectFlag {
struct hkbBlenderGeneratorChild;

struct hkbBlenderGeneratorChild
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m_cachedBindables_m_data; // +0x18
    int m_cachedBindables_m_size; // +0x20
    unsigned int m_cachedBindables_m_capacityAndFlags; // +0x24
};

extern unsigned char hkbBlenderGeneratorChild_vftable[];

hkbBlenderGeneratorChild* hkbBlenderGeneratorChild_ctor(hkbBlenderGeneratorChild* apArg1)
{
    apArg1->m_cachedBindables_m_capacityAndFlags = 0x80000000;
    apArg1->m_cachedBindables_m_data = 0;
    apArg1->m_cachedBindables_m_size = 0;
    apArg1->m0 = hkbBlenderGeneratorChild_vftable;
    return apArg1;
}
}   // namespace ns_hkbBlenderGeneratorChild_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a6b730  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorChild.h:26
// src: PC_PDB_2019 0x141a6b730  static void* hkbBlenderGeneratorChild::operator new(unsigned __int64, void* p)
void* hkbBlenderGeneratorChild_operator_new_hkbBlenderGeneratorChildReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae8570  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection.cpp:105
extern unsigned char hkbBlenderGeneratorChild_Default[];
extern unsigned char hkbBlenderGeneratorChildClass_Members[];
extern unsigned char hkbBlenderGeneratorChildClass[];
extern unsigned char hkbBindableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlenderGeneratorChildClass()
{
    hkClass_ctor(hkbBlenderGeneratorChildClass, "hkbBlenderGeneratorChild", hkbBindableClass, 80, 0, 0, 0, 0, hkbBlenderGeneratorChildClass_Members, 4, hkbBlenderGeneratorChild_Default, 0, 0, 2);
}

// @f4 0x142ae85e0  Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection.cpp:147
namespace ns_init_hkbBlenderGeneratorChildTypeInfo {
extern const void* hkbBlenderGeneratorChildTypeInfo;
extern const void* hkbBlenderGeneratorChildTypeInfo_m_scopedName;
extern void (*hkbBlenderGeneratorChildTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbBlenderGeneratorChildTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbBlenderGeneratorChildTypeInfo_m_vtable;
extern unsigned __int64 hkbBlenderGeneratorChildTypeInfo_m_size;
extern char str_hkbBlenderGeneratorChild[];
extern char str_hkbBlenderGeneratorChild_2[];
void* getVtablehkbBlenderGeneratorChild();
void finishLoadedObjecthkbBlenderGeneratorChild();
void cleanupLoadedObjecthkbBlenderGeneratorChild();

void init_hkbBlenderGeneratorChildTypeInfo()
{
	void* pResult = getVtablehkbBlenderGeneratorChild();
	hkbBlenderGeneratorChildTypeInfo = str_hkbBlenderGeneratorChild;
	hkbBlenderGeneratorChildTypeInfo_m_scopedName = str_hkbBlenderGeneratorChild_2;
	hkbBlenderGeneratorChildTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlenderGeneratorChild;
	hkbBlenderGeneratorChildTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlenderGeneratorChild;
	hkbBlenderGeneratorChildTypeInfo_m_vtable = pResult;
	hkbBlenderGeneratorChildTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbBlenderGeneratorChildTypeInfo
