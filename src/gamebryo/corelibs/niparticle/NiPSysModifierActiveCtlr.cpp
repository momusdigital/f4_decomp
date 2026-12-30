// Functions of gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "BSFixedString.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "NiObjectNET.h"
#include "types/NiInterpolator.h"
#include "types/NiRTTI.h"

// @f4 0x141c74e00  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:67
namespace ns_NiPSysModifierActiveCtlr_CreateClone {
class NiCloningProcess;
// NiPSysModifierActiveCtlr::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierBoolCtlr_ctor(void* self);
void NiPSysModifierBoolCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysModifierActiveCtlr_vftable;  // NiPSysModifierActiveCtlr vtable


struct ContextSave_NiPSysModifierActiveCtlr_CreateClone
{
	explicit ContextSave_NiPSysModifierActiveCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysModifierActiveCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysModifierActiveCtlr_CreateClone(NiPSysModifierActiveCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysModifierActiveCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysModifierActiveCtlr), 0, false);
	NiPSysModifierActiveCtlr* clone;
	if (memory) {
		NiPSysModifierBoolCtlr_ctor(memory);
		clone = (NiPSysModifierActiveCtlr*)memory;
		clone->vtbl = &NiPSysModifierActiveCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierBoolCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysModifierActiveCtlr_CreateClone

// @f4 0x141c74ee0  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:82
void NiPSysModifierBoolCtlr_LoadBinary();

void NiPSysModifierActiveCtlr_LoadBinary(void)
{
    NiPSysModifierBoolCtlr_LoadBinary();
    return;
}

// @f4 0x141c74ef0  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:87
void NiPSysModifierBoolCtlr_LinkObject();

void NiPSysModifierActiveCtlr_LinkObject(void)
{
    NiPSysModifierBoolCtlr_LinkObject();
    return;
}

// @f4 0x141c74f00  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:92
void NiPSysModifierBoolCtlr_RegisterStreamables();

void NiPSysModifierActiveCtlr_RegisterStreamables(void)
{
    NiPSysModifierBoolCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c74f10  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:97
namespace ns_NiPSysModifierActiveCtlr_SaveBinary {
// src: PC_PDB_2019 0x141c74f10

class NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream);
};

class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c74f10
void NiPSysModifierActiveCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}
}   // namespace ns_NiPSysModifierActiveCtlr_SaveBinary

// @f4 0x141c74f20  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:102
void NiPSysModifierBoolCtlr_IsEqual();

void NiPSysModifierActiveCtlr_IsEqual(void)
{
    NiPSysModifierBoolCtlr_IsEqual();
    return;
}

// @f4 0x141c74fe0  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:24
namespace ns_NiPSysModifierActiveCtlr_ctor_char {
// Particle-system controller that switches a modifier on and off.  src: RTTI
class NiPSysModifierActiveCtlr {
public:
    NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr_ctor_char();

