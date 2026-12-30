// Functions of gamebryo/corelibs/nianimation/NiLightDimmerController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "types/NiRTTI.h"

// @f4 0x141c3c920  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:81
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiLightDimmerController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~Tls() {
        etMemContextS = prev;
    }
};

struct Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = NiLightDimmerController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}

// @f4 0x141c3ca00  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:96
void NiFloatInterpController_LoadBinary();

void NiLightDimmerController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}

// @f4 0x141c3ca10  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:101
void NiFloatInterpController_LinkObject();

void NiLightDimmerController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}

// @f4 0x141c3ca20  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:106
unsigned char NiFloatInterpController_RegisterStreamables();

bool NiLightDimmerController_RegisterStreamables()
{
    unsigned char result = NiFloatInterpController_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c3ca40  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:114
void NiFloatInterpController_SaveBinary();

void NiLightDimmerController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}

// @f4 0x141c3ca50  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:120
unsigned char NiFloatInterpController_IsEqual();

bool NiLightDimmerController_IsEqual()
{
    unsigned char result = NiFloatInterpController_IsEqual();
    return result != 0;
}

// @f4 0x141c3ca70  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:93
namespace ns_NiLightDimmerController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiLightDimmerController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a NiLightDimmerController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightDimmerController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = NiLightDimmerController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiLightDimmerController_CreateObject

// @f4 0x141c3cb20  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:25
namespace ns_NiLightDimmerController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiLightDimmerController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiLightDimmerController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiLightDimmerController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = NiLightDimmerController_vftable;
    return this;
}
}   // namespace ns_NiLightDimmerController_ctor

// @f4 0x141c3cb50  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:30
namespace ns_NiLightDimmerController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiLightDimmerController
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* m_spInterpolator;
};
extern void* NiLightDimmerController_vftable[];
void NiTimeController_dtor(NiLightDimmerController* apThis);

void NiLightDimmerController_dtor(NiLightDimmerController* apThis)
{
	apThis->pVtable = NiLightDimmerController_vftable;
	if (NiRefObject* p48 = apThis->m_spInterpolator)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiLightDimmerController_dtor

// @f4 0x141c3cb90  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:40
namespace ns_NiLightDimmerController_Update {
extern float NiInterpController_INVALID_TIME;extern float real_437f0000;struct Data{unsigned field000;unsigned field004;unsigned field008;unsigned field00c;unsigned field010;unsigned field014;unsigned field018;unsigned field01c;unsigned field020;unsigned field024;unsigned field028;unsigned field02c;unsigned field030;unsigned field034;unsigned field038;unsigned field03c;unsigned field040;unsigned field044;unsigned field048;unsigned field04c;unsigned field050;unsigned field054;unsigned field058;unsigned field05c;unsigned field060;unsigned field064;unsigned field068;unsigned field06c;unsigned field070;unsigned field074;unsigned field078;unsigned field07c;unsigned field080;unsigned field084;unsigned field088;unsigned field08c;unsigned field090;unsigned field094;unsigned field098;unsigned field09c;unsigned field0a0;unsigned field0a4;unsigned field0a8;unsigned field0ac;unsigned field0b0;unsigned field0b4;unsigned field0b8;unsigned field0bc;unsigned field0c0;unsigned field0c4;unsigned field0c8;unsigned field0cc;unsigned field0d0;unsigned field0d4;unsigned field0d8;unsigned field0dc;unsigned field0e0;unsigned field0e4;unsigned field0e8;unsigned field0ec;unsigned field0f0;unsigned field0f4;unsigned field0f8;unsigned field0fc;unsigned field100;unsigned field104;unsigned field108;unsigned field10c;unsigned field110;unsigned field114;unsigned field118;unsigned field11c;unsigned field120;unsigned field124;unsigned field128;unsigned field12c;unsigned field130;unsigned field134;unsigned field138;unsigned field13c;unsigned field140;float value;};struct NiObject{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual void v4();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual void IsGeometry();virtual void IsTriStrips();virtual void IsTriShape();virtual void IsDynamicTriShape();virtual void IsSegmentedTriShape();virtual void IsSubIndexTriShape();virtual void IsNiGeometry();virtual void IsNiTriBasedGeom();virtual void IsNiTriShape();virtual void IsParticlesGeom();virtual void IsParticleSystem();virtual void IsLinesGeom();virtual Data* GetData();};struct NiInterpolator{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual void v4();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual void IsGeometry();virtual void IsTriStrips();virtual void IsTriShape();virtual void IsDynamicTriShape();virtual void IsSegmentedTriShape();virtual void IsSubIndexTriShape();virtual void IsNiGeometry();virtual void IsNiTriBasedGeom();virtual void IsNiTriShape();virtual void IsParticlesGeom();virtual void IsParticleSystem();virtual void IsLinesGeom();virtual void IsLight();virtual void IsBhkNiCollisionObject();virtual void IsBhkBlendCollisionObject();virtual void IsBhkRigidBody();virtual void IsBhkLimitedHingeConstraint();virtual void IsbhkNPCollisionObject();virtual void CreateClone();virtual void LoadBinary();virtual void LinkObject();virtual void RegisterStreamables();virtual void SaveBinary();virtual void IsEqual();virtual void ProcessClone();virtual void PostLinkObject();virtual void StreamCanSkip();virtual void GetStreamableRTTI();virtual void GetBlockAllocationSize();virtual void GetGroup();virtual void SetGroup();virtual void IsNiControllerManager();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,NiObject*,float&);virtual void v45();virtual void IsBoolValueSupported();virtual void IsFloatValueSupported();virtual void IsQuaternionValueSupported();virtual void IsPoint3ValueSupported();virtual void IsColorAValueSupported();virtual void IsTransformValueSupported();virtual void Collapse();virtual void GuaranteeTimeRange();virtual void GetSequenceInterpolator();virtual void ResolveDependencies();virtual void SetUpDependencies();virtual bool AlwaysUpdate();};struct NiLightDimmerController{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;NiObject* target;void* field40;NiInterpolator* interpolator;bool NiTimeController_DontDoUpdate(float);void NiLightDimmerController_Update(float&);};void NiLightDimmerController::NiLightDimmerController_Update(float& UpdateData){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(UpdateData)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float fValue;if(interpolator->Update(time,target,fValue)){if(target)target->GetData()->value=fValue;}}}
}   // namespace ns_NiLightDimmerController_Update

