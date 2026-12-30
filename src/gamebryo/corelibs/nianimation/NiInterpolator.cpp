// Functions of gamebryo/corelibs/nianimation/NiInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "NiObject.h"

// @f4 0x141c2bcc0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:234
void NiObject_CopyMembers();

void NiInterpolator_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}

// @f4 0x141c2bcd0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:243
void NiObject_LoadBinary();

void NiInterpolator_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}

// @f4 0x141c2bce0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:248
void NiObject_LinkObject();

void NiInterpolator_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c2bcf0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:253
void NiObject_RegisterStreamables();

void NiInterpolator_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c2bd00  gamebryo/corelibs/nianimation/NiInterpolator.cpp:258
void NiObject_SaveBinary();

void NiInterpolator_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}

// @f4 0x141c2bd10  gamebryo/corelibs/nianimation/NiInterpolator.cpp:263
void NiObject_IsEqual();

void NiInterpolator_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141c2bd20  gamebryo/corelibs/nianimation/NiInterpolator.cpp:45
namespace ns_NiInterpolator_dtor {
struct NiInterpolator {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiInterpolator_dtor(NiInterpolator* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiInterpolator_dtor

// @f4 0x141c2bd40  gamebryo/corelibs/nianimation/NiInterpolator.cpp:50
class NiBlendInterpolator;

bool NiInterpolator_Update_bool(const NiBlendInterpolator*)
{
    return false;
}

// @f4 0x141c2bd50  gamebryo/corelibs/nianimation/NiInterpolator.cpp:60
class NiBlendInterpolator;

bool NiInterpolator_Update(const NiBlendInterpolator*)
{
    return false;
}

// @f4 0x141c2bd60  gamebryo/corelibs/nianimation/NiInterpolator.cpp:70
class NiBlendInterpolator;

bool NiInterpolator_Update_NiQuaternion(const NiBlendInterpolator*)
{
    return false;
}

// @f4 0x141c2bd70  gamebryo/corelibs/nianimation/NiInterpolator.cpp:80
class NiBlendInterpolator;

bool NiInterpolator_Update_NiPoint3(const NiBlendInterpolator*)
{
    return false;
}

// @f4 0x141c2bd80  gamebryo/corelibs/nianimation/NiInterpolator.cpp:90
class NiBlendInterpolator;

bool NiInterpolator_Update_NiColorA(const NiBlendInterpolator*)
{
    return false;
}

// @f4 0x141c2bd90  gamebryo/corelibs/nianimation/NiInterpolator.cpp:100
class NiBlendInterpolator;

bool NiInterpolator_Update_NiQuatTransform(const NiBlendInterpolator*)
{
    return false;
}

// @f4 0x141c2bda0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:109
class NiFloatInterpolator;

bool NiInterpolator_IsBoolValueSupported(const NiFloatInterpolator*)
{
    return false;
}

// @f4 0x141c2bdb0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:114
class NiColorInterpolator;

bool NiInterpolator_IsFloatValueSupported(const NiColorInterpolator*)
{
    return false;
}

// @f4 0x141c2bdc0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:119
class NiFloatInterpolator;

bool NiInterpolator_IsQuaternionValueSupported(const NiFloatInterpolator*)
{
    return false;
}

// @f4 0x141c2bdd0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:124
class NiFloatInterpolator;

bool NiInterpolator_IsPoint3ValueSupported(const NiFloatInterpolator*)
{
    return false;
}

// @f4 0x141c2bde0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:129
class NiFloatInterpolator;

bool NiInterpolator_IsColorAValueSupported(const NiFloatInterpolator*)
{
    return false;
}

// @f4 0x141c2bdf0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:134
class NiFloatInterpolator;

bool NiInterpolator_IsTransformValueSupported(const NiFloatInterpolator*)
{
    return false;
}

// @f4 0x141c2be00  gamebryo/corelibs/nianimation/NiInterpolator.cpp:139
class NiPathInterpolator;

void NiInterpolator_Collapse(NiPathInterpolator*)
{
}

// @f4 0x141c2be70  gamebryo/corelibs/nianimation/NiInterpolator.cpp:162
class NiInterpolator;

void NiInterpolator_GuaranteeTimeRange(NiInterpolator*)
{
}

// @f4 0x141c2be80  gamebryo/corelibs/nianimation/NiInterpolator.cpp:183
namespace ns_NiInterpolator_GetSequenceInterpolator {
// The interpolator for a sequence: a clone of this one, with the clone's virtual at +0x1C0 run on it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange();
    virtual NiInterpolator* GetSequenceInterpolator(float start, float end);
    virtual void ResolveDependencies();
    virtual void SetUpDependencies();
};

NiInterpolator* NiInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiInterpolator* clone = static_cast<NiInterpolator*>(Clone());
    clone->SetUpDependencies();
    return clone;
}
}   // namespace ns_NiInterpolator_GetSequenceInterpolator

// @f4 0x141c2beb0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:168
class NiFloatInterpolator;

bool NiInterpolator_ResolveDependencies(const NiFloatInterpolator*)
{
    return true;
}

// @f4 0x141c2bec0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:174
class NiFloatInterpolator;

bool NiInterpolator_SetUpDependencies(const NiFloatInterpolator*)
{
    return true;
}

// @f4 0x141c2bed0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:222
class NiFloatInterpolator;

bool NiInterpolator_AlwaysUpdate(const NiFloatInterpolator*)
{
    return false;
}

// @f4 0x141c2bee0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:41
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int uiValue;
};
extern void* NiInterpolator_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiInterpolator_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiInterpolator_vftable;
	apThis->uiValue = 0xff7fffff;
	return apThis;
}

// @f4 0x141c2bf10
namespace ns_NiInterpolator_scalar_deleting_dtor {
// NiInterpolator_scalar_deleting_dtor: NiInterpolator, virtual function slot 0 (deleting destructor): the
// NiRefObject teardown (drops the global object count), then returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class NiRefObject
{
public:
    virtual ~NiRefObject() {}

    NiRefObject* NiInterpolator_scalar_deleting_dtor(unsigned int a_flags);
};

NiRefObject* NiRefObject::NiInterpolator_scalar_deleting_dtor(unsigned int a_flags)
{
    this->NiRefObject::~NiRefObject();
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiInterpolator_scalar_deleting_dtor

// @f4 0x141c2bf70  gamebryo/corelibs/nianimation/NiInterpolator.h:42
namespace ns_NiInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiInterpolator_ms_RTTI;

class NiInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiInterpolator::GetRTTI() const
{
    return &NiInterpolator_ms_RTTI;
}
}   // namespace ns_NiInterpolator_GetRTTI

// @f4 0x142af10b0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:29
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float real_ff7fffff;
extern "C" unsigned char NiInterpolator_INVALID_QUATERNION[];

extern "C" void NiQuaternion_ctor(void* object, float first, float second, float third, float fourth);

void init_NiInterpolator_INVALID_QUATERNION()
{
    float value = real_ff7fffff;
    NiQuaternion_ctor(NiInterpolator_INVALID_QUATERNION, value, value, value, value);
}

// @f4 0x142af10e0  gamebryo/corelibs/nianimation/NiInterpolator.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiInterpolator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpolator type by name.  src: STRING "NiInterpolator"
void init_NiInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiInterpolator_ms_RTTI, "NiInterpolator", &NiObject_ms_RTTI);
}
