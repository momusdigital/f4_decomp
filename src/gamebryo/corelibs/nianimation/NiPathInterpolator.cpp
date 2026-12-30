// Functions of gamebryo/corelibs/nianimation/NiPathInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <stddef.h>
#include <float.h>
#include "shared/NiBinaryStream.h"
#include "shared/NiQuaternion.h"
#include "shared/Point3.h"
#include "shared/VirtualObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "shared/NiTFlags.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"
#include "types/NiFloatData.h"
#include "types/NiInterpolator.h"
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
#include "types/NiFloatKey.h"
#include "types/NiPathInterpolator.h"

// @f4 0x141c21070  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:761
namespace ns_NiPathInterpolator_CreateClone {
__declspec(thread) uint8_t tlsPad_141c21070[0x9c0];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint32_t NiInterpolator_INVALID_QUATERNION;
extern uint32_t NiInterpolator_INVALID_QUATERNION_m_fX;
extern uint32_t NiInterpolator_INVALID_QUATERNION_m_fY;
extern uint32_t NiInterpolator_INVALID_QUATERNION_m_fZ;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;
extern __declspec(thread) int32_t etMemContextS;

extern uint8_t NiPathInterpolator_vftable[];

void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void NiKeyBasedInterpolator_ctor(void* object);
void NiPathInterpolator_CopyMembers(void* self, void* clone, void* process);

struct NiPathInterpolator
{
    void* vptr;
    uint32_t m_uiRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t m_uFlags;
    uint16_t unk1a;
    uint32_t m_uiLastPathIdx;
    uint32_t m_uiLastPctIdx;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    float m_fTotalLength;
    uint32_t m_fMaxBankAngle;
    uint32_t m_fSmoothing;
    uint16_t m_sFollowAxis;
    uint16_t unk4e;
    uint32_t m_fMaxCurvature;
    uint32_t m_eBankDir;
    uint32_t m_kRotation_m_fW;
    uint32_t m_kRotation_m_fX;
    uint32_t m_kRotation_m_fY;
    uint32_t m_kRotation_m_fZ;
    float m_kPosition_x;
    float m_kPosition_y;
    float m_kPosition_z;
    uint32_t m_fLastTime;
};

struct AllocationContextScope_141c21070
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x141c21070
NiPathInterpolator* NiPathInterpolator_CreateClone(NiPathInterpolator* self, void* kCloning)
{
    AllocationContextScope_141c21070 scope;
    scope.Enter(0x74);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiPathInterpolator* clone = (NiPathInterpolator*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (clone != 0)
    {
        NiKeyBasedInterpolator_ctor(clone);
        clone->vptr = NiPathInterpolator_vftable;
        (&clone->m_uFlags)[0] = 0;
        clone->unk28 = 0;
        clone->unk2c = 0;
        clone->unk30 = 0;
        clone->unk34 = 0;
        clone->m_kRotation_m_fW = NiInterpolator_INVALID_QUATERNION;
        clone->m_kRotation_m_fX = NiInterpolator_INVALID_QUATERNION_m_fX;
        clone->m_kRotation_m_fY = NiInterpolator_INVALID_QUATERNION_m_fY;
        clone->m_kRotation_m_fZ = NiInterpolator_INVALID_QUATERNION_m_fZ;
        clone->m_kPosition_x = NiInterpolator_INVALID_POINT3;
        clone->m_kPosition_y = NiInterpolator_INVALID_POINT3_y;
        clone->m_kPosition_z = NiInterpolator_INVALID_POINT3_z;
        (&clone->m_uFlags)[0] = 0;
        clone->m_uiLastPathIdx = 0;
        clone->m_uiLastPctIdx = 0;
        (&clone->m_uFlags)[0] &= 0xffcb;
        clone->m_fMaxBankAngle = 0;
        clone->m_fSmoothing = 0;
        clone->m_eBankDir = ::NiPathInterpolator::POSITIVE;
        clone->m_sFollowAxis = 0;
        (&clone->m_uFlags)[0] &= 0xffbf;
        (&clone->m_uFlags)[0] |= 2;
        clone->m_fMaxCurvature = 0;
        *(uint64_t*)&clone->unk38 = 0;
        clone->m_fTotalLength = -1.0f;
        (&clone->m_uFlags)[0] |= 1;
        clone->m_fLastTime = 0xff7fffff;
    }
    else
    {
        clone = 0;
    }
    NiPathInterpolator_CopyMembers(self, clone, kCloning);
    scope.Leave();
    return clone;
}
}   // namespace ns_NiPathInterpolator_CreateClone

// @f4 0x141c211e0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:765
namespace ns_NiPathInterpolator_CopyMembers {
// src: PC_PDB_2019 0x141c211e0





class NiPosData : public NiObject
{
public:
    unsigned int keyCount;
};


class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator* pkDest, NiCloningProcess& kCloning)
    {
        NiKeyBasedInterpolator_CopyMembers(pkDest, kCloning);
    }
private:
    // This entry forwards to NiInterpolator::CopyMembers.
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

void* NiMalloc(size_t size);

class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning);
    float GetTotalPathLength() const;

private:
    void SetConstVelocity(bool value)
    {
        m_uFlags.Set(4, value);
        if (value && m_uFlags.Get(0))
        {
            m_fTotalLength = GetTotalPathLength();
            m_uFlags.Set(0, false);
        }
    }

    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
    NiQuaternion m_kRotation;
    NiPoint3 m_kPosition;
    float m_fLastTime;
};

