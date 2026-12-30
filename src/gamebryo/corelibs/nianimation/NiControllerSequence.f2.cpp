// Functions of gamebryo/corelibs/nianimation/NiControllerSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <string.h>
#include <math.h>
#include <cmath>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BSAnimNote.h"
#include "types/BSAnimNoteListener.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiTextKeyExtraData.h"
#include "types/NiStringPalette.h"
#include "types/NiInterpolator.h"
#include "types/NiInterpController.h"
#include "types/NiBlendInterpolator.h"
#include "types/NiControllerManager.h"
#include "types/NiControllerSequence.h"

// @f4 0x141c12a70  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2595
namespace ns_NiControllerSequence_IsEqual {
// Handle to an engine string: the bytes live in the engine's string table and
// the handle keeps the table's pointer.
class BSFixedString
{
public:
    const char* QString() const;                     // 0x141b41fe0

    // Handles are the same string when they share the table's pointer, or when
    // the two strings match ignoring case.
    bool Equals(const BSFixedString& kOther) const
    {
        return m_pcData == kOther.m_pcData || _stricmp(QString(), kOther.QString()) == 0;
    }
    bool operator==(const BSFixedString& kOther) const { return m_pcData == kOther.m_pcData; }
    bool operator!=(const BSFixedString& kOther) const { return !(*this == kOther); }

    const char* m_pcData;   // +0x00
};










class NiTimeController : public NiObject
{
public:
    enum CycleType : int
    {
        CYCLE_LOOP = 0,
        CYCLE_REVERSE = 1,
        CYCLE_CLAMP = 2
    };
};


// One animation sequence: the interpolators, their ID tags and the state the
// controller manager keeps for it.
class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(const InterpArrayItem& kDest);   // 0x141c175f0

        NiPointer<NiInterpolator> m_spInterpolator;      // +0x00
        NiPointer<NiInterpController> m_spInterpCtlr;    // +0x08
        NiBlendInterpolator* m_pkBlendInterp;            // +0x10
        unsigned char m_ucBlendIdx;                      // +0x18
        unsigned char m_ucPriority;                      // +0x19
    };

    // One entry of the ID tag array: the fixed strings that name an animated
    // entity, compared as a whole and case-insensitively by BSFixedString.
    class IDTag
    {
    public:
        bool operator==(const IDTag& kOther) const
        {
            return m_kID == kOther.m_kID && m_kName == kOther.m_kName &&
                   m_kOwnerName == kOther.m_kOwnerName &&
                   m_kSequenceName == kOther.m_kSequenceName &&
                   m_kRootName == kOther.m_kRootName;
        }
        bool operator!=(const IDTag& kOther) const { return !(*this == kOther); }

        BSFixedString m_kID;             // +0x00
        BSFixedString m_kName;           // +0x08
        BSFixedString m_kOwnerName;      // +0x10
        BSFixedString m_kSequenceName;   // +0x18
        BSFixedString m_kRootName;       // +0x20
    };

    enum AnimState : int;

    virtual bool IsEqual(NiObject* pkObject);

    BSFixedString m_kName;                                // +0x10
    unsigned int m_uiArraySize;                           // +0x18
    unsigned int m_uiArrayGrowBy;                         // +0x1C
    InterpArrayItem* m_pkInterpArray;                     // +0x20
    IDTag* m_pkIDTagArray;                                // +0x28
    float m_fSeqWeight;                                   // +0x30
    NiPointer<NiTextKeyExtraData> m_spTextKeys;           // +0x38
    NiTimeController::CycleType m_eCycleType;             // +0x40
    float m_fFrequency;                                   // +0x44
    float m_fBeginKeyTime;                                // +0x48
    float m_fEndKeyTime;                                  // +0x4C
    float m_fLastTime;                                    // +0x50
    float m_fWeightedLastTime;                            // +0x54
    float m_fLastScaledTime;                              // +0x58
    NiControllerManager* m_pkOwner;                       // +0x60
    AnimState m_eState;                                   // +0x68
    float m_fOffset;                                      // +0x6C
    float m_fStartTime;                                   // +0x70
    float m_fEndTime;                                     // +0x74
    float m_fDestFrame;                                   // +0x78
    NiControllerSequence* m_pkPartnerSequence;            // +0x80
    BSFixedString m_kAccumRootName;                       // +0x88
    NiAVObject* m_pkAccumRoot;                            // +0x90
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;   // +0x98
    short ssCurAnimNIdx;                                  // +0xA0
    NiPointer<BSAnimNote>* spAnimNotesA;                  // +0xA8
    unsigned short usNumNotes;                            // +0xB0
    bool bRemovableObjects;                               // +0xB2
};

