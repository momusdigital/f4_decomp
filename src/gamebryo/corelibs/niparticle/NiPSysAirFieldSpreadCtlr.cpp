// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include "types/NiCloningProcess.h"
#include "types/NiPSysModifier.h"
#include "types/NiRTTI.h"
#include "types/NiPSysAirFieldSpreadCtlr.h"
#include "types/NiPSysFieldModifier.h"

// @f4 0x141c69b00  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:62
namespace ns_NiPSysAirFieldSpreadCtlr_CreateClone {
// NiPSysAirFieldSpreadCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysAirFieldSpreadCtlr_vftable;  // NiPSysAirFieldSpreadCtlr vtable


struct ContextSave_NiPSysAirFieldSpreadCtlr_CreateClone
{
	explicit ContextSave_NiPSysAirFieldSpreadCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysAirFieldSpreadCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysAirFieldSpreadCtlr_CreateClone(NiPSysAirFieldSpreadCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysAirFieldSpreadCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysAirFieldSpreadCtlr), 0, false);
	NiPSysAirFieldSpreadCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysAirFieldSpreadCtlr*)memory;
		clone->vtbl = &NiPSysAirFieldSpreadCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysAirFieldSpreadCtlr_CreateClone

// @f4 0x141c69be0  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:77
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysAirFieldSpreadCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c69bf0  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:82
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysAirFieldSpreadCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c69c00  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:87
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysAirFieldSpreadCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c69c10  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:92
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysAirFieldSpreadCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c69c20  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:97
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysAirFieldSpreadCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c69ce0  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:26
namespace ns_NiPSysAirFieldSpreadCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysAirFieldSpreadCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysAirFieldSpreadCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysAirFieldSpreadCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysAirFieldSpreadCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysAirFieldSpreadCtlr_ctor_char

// @f4 0x141c69d10  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:30
namespace ns_NiPSysAirFieldSpreadCtlr_ctor {
extern const void* NiPSysAirFieldSpreadCtlr_vftable;

struct NiPSysAirFieldSpreadCtlr
{
    const void* vtable;

    NiPSysAirFieldSpreadCtlr* NiPSysAirFieldSpreadCtlr_ctor();
};

void NiPSysModifierFloatCtlr_ctor(NiPSysAirFieldSpreadCtlr* controller);

NiPSysAirFieldSpreadCtlr* NiPSysAirFieldSpreadCtlr::NiPSysAirFieldSpreadCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vtable = &NiPSysAirFieldSpreadCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysAirFieldSpreadCtlr_ctor

// @f4 0x141c69d40  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:35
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

// src: RTTI (.?AVNiPSysAirFieldSpreadCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysAirFieldSpreadCtlrView {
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

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysAirFieldSpreadCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysAirFieldSpreadCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysAirFieldModifier.
bool InterpTargetIsCorrectType(NiPSysAirFieldSpreadCtlrView* controller, PSysCtlrSystem* target)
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

// @f4 0x141c69de0  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:49
namespace ns_NiPSysAirFieldSpreadCtlr_GetTargetFloatValue {
// The spread of the controlled air field.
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

// src: RTTI (NiPSysAirFieldSpreadCtlr; base NiPSysModifierFloatCtlr)
class NiPSysAirFieldSpreadCtlr : public NiPSysModifierCtlr
{
public:
    void GetTargetFloatValue(float& value) const;
};

void NiPSysAirFieldSpreadCtlr::GetTargetFloatValue(float& fValue) const
{
    fValue = static_cast<NiPSysAirFieldModifier*>(modifier)->spread;
}
}   // namespace ns_NiPSysAirFieldSpreadCtlr_GetTargetFloatValue

// @f4 0x141c69e40  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:74
void NiPSysAirFieldSpreadCtlr_CreateObject();

void CreateNS_NiPSysAirFieldSpreadCtlr_Create(void)
{
    NiPSysAirFieldSpreadCtlr_CreateObject();
    return;
}

// @f4 0x141c69e50
void NiPSysModifierCtlr_dtor();

void NiPSysAirFieldSpreadCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c69e60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysAirFieldSpreadCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c69ec0  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.h:24
extern const NiRTTI NiPSysAirFieldSpreadCtlr_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldSpreadCtlr::GetRTTI() const
{
    return &NiPSysAirFieldSpreadCtlr_ms_RTTI;
}

// @f4 0x141c69ed0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.inl:117
// NiPSysAirFieldModifier_GetSpread: returns the float at +0x84.
// src: reasoned (name unknown)
struct Object {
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
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84

    float NiPSysAirFieldModifier_GetSpread();
};

float Object::NiPSysAirFieldModifier_GetSpread()
{
    return value;
}

// @f4 0x142af2ea0  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:21
namespace ns_init_NiPSysAirFieldSpreadCtlr_ms_RTTI {

extern NiRTTI NiPSysAirFieldSpreadCtlr_ms_RTTI;
extern NiRTTI NiPSysModifierFloatCtlr_ms_RTTI;

void NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// Dynamic initializer: the class information of NiPSysAirFieldSpreadCtlr.
void init_NiPSysAirFieldSpreadCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAirFieldSpreadCtlr_ms_RTTI, "NiPSysAirFieldSpreadCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysAirFieldSpreadCtlr_ms_RTTI
