// Functions of gamebryo/corelibs/nianimation/NiTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <atomic>
#include "shared/OwnedRef.h"
#include "NiPointer.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "types/NiCloningProcess.h"
#include "types/NiTransformData.h"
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
#include "types/NiStream.h"
#include "types/NiRotKey.h"
#include "types/NiPosKey.h"
#include "types/NiFloatKey.h"
#include "shared/NiAnimationKey.h"

// @f4 0x141c1fc00  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:521
namespace ns_NiTransformInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern unsigned int NiQuatTransform_INVALID_ROTATE;
extern unsigned int NiQuatTransform_INVALID_ROTATE_m_fX;
extern unsigned int NiQuatTransform_INVALID_ROTATE_m_fY;
extern unsigned int NiQuatTransform_INVALID_ROTATE_m_fZ;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};


class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_interpolatorState[8];
};


class NiTransformInterpolator;
extern "C" void NiTransformInterpolator_CopyMembers(NiTransformInterpolator* source, NiTransformInterpolator* clone,
    NiCloningProcess& kCloning);

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiTransformInterpolator() : NiKeyBasedInterpolator()
    {
        m_afRotation[0] = NiQuatTransform_INVALID_TRANSLATE;
        m_afRotation[1] = NiQuatTransform_INVALID_TRANSLATE_y;
        m_afRotation[2] = NiQuatTransform_INVALID_TRANSLATE_z;
        m_uiRotationW = NiQuatTransform_INVALID_ROTATE;
        m_auiTranslate[0] = NiQuatTransform_INVALID_ROTATE_m_fX;
        m_auiTranslate[1] = NiQuatTransform_INVALID_ROTATE_m_fY;
        m_auiTranslate[2] = NiQuatTransform_INVALID_ROTATE_m_fZ;
        m_spData = nullptr;
        m_uiIndices = 0;
        m_usLastScaleIdx = 0;
        m_bPose = 0;
        *reinterpret_cast<unsigned int*>(&m_afRotation[0]) = 0xff7fffff;
        *&m_auiTranslate[0] = 0xff7fffff;
        *reinterpret_cast<unsigned int*>(&m_fScale) = 0xff7fffff;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_afRotation[3];
    unsigned int m_uiRotationW;
    unsigned int m_auiTranslate[3];
    float m_fScale;
    NiTransformData* m_spData;
    unsigned int m_uiIndices;
    unsigned short m_usLastScaleIdx;
    unsigned char m_bPose;
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

// src: PC_PDB_2019 0x141c1fc00
NiObject* NiTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiTransformInterpolator* clone = new NiTransformInterpolator;
    NiTransformInterpolator_CopyMembers(this, clone, kCloning);
    return clone;
}
}   // namespace ns_NiTransformInterpolator_CreateClone

// @f4 0x141c1fd40  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:525
namespace ns_NiTransformInterpolator_CopyMembers {



class NiTransformInterpolator;

class NiKeyBasedInterpolator
{
public:
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiTransformInterpolator*, NiCloningProcess&);

    uint32_t m_kTransformValue_m_kTranslate_x;
    uint32_t m_kTransformValue_m_kTranslate_y;
    uint32_t m_kTransformValue_m_kTranslate_z;
    uint32_t m_kTransformValue_m_kRotate_m_fW;
    uint32_t m_kTransformValue_m_kRotate_m_fX;
    uint32_t m_kTransformValue_m_kRotate_m_fY;
    uint32_t m_kTransformValue_m_kRotate_m_fZ;
    uint32_t m_kTransformValue_m_fScale;
    NiPointer<NiTransformData> m_spData;
    uint16_t m_usLastTransIdx;
    uint16_t m_usLastRotIdx;
    uint16_t m_usLastScaleIdx;
};


// src: PC_PDB_2019 0x141c1fd40 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiTransformInterpolator::CopyMembers(NiTransformInterpolator* pkDest, NiCloningProcess& kCloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(pkDest, kCloning);
    pkDest->m_kTransformValue_m_kTranslate_x = this->m_kTransformValue_m_kTranslate_x;
    pkDest->m_kTransformValue_m_kTranslate_y = this->m_kTransformValue_m_kTranslate_y;
    pkDest->m_kTransformValue_m_kTranslate_z = this->m_kTransformValue_m_kTranslate_z;
    pkDest->m_kTransformValue_m_kRotate_m_fW = this->m_kTransformValue_m_kRotate_m_fW;
    pkDest->m_kTransformValue_m_kRotate_m_fX = this->m_kTransformValue_m_kRotate_m_fX;
    pkDest->m_kTransformValue_m_kRotate_m_fY = this->m_kTransformValue_m_kRotate_m_fY;
    pkDest->m_kTransformValue_m_kRotate_m_fZ = this->m_kTransformValue_m_kRotate_m_fZ;
    pkDest->m_kTransformValue_m_fScale = this->m_kTransformValue_m_fScale;
    pkDest->m_spData = this->m_spData;
    pkDest->m_usLastTransIdx = this->m_usLastTransIdx;
    pkDest->m_usLastRotIdx = this->m_usLastRotIdx;
    pkDest->m_usLastScaleIdx = this->m_usLastScaleIdx;
}
}   // namespace ns_NiTransformInterpolator_CopyMembers

