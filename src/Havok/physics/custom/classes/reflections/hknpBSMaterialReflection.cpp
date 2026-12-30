// Functions of Havok/physics/custom/classes/reflections/hknpBSMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12540  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:49
namespace ns_hknpBSMaterialProperties_postFinish {
extern uint8_t hknpBSMaterial_vftable[];

void hknpBSMaterialProperties_postFinish(int64_t data)
{
  int index;
  uint64_t *value2;
  int64_t index2;

  index = 0;
  if (0 < *(int *)(data + 0x18)) {
    index2 = 0;
    do {
      value2 = (uint64_t *)(*(int64_t *)(data + 0x10) + index2);
      if (value2 != (uint64_t *)0x0) {
        *value2 = reinterpret_cast<uint64_t>(hknpBSMaterial_vftable);
      }
      index = index + 1;
      index2 = index2 + 0x18;
    } while (index < *(int *)(data + 0x18));
  }
  return;
}
}   // namespace ns_hknpBSMaterialProperties_postFinish

// @f4 0x141e12570  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:62
extern unsigned char hknpBSMaterialClass[];

void* hknpBSMaterial_staticClass()
{
    return hknpBSMaterialClass;
}

// @f4 0x141e12580  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:137
namespace ns_hknpBSMaterialProperties_staticClass {
extern unsigned char hknpBSMaterialPropertiesClass[];

void* hknpBSMaterialProperties_staticClass()
{
    return hknpBSMaterialPropertiesClass;
}
}   // namespace ns_hknpBSMaterialProperties_staticClass

// @f4 0x141e12590  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:69
extern uint8_t hknpBSMaterial_vftable;

void finishLoadedObjecthknpBSMaterial(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpBSMaterial_vftable;
    }
}