// src: PC_PDB_2019 0x141c12a70
// Two sequences are equal when they hold the same name, the same interpolators
// with the same ID tags, the same timing and the same root they accumulate on.
bool NiControllerSequence::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiControllerSequence* pkSeq = static_cast<NiControllerSequence*>(pkObject);

    if (!m_kName.Equals(pkSeq->m_kName) || m_uiArraySize != pkSeq->m_uiArraySize ||
        m_uiArrayGrowBy != pkSeq->m_uiArrayGrowBy)
        return false;

    for (unsigned int uiIndex = 0; uiIndex < m_uiArraySize; uiIndex++)
    {
        if (!m_pkInterpArray[uiIndex].IsEqual(pkSeq->m_pkInterpArray[uiIndex]))
            return false;
        if (m_pkIDTagArray[uiIndex] != pkSeq->m_pkIDTagArray[uiIndex])
            return false;
    }

    if (m_fSeqWeight != pkSeq->m_fSeqWeight)
        return false;

    if (m_spTextKeys && !pkSeq->m_spTextKeys)
        return false;
    if (!m_spTextKeys && pkSeq->m_spTextKeys)
        return false;
    if (m_spTextKeys && pkSeq->m_spTextKeys &&
        !m_spTextKeys->IsEqual(pkSeq->m_spTextKeys))
        return false;

    if (m_eCycleType != pkSeq->m_eCycleType || m_fFrequency != pkSeq->m_fFrequency ||
        m_fBeginKeyTime != pkSeq->m_fBeginKeyTime || m_fEndKeyTime != pkSeq->m_fEndKeyTime)
        return false;

    if (m_pkOwner && !pkSeq->m_pkOwner)
        return false;
    if (!m_pkOwner && pkSeq->m_pkOwner)
        return false;
    if (m_pkOwner && pkSeq->m_pkOwner && !m_pkOwner->IsEqual(pkSeq->m_pkOwner))
        return false;

    if (m_kAccumRootName != pkSeq->m_kAccumRootName)
        return false;
    return true;
}
}   // namespace ns_NiControllerSequence_IsEqual

// @f4 0x141c14630  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:481
float NiControllerSequence_GetKeyTimeAt_BSFixedString();

extern float real_ff7fffff;

float NiControllerSequence_GetKeyTimeAtDivFreq(uint64_t self)
{
    const float callResult91 = NiControllerSequence_GetKeyTimeAt_BSFixedString();
    const float value141 = real_ff7fffff;
    if (!(callResult91 != value141)) {
        return value141;
    } else {
        const float value361 = *reinterpret_cast<const float*>(self + 0x44);
        return (callResult91 / value361);
    }
}

// @f4 0x141c14c80  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:547
namespace ns_NiControllerSequence_Update {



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
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    void* unk48;
    void* m_kSequenceArray_m_pBase;
    void* unk58;
    void* m_kActiveSequences_m_pBase;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* m_kStringMap_pTerminator;
    void* unk90;
    void* m_kStringMap_pTable;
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
    NiTextKeyExtraData* m_spTextKeys;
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
    NiAVObject* m_pkAccumRoot;
    NiStringPalette* m_spDeprecatedStringPalette;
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
}   // namespace ns_NiControllerSequence_Update