// @f4 0x141c1fe90  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:558
void NiKeyBasedInterpolator_LinkObject();

void NiTransformInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}

// @f4 0x141c1fea0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:563
namespace ns_NiTransformInterpolator_RegisterStreamables {
// Registers a transform interpolator with the stream: its base class's objects, then its transform data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool NiKeyBasedInterpolator_RegisterStreamables(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};


// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiTransformInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

bool NiTransformInterpolator::NiTransformInterpolator_RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(kStream))
        return false;
    if (data)
        data->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiTransformInterpolator_RegisterStreamables

// @f4 0x141c1fef0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:576
namespace ns_NiTransformInterpolator_SaveBinary {
// Writes a transform interpolator: its base class's data, its constant transform, then a link to its data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;





// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void NiKeyBasedInterpolator_SaveBinary(NiStream& stream);   // NiKeyBasedInterpolator::SaveBinary, the base class's own
};

// The transform the interpolator holds when it has no keys (NifTools nif.xml: NiQuatTransform).
class NiQuatTransform
{
public:
    void NiQuatTransform_SaveBinary(NiStream& stream);

    unsigned char unknown000[0x20];
};


// src: RTTI (NiTransformInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void NiTransformInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x8];
    NiQuatTransform transform;
    NiTransformData* data;
};

void NiTransformInterpolator::NiTransformInterpolator_SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_SaveBinary(kStream);
    transform.NiQuatTransform_SaveBinary(kStream);
    kStream.SaveLinkID(data);
}
}   // namespace ns_NiTransformInterpolator_SaveBinary

// @f4 0x141c1ff30  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:584
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class TransformInterpData {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual bool IsEqual(TransformInterpData* other);  // slot 31
};

// src: modding community (NiQuatTransform)
struct TransformInterpValue {
    uint8_t storage[0x20];
};

bool NiQuatTransform_operator_ne(const TransformInterpValue* value, const TransformInterpValue* other);  // NiQuatTransform::operator!=

// src: RTTI (.?AVNiTransformInterpolator@@, a NiKeyBasedInterpolator); fields from this function, names from the
// modding community (Gamebryo)
struct TransformInterpolatorEqualView {
    void* vtable;
    void* unk08;
    void* unk10;
    TransformInterpValue transformValue;  // 18
    TransformInterpData* data;            // 38
};

bool NiKeyBasedInterpolator_IsEqual(TransformInterpolatorEqualView* interpolator, TransformInterpolatorEqualView* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiTransformInterpolator) and RTTI. Equal when the
// base part, the stored transform and the data (both or neither, and then equal) agree.
bool IsEqual(TransformInterpolatorEqualView* interpolator, TransformInterpolatorEqualView* other)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, other)) {
        return false;
    }
    if (NiQuatTransform_operator_ne(&interpolator->transformValue, &other->transformValue)) {
        return false;
    }
    if ((interpolator->data && !other->data) || (!interpolator->data && other->data)) {
        return false;
    }
    if (interpolator->data && !interpolator->data->IsEqual(other->data)) {
        return false;
    }
    return true;
}

