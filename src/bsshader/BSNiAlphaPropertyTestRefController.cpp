// Functions of bsshader/BSNiAlphaPropertyTestRefController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "types/NiStream.h"
#include "types/NiFloatInterpController.h"
#include "types/BSNiAlphaPropertyTestRefController.h"

// @f4 0x1428c6710  bsshader/BSNiAlphaPropertyTestRefController.cpp:21
namespace ns_BSNiAlphaPropertyTestRefController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSNiAlphaPropertyTestRefController_vftable[];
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
void* CreateGuardedProperty(void* self, void* kCloning) {
    Tls guard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSNiAlphaPropertyTestRefController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, kCloning);
    return obj;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_CreateClone

// @f4 0x1428c67f0  bsshader/BSNiAlphaPropertyTestRefController.cpp:35
void NiFloatInterpController_LoadBinary();

void BSNiAlphaPropertyTestRefController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}

// @f4 0x1428c6800  bsshader/BSNiAlphaPropertyTestRefController.cpp:42
// src: PC_PDB_2019 0x1428c6800



// src: PC_PDB_2019 0x1428c6800
void BSNiAlphaPropertyTestRefController::LinkObject(NiStream& arStream)
{
    NiFloatInterpController::LinkObject(arStream);
}

// @f4 0x1428c6810  bsshader/BSNiAlphaPropertyTestRefController.cpp:50
void NiFloatInterpController_RegisterStreamables();

void BSNiAlphaPropertyTestRefController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}

// @f4 0x1428c6820  bsshader/BSNiAlphaPropertyTestRefController.cpp:57
void NiFloatInterpController_SaveBinary();

void BSNiAlphaPropertyTestRefController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}

// @f4 0x1428c6830  bsshader/BSNiAlphaPropertyTestRefController.cpp:65
void NiFloatInterpController_IsEqual();

void BSNiAlphaPropertyTestRefController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}

// @f4 0x1428c6840  bsshader/BSNiAlphaPropertyTestRefController.cpp:22
namespace ns_BSNiAlphaPropertyTestRefController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* BSNiAlphaPropertyTestRefController_vftable[];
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

// Allocates and initializes a BSNiAlphaPropertyTestRefController instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSNiAlphaPropertyTestRefController()
{
    AutoTag guard(0x3b);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSNiAlphaPropertyTestRefController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_CreateObject

// @f4 0x1428c68f0  bsshader/BSNiAlphaPropertyTestRefController.cpp:82
namespace ns_BSNiAlphaPropertyTestRefController_Update {
extern float NiInterpController_INVALID_TIME;extern float real_437f0000;struct Target{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short field28;unsigned char value;};struct NiInterpolator{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual void v4();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual void IsGeometry();virtual void IsTriStrips();virtual void IsTriShape();virtual void IsDynamicTriShape();virtual void IsSegmentedTriShape();virtual void IsSubIndexTriShape();virtual void IsNiGeometry();virtual void IsNiTriBasedGeom();virtual void IsNiTriShape();virtual void IsParticlesGeom();virtual void IsParticleSystem();virtual void IsLinesGeom();virtual void IsLight();virtual void IsBhkNiCollisionObject();virtual void IsBhkBlendCollisionObject();virtual void IsBhkRigidBody();virtual void IsBhkLimitedHingeConstraint();virtual void IsbhkNPCollisionObject();virtual void CreateClone();virtual void LoadBinary();virtual void LinkObject();virtual void RegisterStreamables();virtual void SaveBinary();virtual void IsEqual();virtual void ProcessClone();virtual void PostLinkObject();virtual void StreamCanSkip();virtual void GetStreamableRTTI();virtual void GetBlockAllocationSize();virtual void GetGroup();virtual void SetGroup();virtual void IsNiControllerManager();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void IsBoolValueSupported();virtual void IsFloatValueSupported();virtual void IsQuaternionValueSupported();virtual void IsPoint3ValueSupported();virtual void IsColorAValueSupported();virtual void IsTransformValueSupported();virtual void Collapse();virtual void GuaranteeTimeRange();virtual void GetSequenceInterpolator();virtual void ResolveDependencies();virtual void SetUpDependencies();virtual bool AlwaysUpdate();};struct BSNiAlphaPropertyTestRefController{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;NiInterpolator* interpolator;bool NiTimeController_DontDoUpdate(float);void BSNiAlphaPropertyTestRefController_Update(float&);};void BSNiAlphaPropertyTestRefController::BSNiAlphaPropertyTestRefController_Update(float& arUpdateData){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(arUpdateData)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float fvalue;if(interpolator->Update(time,target,fvalue)){if(target){float limit=255.0f;if(fvalue>limit)fvalue=limit;else if(!(fvalue>=0))fvalue=0;target->value=(unsigned char)fvalue;}}}}
}   // namespace ns_BSNiAlphaPropertyTestRefController_Update

