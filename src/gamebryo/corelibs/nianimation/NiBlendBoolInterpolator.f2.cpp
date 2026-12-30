// Functions of gamebryo/corelibs/nianimation/NiBlendBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiObjectNET.h"
#include "types/NiInterpolator.h"

// @f4 0x141c315a0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:130
namespace ns_NiBlendBoolInterpolator_Update_bool {
class NiObjectNET;
class NiInterpolator;

struct NiInterpolatorDispatch {
    void (*objectAndOtherValueOperations[45])();
    bool (*updateBool)(NiInterpolator*, float, NiObjectNET*, bool&);
};

class NiInterpolator {
public:
    bool Update(float time, NiObjectNET* target, bool& value) {
        return m_dispatch->updateBool(this, time, target, value);
    }

private:
    const NiInterpolatorDispatch* m_dispatch;
};

class NiBlendInterpolator : public NiObject {
public:
    void ComputeNormalizedWeights();

protected:
    enum { MANAGER_CONTROLLED = 1 };

    float m_fLastTime;
    unsigned char m_interpolatorTail[4];
    unsigned char m_ucFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    unsigned char m_ucHighPriority;
    unsigned char m_ucNextHighPriority;
    struct InterpArrayItem;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_spSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighWeightSum;
    float m_fNextHighWeightSum;
    float m_fHighEaseSpinner;
};

class NiBlendBoolInterpolator : public NiBlendInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

protected:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    bool UpdateSingleValue(float time, NiObjectNET* target, bool& value);
    unsigned char m_bBoolValue;
};

extern const float NiBlendInterpolator_INVALID_TIME;
extern const unsigned char NiInterpolator_INVALID_BOOL;

inline bool NiBlendBoolInterpolator::UpdateSingleValue(float time, NiObjectNET* target, bool& value) {
    if (m_ucFlags & MANAGER_CONTROLLED)
        time = m_fSingleTime;
    if (time == NiBlendInterpolator_INVALID_TIME)
        return false;
    if (m_spSingleInterpolator->Update(time, target, value)) {
        m_bBoolValue = value;
        return true;
    }

    value = false;
    m_bBoolValue = NiInterpolator_INVALID_BOOL;
    return false;
}

// src: PC_PDB_2019 0x141c315a0
bool NiBlendBoolInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) {
    bool updated = false;
    if (m_ucInterpCount == 1) {
        updated = UpdateSingleValue(fTime, pkInterpTarget, bValue);
    } else if (m_ucInterpCount != 0) {
        ComputeNormalizedWeights();
        updated = BlendValues(fTime, pkInterpTarget, bValue);
    }

    m_fLastTime = fTime;
    return updated;
}
}   // namespace ns_NiBlendBoolInterpolator_Update_bool

// @f4 0x141c316c0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:49
namespace ns_NiBlendBoolInterpolator_StoreSingleValue {
// The state object that is asked whether the operation may proceed.
struct NiBlendBoolInterpolator
{
    unsigned char pad18[0x18];
    uint8_t m_uFlags;            // 0x18
    unsigned char pad19[0x0f];// 0x19
    NiInterpolator* m_pkSingleInterpolator;             // 0x28
    unsigned char pad30[4];   // 0x30
    float m_fSingleTime;            // 0x34
    unsigned char pad38[0x10];// 0x38
    uint8_t m_bBoolValue;           // 0x48
};

extern "C" float NiBlendInterpolator_INVALID_TIME;
extern "C" uint8_t NiInterpolator_INVALID_BOOL;

// Checks the state's flag and object, then records the result.
extern "C" bool NiBlendBoolInterpolator_StoreSingleValue(NiBlendBoolInterpolator* self, float fTime, NiObjectNET* pkInterpTarget, uint8_t* bValue)
{
    if ((self->m_uFlags & 1) != 0)
        fTime = self->m_fSingleTime;

    if (fTime == NiBlendInterpolator_INVALID_TIME)
        return false;

    void** vtable = *(void***)self->m_pkSingleInterpolator;
    typedef bool (*Check)(void* object);
    if (reinterpret_cast<Check>(vtable[0x168 / 8])(self->m_pkSingleInterpolator))
    {
        self->m_bBoolValue = *bValue;
        return true;
    }

    *bValue = 0;
    self->m_bBoolValue = NiInterpolator_INVALID_BOOL;
    return false;
}
}   // namespace ns_NiBlendBoolInterpolator_StoreSingleValue

// @f4 0x141c31730  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:71
namespace ns_NiBlendBoolInterpolator_BlendValues {
class NiObjectNET;
class NiInterpolator;
struct InterpolatorMethods {
    void* objectMethods[45];
    bool (*UpdateBool)(NiInterpolator*, float, NiObjectNET*, bool&);
};
class NiInterpolator {
public:
    InterpolatorMethods* methods;
    unsigned refCount;
    unsigned refObjectState;
    float m_fLastTime;
};
class NiBlendInterpolator : public NiInterpolator {
public:
    struct InterpArrayItem {
        NiInterpolator* m_spInterpolator;
        float m_fWeight, m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner, m_fUpdateTime;
    };
    unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
    char m_cHighPriority, m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold, m_fSingleTime, m_fHighSumOfWeights,
          m_fNextHighSumOfWeights, m_fHighEaseSpinner;
    bool GetUpdateTimeForItem(unsigned char index, float& time) const;
};
extern const float NiBlendInterpolator_INVALID_TIME;
extern const unsigned char NiInterpolator_INVALID_BOOL;
inline bool NiBlendInterpolator::GetUpdateTimeForItem(unsigned char index, float& time) const {
    const InterpArrayItem& item = m_pkInterpArray[index];
    if (!item.m_spInterpolator || 0.0f == item.m_fNormalizedWeight)
        return false;
    if (m_uFlags & 1)
        time = item.m_fUpdateTime;
    return time != NiBlendInterpolator_INVALID_TIME;
}
class NiBlendBoolInterpolator : public NiBlendInterpolator {
    unsigned char m_bBoolValue;
protected:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
};

// src: PC_PDB_2019 0x141c31730
bool NiBlendBoolInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) {
    float totalValue = 0.0f;
    float totalWeight = 1.0f;
    bool modified = false;
    for (unsigned char i = 0; i < m_ucArraySize; ++i) {
        NiInterpolator* child = m_pkInterpArray[i].m_spInterpolator;
        if (child && m_pkInterpArray[i].m_fNormalizedWeight > 0.0f) {
            float updateTime = fTime;
            if (!GetUpdateTimeForItem(i, updateTime)) {
                totalWeight -= m_pkInterpArray[i].m_fNormalizedWeight;
                continue;
            }
            bool bvalue2;
            if (child->methods->UpdateBool(child, updateTime, pkInterpTarget, bvalue2)) {
                totalValue += (bvalue2 ? 1.0f : 0.0f) * m_pkInterpArray[i].m_fNormalizedWeight;
                modified = true;
            } else {
                totalWeight -= m_pkInterpArray[i].m_fNormalizedWeight;
            }
        }
    }
    bool result;
    if (modified) {
        result = true;
        float value = totalValue / totalWeight;
        if (value < 0.5f) {
            m_bBoolValue = false;
            bValue = false;
        } else {
            m_bBoolValue = true;
            bValue = true;
        }
    } else {
        bValue = false;
        m_bBoolValue = NiInterpolator_INVALID_BOOL;
        result = false;
    }
    return result;
}
}   // namespace ns_NiBlendBoolInterpolator_BlendValues