void NiPathInterpolator::CopyMembers(NiPathInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (m_spPathData)
        pkDest->m_spPathData = static_cast<NiPosData*>(m_spPathData->CreateClone(kCloning));
    if (m_spPctData)
        pkDest->m_spPctData = static_cast<NiFloatData*>(m_spPctData->CreateClone(kCloning));

    pkDest->m_uFlags.Set(2, m_uFlags.Get(2));
    pkDest->m_uFlags.Set(3, m_uFlags.Get(3));
    pkDest->m_eBankDir = m_eBankDir;
    pkDest->SetConstVelocity(m_uFlags.Get(4));
    pkDest->m_uFlags.Set(5, m_uFlags.Get(5));
    pkDest->m_fMaxBankAngle = m_fMaxBankAngle;
    pkDest->m_fSmoothing = m_fSmoothing;
    pkDest->m_sFollowAxis = m_sFollowAxis;
    pkDest->m_uFlags.Set(6, m_uFlags.Get(6));
    pkDest->m_uFlags.Set(1, m_uFlags.Get(1));

    if (m_pfPartialLength)
    {
        unsigned int count = m_spPathData ? m_spPathData->keyCount : 0;
        size_t bytes = sizeof(float) * count;
        pkDest->m_pfPartialLength = static_cast<float*>(NiMalloc(bytes));
        memcpy_s(pkDest->m_pfPartialLength, count * static_cast<unsigned int>(sizeof(float)), m_pfPartialLength, bytes);
    }
    pkDest->m_fTotalLength = m_fTotalLength;
}
}   // namespace ns_NiPathInterpolator_CopyMembers

// @f4 0x141c213c0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:835
uint64_t NiKeyBasedInterpolator_LoadBinary();
class DispatchInterface141c213c0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c213c0_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ReadLinkID(uint64_t);