// @f4 0x141c157b0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1312
namespace ns_NiControllerSequence_Deactivate {
// src: RTTI (.?AVNiControllerSequence@@); fields from this function, state values and the frequency, offset and partner names from the modding community (Gamebryo), the rest reasoned
struct NiControllerSequence {
    void* vtable;
    void* unk08;
    void* m_kName;
    void* unk18;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    void* unk30;
    NiTextKeyExtraData* m_spTextKeys;
    uint32_t m_eCycleType;
    float m_fFrequency;                     // 44
    void* unk48;
    float m_fLastTime;                      // 50
    float m_fWeightedLastTime;              // 54
    void* unk58;
    NiControllerSequence* m_pkOwner;  // 60
    int m_eState;                           // 68 0 inactive, 3 ease out, 4 transition destination, 5 morph source
    float m_fOffset;                        // 6C
    float m_fStartTime;                 // 70 (reset to -FLT_MAX)
    float m_fEndTime;                   // 74
    float m_fDestFrame;                // 78 (reset to -FLT_MAX)
    uint32_t unk7C;
    NiControllerSequence* m_pkPartnerSequence;                         // 80
};

void NiControllerManager_StopTransSourceSequence(NiControllerSequence* sequence, float time);  // the partner sequence's matching step
void NiControllerSequence_DetachInterpolators(NiControllerSequence* sequence);              // detaches the sequence's interpolators

// src: modding community (NiControllerSequence::Deactivate(easeOutTime, transition), slot 40) and RTTI. With an ease
// time it starts easing out (or a transition); otherwise it stops at once, keeping its time offset.
bool Deactivate(NiControllerSequence* sequence, float fEaseOutTime, bool bTransition)
{
    if (sequence->m_eState == ::NiControllerSequence::INACTIVE) {
        return false;
    }
    if (fEaseOutTime > 0.0f) {
        sequence->m_fEndTime = fEaseOutTime;
        sequence->m_fStartTime = -FLT_MAX;
        sequence->m_eState = bTransition ? 4 : 3;
        return true;
    }
    if (sequence->m_fLastTime != -FLT_MAX) {
        sequence->m_fOffset += sequence->m_fWeightedLastTime / sequence->m_fFrequency - sequence->m_fLastTime;
    }
    if (sequence->m_eState == ::NiControllerSequence::TRANSDEST && sequence->m_pkOwner) {
        NiControllerManager_StopTransSourceSequence(sequence->m_pkOwner, 0.0f);
    }
    sequence->m_fDestFrame = -FLT_MAX;
    sequence->m_eState = ::NiControllerSequence::INACTIVE;
    sequence->m_pkPartnerSequence = 0;
    NiControllerSequence_DetachInterpolators(sequence);
    return true;
}
}   // namespace ns_NiControllerSequence_Deactivate

