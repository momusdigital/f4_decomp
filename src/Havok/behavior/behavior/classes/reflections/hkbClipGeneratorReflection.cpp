// Functions of Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkRefObj.h"

// @f4 0x1418e1c60  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:107
void finishLoadedObjecthkbClipGeneratorEcho()
{
}

// @f4 0x1418e1c70  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:113
void cleanupLoadedObjecthkbClipGeneratorEcho()
{
}

// @f4 0x1418e1c80  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:223
namespace ns_finishLoadedObjecthkbClipGenerator {
void hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbClipGenerator(void* p)
{
    if (p != 0)
        hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbClipGenerator

// @f4 0x1418e1ca0  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:229
namespace ns_cleanupLoadedObjecthkbClipGenerator {
struct hkbClipGenerator;

struct hkbClipGenerator
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbClipGenerator(hkbClipGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClipGenerator

// @f4 0x1418e1cb0  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:233
namespace ns_getVtablehkbClipGenerator {
void hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbClipGenerator()
{
    char u[0x160];
    hkbClipGenerator_ctor_hkFinishLoadedObjectFlag(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehkbClipGenerator

// @f4 0x1418e1ce0  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:313
void hkbClipTrigger_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbClipTrigger(void* object)
{
    if (object != 0)
        hkbClipTrigger_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x1418e1d00  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:319
// src: PC_PDB_2019 0x1418e1d00

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}

// @f4 0x1418e1d70  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:366
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbClipTriggerArray_vftable;

void finishLoadedObjecthkbClipTriggerArray(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbClipTriggerArray_vftable;
    }
}

// @f4 0x1418e1d90  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:372
namespace ns_cleanupLoadedObjecthkbClipTriggerArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbClipTriggerArray;

struct hkbClipTriggerArray
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClipTriggerArray(hkbClipTriggerArray* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClipTriggerArray

// @f4 0x1418e1da0  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:376
namespace ns_getVtablehkbClipTriggerArray {
extern unsigned char hkbClipTriggerArray_vftable[];

void* getVtablehkbClipTriggerArray()
{
    return hkbClipTriggerArray_vftable;
}
}   // namespace ns_getVtablehkbClipTriggerArray

// @f4 0x1418e1db0  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x1418e1db0  hkbClipGenerator::Echo::Echo(hkFinishLoadedObjectFlag flag)
struct hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor
{
    hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor();
};

hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor::hkArray_hkbClipTrigger_hkContainerHeapAllocator_ctor()
{
}

// @f4 0x1418e1dc0  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x1418e1dc0  hkArrayBase<hkbClipTrigger>::hkArrayBase<hkbClipTrigger>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbClipTrigger_ctor
{
    hkArrayBase_hkbClipTrigger_ctor();
};

hkArrayBase_hkbClipTrigger_ctor::hkArrayBase_hkbClipTrigger_ctor()
{
}

// @f4 0x1418e1dd0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:182
// src: PC_PDB_2019 0x1418e1dd0
struct hkbClipGenerator_Echo_ctor
{
    hkbClipGenerator_Echo_ctor();
};

hkbClipGenerator_Echo_ctor::hkbClipGenerator_Echo_ctor()
{
}

// @f4 0x1418e1de0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:101
namespace ns_hkbClipTriggerArray_ctor_hkFinishLoadedObjectFlag {
struct hkbClipTriggerArray;

struct hkbClipTriggerArray
{
    void* m0; // +0x0
};

extern unsigned char hkbClipTriggerArray_vftable[];

hkbClipTriggerArray* hkbClipTriggerArray_ctor(hkbClipTriggerArray* apArg1)
{
    apArg1->m0 = hkbClipTriggerArray_vftable;
    return apArg1;
}
}   // namespace ns_hkbClipTriggerArray_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418e1df0  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:177
// src: PC_PDB_2019 0x1418e1df0  static void* hkbClipTrigger::operator new(unsigned __int64, void* p)
void* hkbClipGenerator_Echo_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x1418e1e00  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:110
// src: PC_PDB_2019 0x1418e1e00  static void* hkbClipGenerator::operator new(unsigned __int64, void* p)
void* hkbClipGenerator_operator_new_hkbClipGeneratorReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x1418e1e10  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:34
// src: PC_PDB_2019 0x1418e1e10  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* hkbClipTrigger_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x1418e1e20  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:90
// src: PC_PDB_2019 0x1418e1e20  static void* hkbClipTriggerArray::operator new(unsigned __int64, void* p)
void* hkbClipTriggerArray_operator_new_hkbClipGeneratorReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae2b40  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:159
extern uint64_t hkbClipGeneratorPlaybackModeEnum;
extern uint64_t hkbClipGenerator_Members_11_m_enum;

void init_hkbClipGenerator_Members()
{
    hkbClipGenerator_Members_11_m_enum = hkbClipGeneratorPlaybackModeEnum;
}

// @f4 0x142ae2b50  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:213
namespace ns_init_hkbClipGeneratorClass {
// init_hkbClipGeneratorClass: static initialiser for the reflection class record of "hkbClipGenerator".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char hkbClipGeneratorEnums[];
extern unsigned char hkbClipGenerator_Default[];
extern unsigned char hkbClipGenerator_Members[];
extern hkClassRecord hkbGeneratorClass;
extern hkClassRecord hkbClipGeneratorClass;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkbClipGeneratorClass()
{
    hkClass_ctor(&hkbClipGeneratorClass, "hkbClipGenerator", &hkbGeneratorClass, 0x160, 0, 0, hkbClipGeneratorEnums, 2, hkbClipGenerator_Members, 0x1c, hkbClipGenerator_Default, 0, 0, 4);
}
}   // namespace ns_init_hkbClipGeneratorClass

// @f4 0x142ae2bd0  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:97
namespace ns_init_hkbClipGeneratorEchoClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipGenerator_EchoClass_Members[];
extern unsigned char hkbClipGeneratorEchoClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipGeneratorEchoClass()
{
    hkClass_ctor(hkbClipGeneratorEchoClass, "hkbClipGeneratorEcho", 0, 16,
                  0, 0, 0, 0, hkbClipGenerator_EchoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbClipGeneratorEchoClass

// @f4 0x142ae2c30  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:255
namespace ns_init_hkbClipGeneratorTypeInfo {
extern const char* hkbClipGeneratorTypeInfo;
extern const char* hkbClipGeneratorTypeInfo_m_scopedName;
extern void* hkbClipGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbClipGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbClipGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbClipGeneratorTypeInfo_m_size;
void* getVtablehkbClipGenerator();
void finishLoadedObjecthkbClipGenerator(void* apObject);
void cleanupLoadedObjecthkbClipGenerator(void* apObject);

void init_hkbClipGeneratorTypeInfo()
{
	void* pType = getVtablehkbClipGenerator();
	hkbClipGeneratorTypeInfo = "hkbClipGenerator";
	hkbClipGeneratorTypeInfo_m_scopedName = "!hkbClipGenerator";
	hkbClipGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbClipGenerator;
	hkbClipGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbClipGenerator;
	hkbClipGeneratorTypeInfo_m_vtable = pType;
	hkbClipGeneratorTypeInfo_m_size = 0x160;
}
}   // namespace ns_init_hkbClipGeneratorTypeInfo

// @f4 0x142ae2c90  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:356
namespace ns_init_hkbClipTriggerArrayClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipTriggerArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbClipTriggerArrayClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipTriggerArrayClass()
{
    hkClass_ctor(hkbClipTriggerArrayClass, "hkbClipTriggerArray", hkReferencedObjectClass_2, 32,
                  0, 0, 0, 0, hkbClipTriggerArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbClipTriggerArrayClass

// @f4 0x142ae2d00  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:398
extern const char* hkbClipTriggerArrayTypeInfo;
extern const char* hkbClipTriggerArrayTypeInfo_m_scopedName;
extern void* hkbClipTriggerArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbClipTriggerArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbClipTriggerArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbClipTriggerArrayTypeInfo_m_size;
void* getVtablehkbClipTriggerArray();
void finishLoadedObjecthkbClipTriggerArray(void* apObject);
void cleanupLoadedObjecthkbClipTriggerArray(void* apObject);

void init_hkbClipTriggerArrayTypeInfo()
{
	void* pType = getVtablehkbClipTriggerArray();
	hkbClipTriggerArrayTypeInfo = "hkbClipTriggerArray";
	hkbClipTriggerArrayTypeInfo_m_scopedName = "!hkbClipTriggerArray";
	hkbClipTriggerArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbClipTriggerArray;
	hkbClipTriggerArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbClipTriggerArray;
	hkbClipTriggerArrayTypeInfo_m_vtable = pType;
	hkbClipTriggerArrayTypeInfo_m_size = 0x20;
}

// @f4 0x142ae2d60  Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection.cpp:303
namespace ns_init_hkbClipTriggerClass {
extern unsigned char hkbClipTrigger_Default[];
extern unsigned char hkbClipTriggerClass_Members[];
extern unsigned char hkbClipTriggerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbClipTriggerClass()
{
    hkClass_ctor(hkbClipTriggerClass, "hkbClipTrigger", 0, 32, 0, 0, 0, 0, hkbClipTriggerClass_Members, 5, hkbClipTrigger_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbClipTriggerClass
