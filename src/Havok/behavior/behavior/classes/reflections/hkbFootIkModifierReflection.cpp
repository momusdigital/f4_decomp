// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include "shared/hkRefObj.h"

// @f4 0x141de3e60  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:341
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkModifierLeg() {
}

// @f4 0x141de3e70  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:347
namespace ns_cleanupLoadedObjecthkbFootIkModifierLeg {
// src: PC_PDB_2019 0x141de3e70

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* p) {
    if (p->m_pntr) {
        p->m_pntr->removeReference();
    }
    p->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkModifierLeg

// @f4 0x141de3ee0  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:400
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkModifierInternalLegData() {
}

// @f4 0x141de3ef0  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:680
void hkbFootIkModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbFootIkModifier(void* object)
{
    if (object != 0)
        hkbFootIkModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de3f10  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:686
namespace ns_cleanupLoadedObjecthkbFootIkModifier {
struct hkbFootIkModifier;

struct hkbFootIkModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbFootIkModifier(hkbFootIkModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkModifier

// @f4 0x141de3f20  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:690
namespace ns_getVtablehkbFootIkModifier {
// src: PC_PDB_2019 0x141de3f20

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbFootIkModifier
{
public:
    hkbFootIkModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xe0];
};

void* getVtablehkbFootIkModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbFootIkModifier

// @f4 0x141de3f50
namespace ns_hkbFootIkModifier_Leg_dtor {
// src: PC_PDB_2019 0x141de3f50

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbFootIkModifier_Leg_dtor

// @f4 0x141de3fe0  Havok/behavior/behavior/modifier/footik/hkbFootIkModifier.h:85
namespace ns_hkbFootIkModifier_Leg_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbFootIkModifier_Leg_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x90));
  }
  return;
}
}   // namespace ns_hkbFootIkModifier_Leg_operator_delete

// @f4 0x141de4020
class hkbFootIkModifier_Leg {
public:
    char pad[0x58];
    hkReferencedObject* m_ground;
    char pad2[0x90 - 0x60];

    __forceinline void operator delete(void* p, hk_size_t) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
};

// src: PC_PDB_2019 0x141de4020
extern "C" hkbFootIkModifier_Leg* hkbFootIkModifier_Leg_scalar_deleting_dtor(hkbFootIkModifier_Leg* self, unsigned int flags)
{
    hkReferencedObject** g = (hkReferencedObject**)((char*)self + 0x58);
    if (*g) (*g)->removeReference();
    *g = 0;
    if ((flags & 1) && self) {
        hkbFootIkModifier_Leg::operator delete(self, 0x90);
    }
    return self;
}

// @f4 0x142afc650  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:622
extern uint64_t hkbFootIkModifierAlignModeEnum;
extern uint64_t hkbFootIkModifier_Members_15_m_enum;

void init_hkbFootIkModifier_Members()
{
    hkbFootIkModifier_Members_15_m_enum = hkbFootIkModifierAlignModeEnum;
}

// @f4 0x142afc660  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:670
extern unsigned char hkbFootIkModifierEnums[];
extern unsigned char hkbFootIkModifier_Default[];
extern unsigned char hkbFootIkModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbFootIkModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkModifierClass()
{
    hkClass_ctor(hkbFootIkModifierClass, "hkbFootIkModifier", hkbModifierClass, 224, 0, 0, hkbFootIkModifierEnums, 1, hkbFootIkModifier_Members, 20, hkbFootIkModifier_Default, 0, 0, 4);
}

// @f4 0x142afc6e0  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:390
extern unsigned char hkbFootIkModifier_InternalLegDataClass_Members[];
extern unsigned char hkbFootIkModifierInternalLegDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkModifierInternalLegDataClass()
{
    hkClass_ctor(hkbFootIkModifierInternalLegDataClass, "hkbFootIkModifierInternalLegData", 0, 32, 0, 0, 0, 0, hkbFootIkModifier_InternalLegDataClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142afc750  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:331
extern unsigned char hkbFootIkModifier_LegClass_Members[];
extern const char hkbFootIkModifierLeg_Default[];
extern unsigned char hkbFootIkModifierLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkModifierLegClass()
{
    hkClass_ctor(hkbFootIkModifierLegClass, "hkbFootIkModifierLeg", 0, 144, 0, 0, 0, 0, hkbFootIkModifier_LegClass_Members, 17, hkbFootIkModifierLeg_Default, 0, 0, 2);
}

// @f4 0x142afc7c0  Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection.cpp:712
extern const void* hkbFootIkModifierTypeInfo;
extern const void* hkbFootIkModifierTypeInfo_m_scopedName;
extern void (*hkbFootIkModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbFootIkModifierTypeInfo_m_size;
extern char str_hkbFootIkModifier[];
extern char str_hkbFootIkModifier_2[];
void* getVtablehkbFootIkModifier();
void finishLoadedObjecthkbFootIkModifier();
void cleanupLoadedObjecthkbFootIkModifier();

void init_hkbFootIkModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkModifier();
	hkbFootIkModifierTypeInfo = str_hkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_scopedName = str_hkbFootIkModifier_2;
	hkbFootIkModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_vtable = pResult;
	hkbFootIkModifierTypeInfo_m_size = 0xe0;
}