// @f4 0x141c200d0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:31
namespace ns_NiTransformInterpolator_ctor_NiTransformData {
extern float NiQuatTransform_INVALID_TRANSLATE;
extern float NiQuatTransform_INVALID_TRANSLATE_y;
extern float NiQuatTransform_INVALID_TRANSLATE_z;
extern uint32_t NiQuatTransform_INVALID_ROTATE;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fX;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fY;
extern uint32_t NiQuatTransform_INVALID_ROTATE_m_fZ;
extern float NiQuatTransform_INVALID_SCALE;

struct NiObjectBase_NiKeyBasedInterpolator_ctor
{
    NiObjectBase_NiKeyBasedInterpolator_ctor() throw();
    virtual void Unk00();
    char pad[0x10];
};

struct NiTransformData
{
    void* vtable;
    long m_uiRefCount;
};

struct NiQuatTransform
{
    NiQuatTransform() throw()
    {
        tx = NiQuatTransform_INVALID_TRANSLATE;
        ty = NiQuatTransform_INVALID_TRANSLATE_y;
        tz = NiQuatTransform_INVALID_TRANSLATE_z;
        qw = NiQuatTransform_INVALID_ROTATE;
        qx = NiQuatTransform_INVALID_ROTATE_m_fX;
        qy = NiQuatTransform_INVALID_ROTATE_m_fY;
        qz = NiQuatTransform_INVALID_ROTATE_m_fZ;
        scale = NiQuatTransform_INVALID_SCALE;
    }
    float tx, ty, tz;
    uint32_t qw, qx, qy, qz;
    float scale;
};

// src: RTTI (vtable ??_7NiTransformInterpolator@@6B@)
class NiTransformInterpolator : public NiObjectBase_NiKeyBasedInterpolator_ctor
{
public:
    NiTransformInterpolator(NiTransformData* d) throw();
    virtual void DeleteThis();

    NiQuatTransform value;   // 0x18
    NiTransformData* data;         // 0x38
    uint32_t f40;
    uint16_t m_usLastScaleIdx;
    uint8_t bPose;
};

NiTransformInterpolator::NiTransformInterpolator(NiTransformData* pkData) throw()
{
    data = pkData;
    if (pkData)
        _InterlockedIncrement(&pkData->m_uiRefCount);
    value.tx = -3.402823466e+38f;
    *(float*)&value.qx = -3.402823466e+38f;
    f40 = 0;
    m_usLastScaleIdx = 0;
    bPose = 0;
    value.scale = -3.402823466e+38f;
}
}   // namespace ns_NiTransformInterpolator_ctor_NiTransformData

// @f4 0x141c20190  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:43
namespace ns_NiTransformInterpolator_ctor_NiQuatTransform {
struct NiTransformInterpolator;
struct Arg1;

struct NiTransformInterpolator
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_kTransformValue_m_kTranslate_x;
	unsigned int m_kTransformValue_m_kTranslate_y;
	unsigned int m_kTransformValue_m_kTranslate_z;
	unsigned int m_kTransformValue_m_kRotate_m_fW;
	unsigned int m_kTransformValue_m_kRotate_m_fX;
	unsigned int m_kTransformValue_m_kRotate_m_fY;
	unsigned int m_kTransformValue_m_kRotate_m_fZ;
	unsigned int m_kTransformValue_m_fScale;
	unsigned __int64 m_spData;
	unsigned int u40;
	unsigned short m_usLastScaleIdx;
	unsigned char bPose;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
};

extern void* NiTransformInterpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

NiTransformInterpolator* NiTransformInterpolator_ctor_NiQuatTransform(NiTransformInterpolator* apThis, Arg1* kPoseValue)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiTransformInterpolator_vftable;
	apThis->m_kTransformValue_m_kTranslate_x = kPoseValue->u0;
	apThis->m_kTransformValue_m_kTranslate_y = kPoseValue->u4;
	apThis->m_kTransformValue_m_kTranslate_z = kPoseValue->u8;
	apThis->m_kTransformValue_m_kRotate_m_fW = kPoseValue->uc;
	apThis->m_kTransformValue_m_kRotate_m_fX = kPoseValue->u10;
	apThis->m_kTransformValue_m_kRotate_m_fY = kPoseValue->u14;
	apThis->m_kTransformValue_m_kRotate_m_fZ = kPoseValue->u18;
	unsigned int u1c2 = kPoseValue->u1c;
	apThis->m_kTransformValue_m_fScale = u1c2;
	apThis->m_spData = 0;
	apThis->u40 = 0;
	apThis->m_usLastScaleIdx = 0;
	apThis->bPose = 0;
	return apThis;
}
}   // namespace ns_NiTransformInterpolator_ctor_NiQuatTransform

// @f4 0x141c20470  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:49
class NiTransformInterpolator;

bool NiTransformInterpolator_IsTransformValueSupported(const NiTransformInterpolator*)
{
    return true;
}

// @f4 0x141c20480  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:54
class NiTransformInterpolator;

unsigned int NiTransformInterpolator_GetKeyChannelCount(const NiTransformInterpolator*)
{
    return 3u;
}