// @f4 0x141c15900  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1387
namespace ns_NiControllerSequence_StartBlend {
class NiControllerManager;
class NiControllerSequence;
extern void NiControllerSequence_AttachInterpolators(NiControllerSequence *self, char cPriority);
extern void NiControllerManager_NotifySequenceActivate(NiControllerManager *self, NiControllerSequence *pkSequence);
extern bool NiControllerSequence_Activate(NiControllerSequence *self, char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence *pkTimeSyncSeq, bool bTransition);

class NiTextKeyExtraData;
class NiControllerSequence {
public:
  struct Operations {
    void (*objectAndSequenceMethods[40])();
    bool (*Deactivate)(NiControllerSequence *, float, bool);
  } *operations;
  unsigned m_uiRefCount;
  const char *m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  void *m_pkInterpArray, *m_pkIDTagArray;
  float m_fSeqWeight;
  NiTextKeyExtraData* m_spTextKeys;
  int m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  NiControllerManager *m_pkOwner;
  enum AnimState { INACTIVE, ANIMATING } m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  void SetState(AnimState state) {
    bool wasInactive = m_eState == INACTIVE;
    m_eState = state;
    if (wasInactive) NiControllerManager_NotifySequenceActivate(m_pkOwner, this);
  }
  bool StartBlend(NiControllerSequence *, float, float, int, float, float, NiControllerSequence *);
};

// src: PC_PDB_2019 0x141c15900
bool NiControllerSequence::StartBlend(NiControllerSequence *pkDestSequence, float fDuration, float fDestFrame,
                                      int iPriority, float fSourceWeight, float fDestWeight, NiControllerSequence *pkTimeSyncSeq) {
  operations->Deactivate(this, 0.f, true);
  if (fDuration <= 0.f)
    fDuration = 0.0001f;
  if (pkDestSequence->m_eState != INACTIVE || m_eState != INACTIVE)
    return false;
  m_fSeqWeight = fSourceWeight;
  m_pkPartnerSequence = 0;
  NiControllerSequence_AttachInterpolators(this, static_cast<char>(iPriority));
  SetState(ANIMATING);
  m_fStartTime = 0.f;
  m_fLastTime = -FLT_MAX;
  m_fLastScaledTime = 0.f;
  if (!NiControllerSequence_Activate(pkDestSequence, static_cast<char>(iPriority), false, fDestWeight, fDuration, pkTimeSyncSeq, true))
    return false;
  operations->Deactivate(this, fDuration, true);
  m_fDestFrame = m_fLastScaledTime / m_fFrequency;
  pkDestSequence->m_fDestFrame = fDestFrame / pkDestSequence->m_fFrequency;
  return true;
}
}   // namespace ns_NiControllerSequence_StartBlend

// @f4 0x141c16020  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1534
struct KeyString {
  const char *entry;
};
extern const char *BSFixedString_QString(const KeyString *);
struct TextKey {
  float time;
  KeyString text;
  const char *name() const { return BSFixedString_QString(&text); }
};
struct TextKeyData {
  char extraData[0x18];
  unsigned count;
  TextKey *keys;
};
struct Sequence {
  char objectData[0x38];
  TextKeyData *textKeys;
  char timingData[8];
  float start, end;
};
extern float NiControllerSequence_ComputeScaledTime(Sequence *, float, bool);
extern const char *NiControllerSequence_pMorphTag;
extern unsigned NiControllerSequence_uiMorphTagLen;

float NiControllerSequence_FindCorrespondingMorphFrame(Sequence *target, Sequence *source, float time) {
  float scaled = NiControllerSequence_ComputeScaledTime(source, time, false);
  unsigned count = source->textKeys->count;
  TextKey *keys = source->textKeys->keys;
  TextKey *first = 0, *before = 0, *after = 0, *last = 0;
  for (unsigned i = 0; i < count; ++i) {
    TextKey *key = &keys[i];
    const char *name = key->name();
    if (name && !_strnicmp(name, NiControllerSequence_pMorphTag, NiControllerSequence_uiMorphTagLen)) {
      if (!first)
        first = key;
      last = key;
      if (scaled > keys[i].time)
        before = key;
      else if (!after)
        after = key;
    }
  }
  float phase = 0.0f;
  bool wrapped = false;
  if (after) {
    if (before) {
      float low = before->time;
      float high = after->time;
      phase = (scaled - low) / (high - low);
    } else {
      before = last;
      float low = (source->start - source->end) + last->time;
      float high = after->time;
      phase = (scaled - low) / (high - low);
    }
  } else if (before) {
    float low = before->time;
    float high = (source->end - source->start) + first->time;
    phase = (scaled - low) / (high - low);
    after = first;
    wrapped = true;
  }
  TextKey *loKey = 0;
  TextKey *hiKey = 0;
  count = target->textKeys->count;
  keys = target->textKeys->keys;
  bool foundLo = before == 0;
  bool foundHi = after == 0;
  for (unsigned i = 0; i < count; ++i) {
    if (foundLo && foundHi)
      break;
    if (!foundLo && !_stricmp(keys[i].name(), before->name())) {
      loKey = &keys[i];
      foundLo = true;
    }
    if (!foundHi && !_stricmp(keys[i].name(), after->name())) {
      hiKey = &keys[i];
      foundHi = true;
    }
  }
  float hi = 0, lo = 0;
  if (loKey == hiKey) {
    lo = loKey->time;
    hi = hiKey->time;
    if (wrapped)
      hi += target->end - target->start;
    else
      lo -= target->end - target->start;
  } else {
    if (hiKey)
      hi = hiKey->time;
    if (loKey)
      lo = loKey->time;
    if (lo > hi)
      hi += target->end - target->start;
  }
  float mapped = lo + (hi - lo) * phase;
  if (mapped < target->start)
    mapped += target->end - target->start;
  else if (mapped > target->end)
    mapped -= target->end - target->start;
  return mapped;
}

