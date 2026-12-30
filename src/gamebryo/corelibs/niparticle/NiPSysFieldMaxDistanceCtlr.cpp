// Functions of gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "shared/DispatchObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiPSysModifier.h"
#include "types/NiRTTI.h"

// @f4 0x141c723a0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:61
namespace ns_NiPSysFieldMaxDistanceCtlr_CreateClone {
// NiPSysFieldMaxDistanceCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysFieldMaxDistanceCtlr_vftable;  // NiPSysFieldMaxDistanceCtlr vtable


struct ContextSave_NiPSysFieldMaxDistanceCtlr_CreateClone
{
	explicit ContextSave_NiPSysFieldMaxDistanceCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysFieldMaxDistanceCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldMaxDistanceCtlr_CreateClone(NiPSysFieldMaxDistanceCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysFieldMaxDistanceCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysFieldMaxDistanceCtlr), 0, false);
	NiPSysFieldMaxDistanceCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysFieldMaxDistanceCtlr*)memory;
		clone->vtbl = &NiPSysFieldMaxDistanceCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysFieldMaxDistanceCtlr_CreateClone

// @f4 0x141c72480  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldMaxDistanceCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c72490  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldMaxDistanceCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c724a0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysFieldMaxDistanceCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c724b0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldMaxDistanceCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c724c0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldMaxDistanceCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c72580  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:25
extern const char NiPSysFieldMaxDistanceCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysFieldMaxDistanceCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysFieldMaxDistanceCtlr_vftable;
    return self;
}

// @f4 0x141c725b0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:29
extern const char NiPSysFieldMaxDistanceCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysFieldMaxDistanceCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysFieldMaxDistanceCtlr_vftable;
    return self;
}

// @f4 0x141c725e0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:34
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

bool NiPSysFieldMaxDistanceCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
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

// @f4 0x141c72680  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:48
struct Inner
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

struct Object
{
    void NiPSysFieldMaxDistanceCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysFieldMaxDistanceCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}

// @f4 0x141c72690  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:53
// Sets the controlled field's maximum distance, and its square.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiPSysFieldModifier); the field as the NIF format names it (src: nif.xml (NifTools), Max Distance), with
// its square after it (our own words).
class NiPSysFieldModifier : public NiPSysModifier
{
public:
    unsigned char unknown030[0x14];
    float maxDistance;          // 044
    float maxDistanceSquared;   // 048
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysFieldMaxDistanceCtlr; base NiPSysModifierFloatCtlr)
class NiPSysFieldMaxDistanceCtlr : public NiPSysModifierCtlr
{
public:
    void SetTargetFloatValue(float value);
};

void NiPSysFieldMaxDistanceCtlr::SetTargetFloatValue(float value)
{
    NiPSysFieldModifier* field = static_cast<NiPSysFieldModifier*>(modifier);
    field->maxDistance = value;
    field->maxDistanceSquared = value * value;
}

// @f4 0x141c726b0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:73
void NiPSysFieldMaxDistanceCtlr_CreateObject();

void CreateNS_NiPSysFieldMaxDistanceCtlr_Create(void)
{
    NiPSysFieldMaxDistanceCtlr_CreateObject();
    return;
}

// @f4 0x141c726c0
void NiPSysModifierCtlr_dtor();

void NiPSysFieldMaxDistanceCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c726d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysFieldMaxDistanceCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c72740  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.h:24
namespace ns_NiPSysFieldMaxDistanceCtlr_GetRTTI {
extern const NiRTTI NiPSysFieldMaxDistanceCtlr_ms_RTTI;

class NiPSysFieldMaxDistanceCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMaxDistanceCtlr::GetRTTI() const
{
    return &NiPSysFieldMaxDistanceCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysFieldMaxDistanceCtlr_GetRTTI

// @f4 0x141c72750  gamebryo/corelibs/niparticle/NiPSysFieldModifier.inl:61
// Stand-in for the object whose tracked value and its square are cached.
// src: reasoned from the accessed field offsets (0x44 / 0x48).
struct ValueCache {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;   // +0x40
    float value;      // +0x44: last assigned value
    float squared;    // +0x48: square of the last value
};

// Stores the value and caches its square.  src: NiPSysFieldModifier_SetMaxDistance (address).
void NiPSysFieldModifier_SetMaxDistance(ValueCache* self, float value)
{
    self->value = value;
    self->squared = value * value;
}

// @f4 0x142af36a0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldMaxDistanceCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldMaxDistanceCtlr type by name.  src: STRING "NiPSysFieldMaxDistanceCtlr"
void init_NiPSysFieldMaxDistanceCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldMaxDistanceCtlr_ms_RTTI, "NiPSysFieldMaxDistanceCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
