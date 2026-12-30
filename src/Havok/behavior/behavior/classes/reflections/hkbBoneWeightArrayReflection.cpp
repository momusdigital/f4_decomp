// Functions of Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89f80  Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection.cpp:77
namespace ns_finishLoadedObjecthkbBoneWeightArray {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t hkbBoneWeightArray_vftable[];

void finishLoadedObjecthkbBoneWeightArray(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)p + 0x24) = 0x80000000;
    p[3] = 0;
    *(uint32_t *)(p + 4) = 0;
    *p = reinterpret_cast<uint64_t>(hkbBoneWeightArray_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbBoneWeightArray

// @f4 0x141a89fb0  Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection.cpp:83
namespace ns_cleanupLoadedObjecthkbBoneWeightArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBoneWeightArray;

struct hkbBoneWeightArray
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBoneWeightArray(hkbBoneWeightArray* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBoneWeightArray

// @f4 0x141a89fc0  Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection.cpp:87
extern unsigned char hkbBoneWeightArray_vftable[];

void* getVtablehkbBoneWeightArray()
{
    return hkbBoneWeightArray_vftable;
}

// @f4 0x141a89fd0  Havok/behavior/behavior/character/hkbBoneWeightArray.h:41
namespace ns_hkbBoneWeightArray_ctor_hkFinishLoadedObjectFlag {
struct hkbBoneWeightArray;

struct hkbBoneWeightArray
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m_cachedBindables_m_data; // +0x18
    int m_cachedBindables_m_size; // +0x20
    unsigned int m_cachedBindables_m_capacityAndFlags; // +0x24
};

extern unsigned char hkbBoneWeightArray_vftable[];

hkbBoneWeightArray* hkbBoneWeightArray_ctor(hkbBoneWeightArray* apArg1)
{
    apArg1->m_cachedBindables_m_capacityAndFlags = 0x80000000;
    apArg1->m_cachedBindables_m_data = 0;
    apArg1->m_cachedBindables_m_size = 0;
    apArg1->m0 = hkbBoneWeightArray_vftable;
    return apArg1;
}
}   // namespace ns_hkbBoneWeightArray_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a89ff0  Havok/behavior/behavior/character/hkbBoneWeightArray.h:23
// src: PC_PDB_2019 0x141a89ff0  static void* hkbBoneWeightArray::operator new(unsigned __int64, void* p)
void* hkbBoneWeightArray_operator_new_hkbBoneWeightArrayReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae92a0  Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection.cpp:67
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBoneWeightArrayClass;
extern const hkClass hkbBindableClass;
extern hkClassMember const hkbBoneWeightArrayClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoneWeightArray"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoneWeightArray()
{
    hkClass_ctor(&hkbBoneWeightArrayClass, "hkbBoneWeightArray", &hkbBindableClass, 0x40, 0, 0,
                  0, 0, hkbBoneWeightArrayClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae9310  Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection.cpp:109
namespace ns_init_hkbBoneWeightArrayTypeInfo {
extern const char* hkbBoneWeightArrayTypeInfo;
extern const char* hkbBoneWeightArrayTypeInfo_m_scopedName;
extern void* hkbBoneWeightArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBoneWeightArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBoneWeightArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbBoneWeightArrayTypeInfo_m_size;
void* getVtablehkbBoneWeightArray();
void finishLoadedObjecthkbBoneWeightArray(void* apObject);
void cleanupLoadedObjecthkbBoneWeightArray(void* apObject);

void init_hkbBoneWeightArrayTypeInfo()
{
	void* pType = getVtablehkbBoneWeightArray();
	hkbBoneWeightArrayTypeInfo = "hkbBoneWeightArray";
	hkbBoneWeightArrayTypeInfo_m_scopedName = "!hkbBoneWeightArray";
	hkbBoneWeightArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBoneWeightArray;
	hkbBoneWeightArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBoneWeightArray;
	hkbBoneWeightArrayTypeInfo_m_vtable = pType;
	hkbBoneWeightArrayTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbBoneWeightArrayTypeInfo
