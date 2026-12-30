// Functions of gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "types/NiRTTI.h"
#include "types/NiInterpolator.h"

// @f4 0x141c2b5c0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:48
void NiBlendInterpolator_LoadBinary();

void BSBlendTreadTransfInterpolator_LoadBinary(void)
{
    NiBlendInterpolator_LoadBinary();
    return;
}

// @f4 0x141c2b5d0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:57
void NiBlendInterpolator_LinkObject();

void BSBlendTreadTransfInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c2b5e0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:67
void NiBlendInterpolator_RegisterStreamables();

void BSBlendTreadTransfInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c2b5f0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:76
void NiBlendInterpolator_SaveBinary();

void BSBlendTreadTransfInterpolator_SaveBinary(void)
{
    NiBlendInterpolator_SaveBinary();
    return;
}

// @f4 0x141c2b600  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:86
void NiBlendInterpolator_IsEqual();

void BSBlendTreadTransfInterpolator_IsEqual(void)
{
    NiBlendInterpolator_IsEqual();
    return;
}

// @f4 0x141c2b7a0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:97
namespace ns_BSBlendTreadTransfInterpolator_CopyMembers {
struct BSBlendTreadTransfInterpolator
{
    uint8_t unknown000[0x48];
    uint32_t fCurrLerp;
    void CopyMembers(BSBlendTreadTransfInterpolator* source);
};

void NiBlendInterpolator_CopyMembers(BSBlendTreadTransfInterpolator* object, BSBlendTreadTransfInterpolator* source);

void BSBlendTreadTransfInterpolator::CopyMembers(BSBlendTreadTransfInterpolator* pkDest)
{
    NiBlendInterpolator_CopyMembers(this, pkDest);
    pkDest->fCurrLerp = fCurrLerp;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_CopyMembers

// @f4 0x141c2b7d0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:31
// The constructor of BSBlendTreadTransfInterpolator: builds the base part, sets its own vtable and clears the 32-bit value at +0x48.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c2aaa0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiBlendInterpolator_ctor(); }
    virtual ~Base();

    void NiBlendInterpolator_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public Base {
public:
    BSBlendTreadTransfInterpolator();
    virtual ~BSBlendTreadTransfInterpolator();

    uint32_t value;  // 48
};

BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() : value(0)
{
}

// @f4 0x141c2b800  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:38
namespace ns_BSBlendTreadTransfInterpolator_dtor {
struct BSBlendTreadTransfInterpolator {
    void* m_value;
};

extern "C" char BSBlendTreadTransfInterpolator_vftable;
extern "C" void NiBlendInterpolator_dtor(BSBlendTreadTransfInterpolator*);
void BSBlendTreadTransfInterpolator_dtor(BSBlendTreadTransfInterpolator* self) { self->m_value = &BSBlendTreadTransfInterpolator_vftable; NiBlendInterpolator_dtor(self); }
}   // namespace ns_BSBlendTreadTransfInterpolator_dtor

// @f4 0x141c2b820  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:117
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVBSBlendTreadTransfInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct BSBlendTreadTransfInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool BSBlendTreadTransfInterpolator_StoreSingleValue(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(BSBlendTreadTransfInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool BSBlendTreadTransfInterpolator_BlendValues(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by BSBlendTreadTransfInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = BSBlendTreadTransfInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = BSBlendTreadTransfInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}

// @f4 0x141c2b8a0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:105
namespace ns_BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType {

struct BSBlendTreadTransfInterpolator {
    uint64_t unk00;  // 00

    void BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator)
{
    pkInterpolator->IsTransformValueSupported();
}
}   // namespace ns_BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType

// @f4 0x141c2bbe0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:40
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBlendTreadTransfInterpolator_CreateObject();

void CreateNS_BSBlendTreadTransfInterpolator_Create(void)
{
    BSBlendTreadTransfInterpolator_CreateObject();
    return;
}

// @f4 0x141c2bbf0
namespace ns_BSBlendTreadTransfInterpolator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiBlendInterpolator_dtor(void* object);

// src: RTTI (BSBlendTreadTransfInterpolator, vtable slot 0 is its scalar deleting destructor)
class BSBlendTreadTransfInterpolator
{
public:
	virtual ~BSBlendTreadTransfInterpolator() { NiBlendInterpolator_dtor(this); }

	void* BSBlendTreadTransfInterpolator_scalar_deleting_dtor(unsigned int flags);
};

void* BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator_scalar_deleting_dtor(unsigned int flags)
{
	this->BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_scalar_deleting_dtor

// @f4 0x141c2bc50  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:38
namespace ns_BSBlendTreadTransfInterpolator_GetRTTI {
extern const NiRTTI BSBlendTreadTransfInterpolator_ms_RTTI;

class BSBlendTreadTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlendTreadTransfInterpolator::GetRTTI() const
{
    return &BSBlendTreadTransfInterpolator_ms_RTTI;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_GetRTTI

// @f4 0x141c2bc60  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.h:74
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float BSTreadTransfInterpolator_QDiffLerp(Self* self)
{
    return self->value;
}

// @f4 0x141c2bc70  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:52
void NiInterpolator_Update();

void BSBlendTreadTransfInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c2bc80  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:54
void NiInterpolator_Update_NiColorA();

void BSBlendTreadTransfInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c2bc90  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:53
void NiInterpolator_Update_NiPoint3();

void BSBlendTreadTransfInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c2bca0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:55
void NiInterpolator_Update_NiQuaternion();

void BSBlendTreadTransfInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c2bcb0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:51
void NiInterpolator_Update_bool();

void BSBlendTreadTransfInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1040  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlendTreadTransfInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlendTreadTransfInterpolator type by name.  src: STRING "BSBlendTreadTransfInterpolator"
void init_BSBlendTreadTransfInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&BSBlendTreadTransfInterpolator_ms_RTTI, "BSBlendTreadTransfInterpolator", &NiBlendInterpolator_ms_RTTI);
}