// @f4 0x141c16330  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1756
namespace ns_NiControllerSequence_ComputeScaledTime {
// src: PC_PDB_2019 0x141c16330 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (NiFmod and its parameters)
inline float NiFmod(float fNumerator, float fDenominator)
{
    return fmodf(fNumerator, fDenominator);
}

// src: PDB 1.10.155 (the cycle types with their literal values)
class NiTimeController
{
public:
    enum CycleType
    {
        LOOP = 0,
        REVERSE = 1,
        CLAMP = 2,
        MAX_CYCLE_TYPES = 3
    };
};

// src: PDB 1.10.155 (members, ComputeScaledTime and its parameters)
class NiControllerSequence
{
public:
    float ComputeScaledTime(float fTime, bool bStoreLastTime);

private:
    uint8_t unknown000[0x40];
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
};

// fTime in the sequence's own key time: advanced from the last update at the sequence's frequency, wrapped into the
// span from the first to the last key for a looping sequence, then clamped to that span. With bStoreLastTime the times
// are kept for the next update.
float NiControllerSequence::ComputeScaledTime(float fTime, bool bStoreLastTime)
{
    float weightedTime = m_fWeightedLastTime;
    float elapsed;
    if (m_fLastTime == -FLT_MAX)
    {
        weightedTime = 0.0f;
        elapsed = fTime;
    }
    else
    {
        elapsed = fTime - m_fLastTime;
    }

    weightedTime += elapsed * m_fFrequency;
    float scaledTime = weightedTime;

    switch (m_eCycleType)
    {
        case NiTimeController::LOOP:
        {
            float span = m_fEndKeyTime - m_fBeginKeyTime;
            if (span != 0.0f)
            {
                // into the span, measured from the first key; a time exactly at the last key stays there
                float sinceBegin = scaledTime - m_fBeginKeyTime;
                if (sinceBegin != span)
                {
                    scaledTime = NiFmod(sinceBegin, span) + m_fBeginKeyTime;
                }
                else
                {
                    scaledTime = m_fEndKeyTime;
                }

                if (scaledTime < m_fBeginKeyTime)
                {
                    scaledTime += span;
                }
            }
            else
            {
                scaledTime = m_fBeginKeyTime;
            }
            break;
        }
        case NiTimeController::CLAMP:
            break;
        default:
            break;
    }

    if (scaledTime > m_fEndKeyTime)
    {
        scaledTime = m_fEndKeyTime;
    }
    else if (scaledTime < m_fBeginKeyTime)
    {
        scaledTime = m_fBeginKeyTime;
    }

    if (bStoreLastTime)
    {
        m_fWeightedLastTime = weightedTime;
        m_fLastTime = fTime;
        m_fLastScaledTime = scaledTime;
    }

    return scaledTime;
}
}   // namespace ns_NiControllerSequence_ComputeScaledTime

// @f4 0x142af0800  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiControllerSequence;

void init_ISQRT_ADDITIVE_CONSTANT_NiControllerSequence()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiControllerSequence = result;
}

// @f4 0x142af0820  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiControllerSequence;

void init_ISQRT_FACTOR_NiControllerSequence()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiControllerSequence = result;
}
