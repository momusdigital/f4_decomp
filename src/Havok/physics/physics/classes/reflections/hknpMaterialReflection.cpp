// Functions of Havok/physics/physics/classes/reflections/hknpMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "shared/HkReferencedObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a5e480  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:135
void hknpMaterial_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpMaterial(void* object)
{
    if (object != 0)
        hknpMaterial_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141a5e4a0  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:141
void hkStringPtr_dtor();

void cleanupLoadedObjecthknpMaterial(void)
{
    hkStringPtr_dtor();
    return;
}

// @f4 0x141a5e4b0  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:189
void hknpMaterialDescriptor_ctor(void* object);

void finishLoadedObjecthknpMaterialDescriptor(void* object)
{
    if (object != 0)
        hknpMaterialDescriptor_ctor(object);
}

// @f4 0x141a5e4d0  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:195
namespace ns_cleanupLoadedObjecthknpMaterialDescriptor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkStringPtr_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthknpMaterialDescriptor(Object* p)
{
    if (p->m8 != 0)
    {
        HkRemoveReference(p->m8);
    }
    p->m8 = 0;
    hkStringPtr_dtor(p);
}
}   // namespace ns_cleanupLoadedObjecthknpMaterialDescriptor

// @f4 0x141a5e530  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:242
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpRefMaterial_ctor(void* apThis);

void finishLoadedObjecthknpRefMaterial(void* apThis)
{
	if (apThis)
		hknpRefMaterial_ctor(apThis);
}

// @f4 0x141a5e550  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:248
namespace ns_cleanupLoadedObjecthknpRefMaterial {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpRefMaterial;

struct hknpRefMaterial
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpRefMaterial(hknpRefMaterial* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpRefMaterial

// @f4 0x141a5e560  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:252
namespace ns_getVtablehknpRefMaterial {
// src: REASONED 0x141a5e560

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hknpRefMaterial
{
public:
    hknpRefMaterial(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthknpRefMaterialName()
{
    hknpRefMaterial u(hkFinishLoadedObjectFlag(false));
    return u.m_name;
}
}   // namespace ns_getVtablehknpRefMaterial

// @f4 0x141a5e580
namespace ns_hknpMaterialDescriptor_dtor {
struct hknpMaterialDescriptor;

class hknpRefMaterial;
struct hknpMaterialDescriptor
{
    uint8_t pad0[0x8];
    hknpRefMaterial* m_material_m_pntr; // +0x8
};

void hkStringPtr_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpMaterialDescriptor_dtor(hknpMaterialDescriptor* apArg1)
{
    if (apArg1->m_material_m_pntr != 0)
    {
        HkRemoveReference(apArg1->m_material_m_pntr);
    }
    apArg1->m_material_m_pntr = 0;
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hknpMaterialDescriptor_dtor

// @f4 0x141a5e610  Havok/physics/physics/dynamics/material/hknpMaterial.h:298
namespace ns_hknpMaterialDescriptor_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hknpMaterialDescriptor_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hknpMaterialDescriptor_operator_delete

// @f4 0x141a5e650
namespace ns_hknpMaterialDescriptor_scalar_deleting_dtor {
struct hknpMaterialDescriptor;
struct Object2;
struct hkMemoryAllocator;

class hknpRefMaterial;
struct hknpMaterialDescriptor
{
    uint8_t pad0[0x8];
    hknpRefMaterial* m_material_m_pntr; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(hknpMaterialDescriptor*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(hknpMaterialDescriptor*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

hknpMaterialDescriptor* hknpMaterialDescriptor_scalar_deleting_dtor(hknpMaterialDescriptor* apArg1, int apArg2)
{
    if (apArg1->m_material_m_pntr != 0)
    {
        HkRemoveReference(apArg1->m_material_m_pntr);
    }
    apArg1->m_material_m_pntr = 0;
    hkStringPtr_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace ns_hknpMaterialDescriptor_scalar_deleting_dtor

// @f4 0x142ae7410  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:91
extern void* hknpMaterialCombinePolicyEnum;
extern void* hknpMaterialMassChangerCategoryEnum;
extern void* hknpMaterialTriggerTypeEnum;
extern void* hknpMaterial_Members_3_m_enum;
extern void* hknpMaterial_Members_8_m_enum;
extern void* hknpMaterial_Members_9_m_enum;
extern void* hknpMaterial_Members_13_m_enum;

void* init_hknpMaterial_Members()
{
    hknpMaterial_Members_3_m_enum = hknpMaterialTriggerTypeEnum;
    hknpMaterial_Members_8_m_enum = hknpMaterialCombinePolicyEnum;
    hknpMaterial_Members_9_m_enum = hknpMaterialCombinePolicyEnum;
    hknpMaterial_Members_13_m_enum = hknpMaterialMassChangerCategoryEnum;
    return hknpMaterialMassChangerCategoryEnum;
}

// @f4 0x142ae7450  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:125
namespace ns_init_hknpMaterialClass {
extern unsigned char hknpMaterialEnums[];
extern unsigned char hknpMaterial_Members[];
extern unsigned char hknpMaterialClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpMaterialClass()
{
    hkClass_ctor(hknpMaterialClass, "hknpMaterial", 0, 80, 0, 0, hknpMaterialEnums, 3, hknpMaterial_Members, 22, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpMaterialClass

// @f4 0x142ae74c0  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:179
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hknpMaterialDescriptorClass;
extern hkClassMember const hknpMaterialDescriptorClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hknpMaterialDescriptor"); named like the bound hkClassInit_ siblings
void hkClassInit_hknpMaterialDescriptor()
{
    hkClass_ctor(&hknpMaterialDescriptorClass, "hknpMaterialDescriptor", 0, 0x18, 0, 0, 0, 0, hknpMaterialDescriptorClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142ae7520  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:232
namespace ns_init_hknpRefMaterialClass {
extern unsigned char hknpRefMaterialClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpRefMaterialClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRefMaterialClass()
{
    hkClass_ctor(hknpRefMaterialClass, "hknpRefMaterial", hkReferencedObjectClass_2, 96, 0, 0, 0, 0, hknpRefMaterialClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpRefMaterialClass

// @f4 0x142ae7590  Havok/physics/physics/classes/reflections/hknpMaterialReflection.cpp:274
extern const char* hknpRefMaterialTypeInfo;
extern const char* hknpRefMaterialTypeInfo_m_scopedName;
extern void* hknpRefMaterialTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpRefMaterialTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpRefMaterialTypeInfo_m_vtable;
extern unsigned __int64 hknpRefMaterialTypeInfo_m_size;
void* getVtablehknpRefMaterial();
void finishLoadedObjecthknpRefMaterial(void* apObject);
void cleanupLoadedObjecthknpRefMaterial(void* apObject);

void init_hknpRefMaterialTypeInfo()
{
	void* pType = getVtablehknpRefMaterial();
	hknpRefMaterialTypeInfo = "hknpRefMaterial";
	hknpRefMaterialTypeInfo_m_scopedName = "!hknpRefMaterial";
	hknpRefMaterialTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpRefMaterial;
	hknpRefMaterialTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpRefMaterial;
	hknpRefMaterialTypeInfo_m_vtable = pType;
	hknpRefMaterialTypeInfo_m_size = 0x60;
}
