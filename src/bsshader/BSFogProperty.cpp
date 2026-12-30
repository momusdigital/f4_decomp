// Functions of bsshader/BSFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x14289a650  bsshader/BSFogProperty.cpp:86
namespace ns_BSFogProperty_CreateClone {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

NiObject* BSFogProperty_ctor(NiObject* self);

struct BSFogProperty {
    NiObject* BSFogProperty_CreateClone(void* arg);
};

void NiFogProperty_CopyMembers(BSFogProperty* self, NiObject* node, void* arg);

NiObject* BSFogProperty::BSFogProperty_CreateClone(void* arCloneData) {
    NiObject* mem = (NiObject*)Allocate(0x88);
    NiObject* node = mem ? BSFogProperty_ctor(mem) : 0;
    NiFogProperty_CopyMembers(this, node, arCloneData);
    return node;
}
}   // namespace ns_BSFogProperty_CreateClone

// @f4 0x14289a6f0  bsshader/BSFogProperty.cpp:35
namespace ns_BSFogProperty_ctor {
struct BSFogProperty;

struct BSFogProperty
{
    void* m0; // +0x0
    uint8_t pad8[0x24];
    float m_fDepth; // +0x2c
    uint8_t pad30[0x18];
    float fStartDistance; // +0x48
    int fEndDistance; // +0x4c
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    int kWaterColor_b; // +0x78
    int fPower; // +0x7c
    int fClamp; // +0x80
};

extern unsigned char BSFogProperty_vftable[];
void NiPlane_ctor(void*);
void NiFogProperty_ctor(void*);

void* BSFogProperty_ctor(BSFogProperty* apArg1)
{
    NiFogProperty_ctor(apArg1);
    apArg1->m0 = BSFogProperty_vftable;
    apArg1->m50 = 0;
    NiPlane_ctor(&apArg1->m58);
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = 0;
    apArg1->kWaterColor_b = 0;
    float value = apArg1->m_fDepth;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->fEndDistance = 0x48200000;
    apArg1->fPower = 0x3f800000;
    apArg1->fStartDistance = (1.0f - (value * 0.83f)) * 1.6384e+05f;
    apArg1->fClamp = 0x3f800000;
    return apArg1;
}
}   // namespace ns_BSFogProperty_ctor

// @f4 0x14289a7b0  bsshader/BSFogProperty.cpp:57
namespace ns_BSFogProperty_SetDepth {
struct BSFogProperty;

struct BSFogProperty
{
	char pad00[0x48];
	float fStartDistance;
	unsigned int fEndDistance;
    void SetDepth(float afArg1);
};

void BSFogProperty::SetDepth(float afDepth)
{
	fEndDistance = 0x48200000;
	fStartDistance = (1.0f - (afDepth * 0.83f)) * 163840.0f;
}
}   // namespace ns_BSFogProperty_SetDepth

// @f4 0x14289a7e0  bsshader/BSFogProperty.cpp:106
// Always false (a trivial override).
bool BSFogProperty_GetFog()
{
    return false;
}

// @f4 0x14289a7f0
namespace ns_BSFogProperty_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiObjectNET_dtor(void* object);

// src: RTTI (BSFogProperty, vtable slot 0 is its scalar deleting destructor)
class BSFogProperty
{
public:
	virtual ~BSFogProperty() { NiObjectNET_dtor(this); }

	void* BSFogProperty_scalar_deleting_dtor(unsigned int flags);
};

void* BSFogProperty::BSFogProperty_scalar_deleting_dtor(unsigned int flags)
{
	this->BSFogProperty::~BSFogProperty();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSFogProperty_scalar_deleting_dtor

// @f4 0x14289a850  bsshader/BSFogProperty.h:49
class NiRTTI;
class BSFogProperty;
extern const NiRTTI BSFogProperty_ms_RTTI;

// src: RTTI identifies the receiver of BSFogProperty_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSFogProperty_GetRTTI(const BSFogProperty*)
{
    return &BSFogProperty_ms_RTTI;
}

// @f4 0x142b4f500  bsshader/BSFogProperty.cpp:25
namespace ns_init_BSFogProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFogProperty_ms_RTTI;
extern TypeInfo NiFogProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFogProperty type by name.  src: STRING "BSFogProperty"
void init_BSFogProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSFogProperty_ms_RTTI, "BSFogProperty", &NiFogProperty_ms_RTTI);
}
}   // namespace ns_init_BSFogProperty_ms_RTTI
