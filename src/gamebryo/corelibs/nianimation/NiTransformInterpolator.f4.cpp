// Functions of gamebryo/corelibs/nianimation/NiTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/NiTransformData.h"

// @f4 0x141c1ffb0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:542
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiTransformInterpolator_CreateObject {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c1ffb0

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const float NiQuatTransform_INVALID_TRANSLATE;
extern const float NiQuatTransform_INVALID_TRANSLATE_y;
extern const float NiQuatTransform_INVALID_TRANSLATE_z;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;

class NiQuatTransform
{
public:
    __forceinline NiQuatTransform() { m_kTranslate.x = NiQuatTransform_INVALID_TRANSLATE; m_kTranslate.y = NiQuatTransform_INVALID_TRANSLATE_y; m_kTranslate.z = NiQuatTransform_INVALID_TRANSLATE_z; m_kRotate = NiQuatTransform_INVALID_ROTATE; }
    void SetTranslateValid(bool abValid) { if (!abValid) m_kTranslate.x = -3.402823466e+38F; }
    void SetRotateValid(bool abValid) { if (!abValid) m_kRotate.m_fX = -3.402823466e+38F; }
    void SetScaleValid(bool abValid) { if (!abValid) m_fScale = -3.402823466e+38F; }
    void MakeInvalid() { SetTranslateValid(false); SetRotateValid(false); SetScaleValid(false); }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};



class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;
    uint32_t m_uiPad14;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();
};

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline NiTransformInterpolator() : m_spData(0), m_usLastTransIdx(0), m_usLastRotIdx(0), m_usLastScaleIdx(0), bPose(false) { m_kTransformValue.SetTranslateValid(false); m_kTransformValue.SetRotateValid(false); m_kTransformValue.SetScaleValid(false); }
    virtual ~NiTransformInterpolator();
    static NiObject* CreateObject();

    NiQuatTransform m_kTransformValue;
    NiPointer<NiTransformData> m_spData;
    unsigned short m_usLastTransIdx;
    unsigned short m_usLastRotIdx;
    unsigned short m_usLastScaleIdx;
    bool bPose;
};

NiObject* NiTransformInterpolator::CreateObject()
{
    MemoryContextScope kScope(0x74);
    return new NiTransformInterpolator;
}
}   // namespace ns_NiTransformInterpolator_CreateObject
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c20b30  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:251
namespace ns_NiTransformInterpolator_GetSequenceInterpolator {
// src: PC_PDB_2019 0x141c20b30 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)




// src: PDB 1.10.155 (members, the virtual destructor, GetSequenceInterpolator and its parameters)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, SetTransformData, GetSequenceInterpolator and its parameters, the local)
class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    void SetTransformData(NiTransformData* pkData) { m_spData = pkData; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x20];
    NiPointer<NiTransformData> m_spData;
    unsigned short m_usLastTransIdx;
    unsigned short m_usLastRotIdx;
    unsigned short m_usLastScaleIdx;
    bool bPose;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the transform keys
// in that range.
NiInterpolator* NiTransformInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiTransformInterpolator* sequenceInterpolator =
        static_cast<NiTransformInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (sequenceInterpolator && m_spData)
    {
        NiPointer<NiTransformData> spnewData;
        m_spData->GetSequenceData(aStartTime, aEndTime, spnewData);
        sequenceInterpolator->SetTransformData(spnewData);
        sequenceInterpolator->m_usLastTransIdx = 0;
        sequenceInterpolator->m_usLastRotIdx = 0;
        sequenceInterpolator->m_usLastScaleIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace ns_NiTransformInterpolator_GetSequenceInterpolator