uint64_t NiPathInterpolator_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiKeyBasedInterpolator_LoadBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c213c0_31*>(value2)->Invoke(self + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c213c0_4f*>(value6)->Invoke(self + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c213c0_6d*>(value10)->Invoke(self + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c213c0_8b*>(value14)->Invoke(self + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c213c0_a9*>(value18)->Invoke(self + 0x4c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    NiStream_ReadLinkID(kStream);
    return NiStream_ReadLinkID(kStream);
}

// @f4 0x141c214a0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:849
namespace ns_NiPathInterpolator_LinkObject {
struct SharedObject_141c214a0
{
    virtual void unk00();
    virtual void DeleteThis();
    long refCount;
    uint32_t unk0c;
    int32_t unk10;
    uint32_t unk14;
    void* unk18;
    int32_t unk20;
};

struct NiPathInterpolator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t m_uFlags;
    uint16_t unk1a;
    uint32_t m_uiLastPathIdx;
    uint64_t unk20;
    SharedObject_141c214a0* m_spPathData;
    SharedObject_141c214a0* m_spPctData;
    uint64_t m_pfPartialLength;
    float m_fTotalLength;
    uint32_t m_fMaxBankAngle;
    uint64_t unk48;
    float m_fMaxCurvature;
};

typedef float (*ValueFn_141c214a0)(void* context, int32_t arg);

extern void* NiAnimationKey_ms_curves_6;

void NiKeyBasedInterpolator_LinkObject(NiPathInterpolator* object, void* source);
SharedObject_141c214a0* NiStream_GetObjectFromLinkID(void* source);
float NiPathInterpolator_GetTotalPathLength(NiPathInterpolator* object);

void NiPathInterpolator_LinkObject(NiPathInterpolator* object, void* kStream)
{
    NiKeyBasedInterpolator_LinkObject(object, kStream);

    SharedObject_141c214a0* first = NiStream_GetObjectFromLinkID(kStream);
    SharedObject_141c214a0* oldFirst = object->m_spPathData;
    if (oldFirst != first)
    {
        if (first != 0)
            _InterlockedIncrement(&first->refCount);
        object->m_spPathData = first;
        if (oldFirst != 0)
        {
            long remaining = _InterlockedDecrement(&oldFirst->refCount);
            if (remaining == 0)
                oldFirst->DeleteThis();
        }
    }

    SharedObject_141c214a0* second = NiStream_GetObjectFromLinkID(kStream);
    SharedObject_141c214a0* oldSecond = object->m_spPctData;
    if (oldSecond != second)
    {
        if (second != 0)
            _InterlockedIncrement(&second->refCount);
        object->m_spPctData = second;
        if (oldSecond != 0)
        {
            long remaining = _InterlockedDecrement(&oldSecond->refCount);
            if (remaining == 0)
                oldSecond->DeleteThis();
        }
    }

    object->m_uFlags |= 1;
    if (((uint8_t)(object->m_uFlags >> 4) & 1) != 0 && ((uint8_t)object->m_uFlags & 1) != 0)
    {
        float updated = NiPathInterpolator_GetTotalPathLength(object);
        (&object->m_fTotalLength)[0] = updated;
        object->m_uFlags &= 0xfffe;
    }

    SharedObject_141c214a0* valueObject = object->m_spPathData;
    if (valueObject != 0)
    {
        int32_t arg = valueObject->unk10;
        void* context = valueObject->unk18;
        if (arg != 0)
        {
            ValueFn_141c214a0 resolver = reinterpret_cast<ValueFn_141c214a0*>(&NiAnimationKey_ms_curves_6)[valueObject->unk20];
            object->m_fMaxCurvature = resolver(context, arg);
        }
    }
}
}   // namespace ns_NiPathInterpolator_LinkObject

// @f4 0x141c21590  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:875
namespace ns_NiPathInterpolator_RegisterStreamables {
// Registers the path interpolator with the stream: its base class's objects, then its position data and its
// float data when present.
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

// src: RTTI (NiPosData, NiFloatData)
class NiPosData : public NiObject
{
};


// src: RTTI (NiPathInterpolator); its two data fields named by their RTTI types.
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiPathInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x18];
    NiPosData* posData;
    NiFloatData* floatData;
};

bool NiPathInterpolator::NiPathInterpolator_RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(kStream))
        return false;
    if (posData)
        posData->RegisterStreamables(kStream);
    if (floatData)
        floatData->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiPathInterpolator_RegisterStreamables

// @f4 0x141c21600  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:888
uint64_t NiKeyBasedInterpolator_SaveBinary();
class DispatchInterface141c21600_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c21600_ba {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c21600_d6 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t NiPathInterpolator_SaveBinary(uint64_t self, uint64_t kStream)
{
    NiKeyBasedInterpolator_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c21600_31*>(value2)->Invoke(self + 0x18, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c21600_4f*>(value6)->Invoke(self + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c21600_6d*>(value10)->Invoke(self + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c21600_8b*>(value14)->Invoke(self + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c21600_a9*>(value18)->Invoke(self + 0x4c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    reinterpret_cast<DispatchInterface141c21600_ba*>(kStream)->Invoke(value23);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    return reinterpret_cast<DispatchInterface141c21600_d6*>(kStream)->Invoke(value26);
}

// @f4 0x141c218b0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:832
namespace ns_NiPathInterpolator_CreateObject {
extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(void* manager, unsigned int* state);
    void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);
    void NiKeyBasedInterpolator_ctor(void* object);
}

struct NiTFlags_u16 {
    NiTFlags_u16() { m_uiFlags = 0; }
    unsigned short m_uiFlags;
};

// Field offsets follow the target disassembly exactly.
struct Interpolator {
    void** vtbl;
    unsigned char unk08[0x10];
    NiTFlags_u16 flags;      // +0x18
    unsigned char unk1a[2];  // +0x1a
    unsigned char unk1c[8];  // +0x1c..0x23
    unsigned long long unk28;// +0x28
    unsigned long long unk30;// +0x30
    unsigned long long unk38;// +0x38
    float unk40;             // +0x40
    unsigned char unk44[8];  // +0x44..0x4b
    unsigned short unk4c;    // +0x4c
    unsigned char unk4e[2];  // +0x4e
    unsigned int unk50;      // +0x50
    unsigned int unk54;      // +0x54
    unsigned int unk58;      // +0x58
    unsigned int unk5c;      // +0x5c
    unsigned int unk60;      // +0x60
    unsigned int unk64;      // +0x64
    float unk68;             // +0x68
    float unk6c;             // +0x6c
    float unk70;             // +0x70
    unsigned int unk74;      // +0x74
};

extern unsigned int NiInterpolator_INVALID_QUATERNION;
extern unsigned int NiInterpolator_INVALID_QUATERNION_m_fX;
extern unsigned int NiInterpolator_INVALID_QUATERNION_m_fY;
extern unsigned int NiInterpolator_INVALID_QUATERNION_m_fZ;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;
extern void* NiPathInterpolator_vftable[];

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x74; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

// src: PC_PDB_2019 0x141c218b0
Interpolator* NiPathInterpolator_CreateObject()
{
    AutoAllocContext ctx;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x78, 0, false);
    Interpolator* object;
    if (storage) {
        NiKeyBasedInterpolator_ctor(storage);
        unsigned long long zero = 0;
        object = (Interpolator*)storage;
        object->vtbl = NiPathInterpolator_vftable;
        unsigned short* pf = &object->flags.m_uiFlags;
        *pf = 0;
        object->unk28 = zero;
        object->unk30 = zero;
        object->unk58 = NiInterpolator_INVALID_QUATERNION;
        object->unk5c = NiInterpolator_INVALID_QUATERNION_m_fX;
        object->unk60 = NiInterpolator_INVALID_QUATERNION_m_fY;
        object->unk64 = NiInterpolator_INVALID_QUATERNION_m_fZ;
        object->unk68 = NiInterpolator_INVALID_POINT3;
        object->unk6c = NiInterpolator_INVALID_POINT3_y;
        object->unk70 = NiInterpolator_INVALID_POINT3_z;
        *pf = 0;
        *(unsigned long long*)object->unk1c = zero;
        *pf &= 0xffcb;
        *(unsigned long long*)object->unk44 = zero;
        object->unk54 = 1;
        object->unk4c = 0;
        *pf &= 0xffbf;
        *pf |= 2;
        object->unk50 = 0;
        object->unk38 = zero;
        object->unk40 = -1.0f;
        *pf |= 1;
        object->unk74 = 0xff7fffff;
    } else {
        object = 0;
    }
    return object;
}
}   // namespace ns_NiPathInterpolator_CreateObject

// @f4 0x141c21a00  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:30
extern unsigned char NiPathInterpolator_vftable[];
extern unsigned char NiInterpolator_INVALID_POINT3[];
extern unsigned char NiInterpolator_INVALID_POINT3_y[];
extern unsigned char NiInterpolator_INVALID_POINT3_z[];
extern unsigned char NiInterpolator_INVALID_QUATERNION[];
extern unsigned char NiInterpolator_INVALID_QUATERNION_m_fX[];
extern unsigned char NiInterpolator_INVALID_QUATERNION_m_fY[];
extern unsigned char NiInterpolator_INVALID_QUATERNION_m_fZ[];
void NiKeyBasedInterpolator_ctor(__int64);

__int64 NiPathInterpolator_ctor(__int64 self, __int64 pkPathData, __int64 pkPctData)
{
    unsigned short* vp9000;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1024;
    unsigned int v1025;
    unsigned int v1026;
    unsigned int v1027;
    float v1028;
    float v1029;
    float v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    v1004 = (__int64)((__int64)(pkPctData));
    v1005 = (__int64)((__int64)(pkPathData));
    v1006 = (__int64)((__int64)(self));
    NiKeyBasedInterpolator_ctor((__int64)((__int64)(self)));
    v1020 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((__int64)NiPathInterpolator_vftable);
    *(__int64*)((char*)(v1006)) = (__int64)(v1021);
    vp9000 = (unsigned short*)((char*)(v1006) + 24);
    *vp9000 = (unsigned short)((unsigned short)(v1020));
    *(__int64*)((char*)(v1006) + 40) = (__int64)(v1005);
    if (v1005 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1005) + 8));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)(v1006) + 48) = (__int64)(v1004);
    if (v1004 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1004) + 8));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1022 = (unsigned int)((int)(*(int*)NiInterpolator_INVALID_QUATERNION));
    *(int*)((char*)(v1006) + 88) = (int)(v1022);
    v1024 = (unsigned int)((int)(*(int*)NiInterpolator_INVALID_QUATERNION_m_fX));
    *(int*)((char*)(v1006) + 92) = (int)(v1024);
    v1025 = (unsigned int)((int)(*(int*)NiInterpolator_INVALID_QUATERNION_m_fY));
    *(int*)((char*)(v1006) + 96) = (int)(v1025);
    v1026 = (unsigned int)((int)(*(int*)NiInterpolator_INVALID_QUATERNION_m_fZ));
    *(int*)((char*)(v1006) + 100) = (int)(v1026);
    v1027 = (unsigned int)((int)65483);
    v1028 = (float)((float)(*(float*)NiInterpolator_INVALID_POINT3));
    *(float*)((char*)(v1006) + 104) = (float)(v1028);
    v1029 = (float)((float)(*(float*)NiInterpolator_INVALID_POINT3_y));
    *(float*)((char*)(v1006) + 108) = (float)(v1029);
    v1030 = (float)((float)(*(float*)NiInterpolator_INVALID_POINT3_z));
    *(float*)((char*)(v1006) + 112) = (float)(v1030);
    *vp9000 = (unsigned short)((unsigned short)(v1020));
    *(__int64*)((char*)(v1006) + 28) = (__int64)(v1020);
    *vp9000 &= (unsigned short)(v1027);
    *(__int64*)((char*)(v1006) + 68) = (__int64)(v1020);
    *(int*)((char*)(v1006) + 84) = (int)((int)1);
    *(unsigned short*)((char*)(v1006) + 76) = (unsigned short)((unsigned short)(v1020));
    v1031 = (unsigned int)((int)65471);
    *vp9000 &= (unsigned short)(v1031);
    *vp9000 |= (unsigned short)2;
    *(int*)((char*)(v1006) + 80) = (int)((unsigned int)(v1020));
    *(__int64*)((char*)(v1006) + 56) = (__int64)(v1020);
    *(int*)((char*)(v1006) + 64) = (int)((int)(-1082130432));
    *vp9000 |= (unsigned short)1;
    *(int*)((char*)(v1006) + 116) = (int)((int)(-8388609));
    v1032 = (__int64)(v1006);
    return (__int64)(v1032);
}

