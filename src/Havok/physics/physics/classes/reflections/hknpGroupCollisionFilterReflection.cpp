// Functions of Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e062f0  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:63
namespace ns_finishLoadedObjecthknpGroupCollisionFilter {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpGroupCollisionFilter_vftable;

void finishLoadedObjecthknpGroupCollisionFilter(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpGroupCollisionFilter_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpGroupCollisionFilter

// @f4 0x141e06310  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:69
namespace ns_cleanupLoadedObjecthknpGroupCollisionFilter {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpGroupCollisionFilter;

struct hknpGroupCollisionFilter
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpGroupCollisionFilter(hknpGroupCollisionFilter* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpGroupCollisionFilter

// @f4 0x141e06320  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:73
namespace ns_getVtablehknpGroupCollisionFilter {
extern unsigned char hknpGroupCollisionFilter_vftable[];

void* getVtablehknpGroupCollisionFilter()
{
    return hknpGroupCollisionFilter_vftable;
}
}   // namespace ns_getVtablehknpGroupCollisionFilter

// @f4 0x141e06330  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:132
namespace ns_finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516 {
extern uint8_t hknpGroupCollisionFilterBase_vftable;

void finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpGroupCollisionFilterBase_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516

// @f4 0x141e06350  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:138
namespace ns_cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516(Object* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516

// @f4 0x141e06360  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:142
extern unsigned char hknpGroupCollisionFilterBase_vftable[];

void* getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516()
{
    return hknpGroupCollisionFilterBase_vftable;
}

// @f4 0x141e06370  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:95
namespace ns_hknpGroupCollisionFilterBase_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpGroupCollisionFilterBase_vftable[];

Object* hknpGroupCollisionFilterBase_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hknpGroupCollisionFilterBase_vftable;
    return apArg1;
}
}   // namespace ns_hknpGroupCollisionFilterBase_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e06380  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:167
namespace ns_hknpGroupCollisionFilter_ctor_hkFinishLoadedObjectFlag {
struct hknpGroupCollisionFilter;

struct hknpGroupCollisionFilter
{
    void* m0; // +0x0
};

extern unsigned char hknpGroupCollisionFilter_vftable[];

hknpGroupCollisionFilter* hknpGroupCollisionFilter_ctor_hkFinishLoadedObjectFlag(hknpGroupCollisionFilter* apArg1)
{
    apArg1->m0 = hknpGroupCollisionFilter_vftable;
    return apArg1;
}
}   // namespace ns_hknpGroupCollisionFilter_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e06390  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:87
// src: PC_PDB_2019 0x141e06390
class hknpGroupCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpGroupCollisionFilter::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e063a0  Havok/physics/physics/collide/filter/group/hknpGroupCollisionFilter.h:162
void* hknpGroupCollisionFilter_operator_new_hknpGroupCollisionFilterReflection(__int64, void* p)
{
    return p;
}

// @f4 0x142b10d40  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:126
namespace ns_init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class {
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members[];
extern unsigned char hknpCollisionFilterClass[];
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class()
{
    hkClass_ctor(hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class, "hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516", hknpCollisionFilterClass, 176, 0, 0, 0, 0, hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class

// @f4 0x142b10db0  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:164
namespace ns_init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo {
extern const void* hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo;
extern const void* hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_scopedName;
extern void (*hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_finishLoadedObjectFun)();
extern void (*hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_cleanupLoadedObjectFu)();
extern void* hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_vtable;
extern unsigned __int64 hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_size;
extern char str_hknpGroupCollisionFilterBasehknpGroupCol[];
extern char str_hknpGroupCollisionFilterBasehknpGroupCol_2[];
void* getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516();
void finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516();
void cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516();

void init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo()
{
	void* pResult = getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516();
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo = str_hknpGroupCollisionFilterBasehknpGroupCol;
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_scopedName = str_hknpGroupCollisionFilterBasehknpGroupCol_2;
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_finishLoadedObjectFun = finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516;
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_cleanupLoadedObjectFu = cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516;
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_vtable = pResult;
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo

// @f4 0x142b10e10  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:53
extern unsigned char hknpGroupCollisionFilterClass[];
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpGroupCollisionFilterClass()
{
    hkClass_ctor(hknpGroupCollisionFilterClass, "hknpGroupCollisionFilter", hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class, 176, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}

// @f4 0x142b10e70  Havok/physics/physics/classes/reflections/hknpGroupCollisionFilterReflection.cpp:95
namespace ns_init_hknpGroupCollisionFilterTypeInfo {
extern const void* hknpGroupCollisionFilterTypeInfo;
extern const void* hknpGroupCollisionFilterTypeInfo_m_scopedName;
extern void (*hknpGroupCollisionFilterTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpGroupCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpGroupCollisionFilterTypeInfo_m_vtable;
extern unsigned __int64 hknpGroupCollisionFilterTypeInfo_m_size;
extern char str_hknpGroupCollisionFilter[];
extern char str_hknpGroupCollisionFilter_2[];
void* getVtablehknpGroupCollisionFilter();
void finishLoadedObjecthknpGroupCollisionFilter();
void cleanupLoadedObjecthknpGroupCollisionFilter();

void init_hknpGroupCollisionFilterTypeInfo()
{
	void* pResult = getVtablehknpGroupCollisionFilter();
	hknpGroupCollisionFilterTypeInfo = str_hknpGroupCollisionFilter;
	hknpGroupCollisionFilterTypeInfo_m_scopedName = str_hknpGroupCollisionFilter_2;
	hknpGroupCollisionFilterTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpGroupCollisionFilter;
	hknpGroupCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpGroupCollisionFilter;
	hknpGroupCollisionFilterTypeInfo_m_vtable = pResult;
	hknpGroupCollisionFilterTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hknpGroupCollisionFilterTypeInfo