// @f4 0x141c20490  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:60
namespace ns_NiTransformInterpolator_GetKeyCount {
// The number of keys of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    NiRotKey* rotationKeys;
    NiPosKey* translationKeys;
    NiFloatKey* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::GetKeyCount(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (data)
            return data->numTranslationKeys;
    }
    else if (usChannel == 1)
    {
        if (data)
            return data->numRotationKeys;
    }
    else if (usChannel == 2 && data)
    {
        return data->numScaleKeys;
    }
    return 0;
}
}   // namespace ns_NiTransformInterpolator_GetKeyCount

// @f4 0x141c204e0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:91
namespace ns_NiTransformInterpolator_GetKeyType {
// The key type of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    NiRotKey* rotationKeys;
    NiPosKey* translationKeys;
    NiFloatKey* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::GetKeyType(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (data)
            return data->translationType;
    }
    else if (usChannel == 1)
    {
        if (data)
            return data->rotationType;
    }
    else if (usChannel == 2 && data)
    {
        return data->scaleType;
    }
    return NiAnimationKey::NOINTERP;
}
}   // namespace ns_NiTransformInterpolator_GetKeyType

// @f4 0x141c20530  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:135
namespace ns_NiTransformInterpolator_GetKeyContent {
// The kind of key content of a channel: 1 for channel 0, 2 for channel 1, 0 for channel 2 and 6 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiTransformInterpolator)
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t GetKeyContent(uint16_t channel) const;
};

uint32_t NiTransformInterpolator::GetKeyContent(uint16_t usChannel) const
{
    if (usChannel == 0)
        return NiAnimationKey::POSKEY;
    if (usChannel == 1)
        return NiAnimationKey::ROTKEY;
    return usChannel == 2 ? 0 : 6;
}
}   // namespace ns_NiTransformInterpolator_GetKeyContent

// @f4 0x141c20560  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:149
namespace ns_NiTransformInterpolator_GetKeyArray {
// The key array of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; null
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    NiRotKey* rotationKeys;
    NiPosKey* translationKeys;
    NiFloatKey* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    void* GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

void* NiTransformInterpolator::GetKeyArray(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (data)
            return data->translationKeys;
    }
    else if (usChannel == 1)
    {
        if (data)
            return data->rotationKeys;
    }
    else if (usChannel == 2 && data)
    {
        return data->scaleKeys;
    }
    return NULL;
}
}   // namespace ns_NiTransformInterpolator_GetKeyArray

// @f4 0x141c205b0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:195
namespace ns_NiTransformInterpolator_GetKeyStride {
// The size of one key of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    NiRotKey* rotationKeys;
    NiPosKey* translationKeys;
    NiFloatKey* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint8_t GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint8_t NiTransformInterpolator::GetKeyStride(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (data)
            return data->translationKeySize;
    }
    else if (usChannel == 1)
    {
        if (data)
            return data->rotationKeySize;
    }
    else if (usChannel == 2 && data)
    {
        return data->scaleKeySize;
    }
    return 0;
}
}   // namespace ns_NiTransformInterpolator_GetKeyStride

// @f4 0x141c20b10  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:238
namespace ns_NiTransformInterpolator_GuaranteeTimeRange {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// Makes a transform data's keys cover a time range.
void NiTransformData_GuaranteeKeysAtStartAndEnd(NiTransformData* data, float start, float end);

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools), Data).
class NiTransformInterpolator : public NiObject
{
public:
    void GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x28];
    NiTransformData* data;   // 038
};

void NiTransformInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (data)
        NiTransformData_GuaranteeKeysAtStartAndEnd(data, fStartTime, fEndTime);
}
}   // namespace ns_NiTransformInterpolator_GuaranteeTimeRange

// @f4 0x141c20c00  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:542
// Same code as 0x14019c020 (matched). Original name unknown.
void NiTransformInterpolator_CreateObject();

void CreateNS_NiTransformInterpolator_Create(void)
{
    NiTransformInterpolator_CreateObject();
    return;
}

// @f4 0x141c20c50
namespace ns_NiTransformInterpolator_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiTransformInterpolator
{
	char pad00[0x38];
	NiRefObject* m_spData;
};
void NiKeyBasedInterpolator_dtor(NiTransformInterpolator* apThis);