    const void* const* vtable;
};

extern const void* NiPSysModifierActiveCtlr_vftable[];

// NiPSysModifierBoolCtlr constructor.
void NiPSysModifierBoolCtlr_ctor_char(NiPSysModifierActiveCtlr* controller);

// Constructor: builds the bool-controller base, then installs this class's vtable.
NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr_ctor_char()
{
    NiPSysModifierBoolCtlr_ctor_char(this);
    vtable = NiPSysModifierActiveCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysModifierActiveCtlr_ctor_char

// @f4 0x141c75010  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:28
namespace ns_NiPSysModifierActiveCtlr_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysModifierActiveCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysModifierActiveCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierBoolCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysModifierActiveCtlr_ctor()
{
    NiPSysModifierBoolCtlr_ctor(this);
    vftable = NiPSysModifierActiveCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysModifierActiveCtlr_ctor

// @f4 0x141c75040  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:33
namespace ns_NiPSysModifierActiveCtlr_InterpTargetIsCorrectType {

// src: reasoned layout. A particle-system modifier: its name.
struct NiPSysModifier {
    void* unk00;
    void* unk08;
    const char* name;  // 10
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct ModifierListNode {
    ModifierListNode* next;     // 00
    ModifierListNode* previous; // 08
    NiPSysModifier* element;    // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline NiPSysModifier* const& GetNext(ModifierListNode*& position)
{
    NiPSysModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
class NiParticlesData;
struct NiParticleSystem {
    void* unk000;
    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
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
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* spSkinInstance_m_pObject;
    void* pRendererData;
    void* uiVertexDesc;
    void* unk158;
    NiParticlesData* m_spModelData_m_pObject;
    void* unk168;
    ModifierListNode* modifiers;  // 170
};

// src: RTTI (.?AVNiPSysModifierActiveCtlr@@); fields from this function
class NiPSysModifierActiveCtlr {
public:
    virtual ~NiPSysModifierActiveCtlr();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    NiInterpolator* m_spInterpolator_m_pObject;
    const char* modifierName;  // 50
};

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target);  // the base type check

// src: modding community (NiTimeController::TargetIsRequiredType, slot 63, here NiPSysModifierCtlr's) and RTTI. The
// target must pass the base check and hold a modifier with the controller's modifier name.
bool TargetIsRequiredType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* pkTarget)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, pkTarget)) {
        return false;
    }
    ModifierListNode* node = pkTarget->modifiers;
    while (node) {
        NiPSysModifier* modifier = GetNext(node);
        if (modifier && modifier->name == controller->modifierName) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NiPSysModifierActiveCtlr_InterpTargetIsCorrectType

// @f4 0x141c750b0  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:49
// Whether the controlled modifier is active.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysModifierActiveCtlr; base NiPSysModifierBoolCtlr)
class NiPSysModifierActiveCtlr : public NiPSysModifierCtlr
{
public:
    void GetTargetBoolValue(bool& value) const;
};

void NiPSysModifierActiveCtlr::GetTargetBoolValue(bool& value) const
{
    value = modifier->active;
}

// @f4 0x141c750d0  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:55
namespace ns_NiPSysModifierActiveCtlr_SetTargetBoolValue {
// SetTargetBoolValue: NiPSysModifierActiveCtlr, virtual function slot 66.
class NiPSysModifier {
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Update();
    virtual void Initialize();
    virtual void HandleReset();
    virtual void SetActive(uint8_t active);

    char pad08[0x20];
    uint8_t m_bActive;     // 0x28
};

class NiPSysModifierActiveCtlr {
public:
    void SetTargetBoolValue(bool value);

    char pad[0x58];
    NiPSysModifier* target;     // 0x58
};

void NiPSysModifierActiveCtlr::SetTargetBoolValue(bool bValue)
{
    NiPSysModifier* t = target;
    if (t->m_bActive != bValue) {
        t->SetActive(bValue);
    }
}
}   // namespace ns_NiPSysModifierActiveCtlr_SetTargetBoolValue

// @f4 0x141c750f0  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:79
void NiPSysModifierActiveCtlr_CreateObject();

void CreateNS_NiPSysModifierActiveCtlr_Create(void)
{
    NiPSysModifierActiveCtlr_CreateObject();
    return;
}

// @f4 0x141c75100
void NiPSysModifierCtlr_dtor();

void NiPSysModifierActiveCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c75110
void NiPSysModifierCtlr_dtor();

void NiPSysModifierBoolCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c75120
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysModifierActiveCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c75190  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.h:26
namespace ns_NiPSysModifierActiveCtlr_GetRTTI {
extern const NiRTTI NiPSysModifierActiveCtlr_ms_RTTI;

class NiPSysModifierActiveCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierActiveCtlr::GetRTTI() const
{
    return &NiPSysModifierActiveCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysModifierActiveCtlr_GetRTTI

// @f4 0x142af3a20  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierActiveCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierBoolCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierActiveCtlr type by name.  src: STRING "NiPSysModifierActiveCtlr"
void init_NiPSysModifierActiveCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierActiveCtlr_ms_RTTI, "NiPSysModifierActiveCtlr", &NiPSysModifierBoolCtlr_ms_RTTI);
}
