// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>
#include "types/NiCloningProcess.h"
#include "types/NiPSysModifier.h"
#include "types/NiRTTI.h"
#include "types/NiPSysFieldModifier.h"

// @f4 0x141c67a40  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:62
namespace ns_NiPSysAirFieldAirFrictionCtlr_CreateClone {
// NiPSysAirFieldAirFrictionCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysAirFieldAirFrictionCtlr_vftable;  // NiPSysAirFieldAirFrictionCtlr vtable


struct ContextSave_NiPSysAirFieldAirFrictionCtlr_CreateClone
{
	explicit ContextSave_NiPSysAirFieldAirFrictionCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysAirFieldAirFrictionCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysAirFieldAirFrictionCtlr_CreateClone(NiPSysAirFieldAirFrictionCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysAirFieldAirFrictionCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysAirFieldAirFrictionCtlr), 0, false);
	NiPSysAirFieldAirFrictionCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysAirFieldAirFrictionCtlr*)memory;
		clone->vtbl = &NiPSysAirFieldAirFrictionCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysAirFieldAirFrictionCtlr_CreateClone

// @f4 0x141c67b20  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:77
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysAirFieldAirFrictionCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c67b30  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:82
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysAirFieldAirFrictionCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c67b40  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:87
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysAirFieldAirFrictionCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c67b50  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:92
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysAirFieldAirFrictionCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c67b60  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:97
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysAirFieldAirFrictionCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c67b70  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:74
namespace ns_NiPSysAirFieldAirFrictionCtlr_CreateObject {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct NiPSysAirFieldAirFrictionCtlr;

void NiPSysModifierFloatCtlr_ctor(NiPSysAirFieldAirFrictionCtlr* controller) throw(); // base class constructor

// src: RTTI
struct NiPSysAirFieldAirFrictionCtlr
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysAirFieldAirFrictionCtlr() {}
    virtual void unk00();

    uint8_t unk08[0x58];
};

// Creates a controller in memory context 0x3E.
NiPSysAirFieldAirFrictionCtlr* NiPSysAirFieldAirFrictionCtlr_CreateObject()
{
    MemoryContextScope scope(0x3E);
    NiPSysAirFieldAirFrictionCtlr* controller =
        static_cast<NiPSysAirFieldAirFrictionCtlr*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiPSysAirFieldAirFrictionCtlr), 0, false));
    if (controller)
    {
        NiPSysModifierFloatCtlr_ctor(controller);
        controller->NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr();
        return controller;
    }
    return NULL;
}
}   // namespace ns_NiPSysAirFieldAirFrictionCtlr_CreateObject

// @f4 0x141c67c20  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:26
namespace ns_NiPSysAirFieldAirFrictionCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysAirFieldAirFrictionCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldAirFrictionCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldAirFrictionCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysAirFieldAirFrictionCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysAirFieldAirFrictionCtlr_ctor_char

// @f4 0x141c67c50  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:30
namespace ns_NiPSysAirFieldAirFrictionCtlr_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysAirFieldAirFrictionCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldAirFrictionCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldAirFrictionCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = NiPSysAirFieldAirFrictionCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysAirFieldAirFrictionCtlr_ctor

// @f4 0x141c67c80  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:35
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct PSysCtlrRTTI {
    const char* name;
    const PSysCtlrRTTI* base;
};

// src: modding community (Gamebryo NiPSysModifier: GetRTTI is vtable slot 2, its name at +0x10)
class PSysCtlrModifier {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const PSysCtlrRTTI* GetRTTI();  // slot 2

    void* unk08;
    const char* name;  // 10 (a pooled string: equal names share one pointer)
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct PSysCtlrModifierNode {
    PSysCtlrModifierNode* next;      // 00
    PSysCtlrModifierNode* previous;  // 08
    PSysCtlrModifier* element;       // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline PSysCtlrModifier* const& GetNext(PSysCtlrModifierNode*& position)
{
    PSysCtlrModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct PSysCtlrSystem {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    PSysCtlrModifierNode* modifiers;  // 170
};

// src: modding community (Gamebryo NiParticleSystem::GetModifierByName, inlined)
inline PSysCtlrModifier* GetModifierByName(PSysCtlrSystem* system, const char* const& name)
{
    PSysCtlrModifierNode* position = system->modifiers;
    while (position) {
        PSysCtlrModifier* modifier = GetNext(position);
        if (modifier && modifier->name == name) {
            return modifier;
        }
    }
    return 0;
}

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const PSysCtlrRTTI* rtti, PSysCtlrModifier* object)
{
    if (!object) {
        return false;
    }
    for (const PSysCtlrRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

extern PSysCtlrRTTI NiPSysAirFieldModifier_ms_RTTI;  // NiPSysAirFieldModifier::ms_RTTI

// src: RTTI (.?AVNiPSysAirFieldAirFrictionCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldAirFrictionCtlrView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* modifierName;  // 50
};

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysAirFieldAirFrictionCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldAirFrictionCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldAirFrictionCtlrView* controller, PSysCtlrSystem* target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&NiPSysAirFieldModifier_ms_RTTI, modifier);
}

// @f4 0x141c67d20  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:49
namespace ns_NiPSysAirFieldAirFrictionCtlr_GetTargetFloatValue {
// The air friction of the controlled air field.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (NiPSysAirFieldModifier); the fields as the NIF format names them (src: nif.xml (NifTools), Air Friction,
// Inherit Velocity, Spread).
class NiPSysAirFieldModifier : public NiPSysFieldModifier
{
public:
    unsigned char unknown050[0x28];
    float airFriction;       // 078
    float inheritVelocity;   // 07C
    unsigned char unknown080[0x4];
    float spread;            // 084
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysAirFieldAirFrictionCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldAirFrictionCtlr : public NiPSysModifierCtlr
{
public:
    void GetTargetFloatValue(float& value) const;
};

void NiPSysAirFieldAirFrictionCtlr::GetTargetFloatValue(float& fValue) const
{
    fValue = static_cast<NiPSysAirFieldModifier*>(modifier)->airFriction;
}
}   // namespace ns_NiPSysAirFieldAirFrictionCtlr_GetTargetFloatValue

// @f4 0x141c67d60  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:74
void NiPSysAirFieldAirFrictionCtlr_CreateObject();

void CreateNS_NiPSysAirFieldAirFrictionCtlr_Create(void)
{
    NiPSysAirFieldAirFrictionCtlr_CreateObject();
    return;
}

// @f4 0x141c67d70
void NiPSysModifierCtlr_dtor();

void NiPSysAirFieldAirFrictionCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c67d80
void NiPSysModifierCtlr_dtor();

void NiPSysModifierFloatCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c67d90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysAirFieldAirFrictionCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c67e00  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.h:24
namespace ns_NiPSysAirFieldAirFrictionCtlr_GetRTTI {
extern const NiRTTI NiPSysAirFieldAirFrictionCtlr_ms_RTTI;

class NiPSysAirFieldAirFrictionCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldAirFrictionCtlr::GetRTTI() const
{
    return &NiPSysAirFieldAirFrictionCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysAirFieldAirFrictionCtlr_GetRTTI

// @f4 0x142af2d50  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAirFieldAirFrictionCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldAirFrictionCtlr type by name.  src: STRING "NiPSysAirFieldAirFrictionCtlr"
void init_NiPSysAirFieldAirFrictionCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAirFieldAirFrictionCtlr_ms_RTTI, "NiPSysAirFieldAirFrictionCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
