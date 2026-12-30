// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "fields/NiPSysEmitter.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c71890  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:61
namespace ns_NiPSysEmitterSpeedCtlr_CreateClone {
// NiPSysEmitterSpeedCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterSpeedCtlr_vftable;  // NiPSysEmitterSpeedCtlr vtable


struct ContextSave_NiPSysEmitterSpeedCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterSpeedCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterSpeedCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterSpeedCtlr_CreateClone(NiPSysEmitterSpeedCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysEmitterSpeedCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterSpeedCtlr), 0, false);
	NiPSysEmitterSpeedCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterSpeedCtlr*)memory;
		clone->vtbl = &NiPSysEmitterSpeedCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterSpeedCtlr_CreateClone

// @f4 0x141c71970  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterSpeedCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c71980  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterSpeedCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c71990  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterSpeedCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c719a0  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterSpeedCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c719b0  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterSpeedCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c71a70  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:25
extern const char NiPSysEmitterSpeedCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysEmitterSpeedCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysEmitterSpeedCtlr_vftable;
    return self;
}

// @f4 0x141c71aa0  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:29
extern const char NiPSysEmitterSpeedCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysEmitterSpeedCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysEmitterSpeedCtlr_vftable;
    return self;
}

// @f4 0x141c71ad0  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:34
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

bool NiPSysEmitterSpeedCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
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

// @f4 0x141c71b70  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:48
namespace ns_NiPSysEmitterSpeedCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x34];
    uint32_t value; // 0x34
};

struct NiPSysEmitterSpeedCtlr
{
    void NiPSysEmitterSpeedCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysEmitterSpeedCtlr::NiPSysEmitterSpeedCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysEmitterSpeedCtlr_GetTargetFloatValue

// @f4 0x141c71b80  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:53
namespace ns_NiPSysEmitterSpeedCtlr_SetTargetFloatValue {
// NiPSysEmitterSpeedCtlr_SetTargetFloatValue: sets the float at +0x34 of the object held at +0x58.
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

struct NiPSysEmitterSpeedCtlr {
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

    void NiPSysEmitterSpeedCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysEmitterSpeedCtlr::NiPSysEmitterSpeedCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysEmitterSpeedCtlr_SetTargetFloatValue

// @f4 0x141c71b90  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:73
void NiPSysEmitterSpeedCtlr_CreateObject();

void CreateNS_NiPSysEmitterSpeedCtlr_Create(void)
{
    NiPSysEmitterSpeedCtlr_CreateObject();
    return;
}

// @f4 0x141c71ba0
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterSpeedCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c71bb0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterSpeedCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c71c10  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.h:26
namespace ns_NiPSysEmitterSpeedCtlr_GetRTTI {
extern const NiRTTI NiPSysEmitterSpeedCtlr_ms_RTTI;

class NiPSysEmitterSpeedCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterSpeedCtlr::GetRTTI() const
{
    return &NiPSysEmitterSpeedCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterSpeedCtlr_GetRTTI

// @f4 0x141c71c20  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:16
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    unsigned char pad30;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    float unk34;
};

float NiPSysEmitter_GetSpeed(C* self)
{
    return self->unk34;
}

// @f4 0x141c71c30  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:21
// movss dword ptr [rcx + 0x34], xmm1. // src: reasoned name

void NiPSysEmitter_SetSpeed(void* self, float fSpeed)
{
    ((fields::NiPSysEmitter *)self)->m_fSpeed = fSpeed;
}

// @f4 0x142af3550  gamebryo/corelibs/niparticle/NiPSysEmitterSpeedCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterSpeedCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterSpeedCtlr type by name.  src: STRING "NiPSysEmitterSpeedCtlr"
void init_NiPSysEmitterSpeedCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterSpeedCtlr_ms_RTTI, "NiPSysEmitterSpeedCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