// @f4 0x141e125b0  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:75
namespace ns_cleanupLoadedObjecthknpBSMaterial {
struct hknpBSMaterial;

struct hknpBSMaterial
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpBSMaterial(hknpBSMaterial* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBSMaterial

// @f4 0x141e125c0  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:79
namespace ns_getVtablehknpBSMaterial {
extern unsigned char hknpBSMaterial_vftable[];

void* getVtablehknpBSMaterial()
{
    return hknpBSMaterial_vftable;
}
}   // namespace ns_getVtablehknpBSMaterial

// @f4 0x141e125d0  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:144
extern uint8_t hknpBSMaterialProperties_vftable;

void finishLoadedObjecthknpBSMaterialProperties(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpBSMaterialProperties_vftable;
    }
}

// @f4 0x141e125f0  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:150
namespace ns_cleanupLoadedObjecthknpBSMaterialProperties {
struct hknpBSMaterialProperties;

struct hknpBSMaterialProperties
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpBSMaterialProperties(hknpBSMaterialProperties* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBSMaterialProperties

// @f4 0x141e12600  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:154
namespace ns_getVtablehknpBSMaterialProperties {
extern unsigned char hknpBSMaterialProperties_vftable[];

void* getVtablehknpBSMaterialProperties()
{
    return hknpBSMaterialProperties_vftable;
}
}   // namespace ns_getVtablehknpBSMaterialProperties

// @f4 0x141e12610  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_ctor

// @f4 0x141e12620  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpBSMaterial_ctor {
struct Obj
{
    void* hkArrayBase_hknpBSMaterial_ctor();
};

void* Obj::hkArrayBase_hknpBSMaterial_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_ctor

// @f4 0x141e12630  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:25
namespace ns_hknpBSMaterial_ctor {
struct hknpBSMaterial;

struct hknpBSMaterial
{
    void* m0; // +0x0
};

extern unsigned char hknpBSMaterial_vftable[];

hknpBSMaterial* hknpBSMaterial_ctor(hknpBSMaterial* apArg1)
{
    apArg1->m0 = hknpBSMaterial_vftable;
    return apArg1;
}
}   // namespace ns_hknpBSMaterial_ctor

// @f4 0x141e12640  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:45
namespace ns_hknpBSMaterialProperties_ctor {
struct hknpBSMaterialProperties;

struct hknpBSMaterialProperties
{
    void* m0; // +0x0
};

extern unsigned char hknpBSMaterialProperties_vftable[];

hknpBSMaterialProperties* hknpBSMaterialProperties_ctor(hknpBSMaterialProperties* apArg1)
{
    apArg1->m0 = hknpBSMaterialProperties_vftable;
    return apArg1;
}
}   // namespace ns_hknpBSMaterialProperties_ctor

// @f4 0x141e12650  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:20
// src: PC_PDB_2019 0x141e12650
class hknpBSMaterialProperties {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpBSMaterialProperties::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e12660  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:35
void* hknpBSMaterialProperties_operator_new_hknpBSMaterialReflection(__int64, void* p)
{
    return p;
}

// @f4 0x142b139d0  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:59
namespace ns_init_hknpBSMaterialClass {
// Havok type-info registration tables filled in by this helper.
extern uint8_t hknpBSMaterialClass[];
extern uint8_t hkReferencedObjectClass_2[];
extern uint8_t hknpBSMaterialClass_Members[];

void hkClass_ctor(void* dst, const char* name, void* parent, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hknpBSMaterial" string in the executable
void hknpBSMaterial_RegisterClass()
{
    hkClass_ctor(&hknpBSMaterialClass, "hknpBSMaterial", &hkReferencedObjectClass_2, 0x18,
                  0, 0, 0, 0, &hknpBSMaterialClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBSMaterialClass

// @f4 0x142b13a40  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:134
extern unsigned char hknpBSMaterialProperties_Attributes[];
extern unsigned char hknpBSMaterialPropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpBSMaterialPropertiesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpBSMaterialPropertiesClass()
{
    hkClass_ctor(hknpBSMaterialPropertiesClass, "hknpBSMaterialProperties", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hknpBSMaterialPropertiesClass_Members, 1, 0, hknpBSMaterialProperties_Attributes, 0, 0);
}

// @f4 0x142b13ab0  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:176
namespace ns_init_hknpBSMaterialPropertiesTypeInfo {
extern const char* hknpBSMaterialPropertiesTypeInfo;
extern const char* hknpBSMaterialPropertiesTypeInfo_m_scopedName;
extern void* hknpBSMaterialPropertiesTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpBSMaterialPropertiesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpBSMaterialPropertiesTypeInfo_m_vtable;
extern unsigned __int64 hknpBSMaterialPropertiesTypeInfo_m_size;
void* getVtablehknpBSMaterialProperties();
void finishLoadedObjecthknpBSMaterialProperties(void* apObject);
void cleanupLoadedObjecthknpBSMaterialProperties(void* apObject);

void init_hknpBSMaterialPropertiesTypeInfo()
{
	void* pType = getVtablehknpBSMaterialProperties();
	hknpBSMaterialPropertiesTypeInfo = "hknpBSMaterialProperties";
	hknpBSMaterialPropertiesTypeInfo_m_scopedName = "!hknpBSMaterialProperties";
	hknpBSMaterialPropertiesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpBSMaterialProperties;
	hknpBSMaterialPropertiesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpBSMaterialProperties;
	hknpBSMaterialPropertiesTypeInfo_m_vtable = pType;
	hknpBSMaterialPropertiesTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpBSMaterialPropertiesTypeInfo

// @f4 0x142b13b10  Havok/physics/custom/classes/reflections/hknpBSMaterialReflection.cpp:101
namespace ns_init_hknpBSMaterialTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hknpBSMaterialTypeInfo;

void finishLoadedObjecthknpBSMaterial(void* object, int finishing);
void cleanupLoadedObjecthknpBSMaterial(void* object);
const void* getVtablehknpBSMaterial();

void init_hknpBSMaterialTypeInfo()
{
    const void* vtable = getVtablehknpBSMaterial();
    hknpBSMaterialTypeInfo.name = "hknpBSMaterial";
    hknpBSMaterialTypeInfo.scopedName = "!hknpBSMaterial";
    hknpBSMaterialTypeInfo.finishLoadedObject = finishLoadedObjecthknpBSMaterial;
    hknpBSMaterialTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpBSMaterial;
    hknpBSMaterialTypeInfo.vtable = vtable;
    hknpBSMaterialTypeInfo.objectSize = 0x18;
}
}   // namespace ns_init_hknpBSMaterialTypeInfo
