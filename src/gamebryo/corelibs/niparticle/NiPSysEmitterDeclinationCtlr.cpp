// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c70290  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:61
namespace ns_NiPSysEmitterDeclinationCtlr_CreateClone {
// NiPSysEmitterDeclinationCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterDeclinationCtlr_vftable;  // NiPSysEmitterDeclinationCtlr vtable


struct ContextSave_NiPSysEmitterDeclinationCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterDeclinationCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterDeclinationCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterDeclinationCtlr_CreateClone(NiPSysEmitterDeclinationCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysEmitterDeclinationCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterDeclinationCtlr), 0, false);
	NiPSysEmitterDeclinationCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterDeclinationCtlr*)memory;
		clone->vtbl = &NiPSysEmitterDeclinationCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_CreateClone

// @f4 0x141c70370  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterDeclinationCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c70380  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterDeclinationCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c70390  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:86
namespace ns_NiPSysEmitterDeclinationCtlr_RegisterStreamables {
// src: PC_PDB_2019 0x141c70390
class NiObject;

// src: PC_PDB_2019 0x141c7ffc0
class NiPSysModifierFloatCtlr
{
public:
    virtual bool NiPSysModifierFloatCtlr_RegisterStreamables(NiObject& pkObject);
};

class NiPSysEmitterDeclinationCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual bool NiPSysModifierFloatCtlr_RegisterStreamables(NiObject& pkObject) override;
};

// src: PC_PDB_2019 0x141c70390
bool NiPSysEmitterDeclinationCtlr::NiPSysModifierFloatCtlr_RegisterStreamables(NiObject& kStream)
{
    return NiPSysModifierFloatCtlr::NiPSysModifierFloatCtlr_RegisterStreamables(kStream);
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_RegisterStreamables

// @f4 0x141c703a0  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterDeclinationCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c703b0  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:96
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterDeclinationCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}

// @f4 0x141c70470  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:25
namespace ns_NiPSysEmitterDeclinationCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysEmitterDeclinationCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterDeclinationCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterDeclinationCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysEmitterDeclinationCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_ctor_char

// @f4 0x141c704a0  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:29
namespace ns_NiPSysEmitterDeclinationCtlr_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysEmitterDeclinationCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterDeclinationCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterDeclinationCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = NiPSysEmitterDeclinationCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_ctor

// @f4 0x141c704d0  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:34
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

extern PSysCtlrRTTI NiPSysEmitter_ms_RTTI;  // NiPSysEmitter::ms_RTTI

// src: RTTI (.?AVNiPSysEmitterDeclinationCtlr@@, a NiPSysModifierCtlr); fields from this function, names from the modding community
struct NiPSysEmitterDeclinationCtlrView {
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

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysEmitterDeclinationCtlrView* controller, PSysCtlrSystem* target);  // NiPSysModifierCtlr::InterpTargetIsCorrectType (base)

// src: modding community (NiInterpController::InterpTargetIsCorrectType, slot 63, overridden by NiPSysEmitterDeclinationCtlr) and RTTI.
// The target must pass the base check and have a modifier of this controller's name that is a NiPSysEmitter.
bool InterpTargetIsCorrectType(NiPSysEmitterDeclinationCtlrView* controller, PSysCtlrSystem* target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, target)) {
        return false;
    }
    PSysCtlrModifier* modifier = GetModifierByName(target, controller->modifierName);
    if (!modifier) {
        return false;
    }
    return IsKindOf(&NiPSysEmitter_ms_RTTI, modifier);
}

// @f4 0x141c70570  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:48
namespace ns_NiPSysEmitterDeclinationCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct NiPSysEmitterDeclinationCtlr
{
    void NiPSysEmitterDeclinationCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysEmitterDeclinationCtlr::NiPSysEmitterDeclinationCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_GetTargetFloatValue

// @f4 0x141c70580  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:53
namespace ns_NiPSysEmitterDeclinationCtlr_SetTargetFloatValue {
// NiPSysEmitterDeclinationCtlr_SetTargetFloatValue: sets the float at +0x3C of the object held at +0x58.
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

struct NiPSysEmitterDeclinationCtlr {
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

    void NiPSysEmitterDeclinationCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysEmitterDeclinationCtlr::NiPSysEmitterDeclinationCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_SetTargetFloatValue

// @f4 0x141c70590  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:73
void NiPSysEmitterDeclinationCtlr_CreateObject();

void CreateNS_NiPSysEmitterDeclinationCtlr_Create(void)
{
    NiPSysEmitterDeclinationCtlr_CreateObject();
    return;
}

// @f4 0x141c705a0
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterDeclinationCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c705b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterDeclinationCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c70620  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.h:24
namespace ns_NiPSysEmitterDeclinationCtlr_GetRTTI {
extern const NiRTTI NiPSysEmitterDeclinationCtlr_ms_RTTI;

class NiPSysEmitterDeclinationCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterDeclinationCtlr::GetRTTI() const
{
    return &NiPSysEmitterDeclinationCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterDeclinationCtlr_GetRTTI

// @f4 0x141c70630  gamebryo/corelibs/niparticle/NiPSysEmitter.inl:41
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; int f038;
    float value;
};

// src: reasoned - float accessor at offset 0x3c
void NiPSysEmitter_SetDeclination(Self* self, float value)
{
    self->value = value;
}

// @f4 0x142af32b0  gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterDeclinationCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterDeclinationCtlr type by name.  src: STRING "NiPSysEmitterDeclinationCtlr"
void init_NiPSysEmitterDeclinationCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterDeclinationCtlr_ms_RTTI, "NiPSysEmitterDeclinationCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
