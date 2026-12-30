// Functions of gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "fields/NiPSysRotationModifier.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c74a50  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:62
namespace ns_NiPSysInitialRotSpeedVarCtlr_CreateClone {
// NiPSysInitialRotSpeedVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysInitialRotSpeedVarCtlr_vftable;  // NiPSysInitialRotSpeedVarCtlr vtable


struct ContextSave_NiPSysInitialRotSpeedVarCtlr_CreateClone
{
	explicit ContextSave_NiPSysInitialRotSpeedVarCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysInitialRotSpeedVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysInitialRotSpeedVarCtlr_CreateClone(NiPSysInitialRotSpeedVarCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysInitialRotSpeedVarCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysInitialRotSpeedVarCtlr), 0, false);
	NiPSysInitialRotSpeedVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysInitialRotSpeedVarCtlr*)memory;
		clone->vtbl = &NiPSysInitialRotSpeedVarCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysInitialRotSpeedVarCtlr_CreateClone

// @f4 0x141c74b30  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:77
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotSpeedVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c74b40  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:82
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotSpeedVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c74b50  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:87
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotSpeedVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c74b60  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:92
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotSpeedVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c74b70  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:97
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysInitialRotSpeedVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c74c30  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:25
namespace ns_NiPSysInitialRotSpeedVarCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysInitialRotSpeedVarCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysInitialRotSpeedVarCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysInitialRotSpeedVarCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysInitialRotSpeedVarCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysInitialRotSpeedVarCtlr_ctor_char

// @f4 0x141c74c60  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:29
extern const char NiPSysInitialRotSpeedVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysInitialRotSpeedVarCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysInitialRotSpeedVarCtlr_vftable;
    return self;
}

// @f4 0x141c74c90  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:34
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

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

bool NiPSysInitialRotSpeedVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// @f4 0x141c74d30  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:48
namespace ns_NiPSysInitialRotSpeedVarCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

struct NiPSysInitialRotSpeedVarCtlr
{
    void NiPSysInitialRotSpeedVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysInitialRotSpeedVarCtlr::NiPSysInitialRotSpeedVarCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysInitialRotSpeedVarCtlr_GetTargetFloatValue

// @f4 0x141c74d40  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:54
namespace ns_NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue {
// NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue: sets the float at +0x34 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t unk30;  // 30
    float    value;  // 34
};

struct NiPSysInitialRotSpeedVarCtlr {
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

    void NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysInitialRotSpeedVarCtlr::NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysInitialRotSpeedVarCtlr_SetTargetFloatValue

// @f4 0x141c74d50  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:74
void NiPSysInitialRotSpeedVarCtlr_CreateObject();

void CreateNS_NiPSysInitialRotSpeedVarCtlr_Create(void)
{
    NiPSysInitialRotSpeedVarCtlr_CreateObject();
    return;
}

// @f4 0x141c74d60
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotSpeedVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c74d70
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotSpeedVarCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c74de0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.h:24
namespace ns_NiPSysInitialRotSpeedVarCtlr_GetRTTI {
extern const NiRTTI NiPSysInitialRotSpeedVarCtlr_ms_RTTI;

class NiPSysInitialRotSpeedVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotSpeedVarCtlr::GetRTTI() const
{
    return &NiPSysInitialRotSpeedVarCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysInitialRotSpeedVarCtlr_GetRTTI

// @f4 0x141c74df0  gamebryo/corelibs/niparticle/NiPSysRotationModifier.inl:32
// movss dword ptr [rcx + 0x34], xmm1. // src: reasoned name

void NiPSysRotationModifier_SetInitialRotSpeedVar(void* self, float fInitialRotSpeedVar)
{
    ((fields::NiPSysRotationModifier *)self)->m_fInitialRotSpeedVar = fInitialRotSpeedVar;
}

// @f4 0x142af39b0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedVarCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotSpeedVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotSpeedVarCtlr type by name.  src: STRING "NiPSysInitialRotSpeedVarCtlr"
void init_NiPSysInitialRotSpeedVarCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotSpeedVarCtlr_ms_RTTI, "NiPSysInitialRotSpeedVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
