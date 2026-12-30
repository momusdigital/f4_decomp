// Functions of gamebryo/corelibs/nianimation/NiBlendFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <float.h>
#include "NiObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiInterpolator.h"

// @f4 0x141c252a0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:182
namespace ns_NiBlendFloatInterpolator_IsEqual {
// Two float blend interpolators are equal when they are equal as blend interpolators and have the same value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;


// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    bool NiBlendInterpolator_IsEqual(NiObject* object);   // NiBlendInterpolator::IsEqual, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    bool NiBlendFloatInterpolator_IsEqual(NiObject* object);

    float value;
};

bool NiBlendFloatInterpolator::NiBlendFloatInterpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::NiBlendInterpolator_IsEqual(pkObject))
        return false;
    NiBlendFloatInterpolator* other = static_cast<NiBlendFloatInterpolator*>(pkObject);
    if (value != other->value)
        return false;
    return true;
}
}   // namespace ns_NiBlendFloatInterpolator_IsEqual

// @f4 0x141c254d0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:49
namespace ns_NiBlendFloatInterpolator_StoreSingleValue {
class NiObjectNET;
extern float NiBlendInterpolator_INVALID_TIME;
extern float NiInterpolator_INVALID_FLOAT;

class NiInterpolator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual bool Evaluate(float value, void* context, float* result);
};

struct NiBlendFloatInterpolator {
    uint8_t unk00[0x18];
    uint8_t m_uFlags;
    uint8_t unk19[0xf];
    NiInterpolator* evaluator;
    uint32_t m_fWeightThreshold;
    float m_fSingleTime;
    uint8_t unk38[0x10];
    float result;

    bool NiBlendFloatInterpolator_StoreSingleValue(float value, NiObjectNET* context, float* out);
};

// Evaluates value (or the override when flag 1 is set); on failure stores the fallback result.
bool NiBlendFloatInterpolator::NiBlendFloatInterpolator_StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, float* fValue) {
    if (m_uFlags & 1) {
        fTime = m_fSingleTime;
    }
    if (fTime == NiBlendInterpolator_INVALID_TIME) {
        return false;
    }
    if (evaluator->Evaluate(fTime, pkInterpTarget, &result)) {
        *fValue = result;
        return true;
    }
    result = NiInterpolator_INVALID_FLOAT;
    *fValue = NiInterpolator_INVALID_FLOAT;
    return false;
}
}   // namespace ns_NiBlendFloatInterpolator_StoreSingleValue

// @f4 0x141c25560  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:68
namespace ns_NiBlendFloatInterpolator_BlendValues {
// NiBlendInterpolator::INVALID_TIME and the float interpolator's INVALID_FLOAT (both -FLT_MAX, unnamed data)
extern const float NiBlendInterpolator_INVALID_TIME;
extern const float NiInterpolator_INVALID_FLOAT;






// src: PC_PDB_2019 (class name)
template <class T, class OWNER>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }

    T m_uFlags;
};

// src: PC_PDB_2019 (class and member names)
class NiBlendInterpolator : public NiInterpolator {
public:
    enum {
        INVALID_INDEX = 0xff,
        INVALID_PRIORITY = -128
    };

    // src: PC_PDB_2019 (class name).  Reasoned member names (Gamebryo).
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetManagerControlled() const { return (m_uFlags.m_uFlags & 1) != 0; }
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem)
    {
        NiInterpolator* pkInterpolator = kItem.m_spInterpolator;
        if (pkInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
            if (GetManagerControlled()) {
                fTime = kItem.m_fUpdateTime;
            }
            if (fTime == NiBlendInterpolator_INVALID_TIME) {
                return false;
            }
            return true;
        }
        return false;
    }

    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }
    void SetComputeNormalizedWeights(bool bCompute)
    {
        m_uFlags.SetBit(bCompute, 4);
    }
    void ComputeHighPriorities();

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// src: PC_PDB_2019 (class and member names)
class NiBlendFloatInterpolator : public NiBlendInterpolator {
public:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue);

    float m_fFloatValue;
};

// src: PC_PDB_2019 0x141c25560
bool NiBlendFloatInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    float fTotalNormalizedWeight = 1.0f;
    bool bModified = false;
    m_fFloatValue = 0.0f;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
        if (m_pkInterpArray[uc].m_spInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f) {
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc])) {
                fTotalNormalizedWeight -= m_pkInterpArray[uc].m_fNormalizedWeight;
                continue;
            }

            float fvalue2;
            if (m_pkInterpArray[uc].m_spInterpolator->Update(fUpdateTime, pkInterpTarget, fvalue2)) {
                bModified = true;
                m_fFloatValue += fvalue2 * m_pkInterpArray[uc].m_fNormalizedWeight;
            } else {
                fTotalNormalizedWeight -= m_pkInterpArray[uc].m_fNormalizedWeight;
            }
        }
    }

    m_fFloatValue /= fTotalNormalizedWeight;
    if (!bModified) {
        fValue = NiInterpolator_INVALID_FLOAT;
        m_fFloatValue = NiInterpolator_INVALID_FLOAT;
        return false;
    }
    fValue = m_fFloatValue;
    return true;
}
}   // namespace ns_NiBlendFloatInterpolator_BlendValues