// @f4 0x141c21b00  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:54
namespace ns_NiPathInterpolator_dtor {
// A reference-counted payload held by the intrusive pointers below.
// The second virtual slot frees the object when the count drops to zero.
// src: reasoned name (count at +0x08, release hook at vtable slot 1).
struct NiRefObject {
    virtual void UnusedSlot() = 0;   // vtable slot 0
    virtual void Destroy() = 0;      // vtable slot 1
    volatile long count;             // +0x08
};

// Destroyed object: the vtable lives at +0x00, the intrusive pointers at
// +0x28 and +0x30, and a raw allocation at +0x38.  src: RTTI.
struct NiPathInterpolator {
    void* vtable;            // +0x00
    uint64_t unk08;          // +0x08
    uint64_t unk10;          // +0x10
    uint64_t unk18;          // +0x18
    uint64_t unk20;          // +0x20
    NiRefObject* path;           // +0x28
    NiRefObject* keys;           // +0x30
    void* buffer;            // +0x38
};

extern "C" {
extern unsigned char NiPathInterpolator_vftable[];                 // NiPathInterpolator vftable
void NiFree_NiMemoryDefines(void* memory);                     // NiFree
void NiKeyBasedInterpolator_dtor(void* self);                       // base destructor
}

// Releases the payloads owned by an interpolator and hands it to its base
// destructor.  src: RTTI (NiPathInterpolator).
void NiPathInterpolator_Destroy(NiPathInterpolator* self)
{
    self->vtable = NiPathInterpolator_vftable;

    NiRefObject* old = self->path;
    if (old)
    {
        self->path = nullptr;
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    old = self->keys;
    if (old)
    {
        self->keys = nullptr;
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    NiFree_NiMemoryDefines(self->buffer);

    old = self->keys;
    if (old)
    {
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }
    old = self->path;
    if (old)
    {
        long remaining = _InterlockedDecrement(&old->count);
        if (remaining == 0)
            old->Destroy();
    }

    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace ns_NiPathInterpolator_dtor

// @f4 0x141c21dd0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:330
class NiPathInterpolator;

bool NiPathInterpolator_IsTransformValueSupported(const NiPathInterpolator*)
{
    return true;
}

// @f4 0x141c21f70  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:227
namespace ns_NiPathInterpolator_ReplacePctKeys {
struct NiPathInterpolator;
struct Object2;
struct NiFloatData;

struct NiPathInterpolator
{
    uint8_t pad0[0x20];
    int m_uiLastPctIdx; // +0x20
    uint8_t pad24[0xc];
    NiFloatData* m_spPctData; // +0x30
    void ReplacePctKeys(NiFloatKey* apArg2, unsigned int apArg3, int apArg4);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

struct NiFloatData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiFloatData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
void* NiObject_ctor(Object2*);
void* NiFloatData_ReplaceAnim(void*, void*, int, int);

void NiPathInterpolator::ReplacePctKeys(NiFloatKey* pkKeys, unsigned int uiNumKeys, int eType)
{
    if (m_spPctData == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, uiNumKeys, eType);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            NiObject_ctor(result2);
            result2->m10 = 0;
            result2->m0 = NiFloatData_vftable;
            result2->m18 = 0;
            result2->m20 = 0;
            result2->m24 = 0;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)m_spPctData != value5)
        {
            NiFloatData* value7 = m_spPctData;
            if (value5 != 0)
            {
                void* value6 = m_spPctData;
                _InterlockedIncrement((long*)&value5->m8);
                value7 = (NiFloatData*)value6;
            }
            m_spPctData = (NiFloatData*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m_uiRefCount);
                if (count0 == 0)
                {
                    value7->DeleteThis();
                }
            }
        }
    }
    NiFloatData_ReplaceAnim(m_spPctData, pkKeys, uiNumKeys, eType);
    m_uiLastPctIdx = 0;
}
}   // namespace ns_NiPathInterpolator_ReplacePctKeys

// @f4 0x141c22060  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:237
namespace ns_NiPathInterpolator_GetTotalPathLength {
extern void* NiMalloc_uint64(size_t size);
extern void NiFree_NiMemoryDefines(void* ptr);

struct NiPosData {
    uint8_t baseData[0x10];
    uint32_t numKeys;
};

class NiFloatData;
class NiPathInterpolator {
public:
    uint8_t baseData[0x28];
    NiPosData* m_spPathData;
    NiFloatData* m_spPctData;
    mutable float* m_pfPartialLength;
    mutable float m_fTotalLength;

