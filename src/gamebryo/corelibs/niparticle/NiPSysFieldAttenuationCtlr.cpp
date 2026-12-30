// Functions of gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "fields/NiPSysFieldModifier.h"

// @f4 0x141c71c40  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:61
namespace ns_NiPSysFieldAttenuationCtlr_CreateClone {
// NiPSysFieldAttenuationCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysFieldAttenuationCtlr_vftable;  // NiPSysFieldAttenuationCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysFieldAttenuationCtlr_CreateClone
{
	explicit ContextSave_NiPSysFieldAttenuationCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysFieldAttenuationCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldAttenuationCtlr_CreateClone(NiPSysFieldAttenuationCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysFieldAttenuationCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysFieldAttenuationCtlr), 0, false);
	NiPSysFieldAttenuationCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysFieldAttenuationCtlr*)memory;
		clone->vtbl = &NiPSysFieldAttenuationCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysFieldAttenuationCtlr_CreateClone

// @f4 0x141c71d20  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldAttenuationCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c71d30  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldAttenuationCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c71d40  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:86
namespace ns_NiPSysFieldAttenuationCtlr_RegisterStreamables {
// src: PC_PDB_2019 0x141c71d40
class NiStream;

// src: PC_PDB_2019 0x141c7ffc0
class NiPSysModifierFloatCtlr
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiPSysFieldAttenuationCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c71d40
bool NiPSysFieldAttenuationCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}
}   // namespace ns_NiPSysFieldAttenuationCtlr_RegisterStreamables

// @f4 0x141c71d50  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldAttenuationCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c71d60  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldAttenuationCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c71e20  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:25
namespace ns_NiPSysFieldAttenuationCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysFieldAttenuationCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysFieldAttenuationCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysFieldAttenuationCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysFieldAttenuationCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysFieldAttenuationCtlr_ctor_char

// @f4 0x141c71e50  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:29
extern const char NiPSysFieldAttenuationCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysFieldAttenuationCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysFieldAttenuationCtlr_vftable;
    return self;
}

// @f4 0x141c71e80  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:34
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

bool NiPSysFieldAttenuationCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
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

// @f4 0x141c71f20  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:48
namespace ns_NiPSysFieldAttenuationCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct NiPSysFieldAttenuationCtlr
{
    void NiPSysFieldAttenuationCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysFieldAttenuationCtlr_GetTargetFloatValue

// @f4 0x141c71f30  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:53
namespace ns_NiPSysFieldAttenuationCtlr_SetTargetFloatValue {
// NiPSysFieldAttenuationCtlr_SetTargetFloatValue: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t unk38;  // 38
    float    value;  // 3C
};

struct NiPSysFieldAttenuationCtlr {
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

    void NiPSysFieldAttenuationCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysFieldAttenuationCtlr::NiPSysFieldAttenuationCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysFieldAttenuationCtlr_SetTargetFloatValue

// @f4 0x141c71f40  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:73
void NiPSysFieldAttenuationCtlr_CreateObject();

void CreateNS_NiPSysFieldAttenuationCtlr_Create(void)
{
    NiPSysFieldAttenuationCtlr_CreateObject();
    return;
}

// @f4 0x141c71f50
void NiPSysModifierCtlr_dtor();

void NiPSysFieldAttenuationCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c71f60
class NiPSysFieldAttenuationCtlr;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiPSysModifierCtlr_dtor(NiPSysFieldAttenuationCtlr* controller);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiPSysFieldAttenuationCtlr* NiPSysFieldAttenuationCtlr_scalar_deleting_dtor(NiPSysFieldAttenuationCtlr* controller, uint32_t flags)
{
    NiPSysModifierCtlr_dtor(controller);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, controller, false);
    }
    return controller;
}

// @f4 0x141c71fd0  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.h:24
namespace ns_NiPSysFieldAttenuationCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysFieldAttenuationCtlr_ms_RTTI;

class NiPSysFieldAttenuationCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldAttenuationCtlr::GetRTTI() const
{
    return &NiPSysFieldAttenuationCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysFieldAttenuationCtlr_GetRTTI

// @f4 0x141c71fe0  gamebryo/corelibs/niparticle/NiPSysFieldModifier.inl:41
// movss dword ptr [rcx + 0x3c], xmm1. // src: reasoned name

void NiPSysFieldModifier_SetAttenuation(void* self, float fAttenuation)
{
    ((fields::NiPSysFieldModifier *)self)->m_fAttenuation = fAttenuation;
}

// @f4 0x142af35c0  gamebryo/corelibs/niparticle/NiPSysFieldAttenuationCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldAttenuationCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldAttenuationCtlr type by name.  src: STRING "NiPSysFieldAttenuationCtlr"
void init_NiPSysFieldAttenuationCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldAttenuationCtlr_ms_RTTI, "NiPSysFieldAttenuationCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