// @f4 0x1428c69a0  bsshader/BSNiAlphaPropertyTestRefController.cpp:113
namespace ns_BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiAlphaProperty_ms_RTTI;
struct NiObjectNET { virtual void slot0(); virtual void DeleteThis(); virtual TypeInfo* getType(); };
struct BSNiAlphaPropertyTestRefController { bool BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType(NiObjectNET* object) const; };
// Checks the object's runtime type and its ancestors.
bool BSNiAlphaPropertyTestRefController::BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType(NiObjectNET* apTarget) const {
 if(apTarget) {
  TypeInfo* type=apTarget->getType();
  if(type) { do { if(type==&NiAlphaProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType

// @f4 0x1428c69f0  bsshader/BSNiAlphaPropertyTestRefController.cpp:120
namespace ns_BSNiAlphaPropertyTestRefController_GetTargetFloatValue {
// Stand-in for the alpha property read by this controller.  src: RTTI / layout from the access at +0x2a
struct NiAlphaPropertyStub {
    uint8_t unk00[0x2a];
    uint8_t alpha;
};

// BSNiAlphaPropertyTestRefController, virtual function slot 64.  src: RTTI
class BSNiAlphaPropertyTestRefController {
    uint8_t unk00[0x38];
    NiAlphaPropertyStub* alphaProperty;
public:
    void GetTargetFloatValue(float* out);
};

void BSNiAlphaPropertyTestRefController::GetTargetFloatValue(float* arfValue) {
    NiAlphaPropertyStub* prop = alphaProperty;
    if (prop) {
        *arfValue = (float)prop->alpha;
    } else {
        *arfValue = 0.0f;
    }
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_GetTargetFloatValue

// @f4 0x1428c6a20  bsshader/BSNiAlphaPropertyTestRefController.cpp:22
void BSNiAlphaPropertyTestRefController_CreateObject();

void CreateNS_BSNiAlphaPropertyTestRefController_Create(void)
{
    BSNiAlphaPropertyTestRefController_CreateObject();
    return;
}

// @f4 0x1428c6a30  bsshader/BSNiAlphaPropertyTestRefController.h:33
// Base constructor of the object.
void NiFloatInterpController_ctor(ConstructedObject* object);

extern const char BSNiAlphaPropertyTestRefController_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNiAlphaPropertyTestRefController_ctor(ConstructedObject* object)
{
    NiFloatInterpController_ctor(object);
    object->vtable = &BSNiAlphaPropertyTestRefController_vftable;
    return object;
}

// @f4 0x1428c6a60
namespace ns_BSNiAlphaPropertyTestRefController_dtor {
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

struct BSNiAlphaPropertyTestRefController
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

void BSNiAlphaPropertyTestRefController_dtor(BSNiAlphaPropertyTestRefController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_dtor

// @f4 0x1428c6a90
namespace ns_BSNiAlphaPropertyTestRefController_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSNiAlphaPropertyTestRefController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_scalar_deleting_dtor

// @f4 0x1428c6b00  bsshader/BSNiAlphaPropertyTestRefController.h:26
namespace ns_BSNiAlphaPropertyTestRefController_GetRTTI {
class NiRTTI;
class BSNiAlphaPropertyTestRefController;
extern const NiRTTI BSNiAlphaPropertyTestRefController_ms_RTTI;

// src: RTTI identifies the receiver of BSNiAlphaPropertyTestRefController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNiAlphaPropertyTestRefController_GetRTTI(const BSNiAlphaPropertyTestRefController*)
{
    return &BSNiAlphaPropertyTestRefController_ms_RTTI;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_GetRTTI

// @f4 0x142b4fc20  bsshader/BSNiAlphaPropertyTestRefController.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNiAlphaPropertyTestRefController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiAlphaPropertyTestRefController type by name.  src: STRING "BSNiAlphaPropertyTestRefController"
void init_BSNiAlphaPropertyTestRefController_ms_RTTI()
{
    NiRTTI_ctor(&BSNiAlphaPropertyTestRefController_ms_RTTI, "BSNiAlphaPropertyTestRefController", &NiFloatInterpController_ms_RTTI);
}
