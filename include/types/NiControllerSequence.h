// NiControllerSequence: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"

class BSAnimNote;
class BSFixedString;
class NiAVObject;
class NiAVObjectPalette;
class NiCloningProcess;
class NiControllerManager;
class NiInterpController;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiSequence;
class NiStream;
class NiStringPalette;
class NiTextKeyExtraData;
class NiTextKeyMatch;
class NiTimeController;

class NiControllerSequence : public NiObject
{
public:
    // src: PC_PDB_2019
    enum AnimState
    {
        INACTIVE,
        ANIMATING,
        EASEIN,
        EASEOUT,
        TRANSSOURCE,
        TRANSDEST,
        MORPHSOURCE,
    };

    virtual ~NiControllerSequence();
    virtual bool Deactivate(float, bool);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiControllerSequence *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static void CreateSequenceFromFile(const NiStream &, unsigned int, NiPointer<NiControllerSequence> &);
    static void CreateSequenceFromFile(const char *, unsigned int, NiPointer<NiControllerSequence> &);
    static bool CreateAllSequencesFromFile(const NiStream &, NiTObjectArray<NiPointer<NiControllerSequence> > &);
    static bool CreateAllSequencesFromFile(const char *, NiTObjectArray<NiPointer<NiControllerSequence> > &);
    static void ConvertOldSequence(NiSequence *, NiPointer<NiControllerSequence> &);
    const BSFixedString &GetName() const;
    void SetName(const BSFixedString &);
    void SetTextKeys(NiTextKeyExtraData *);
    int GetState() const;
    void SetPhase(float, bool);
    unsigned int AddInterpolator(NiInterpolator *, const BSFixedString &, const BSFixedString &, const BSFixedString &, const BSFixedString &, const BSFixedString &);
    void RemoveInterpolator(unsigned int, NiPointer<NiInterpolator> &);
    void RemoveInterpolator(unsigned int);
    void CompactArray();
    void SetArraySize(unsigned int);
    void SetSequenceWeight(float);
    float GetTimeAt(NiTextKeyMatch *, float);
    float GetTimeAt(const BSFixedString &, float);
    float GetKeyTimeAt(NiTextKeyMatch *) const;
    float GetKeyTimeAt(const BSFixedString &) const;
    bool SetCycleType(int);
    float GetLastTime() const;
    bool AddNameControllerPair(const char *, NiTimeController *);
    void Update(float, bool);
    bool SetOwner(NiControllerManager *);
    bool StoreTargets(NiAVObject *);
    void ClearTargets();
    bool Activate(char, bool, float, float, NiControllerSequence *, bool);
    bool StartBlend(NiControllerSequence *, float, float, int, float, float, NiControllerSequence *);
    bool StartBlend(NiControllerSequence *, float, const char *, int, float, float, NiControllerSequence *);
    bool StartMorph(NiControllerSequence *, float, int, float, float);
    void PopulatePoseSequence(NiControllerSequence *, unsigned int, NiControllerSequence *, bool);
    void SetAccumRootName(const BSFixedString &);
    NiAVObject *GetAccumRoot() const;
    float FindCorrespondingMorphFrame(NiControllerSequence *, float);
    float ComputeScaledTime(float, bool);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    void ChangeBlendInterpolator(NiAVObject *);
    void CopySequenceMembers(NiControllerSequence *, NiCloningProcess &);
    void SetPriority(unsigned int, NiAVObject *);
    void SetPriority(unsigned int, unsigned char);
    void SetupSequenceFromLoadedData(float, float, float, float, const int &);
    void SortByBlendInterpolator();
    void AttachInterpolators(char);
    bool ConvertOldNameControllerPair(const char *, NiInterpController *);
    void SetInterpsWeightAndTime(float, float, float);
    bool VerifyDependencies(NiControllerSequence *);
    bool VerifyMatchingMorphKeys(NiControllerSequence *);
    bool ReallocateArrays();
    bool ResolveTransformInterpolators(NiAVObject *, NiAVObjectPalette *, unsigned int);
    void SetState(int);

    BSFixedString m_kName;   // 0x10
    unsigned int m_uiArraySize;   // 0x18
    unsigned int m_uiArrayGrowBy;   // 0x1c
    void *m_pkInterpArray;   // NiControllerSequence::InterpArrayItem *, 0x20
    void *m_pkIDTagArray;   // NiControllerSequence::IDTag *, 0x28
    float m_fSeqWeight;   // 0x30
    NiPointer<NiTextKeyExtraData> m_spTextKeys;   // 0x38
    int m_eCycleType;   // 0x40
    float m_fFrequency;   // 0x44
    float m_fBeginKeyTime;   // 0x48
    float m_fEndKeyTime;   // 0x4c
    float m_fLastTime;   // 0x50
    float m_fWeightedLastTime;   // 0x54
    float m_fLastScaledTime;   // 0x58
    NiControllerManager *m_pkOwner;   // 0x60
    int m_eState;   // 0x68
    float m_fOffset;   // 0x6c
    float m_fStartTime;   // 0x70
    float m_fEndTime;   // 0x74
    float m_fDestFrame;   // 0x78
    NiControllerSequence *m_pkPartnerSequence;   // 0x80
    BSFixedString m_kAccumRootName;   // 0x88
    NiAVObject *m_pkAccumRoot;   // 0x90
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;   // 0x98
    short ssCurAnimNIdx;   // 0xa0
    NiPointer<BSAnimNote> *spAnimNotesA;   // 0xa8
    unsigned short usNumNotes;   // 0xb0
    bool bRemovableObjects;   // 0xb2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiTextKeyExtraData *GetTextKeys() const;
    float GetKeyTimeAtDivFreq(const BSFixedString &) const;
    float GetLength();
    float GetLastWeightedTime() const;
    void GetObjectNameAt(unsigned int, char *) const;
    bool CanSyncTo(NiControllerSequence *);
    void DetachInterpolators();
};   // 0xb8
