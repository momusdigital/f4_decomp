// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "fields/NiPSysEmitter.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c70d90  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:61
namespace ns_NiPSysEmitterLifeSpanCtlr_CreateClone {
// NiPSysEmitterLifeSpanCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterLifeSpanCtlr_vftable;  // NiPSysEmitterLifeSpanCtlr vtable


struct ContextSave_NiPSysEmitterLifeSpanCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterLifeSpanCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterLifeSpanCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterLifeSpanCtlr_CreateClone(NiPSysEmitterLifeSpanCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysEmitterLifeSpanCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterLifeSpanCtlr), 0, false);
	NiPSysEmitterLifeSpanCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterLifeSpanCtlr*)memory;
		clone->vtbl = &NiPSysEmitterLifeSpanCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterLifeSpanCtlr_CreateClone

// @f4 0x141c70e70  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterLifeSpanCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c70e80  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterLifeSpanCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c70e90  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterLifeSpanCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c70ea0  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterLifeSpanCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c70eb0  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterLifeSpanCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c70f70  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:25
namespace ns_NiPSysEmitterLifeSpanCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysEmitterLifeSpanCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterLifeSpanCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterLifeSpanCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysEmitterLifeSpanCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysEmitterLifeSpanCtlr_ctor_char

// @f4 0x141c70fa0  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:29
extern const char NiPSysEmitterLifeSpanCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysEmitterLifeSpanCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysEmitterLifeSpanCtlr_vftable;
    return self;
}

// @f4 0x141c70fd0  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:34
extern "C" extern const void* NiPSysEmitter_ms_RTTI[];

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

bool NiPSysEmitterLifeSpanCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysEmitter_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// @f4 0x141c71070  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:48
namespace ns_NiPSysEmitterLifeSpanCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x64];
    uint32_t value; // 0x64
};

struct NiPSysEmitterLifeSpanCtlr
{
    void NiPSysEmitterLifeSpanCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysEmitterLifeSpanCtlr::NiPSysEmitterLifeSpanCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysEmitterLifeSpanCtlr_GetTargetFloatValue

// @f4 0x141c71080  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:53
namespace ns_NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue {
// NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue: sets the float at +0x64 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint32_t unk60;  // 60
    float    value;  // 64
};

struct NiPSysEmitterLifeSpanCtlr {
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

    void NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysEmitterLifeSpanCtlr::NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysEmitterLifeSpanCtlr_SetTargetFloatValue

// @f4 0x141c71090  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:73
void NiPSysEmitterLifeSpanCtlr_CreateObject();

void CreateNS_NiPSysEmitterLifeSpanCtlr_Create(void)
{
    NiPSysEmitterLifeSpanCtlr_CreateObject();
    return;
}

// @f4 0x141c710a0
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterLifeSpanCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c710b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterLifeSpanCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c71110  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.h:24
namespace ns_NiPSysEmitterLifeSpanCtlr_GetRTTI {
extern const NiRTTI NiPSysEmitterLifeSpanCtlr_ms_RTTI;

class NiPSysEmitterLifeSpanCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterLifeSpanCtlr::GetRTTI() const
{
    return &NiPSysEmitterLifeSpanCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterLifeSpanCtlr_GetRTTI

// @f4 0x141c71120  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:112
// movss dword ptr [rcx + 0x64], xmm1. // src: reasoned name

void NiPSysEmitter_SetLifeSpan(void* self, float fLifeSpan)
{
    ((fields::NiPSysEmitter *)self)->m_fLifeSpan = fLifeSpan;
}

// @f4 0x142af3400  gamebryo/corelibs/niparticle/NiPSysEmitterLifeSpanCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterLifeSpanCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterLifeSpanCtlr type by name.  src: STRING "NiPSysEmitterLifeSpanCtlr"
void init_NiPSysEmitterLifeSpanCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterLifeSpanCtlr_ms_RTTI, "NiPSysEmitterLifeSpanCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
