// Functions of gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "shared/DispatchObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c71ff0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:61
namespace ns_NiPSysFieldMagnitudeCtlr_CreateClone {
// NiPSysFieldMagnitudeCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysFieldMagnitudeCtlr_vftable;  // NiPSysFieldMagnitudeCtlr vtable


struct ContextSave_NiPSysFieldMagnitudeCtlr_CreateClone
{
	explicit ContextSave_NiPSysFieldMagnitudeCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysFieldMagnitudeCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldMagnitudeCtlr_CreateClone(NiPSysFieldMagnitudeCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysFieldMagnitudeCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysFieldMagnitudeCtlr), 0, false);
	NiPSysFieldMagnitudeCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysFieldMagnitudeCtlr*)memory;
		clone->vtbl = &NiPSysFieldMagnitudeCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_CreateClone

// @f4 0x141c720d0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldMagnitudeCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c720e0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldMagnitudeCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c720f0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysFieldMagnitudeCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c72100  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldMagnitudeCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c72110  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldMagnitudeCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c721d0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:25
namespace ns_NiPSysFieldMagnitudeCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysFieldMagnitudeCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysFieldMagnitudeCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysFieldMagnitudeCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysFieldMagnitudeCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_ctor_char

// @f4 0x141c72200  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:29
extern const char NiPSysFieldMagnitudeCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysFieldMagnitudeCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysFieldMagnitudeCtlr_vftable;
    return self;
}

// @f4 0x141c72230  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:34
extern "C" extern const void* NiPSysFieldModifier_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysFieldMagnitudeCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysFieldModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// @f4 0x141c722d0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:48
namespace ns_NiPSysFieldMagnitudeCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct NiPSysFieldMagnitudeCtlr
{
    void NiPSysFieldMagnitudeCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_GetTargetFloatValue

// @f4 0x141c722e0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:53
namespace ns_NiPSysFieldMagnitudeCtlr_SetTargetFloatValue {
// NiPSysFieldMagnitudeCtlr_SetTargetFloatValue: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
};

struct NiPSysFieldMagnitudeCtlr {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    uint64_t m_spInterpolator;  // 48
    uint64_t m_kModifierName;  // 50
    Inner* inner;  // 58

    void NiPSysFieldMagnitudeCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysFieldMagnitudeCtlr::NiPSysFieldMagnitudeCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_SetTargetFloatValue

// @f4 0x141c722f0  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:73
void NiPSysFieldMagnitudeCtlr_CreateObject();

void CreateNS_NiPSysFieldMagnitudeCtlr_Create(void)
{
    NiPSysFieldMagnitudeCtlr_CreateObject();
    return;
}

// @f4 0x141c72300
void NiPSysModifierCtlr_dtor();

void NiPSysFieldMagnitudeCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c72310
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysFieldMagnitudeCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifierCtlr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c72380  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.h:24
namespace ns_NiPSysFieldMagnitudeCtlr_GetRTTI {
extern const NiRTTI NiPSysFieldMagnitudeCtlr_ms_RTTI;

class NiPSysFieldMagnitudeCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMagnitudeCtlr::GetRTTI() const
{
    return &NiPSysFieldMagnitudeCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_GetRTTI

// @f4 0x141c72390  gamebryo/corelibs/niparticle/NiPSysFieldModifier.inl:31
struct ObjectWithFloat38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  float value38;
};

void NiPSysFieldModifier_SetMagnitude(ObjectWithFloat38 *object, float value) {
  object->value38 = value;
}

// @f4 0x142af3630  gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldMagnitudeCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldMagnitudeCtlr type by name.  src: STRING "NiPSysFieldMagnitudeCtlr"
void init_NiPSysFieldMagnitudeCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldMagnitudeCtlr_ms_RTTI, "NiPSysFieldMagnitudeCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