    float NiPathInterpolator_PathLength(int i0, int i1, float fTime) const;
    float GetTotalPathLength() const;
};

// src: PC_PDB_2019 0x141c22060
float NiPathInterpolator::GetTotalPathLength() const
{
    if (m_fTotalLength < 0.0f) {
        uint32_t numKeys = m_spPathData ? m_spPathData->numKeys : 0;
        NiFree_NiMemoryDefines(m_pfPartialLength);
        m_pfPartialLength = static_cast<float*>(NiMalloc_uint64(static_cast<size_t>(numKeys) * sizeof(float)));
        m_pfPartialLength[0] = 0.0f;
        for (uint32_t i0 = 0, i1 = 1; i0 < numKeys - 1; ++i0, ++i1) { float arcLength = NiPathInterpolator_PathLength(i0, i1, 1.0f); m_pfPartialLength[i1] = m_pfPartialLength[i0] + arcLength; }
        m_fTotalLength = m_pfPartialLength[numKeys - 1];
    }
    return m_fTotalLength;
}
}   // namespace ns_NiPathInterpolator_GetTotalPathLength

// @f4 0x141c22160  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:61
class NiPathInterpolator;

unsigned int NiPathInterpolator_GetKeyChannelCount(const NiPathInterpolator*)
{
    return 2u;
}

// @f4 0x141c22170  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:66
namespace ns_NiPathInterpolator_GetKeyCount {
// The key count of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint32_t NiPathInterpolator_GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint32_t NiPathInterpolator::NiPathInterpolator_GetKeyCount(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (pathData)
            return pathData->data.numKeys;
    }
    else if (usChannel == 1 && percentData)
    {
        return percentData->data.numKeys;
    }
    return 0;
}
}   // namespace ns_NiPathInterpolator_GetKeyCount

// @f4 0x141c221a0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:90
namespace ns_NiPathInterpolator_GetKeyType {
// The key type of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint32_t NiPathInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint32_t NiPathInterpolator::NiPathInterpolator_GetKeyType(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (pathData)
            return pathData->data.interpolation;
    }
    else if (usChannel == 1 && percentData)
    {
        return percentData->data.interpolation;
    }
    return NiAnimationKey::NOINTERP;
}
}   // namespace ns_NiPathInterpolator_GetKeyType

// @f4 0x141c221d0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:123
namespace ns_NiPathInterpolator_GetKeyContent {
// The kind of keys a path interpolator holds on a channel: position keys on channel 0 (the path), float keys on
// channel 1 (the percentage along it), none on any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (NiPathInterpolator)
class NiPathInterpolator
{
public:
    enum
    {
        kFloatKeys = 0,
        kPositionKeys = 1,
        kNoKeys = 6
    };

    virtual ~NiPathInterpolator();
    uint32_t NiPathInterpolator_GetKeyContent(uint16_t channel) const;
};

uint32_t NiPathInterpolator::NiPathInterpolator_GetKeyContent(uint16_t usChannel) const
{
    if (usChannel == 0)
        return kPositionKeys;
    return usChannel == 1 ? kFloatKeys : kNoKeys;
}
}   // namespace ns_NiPathInterpolator_GetKeyContent

// @f4 0x141c221f0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:135
namespace ns_NiPathInterpolator_GetKeyArray {
class NiAnimationKey;
// The key array of a channel: the path's for channel 0, the percent's for 1; null otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    void* NiPathInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

void* NiPathInterpolator::NiPathInterpolator_GetKeyArray(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (pathData)
            return pathData->data.keys;
    }
    else if (usChannel == 1 && percentData)
    {
        return percentData->data.keys;
    }
    return NULL;
}
}   // namespace ns_NiPathInterpolator_GetKeyArray

