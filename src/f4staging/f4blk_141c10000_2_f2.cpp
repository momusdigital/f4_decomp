// src/f4staging/f4blk_141c10000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"


// @f4 0x141c12a70
namespace f4m_141c12a70 {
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

// Smart handle to an engine object.
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // +0x00
};

class NiInterpolator : public NiObject
{
};

class NiInterpController : public NiObject
{
};

class NiBlendInterpolator : public NiObject
{
};

class NiTextKeyExtraData : public NiObject
{
};

class NiStringPalette : public NiObject
{
};

class NiAVObject : public NiObject
{
};

class NiControllerManager : public NiObject
{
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

class BSAnimNote;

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
}   // namespace f4m_141c12a70
