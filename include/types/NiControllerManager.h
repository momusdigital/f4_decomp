// NiControllerManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"
#include "types/NiTimeController.h"

class BSAnimNoteListener;
class BSFixedString;
class NiAVObjectPalette;
class NiCloningProcess;
class NiControllerSequence;
class NiObject;
class NiObjectNET;
class NiQuatTransform;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiInterpolator;
class NiControllerManager : public NiTimeController
{
public:
    virtual ~NiControllerManager();
    virtual void Start();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    NiAVObjectPalette *GetObjectPalette() const;
    NiControllerSequence *AddSequenceFromFile(const NiStream &, unsigned int, const BSFixedString &);
    NiControllerSequence *AddSequenceFromFile(const char *, unsigned int, const BSFixedString &);
    bool AddAllSequencesFromFile(const char *);
    bool AddSequence(NiControllerSequence *, const BSFixedString &, bool);
    void RemoveSequence(NiControllerSequence *, NiPointer<NiControllerSequence> &);
    void RemoveSequence(NiControllerSequence *);
    void RemoveSequence(const BSFixedString &, NiPointer<NiControllerSequence> &);
    void RemoveAllSequences();
    unsigned int GetSequenceCount() const;
    NiControllerSequence *GetSequenceByName(const BSFixedString &);
    NiControllerSequence *GetSequenceAt(unsigned int);
    bool DeactivateSequenceAndRemoveFromActive(NiControllerSequence *);
    void DeactivateAll(float);
    bool CrossFade(NiControllerSequence *, NiControllerSequence *, float, int, bool, float, NiControllerSequence *);
    bool CrossFade(const BSFixedString &, const BSFixedString &, float, int, bool, float, const BSFixedString &);
    bool BlendFromSequence(NiControllerSequence *, NiControllerSequence *, float, float, int, float, float, NiControllerSequence *);
    bool BlendFromSequence(NiControllerSequence *, NiControllerSequence *, float, const BSFixedString &, int, float, float, NiControllerSequence *);
    bool BlendFromSequence(const BSFixedString &, const BSFixedString &, float, float, int, float, float, const BSFixedString &);
    bool BlendFromSequence(const BSFixedString &, const BSFixedString &, float, const BSFixedString &, int, float, float, const BSFixedString &);
    bool StopBlendFromSequence(NiControllerSequence *, NiControllerSequence *, float);
    bool StopBlendFromSequence(const BSFixedString &, const BSFixedString &, float);
    bool Morph(NiControllerSequence *, NiControllerSequence *, float, int, float, float);
    bool Morph(const BSFixedString &, const BSFixedString &, float, int, float, float);
    bool StopMorph(NiControllerSequence *, NiControllerSequence *, float);
    bool StopMorph(const BSFixedString &, const BSFixedString &, float);
    void ClearCumulativeAnimations();
    bool GetAccumulatedTransform(NiQuatTransform &) const;
    bool BlendFromPose(NiControllerSequence *, float, float, int, NiControllerSequence *);
    bool BlendFromPose(NiControllerSequence *, const BSFixedString &, float, int, NiControllerSequence *);
    bool BlendFromPose(const BSFixedString &, float, float, int, const BSFixedString &);
    bool BlendFromPose(const BSFixedString &, const BSFixedString &, float, int, const BSFixedString &);
    bool Sum(NiControllerSequence *, NiControllerSequence *, float, int, float);
    bool Sum(const BSFixedString &, const BSFixedString &, float, int, float);
    bool StopSum(NiControllerSequence *, NiControllerSequence *, float);
    bool StopSum(const BSFixedString &, const BSFixedString &, float);
    virtual void ProcessClone(NiCloningProcess &);
    static NiControllerManager *GetNiControllerManager(const NiObjectNET *);
    void NotifySequenceActivate(NiControllerSequence *);

    NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;   // 0x48
    __declspec(align(8)) uint8_t m_kActiveSequences[0x10];   // NiTPrimitiveSet<NiControllerSequence *>, 0x60
    __declspec(align(8)) uint8_t m_kStringMap[0x30];   // BSTHashMap<BSFixedString,NiControllerSequence *,BSTDefaultScatterTable>, 0x70
    BSAnimNoteListener *pListener;   // 0xa0
    bool m_bCumulative;   // 0xa8
    __declspec(align(8)) uint8_t m_kTempBlendSeqs[0x10];   // NiTObjectSet<NiPointer<NiControllerSequence> >, 0xb0
    NiPointer<NiAVObjectPalette> m_spObjectPalette;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiControllerManager *, NiCloningProcess &);
    bool GetCumulativeAnimations() const;
    void SetAccumulatedTransform(const NiQuatTransform &);
    bool StopBlendFromPose(NiControllerSequence *);
    bool StopBlendFromPose(const BSFixedString &);
    bool SetSumWeight(NiControllerSequence *, NiControllerSequence *, float);
    bool SetSumWeight(const BSFixedString &, const BSFixedString &, float);
    NiControllerSequence *FindControllerSequence(NiInterpolator *, bool);
    bool StopTransSourceSequence(float);
    void RemoveTempBlendSequences();
    NiControllerSequence *CreateTempBlendSequence(NiControllerSequence *, NiControllerSequence *);
};   // 0xc8