void NiTransformInterpolator_dtor(NiTransformInterpolator* apThis)
{
	if (NiRefObject* p38 = apThis->m_spData)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiTransformInterpolator_dtor

// @f4 0x141c20c80  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiTransformData_operator_assign_NiTransformInterpolator(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141c20cc0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiTransformData_operator_assign_NiTransformInterpolator_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141c20e00
namespace ns_NiTransformInterpolator_scalar_deleting_dtor {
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

struct NiTransformInterpolator
{
	char pad00[0x38];
	NiRefObject* m_spData;
};
void NiKeyBasedInterpolator_dtor(NiTransformInterpolator* apThis);

NiTransformInterpolator* NiTransformInterpolator_scalar_deleting_dtor(NiTransformInterpolator* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p38 = apThis->m_spData)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_NiTransformInterpolator_scalar_deleting_dtor

// @f4 0x141c20f40  gamebryo/corelibs/nianimation/NiTransformInterpolator.h:31
namespace ns_NiTransformInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTransformInterpolator_ms_RTTI;

class NiTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformInterpolator::GetRTTI() const
{
    return &NiTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiTransformInterpolator_GetRTTI

// @f4 0x141c20f50  gamebryo/corelibs/nianimation/NiTransformData.inl:61
namespace ns_NiTransformData_GetScaleAnim {
struct NiTransformData;
struct Arg1;
struct Arg2;
struct Arg3;

struct NiTransformData
{
	char pad00[0x14];
	unsigned short m_usNumScaleKeys;
	char pad16[0xa];
	unsigned int m_eScaleType;
	char pad24[0x2];
	unsigned char m_ucScaleSize;
	char pad27[0x11];
	unsigned __int64 m_pkScaleKeys;
    unsigned __int64 GetScaleAnim(Arg1* apArg1, Arg2* apArg2, Arg3* apArg3);
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};

unsigned __int64 NiTransformData::GetScaleAnim(Arg1* uiNumKeys, Arg2* eType, Arg3* ucSize)
{
	uiNumKeys->u0 = m_usNumScaleKeys;
	eType->u0 = m_eScaleType;
	ucSize->u0 = (unsigned char)m_ucScaleSize;
	return m_pkScaleKeys;
}
}   // namespace ns_NiTransformData_GetScaleAnim

// @f4 0x141c20f70  gamebryo/corelibs/nianimation/NiTransformInterpolator.inl:134
uint64_t NiTransformInterpolator_GetScaleData(uint64_t self, uint64_t uiNumKeys, uint64_t eType, uint64_t ucSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x14);
        *reinterpret_cast<uint32_t*>(uiNumKeys) = static_cast<uint32_t>(value2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        *reinterpret_cast<uint32_t*>(eType) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x26);
        *reinterpret_cast<uint8_t*>(ucSize) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x38);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(uiNumKeys) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(eType) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(ucSize) = static_cast<uint8_t>(value1);
    return value1;
}

// @f4 0x141c20fc0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiTransformData_Release {
// NiPointer_NiTransformData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiTransformData {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiTransformData_Release(NiTransformData* a_object);
};

void Object::NiPointer_NiTransformData_Release(NiTransformData* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiTransformData_Release

// @f4 0x141c20fe0  gamebryo/corelibs/nianimation/NiTransformInterpolator.inl:22
struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct HolderWithRef {
    uint64_t unk00;
    uint64_t field08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    RefCountedObject* object;
    uint16_t flags;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
};

void NiTransformInterpolator_SetTransformData(HolderWithRef* holder, RefCountedObject* newObject)
{
    RefCountedObject* previous = holder->object;
    if (previous != newObject)
    {
        if (newObject != 0)
            _InterlockedIncrement(&newObject->refCount);
        holder->object = newObject;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
    *reinterpret_cast<uint32_t*>(&holder->unk42) = 0;
    holder->flags = 0;
}

// @f4 0x141c21020  gamebryo/corelibs/nianimation/NiTransformInterpolator.h:104
void NiInterpolator_Update();

void NiTransformInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c21030  gamebryo/corelibs/nianimation/NiTransformInterpolator.h:106
void NiInterpolator_Update_NiColorA();

void NiTransformInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c21040  gamebryo/corelibs/nianimation/NiTransformInterpolator.h:105
void NiInterpolator_Update_NiPoint3();

void NiTransformInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c21050  gamebryo/corelibs/nianimation/NiTransformInterpolator.h:107
void NiInterpolator_Update_NiQuaternion();

void NiTransformInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c21060  gamebryo/corelibs/nianimation/NiTransformInterpolator.h:103
void NiInterpolator_Update_bool();

void NiTransformInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af0ac0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTransformInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTransformInterpolator type by name.  src: STRING "NiTransformInterpolator"
void init_NiTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiTransformInterpolator_ms_RTTI, "NiTransformInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
