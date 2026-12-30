// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "fields/NiPSysEmitter.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c709e0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:61
namespace ns_NiPSysEmitterInitialRadiusCtlr_CreateClone {
// NiPSysEmitterInitialRadiusCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterInitialRadiusCtlr_vftable;  // NiPSysEmitterInitialRadiusCtlr vtable


struct ContextSave_NiPSysEmitterInitialRadiusCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterInitialRadiusCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterInitialRadiusCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterInitialRadiusCtlr_CreateClone(NiPSysEmitterInitialRadiusCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysEmitterInitialRadiusCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterInitialRadiusCtlr), 0, false);
	NiPSysEmitterInitialRadiusCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterInitialRadiusCtlr*)memory;
		clone->vtbl = &NiPSysEmitterInitialRadiusCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_CreateClone

// @f4 0x141c70ac0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterInitialRadiusCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c70ad0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterInitialRadiusCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c70ae0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterInitialRadiusCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c70af0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterInitialRadiusCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c70b00  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterInitialRadiusCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c70bc0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:25
extern const char NiPSysEmitterInitialRadiusCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysEmitterInitialRadiusCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysEmitterInitialRadiusCtlr_vftable;
    return self;
}

// @f4 0x141c70bf0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:29
extern const char NiPSysEmitterInitialRadiusCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysEmitterInitialRadiusCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysEmitterInitialRadiusCtlr_vftable;
    return self;
}

// @f4 0x141c70c20  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:34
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

bool NiPSysEmitterInitialRadiusCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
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

// @f4 0x141c70cc0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:48
namespace ns_NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x5C];
    uint32_t value; // 0x5C
};

struct NiPSysEmitterInitialRadiusCtlr
{
    void NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysEmitterInitialRadiusCtlr::NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue

// @f4 0x141c70cd0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:53
namespace ns_NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue {
// NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue: sets the float at +0x5C of the object held at +0x58.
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
    uint32_t unk58;  // 58
    float    value;  // 5C
};

struct NiPSysEmitterInitialRadiusCtlr {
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

    void NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysEmitterInitialRadiusCtlr::NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue

// @f4 0x141c70ce0  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:73
void NiPSysEmitterInitialRadiusCtlr_CreateObject();

void CreateNS_NiPSysEmitterInitialRadiusCtlr_Create(void)
{
    NiPSysEmitterInitialRadiusCtlr_CreateObject();
    return;
}

// @f4 0x141c70cf0
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterInitialRadiusCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c70d00
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterInitialRadiusCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c70d70  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.h:24
namespace ns_NiPSysEmitterInitialRadiusCtlr_GetRTTI {
extern const NiRTTI NiPSysEmitterInitialRadiusCtlr_ms_RTTI;

class NiPSysEmitterInitialRadiusCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterInitialRadiusCtlr::GetRTTI() const
{
    return &NiPSysEmitterInitialRadiusCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_GetRTTI

// @f4 0x141c70d80  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:92
// movss dword ptr [rcx + 0x5c], xmm1. // src: reasoned name

void NiPSysEmitter_SetInitialRadius(void* self, float fInitialRadius)
{
    ((fields::NiPSysEmitter *)self)->m_fInitialRadius = fInitialRadius;
}

// @f4 0x142af3390  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterInitialRadiusCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterInitialRadiusCtlr type by name.  src: STRING "NiPSysEmitterInitialRadiusCtlr"
void init_NiPSysEmitterInitialRadiusCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterInitialRadiusCtlr_ms_RTTI, "NiPSysEmitterInitialRadiusCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
