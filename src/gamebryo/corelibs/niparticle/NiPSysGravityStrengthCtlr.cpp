// Functions of gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/DispatchObject.h"
#include "types/NiPSysGravityModifier.h"

// @f4 0x141c73510  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:61
namespace ns_NiPSysGravityStrengthCtlr_CreateClone {
// NiPSysGravityStrengthCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysGravityStrengthCtlr_vftable;  // NiPSysGravityStrengthCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysGravityStrengthCtlr_CreateClone
{
	explicit ContextSave_NiPSysGravityStrengthCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysGravityStrengthCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysGravityStrengthCtlr_CreateClone(NiPSysGravityStrengthCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysGravityStrengthCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysGravityStrengthCtlr), 0, false);
	NiPSysGravityStrengthCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysGravityStrengthCtlr*)memory;
		clone->vtbl = &NiPSysGravityStrengthCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_CreateClone

// @f4 0x141c735f0  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysGravityStrengthCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c73600  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysGravityStrengthCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c73610  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysGravityStrengthCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c73620  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysGravityStrengthCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c73630  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysGravityStrengthCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c736f0  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:25
extern const char NiPSysGravityStrengthCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysGravityStrengthCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysGravityStrengthCtlr_vftable;
    return self;
}

// @f4 0x141c73720  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:29
namespace ns_NiPSysGravityStrengthCtlr_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysGravityStrengthCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysGravityStrengthCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysGravityStrengthCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = NiPSysGravityStrengthCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_ctor

// @f4 0x141c73750  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:34
extern "C" extern const void* NiPSysGravityModifier_ms_RTTI[];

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

bool NiPSysGravityStrengthCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysGravityModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// @f4 0x141c737f0  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:48
struct Inner
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object
{
    void NiPSysGravityStrengthCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysGravityStrengthCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}

// @f4 0x141c73800  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:53
void NiPSysGravityStrengthCtlr_SetTargetFloatValue(void *object, float value) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 0x58);
  *reinterpret_cast<float *>(static_cast<char *>(nested) + 0x48) = value;
}

// @f4 0x141c73810  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:73
void NiPSysGravityStrengthCtlr_CreateObject();

void CreateNS_NiPSysGravityStrengthCtlr_Create(void)
{
    NiPSysGravityStrengthCtlr_CreateObject();
    return;
}

// @f4 0x141c73820
void NiPSysModifierCtlr_dtor();

void NiPSysGravityStrengthCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c73830
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysGravityStrengthCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c73890  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.h:24
namespace ns_NiPSysGravityStrengthCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysGravityStrengthCtlr_ms_RTTI;

class NiPSysGravityStrengthCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityStrengthCtlr::GetRTTI() const
{
    return &NiPSysGravityStrengthCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_GetRTTI

// @f4 0x141c738a0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.inl:46
namespace ns_NiPSysGravityModifier_GetStrength {
struct NiPSysGravityModifier {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float m_fStrength;
    float GetStrength();
};

// src: reasoned - float accessor at offset 0x48
float NiPSysGravityModifier::GetStrength()
{
    return m_fStrength;
}
}   // namespace ns_NiPSysGravityModifier_GetStrength

// @f4 0x141c738b0  gamebryo/corelibs/niparticle/NiPSysGravityModifier.inl:51

// src: reasoned - float accessor at offset 0x48
void NiPSysGravityModifier::SetStrength(float value)
{
    m_fStrength = value;
}

// @f4 0x142af3780  gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityStrengthCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityStrengthCtlr type by name.  src: STRING "NiPSysGravityStrengthCtlr"
void init_NiPSysGravityStrengthCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityStrengthCtlr_ms_RTTI, "NiPSysGravityStrengthCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
