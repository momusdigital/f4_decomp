// src/f4staging/f4blk_141c10000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c14630
namespace f4m_141c14630 {
float FUN_141c14430();

extern float DAT_142c4b1f4;

float FUN_141c14630(uint64_t arg1)
{
    const float callResult91 = FUN_141c14430();
    const float value141 = DAT_142c4b1f4;
    if (!(callResult91 != value141)) {
        return value141;
    } else {
        const float value361 = *reinterpret_cast<const float*>(arg1 + 0x44);
        return (callResult91 / value361);
    }
}
}   // namespace f4m_141c14630

// @f4 0x141c14c80
namespace f4m_141c14c80 {
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSAnimNote : public NiObject {
public:
    int eType;
    float fTime;
};

class BSAnimNoteListener {
public:
    void Update(BSAnimNote* apNote);
};

class NiControllerSequence;

class NiControllerManager {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    BSAnimNoteListener* pListener;

protected:
    friend class NiControllerSequence;
    void NotifySequenceActivate(NiControllerSequence* pkSequence);
};

class NiControllerSequence : public NiObject {
public:
    enum AnimState { INACTIVE, ANIMATING, EASEIN, EASEOUT, TRANSSOURCE, TRANSDEST, MORPHSOURCE };

    virtual bool Deactivate(float fEaseOutTime, bool bTransition);

    void Update(float fTime, bool bUpdateInterpolators);
    float FindCorrespondingMorphFrame(NiControllerSequence* pkSourceSequence, float fSourceSequenceTime);
    float ComputeScaledTime(float fTime, bool bUpdateLastTime);
    float GetLastTime() const { return m_fLastTime; }
    void SetState(AnimState eState)
    {
        bool bWasInactive = m_eState == INACTIVE;
        m_eState = eState;
        if (bWasInactive)
            m_pkOwner->NotifySequenceActivate(this);
    }

protected:
    void SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    void* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

const float NI_INFINITY = 3.402823466e+38f;

// src: PC_PDB_2019 0x141c14c80
void NiControllerSequence::Update(float fTime, bool bUpdateInterpolators)
{
    if (m_eState == INACTIVE) {
        ssCurAnimNIdx = -1;
        return;
    }
    if (m_fOffset == -NI_INFINITY)
        m_fOffset = -fTime;
    if (m_fStartTime == -NI_INFINITY) {
        m_fStartTime = fTime;
        m_fEndTime = fTime + m_fEndTime;
    }
    float fEaseSpinner = 1.0f;
    float fTransSpinner = 1.0f;
    switch (m_eState) {
    case EASEIN:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fEaseSpinner = (fTime - m_fStartTime) / (m_fEndTime - m_fStartTime);
        } else {
            m_eState = ANIMATING;
            m_fStartTime = 0.0f;
        }
        break;
    case TRANSDEST:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fTransSpinner = (fTime - m_fStartTime) / (m_fEndTime - m_fStartTime);
        } else {
            if (m_fDestFrame != -NI_INFINITY) {
                m_fOffset = -fTime + m_fDestFrame;
                m_fDestFrame = -NI_INFINITY;
            }
            SetState(ANIMATING);
            m_fStartTime = 0.0f;
        }
        break;
    case EASEOUT:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fEaseSpinner = (m_fEndTime - fTime) / (m_fEndTime - m_fStartTime);
        } else {
            Deactivate(0.0f, false);
            return;
        }
        break;
    case MORPHSOURCE: {
        float fStartFrame = m_pkPartnerSequence->FindCorrespondingMorphFrame(this, m_fOffset + fTime);
        fStartFrame /= m_pkPartnerSequence->m_fFrequency;
        m_pkPartnerSequence->m_fOffset = fStartFrame - fTime;
        SetState(TRANSSOURCE);
    }
    case TRANSSOURCE:
        if (fTime < m_fEndTime) {
            if (fTime < m_fStartTime)
                fTime = m_fStartTime;
            fTransSpinner = (m_fEndTime - fTime) / (m_fEndTime - m_fStartTime);
        } else {
            Deactivate(0.0f, true);
            return;
        }
        break;
    case ANIMATING:
        m_fStartTime = m_fLastScaledTime;
        break;
    default:
        break;
    }
    float fOldScaledTime = m_fLastScaledTime;
    if (bUpdateInterpolators) {
        float fUpdateTime;
        if (m_fDestFrame != -NI_INFINITY) {
            fUpdateTime = m_fDestFrame;
        } else if (m_pkPartnerSequence) {
            if (m_pkPartnerSequence->GetLastTime() != m_pkPartnerSequence->m_fOffset + fTime)
                m_pkPartnerSequence->Update(fTime, false);
            fUpdateTime = FindCorrespondingMorphFrame(m_pkPartnerSequence, m_pkPartnerSequence->m_fOffset + fTime);
            fUpdateTime /= m_fFrequency;
        } else {
            fUpdateTime = m_fOffset + fTime;
        }
        SetInterpsWeightAndTime(m_fSeqWeight * fTransSpinner, fEaseSpinner, ComputeScaledTime(fUpdateTime, true));
        if (spAnimNotesA) {
            if (fOldScaledTime > m_fLastScaledTime)
                ssCurAnimNIdx = -1;
            for (short sIndex = ssCurAnimNIdx + 1; sIndex < usNumNotes; sIndex++) {
                if (fUpdateTime > spAnimNotesA[sIndex]->fTime) {
                    ssCurAnimNIdx = sIndex;
                    m_pkOwner->pListener->Update(spAnimNotesA[sIndex]);
                } else {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_141c14c80