// @f4 0x141c22220  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:169
namespace ns_NiPathInterpolator_GetKeyStride {
// The size of one key of a channel: the path's for channel 0, the percent's for 1; 0 otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    uint8_t NiPathInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

uint8_t NiPathInterpolator::NiPathInterpolator_GetKeyStride(uint16_t usChannel) const
{
    if (usChannel == 0)
    {
        if (pathData)
            return pathData->data.keySize;
    }
    else if (usChannel == 1 && percentData)
    {
        return percentData->data.keySize;
    }
    return 0;
}
}   // namespace ns_NiPathInterpolator_GetKeyStride

// @f4 0x141c22250  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:721
class NiPathInterpolator;

bool NiPathInterpolator_GetChannelPosed(const NiPathInterpolator*)
{
    return false;
}

// @f4 0x141c22260  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:728
namespace ns_NiPathInterpolator_GuaranteeTimeRange {
// Makes the percent data cover a time range, when there is percent data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// A key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys, Interpolation, Keys),
// with the size in bytes of one key after them (our own words).
struct KeyGroup
{
    uint32_t numKeys;
    unsigned char unknown04[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiPosData); its key group as nif.xml names it (Data)
class NiPosData : public NiObject
{
public:
    KeyGroup data;
};

// src: RTTI (NiFloatData); its key group as nif.xml names it (Data)
class NiFloatData : public NiObject
{
public:
    KeyGroup data;
};

// Makes a float data's keys cover a time range.
void NiFloatData_GuaranteeKeysAtStartAndEnd(NiFloatData* data, float start, float end);

// src: RTTI (NiPathInterpolator); its data fields as the NIF format names them (src: nif.xml (NifTools), Path Data,
// Percent Data).
class NiPathInterpolator : public NiObject
{
public:
    void NiPathInterpolator_GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x18];
    NiPosData* pathData;        // 028
    NiFloatData* percentData;   // 030
};

void NiPathInterpolator::NiPathInterpolator_GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (percentData)
        NiFloatData_GuaranteeKeysAtStartAndEnd(percentData, fStartTime, fEndTime);
}
}   // namespace ns_NiPathInterpolator_GuaranteeTimeRange

// @f4 0x141c22340  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:814
namespace ns_NiPathInterpolator_ProcessClone {
// Finishes cloning a path interpolator: its base object's part, then its position data and float data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);

    void NiObject_ProcessClone(NiCloningProcess& cloning);   // NiObject::ProcessClone, the base class's own

    unsigned char unknown008[0x8];
};



// src: RTTI (NiPosData)
class NiPosData : public NiObject
{
};

// src: RTTI (NiPathInterpolator); its two data fields named by their RTTI types.
class NiPathInterpolator : public NiObject
{
public:
    void NiPathInterpolator_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x18];
    NiPosData* posData;
    NiFloatData* floatData;
};

void NiPathInterpolator::NiPathInterpolator_ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::NiObject_ProcessClone(kCloning);
    if (posData)
        posData->ProcessClone(kCloning);
    if (floatData)
        floatData->ProcessClone(kCloning);
}
}   // namespace ns_NiPathInterpolator_ProcessClone

// @f4 0x141c22390  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:487
namespace ns_NiPathInterpolator_GenPathInterp {
class NiPosKey;
class NiPosData {
public:
    char pad[0x18];
    NiPosKey* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
};

typedef void (*InterpFunction)(float fTime, const void* pKey0, const void* pKey1, void* pResult);
extern InterpFunction NiAnimationKey_ms_interps_6[];

class NiPathInterpolator {
public:
    char pad[0x28];
    NiPosData* m_spPathData;

    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
};

// src: PC_PDB_2019 0x141c22390
NiPoint3 NiPathInterpolator::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    NiPosData* pkPathData = m_spPathData;
    void* pkKeys = 0;
    int eType;
    unsigned char ucSize;

    if (pkPathData) {
        eType = pkPathData->m_eType;
        ucSize = pkPathData->m_ucKeySize;
        pkKeys = pkPathData->m_pkKeys;
    } else {
        eType = 0;
        ucSize = 0;
    }

    InterpFunction pfnInterp = NiAnimationKey_ms_interps_6[eType];
    NiPoint3 kResult;
    pfnInterp(fNormTime, (const char*)pkKeys + (unsigned int)iI1 * ucSize,
        (const char*)pkKeys + (unsigned int)iI2 * ucSize, &kResult);
    return kResult;
}
}   // namespace ns_NiPathInterpolator_GenPathInterp

// @f4 0x141c232d0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:265
namespace ns_NiPathInterpolator_SetConstantVelocityData {
// Computes the object's current value.  src: reasoned name
extern "C" float NiPathInterpolator_GetTotalPathLength(void* aSelf);

// The object.  src: reasoned name
struct NiPathInterpolator
{
    char pad000[0x18];
    unsigned short m_uFlags;  // 0x18
    char pad01A[0x26];
    float m_fTotalLength;                // 0x40
    void SetConstantVelocityData();
};

// Refreshes the value when the object is dirty.
// src: reasoned name
void NiPathInterpolator::SetConstantVelocityData()
{
    if (m_uFlags & 1)
    {
        float* pValue = &m_fTotalLength;
        *pValue = NiPathInterpolator_GetTotalPathLength(this);
        m_uFlags &= 0xFFFE;
    }
}
}   // namespace ns_NiPathInterpolator_SetConstantVelocityData

// @f4 0x141c23490  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:974
void* NiKeyBasedInterpolator_GetChannelTimeRange(void* a, uint16_t b, float* c, float* d);
void* NiPathInterpolator_GetActiveTimeRangeImpl(void* a, float* b, float* c) { return NiKeyBasedInterpolator_GetChannelTimeRange(a, 1, b, c); }