// @f4 0x141c3cc30  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:35
namespace ns_NiLightDimmerController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo NiLight_ms_RTTI;
struct NiObjectNET
{
    virtual void slot0();
    virtual void DeleteThis();
    virtual TypeInfo* GetType();
};
struct NiLightDimmerController
{
    bool NiLightDimmerController_InterpTargetIsCorrectType(NiObjectNET* target) const;
};
bool NiLightDimmerController::NiLightDimmerController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (pkTarget)
    {
        const TypeInfo* type = pkTarget->GetType();
        if (type)
        {
            do
            {
                if (type == &NiLight_ms_RTTI)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace ns_NiLightDimmerController_InterpTargetIsCorrectType

// @f4 0x141c3cc80  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:68
// The dimmer of the controller's target light, when it has a target; otherwise leaves the value as it is.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
};

// src: RTTI (NiLight; base NiAVObject); the field as the NIF format names it (src: nif.xml (NifTools), Dimmer).
class NiLight : public NiObjectNET
{
public:
    unsigned char unknown010[0x134];
    float dimmer;   // 144
};

// src: RTTI (NiLightDimmerController; bases NiFloatInterpController ... NiTimeController); target after CommonLibF4
// NiTimeController.h
class NiLightDimmerController : public NiObject
{
public:
    void GetTargetFloatValue(float& value) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

void NiLightDimmerController::GetTargetFloatValue(float& value) const
{
    if (target)
        value = static_cast<NiLight*>(target)->dimmer;
}

// @f4 0x141c3cca0  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:93
void NiLightDimmerController_CreateObject();

void CreateNS_NiLightDimmerController_Create(void)
{
    NiLightDimmerController_CreateObject();
    return;
}

// @f4 0x141c3ccb0
namespace ns_NiFloatInterpController_dtor {
struct NiInterpolator
{
	virtual ~NiInterpolator() {}
	virtual void DeleteThis() {}
	long m_uiRefCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &m_uiRefCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct NiFloatInterpController
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t m_pkTarget;
	uint64_t m_spNext;
	NiInterpolator* m_spInterpolator;
};

extern "C" void NiTimeController_dtor(void* param);

void NiFloatInterpController_dtor(NiFloatInterpController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_NiFloatInterpController_dtor

// @f4 0x141c3cce0
namespace ns_NiLightDimmerController_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct NiLightDimmerController
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* m_spInterpolator;
};
extern void* NiLightDimmerController_vftable[];
void NiTimeController_dtor(NiLightDimmerController* apThis);

NiLightDimmerController* NiLightDimmerController_scalar_deleting_dtor(NiLightDimmerController* apThis, unsigned int auiFlags)
{
	apThis->pVtable = NiLightDimmerController_vftable;
	if (NiRefObject* p48 = apThis->m_spInterpolator)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_NiLightDimmerController_scalar_deleting_dtor

// @f4 0x141c3cd60  gamebryo/corelibs/nianimation/NiLightDimmerController.h:26
namespace ns_NiLightDimmerController_GetRTTI {
extern const NiRTTI NiLightDimmerController_ms_RTTI;

class NiLightDimmerController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightDimmerController::GetRTTI() const
{
    return &NiLightDimmerController_ms_RTTI;
}
}   // namespace ns_NiLightDimmerController_GetRTTI

// @f4 0x142af18f0  gamebryo/corelibs/nianimation/NiLightDimmerController.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightDimmerController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightDimmerController type by name.  src: STRING "NiLightDimmerController"
void init_NiLightDimmerController_ms_RTTI()
{
    NiRTTI_ctor(&NiLightDimmerController_ms_RTTI, "NiLightDimmerController", &NiFloatInterpController_ms_RTTI);
}
