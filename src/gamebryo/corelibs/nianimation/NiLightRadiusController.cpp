// Functions of gamebryo/corelibs/nianimation/NiLightRadiusController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x141c3cd70  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:14
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiLightRadiusController_vftable[];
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
        obj->vtbl = NiLightRadiusController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}

// @f4 0x141c3ce50  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:77
void NiFloatInterpController_LoadBinary();

void NiLightRadiusController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}

// @f4 0x141c3ce60  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:84
void NiFloatInterpController_LinkObject();

void NiLightRadiusController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}

// @f4 0x141c3ce70  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:92
void NiFloatInterpController_RegisterStreamables();

void NiLightRadiusController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c3ce80  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:99
void NiFloatInterpController_SaveBinary();

void NiLightRadiusController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}

// @f4 0x141c3ce90  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:107
void NiFloatInterpController_IsEqual();

void NiLightRadiusController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}

// @f4 0x141c3cea0  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:15
namespace ns_NiLightRadiusController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiLightRadiusController_vftable[];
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

// Allocates and initializes a NiLightRadiusController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightRadiusController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = NiLightRadiusController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiLightRadiusController_CreateObject

// @f4 0x141c3cf50  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:19
namespace ns_NiLightRadiusController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiLightRadiusController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiLightRadiusController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiLightRadiusController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = NiLightRadiusController_vftable;
    return this;
}
}   // namespace ns_NiLightRadiusController_ctor

// @f4 0x141c3cf80  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:24
namespace ns_NiLightRadiusController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiLightRadiusController
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* m_spInterpolator;
};
extern void* NiLightRadiusController_vftable[];
void NiTimeController_dtor(NiLightRadiusController* apThis);

void NiLightRadiusController_dtor(NiLightRadiusController* apThis)
{
	apThis->pVtable = NiLightRadiusController_vftable;
	if (NiRefObject* p48 = apThis->m_spInterpolator)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiLightRadiusController_dtor

// @f4 0x141c3d0c0  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:62
namespace ns_NiLightRadiusController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiLight_ms_RTTI;
struct NiObjectNET { virtual void slot0(); virtual void DeleteThis(); virtual TypeInfo* getType(); };
struct NiLightRadiusController { bool NiLightRadiusController_InterpTargetIsCorrectType(NiObjectNET* object) const; };
// Checks the object's runtime type and its ancestors.
bool NiLightRadiusController::NiLightRadiusController_InterpTargetIsCorrectType(NiObjectNET* apTarget) const {
 if(apTarget) {
  TypeInfo* type=apTarget->getType();
  if(type) { do { if(type==&NiLight_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_NiLightRadiusController_InterpTargetIsCorrectType

// @f4 0x141c3d110  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:49
struct Data_141c3d110 {
    char unk000[0x138];
    unsigned int value;  // 138
};

struct Object_141c3d110 {
    char unk00[0x38];
    Data_141c3d110* data;  // 38
};

// src: reasoned; copies the data +0x138 value into *result when there is data. Name unknown.
void NiLightRadiusController_GetTargetFloatValue(const Object_141c3d110* object, unsigned int* result)
{
    Data_141c3d110* data = object->data;
    if (data) {
        *result = data->value;
    }
}

// @f4 0x141c3d130  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:15
void NiLightRadiusController_CreateObject();

void CreateNS_NiLightRadiusController_Create(void)
{
    NiLightRadiusController_CreateObject();
    return;
}

// @f4 0x141c3d140
namespace ns_NiLightRadiusController_scalar_deleting_dtor {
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

struct NiLightRadiusController
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* m_spInterpolator;
};
extern void* NiLightRadiusController_vftable[];
void NiTimeController_dtor(NiLightRadiusController* apThis);

NiLightRadiusController* NiLightRadiusController_scalar_deleting_dtor(NiLightRadiusController* apThis, unsigned int auiFlags)
{
	apThis->pVtable = NiLightRadiusController_vftable;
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
}   // namespace ns_NiLightRadiusController_scalar_deleting_dtor

// @f4 0x141c3d1c0  gamebryo/corelibs/nianimation/NiLightRadiusController.h:23
namespace ns_NiLightRadiusController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiLightRadiusController_ms_RTTI;

class NiLightRadiusController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightRadiusController::GetRTTI() const
{
    return &NiLightRadiusController_ms_RTTI;
}
}   // namespace ns_NiLightRadiusController_GetRTTI

// @f4 0x142af1960  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:13
// The engine's type description; only its address is used here.
struct NiRTTI;

// Description of a light-radius controller type.
extern NiRTTI NiLightRadiusController_ms_RTTI;
// Description of the float-controller base type.
extern NiRTTI NiFloatInterpController_ms_RTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* typeInfo, const char* name, const NiRTTI* baseTypeInfo);

// Initialise the type description of the light-radius controller.
void init_NiLightRadiusController_ms_RTTI()
{
    NiRTTI_ctor(&NiLightRadiusController_ms_RTTI, "NiLightRadiusController", &NiFloatInterpController_ms_RTTI);
}
