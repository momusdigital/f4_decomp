// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4650  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:295
// addr: 0x1419b5830
// src: RTTI

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

void finishLoadedObjecthkbHandIkModifierHand(void* obj)
{
    if (obj != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)obj + 0x58);
}

// @f4 0x141de4670  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:301
namespace ns_cleanupLoadedObjecthkbHandIkModifierHand {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbHandIkModifierHand(Object* p)
{
    hkStringPtr_dtor(&p->m58);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkModifierHand

// @f4 0x141de4680  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:383
void hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbHandIkModifier(void* object)
{
    if (object != 0)
        hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de46a0  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:389
namespace ns_cleanupLoadedObjecthkbHandIkModifier {
struct hkbHandIkModifier;

struct hkbHandIkModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkModifier(hkbHandIkModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkModifier

// @f4 0x141de46b0  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:393
namespace ns_getVtablehkbHandIkModifier {
// src: PC_PDB_2019 0x141de46b0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbHandIkModifier
{
public:
	hkbHandIkModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbHandIkModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbHandIkModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbHandIkModifier

// @f4 0x141de46d0  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.h:158
namespace ns_hkbHandIkModifier_Hand_ctor_hkFinishLoadedObjectFlag {
struct Hand;

struct Hand
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbHandIkModifier_Hand_ctor_hkFinishLoadedObjectFlag(Hand* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m58);
    return apArg1;
}
}   // namespace ns_hkbHandIkModifier_Hand_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de4720  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.h:78
namespace ns_hkbHandIkModifier_Hand_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkModifier_Hand_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hkbHandIkModifier_Hand_operator_delete

// @f4 0x141de4760
namespace ns_hkbHandIkModifier_Hand_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void* arg);

struct Hand
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* m_localFrameName;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* data, uint32_t size);
};

struct ThreadContext
{
    uint64_t m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* dispatcher;
};

Hand* hkbHandIkModifier_Hand_scalar_deleting_dtor(Hand* task, uint32_t flags)
{
    hkStringPtr_dtor(&task->m_localFrameName);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* dispatcher = context->dispatcher;
        dispatcher->blockFree(task, 0x60);
    }

    return task;
}
}   // namespace ns_hkbHandIkModifier_Hand_scalar_deleting_dtor

// @f4 0x142afcf50  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:334
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t hkbHandIkModifier_Members_1_m_enum;

void init_hkbHandIkModifier_Members()
{
    hkbHandIkModifier_Members_1_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
}

// @f4 0x142afcf60  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:373
extern unsigned char hkbHandIkModifier_Default[];
extern unsigned char hkbHandIkModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbHandIkModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkModifierClass()
{
    hkClass_ctor(hkbHandIkModifierClass, "hkbHandIkModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbHandIkModifier_Members, 3, hkbHandIkModifier_Default, 0, 0, 0);
}

// @f4 0x142afcfd0  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:285
extern unsigned char hkbHandIkModifier_HandClass_Members[];
extern const char hkbHandIkModifierHand_Default[];
extern unsigned char hkbHandIkModifierHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkModifierHandClass()
{
    hkClass_ctor(hkbHandIkModifierHandClass, "hkbHandIkModifierHand", 0, 96, 0, 0, 0, 0, hkbHandIkModifier_HandClass_Members, 14, hkbHandIkModifierHand_Default, 0, 0, 4);
}

// @f4 0x142afd040  Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection.cpp:415
extern const void* hkbHandIkModifierTypeInfo;
extern const void* hkbHandIkModifierTypeInfo_m_scopedName;
extern void (*hkbHandIkModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbHandIkModifierTypeInfo_m_size;
extern char str_hkbHandIkModifier[];
extern char str_hkbHandIkModifier_2[];
void* getVtablehkbHandIkModifier();
void finishLoadedObjecthkbHandIkModifier();
void cleanupLoadedObjecthkbHandIkModifier();

void init_hkbHandIkModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkModifier();
	hkbHandIkModifierTypeInfo = str_hkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_scopedName = str_hkbHandIkModifier_2;
	hkbHandIkModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_vtable = pResult;
	hkbHandIkModifierTypeInfo_m_size = 0x80;
}