// @f4 0x141c234b0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:832
void NiPathInterpolator_CreateObject();

void CreateNS_NiPathInterpolator_Create(void)
{
    NiPathInterpolator_CreateObject();
    return;
}

// @f4 0x141c234c0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_short {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_short(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_short

// @f4 0x141c234e0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiPathInterpolator {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiPathInterpolator(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiPathInterpolator

// @f4 0x141c23500  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiPathInterpolator_BankDir {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiPathInterpolator_BankDir(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPathInterpolator_BankDir

// @f4 0x141c23520  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_short {

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, T* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(T);
    os.Write(pValue, uiNumEls * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<short>(NiBinaryStream& stream, short* values, uint32_t count)
{
    uint32_t elementSize = sizeof(short);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_short

// @f4 0x141c23540  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiPathInterpolator {

// src: RTTI (class key)
class NiPathInterpolator;


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, T* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(T);
    os.Write(pValue, uiNumEls * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiPathInterpolator>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiPathInterpolator>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiPathInterpolator>);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiPathInterpolator

// @f4 0x141c23560  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}

// @f4 0x141c23580  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_short_NiPathInterpolator {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiStreamLoadBinary_short(NiStream* kStream, uint64_t value)
{
    NiBinaryStream* subObject = kStream->m_pkIstr;
    uint64_t result = subObject->DoRead(value, 2);
    subObject->m_uiAbsoluteCurrentPos += result;
}
}   // namespace ns_NiStreamLoadBinary_short_NiPathInterpolator

// @f4 0x141c235b0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiPathInterpolator {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiStreamLoadBinary_NiTFlags_unsigned_short_NiPathInterpolator(NiStream* kStream, uint64_t value)
{
    NiBinaryStream* subObject = kStream->m_pkIstr;
    uint64_t result = subObject->DoRead(value, 2);
    subObject->m_uiAbsoluteCurrentPos += result;
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiPathInterpolator

// @f4 0x141c235e0  gamebryo/corelibs/nimain/NiStream.inl:42
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiPathInterpolator_BankDir(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x141c23610  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_short_NiPathInterpolator {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_short(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_short_NiPathInterpolator

// @f4 0x141c23640  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiPathInterpolator {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_NiTFlags_unsigned_short_NiPathInterpolator(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiPathInterpolator

// @f4 0x141c23670  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPathInterpolator_BankDir {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPathInterpolator_BankDir(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPathInterpolator_BankDir

// @f4 0x141c236d0  gamebryo/corelibs/nianimation/NiPosData.inl:17
namespace ns_NiPosData_ctor {
struct NiPosData
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* NiPosData_vftable[];
void NiObject_ctor(NiPosData* apThis);

NiPosData* NiPosData_ctor(NiPosData* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiPosData_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace ns_NiPosData_ctor

// @f4 0x141c23720  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_NiPosData_operator_assign_NiPathInterpolator(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141c23790
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPathInterpolator_dtor(void*, int);

void* NiPathInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPathInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c237f0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPosData_dtor(void*, int);

void* NiPosData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPosData_dtor(apArg1, apArg2);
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

// @f4 0x141c23a50  gamebryo/corelibs/nianimation/NiPathInterpolator.h:35
namespace ns_NiPathInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPathInterpolator_ms_RTTI;

class NiPathInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPathInterpolator::GetRTTI() const
{
    return &NiPathInterpolator_ms_RTTI;
}
}   // namespace ns_NiPathInterpolator_GetRTTI

// @f4 0x141c23a60  gamebryo/corelibs/nianimation/NiPosData.h:32
extern const NiRTTI NiPosData_ms_RTTI;

class NiPosData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPosData::GetRTTI() const
{
    return &NiPosData_ms_RTTI;
}

// @f4 0x141c23a70  gamebryo/corelibs/nianimation/NiPathInterpolator.inl:138
namespace ns_NiPathInterpolator_GetSmoothing {
struct NiPathInterpolator {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float m_fSmoothing;
    float GetSmoothing();
};

// src: reasoned - float accessor at offset 0x48
float NiPathInterpolator::GetSmoothing()
{
    return m_fSmoothing;
}
}   // namespace ns_NiPathInterpolator_GetSmoothing

// @f4 0x141c23a80  gamebryo/corelibs/nianimation/NiAnimationKey.inl:35
// Returns the float stored at the start of the given object.
float NiAnimationKey_GetTime(const float* value)
{
    return *value;
}

// @f4 0x141c23a90  gamebryo/corelibs/nianimation/NiQuatTransform.inl:177
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

struct AnimationTransform
{
    Quaternion rotation;
    Point3 translation;
    float scale;
};

void NiQuatTransform_MakeInvalid(AnimationTransform* transform)
{
    const float invalid = -FLT_MAX;
    transform->rotation.w = invalid;
    transform->translation.x = invalid;
    transform->scale = invalid;
}

// @f4 0x141c23ab0  gamebryo/corelibs/nimain/nismartpointer.h:82
// A reference-counted object: vtable pointer at offset 0, 32-bit refcount at offset 8.
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

// NiPointer_NiPosData_Release: release a reference.  When the count reaches zero, dispatch the
// object's virtual cleanup (vtable slot 1) with the object as `this`.
void NiPointer_NiPosData_Release(void*, RefCounted* obj)
{
    if (!obj)
        return;
    if (_InterlockedDecrement(&obj->refCount) != 0)
        return;
    typedef void (*DestroyFn)(RefCounted*);
    ((DestroyFn)obj->vtable[1])(obj);
}

// @f4 0x141c23ad0  gamebryo/corelibs/nianimation/NiPathInterpolator.inl:71
namespace ns_NiPathInterpolator_SetAllowFlip {
// NiPathInterpolator_SetAllowFlip: sets or clears flag 0x4 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct NiPathInterpolator {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t m_uFlags;  // 18

    void NiPathInterpolator_SetAllowFlip(bool a_set);
};

void NiPathInterpolator::NiPathInterpolator_SetAllowFlip(bool bAllowFlip)
{
    if (bAllowFlip) {
        m_uFlags |= 0x4;
    } else {
        m_uFlags &= ~0x4;
    }
}
}   // namespace ns_NiPathInterpolator_SetAllowFlip

// @f4 0x141c23af0  gamebryo/corelibs/nianimation/NiPathInterpolator.inl:81
namespace ns_NiPathInterpolator_SetBank {
// NiPathInterpolator_SetBank: sets or clears flag 0x8 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct NiPathInterpolator {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t m_uFlags;  // 18

    void NiPathInterpolator_SetBank(bool a_set);
};

void NiPathInterpolator::NiPathInterpolator_SetBank(bool bBank)
{
    if (bBank) {
        m_uFlags |= 0x8;
    } else {
        m_uFlags &= ~0x8;
    }
}
}   // namespace ns_NiPathInterpolator_SetBank

// @f4 0x141c23b10  gamebryo/corelibs/nianimation/NiPathInterpolator.inl:91
namespace ns_NiPathInterpolator_SetBankDir {
struct NiPathInterpolator
{
    uint8_t unk00[0x54];
    uint32_t m_eBankDir; // 0x54
    void SetBankDir(uint32_t value);
};

// Sets the 32-bit field at offset 0x54.
void NiPathInterpolator::SetBankDir(uint32_t eDir)
{
    m_eBankDir = eDir;
}
}   // namespace ns_NiPathInterpolator_SetBankDir

// @f4 0x141c23b20  gamebryo/corelibs/nimain/niflags.h:43
void NiTFlags_unsigned_short_NiPathInterpolator_SetBit(uint16_t* value, bool enable, uint16_t mask)
{
    if (enable)
        *value |= mask;
    else
        *value &= ~mask;
}

// @f4 0x141c23b40  gamebryo/corelibs/nianimation/NiPathInterpolator.h:39
namespace ns_NiPathInterpolator_SetBit {
struct NiPathInterpolator
{
    uint8_t unknown000[0x18];
    uint16_t m_uFlags;
    void SetBit(bool set, uint16_t mask);
};

void NiPathInterpolator::SetBit(bool bVal, uint16_t uMask)
{
    if (bVal)
        m_uFlags |= uMask;
    else
        m_uFlags &= ~uMask;
}
}   // namespace ns_NiPathInterpolator_SetBit

// @f4 0x141c23b60  gamebryo/corelibs/nianimation/NiPathInterpolator.inl:173
namespace ns_NiPathInterpolator_SetCVDataNeedsUpdate {
// NiPathInterpolator_SetCVDataNeedsUpdate: sets or clears flag 0x1 of the 16-bit flags at +0x18.
// src: reasoned (name unknown)
struct NiPathInterpolator {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint16_t m_uFlags;  // 18

    void NiPathInterpolator_SetCVDataNeedsUpdate(bool a_set);
};

void NiPathInterpolator::NiPathInterpolator_SetCVDataNeedsUpdate(bool bUpdate)
{
    if (bUpdate) {
        m_uFlags |= 0x1;
    } else {
        m_uFlags &= ~0x1;
    }
}
}   // namespace ns_NiPathInterpolator_SetCVDataNeedsUpdate

// @f4 0x141c23b80  gamebryo/corelibs/nianimation/NiPathInterpolator.inl:101
namespace ns_NiPathInterpolator_SetConstVelocity {
extern "C" float NiPathInterpolator_GetTotalPathLength(void* self);

struct NiPathInterpolator
{
    char pad000[0x18];
    unsigned short m_uFlags;
    char pad01a[0x26];
    float m_fTotalLength;
    void SetConstVelocity(bool bConstVelocity);
};

void NiPathInterpolator::SetConstVelocity(bool bConstVelocity)
{
    if (bConstVelocity)
    {
        m_uFlags |= 0x10;
        if (m_uFlags & 1)
        {
            float& f = m_fTotalLength;
            f = NiPathInterpolator_GetTotalPathLength(this);
            m_uFlags &= 0xFFFE;
        }
    }
    else
    {
        m_uFlags &= 0xFFEF;
    }
}
}   // namespace ns_NiPathInterpolator_SetConstVelocity

// @f4 0x141c23cb0  gamebryo/corelibs/nianimation/NiPathInterpolator.h:137
void NiInterpolator_Update();

void NiPathInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c23cc0  gamebryo/corelibs/nianimation/NiPathInterpolator.h:139
void NiInterpolator_Update_NiColorA();

void NiPathInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c23cd0  gamebryo/corelibs/nianimation/NiPathInterpolator.h:138
void NiInterpolator_Update_NiPoint3();

void NiPathInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c23ce0  gamebryo/corelibs/nianimation/NiPathInterpolator.h:140
void NiInterpolator_Update_NiQuaternion();

void NiPathInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c23cf0  gamebryo/corelibs/nianimation/NiPathInterpolator.h:136
void NiInterpolator_Update_bool();

void NiPathInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af0b30  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPathInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPathInterpolator type by name.  src: STRING "NiPathInterpolator"
void init_NiPathInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiPathInterpolator_ms_RTTI, "NiPathInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
