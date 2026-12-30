// BSFaceGenAnimationData.h: BSFaceGenAnimationData, the face animation state of one actor: the morph channels, the lip sync,
// the blinking and the emotional idle (header of 23 Dec 2026; standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 0x140667e50 (class layout, field and method names, as the matched copy of UpdateMorphsFromLip carries them);
// the offsets agree with the raw offsets of the matched constructor 0x140668430, of SetDead 0x140668840 and of the other
// functions of the class in src/shared/facegen/ (the BSFaceGenAnimationData files). Method names and parameter
// names: the PDB-tagged copies of the tree (SetDead, Update, ResetCurrentMorphs, CopyDataForCharGen, SetLidsToFollowEyes,
// SetLipSynchAnimResource, InitSDM, KillSDM, BlinkEyes, ReleaseLipHandleIfFinished, UpdateMorphsFromLip).
// Fields are at their PDB offsets; size 0x2e8.
// Base: NiExtraData (NiObject, NiRefObject), 0x18 bytes: the vftable, the reference count and the name. include/ has no
// NiExtraData yet, so the base is kept as bytes and this header declares no virtual function (GetRTTI 0x140669cf0 and the
// destructor 0x1406685f0 stay in their staging units); a constructor written against it stores the vftable itself, as the
// matched code does.
// The constructor is declared outright: nothing in the game holds a BSFaceGenAnimationData by value, so no other unit changes.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSResource_RHandleType.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include "FaceEmotionalIdles_InstanceData.h"
#include "SEX.h"

class LipSynchAnim;
namespace LipSynchAnimDB {
    struct DBTraits;
}

typedef BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipResourceHandle;

// shared/bsfacegen/bsfacegenanimationdata.h  (size 0x2e8)
class BSFixedString;
class BSFaceGenAnimationData
{
public:
    // src: the 1.10.155 PDB, which carries these four enumerators with exactly these names and values.
    enum LIP_SYNC_STATE {
        LIP_SYNC_STATE_NONE = 0,
        LIP_SYNC_STATE_PLAYING = 1,
        LIP_SYNC_STATE_ENDING = 2,
        LIP_SYNC_STATE_NO_LIP = 3
    };

    BSFaceGenAnimationData();   // 0x140668430
    bool Update(float afTime, bool abProceduralBlinking);   // 0x1406689d0
    void ResetCurrentMorphs(float afTime);   // 0x140668780
    void SetDead(bool abDead, bool abImmediate);   // 0x140668840
    void SetLidsToFollowEyes(float afEyeUpDown);   // 0x1406689a0
    void CopyDataForCharGen(BSFaceGenAnimationData* apOther);   // 0x140668da0
    void SetLipSynchAnimResource(LipResourceHandle& arhAnim);   // 0x140668e70
    static void InitSDM();   // 0x1406686f0
    static void KillSDM();   // 0x140668760
    bool GetChangedLastUpdate() const { return bChangedLastUpdate; }
    bool GetMustUpdate() const { return bMustUpdate; }
    bool GetDead() const { return bDead; }
    void SetMustUpdate(bool abMustUpdate) { bMustUpdate = abMustUpdate; }
    void SetSex(SEX aeSex) { eSex = aeSex; }

    unsigned char NiExtraData_[0x18];   // 0x0: the base, NiExtraData (see above)
    float CurrentMorphData[54];   // 0x18
    float CurrentSpeechMorphData[54];   // 0xf0
    float CurrentEmotionalStateData[54];   // 0x1c8
    float fCurrentSpeechTime;   // 0x2a0
    FaceEmotionalIdles::InstanceData EmotionalIdleHandle;   // 0x2a4
    unsigned int eBlinkState;   // 0x2a8: the state machine of 0x140668170 (0 waiting for the next blink, 1 closing, 2 opening, 3 restart the delay, 4 held shut); SetDead sets 5
    float fBlinkTime;   // 0x2ac
    float fLidsFollowingEyes;   // 0x2b0
    BSSpinLock AnimLock;   // 0x2b4
    LipResourceHandle hLipSynchAnim;   // 0x2c0
    BSSoundHandle hCurrentSound;   // 0x2c8
    BSFixedString sExpression;   // 0x2d0
    bool bChangedLastUpdate;   // 0x2d8
    bool bMustUpdate;   // 0x2d9
    bool bDoNotUpdateNextTime;   // 0x2da
    bool bDead;   // 0x2db
    SEX eSex;   // 0x2dc
    LIP_SYNC_STATE ucLipSynchState;   // 0x2e0
    unsigned char pad_02e4[0x4];

protected:
    bool UpdateMorphsFromLip(float afDeltaTime);   // 0x140667e50
    void ReleaseLipHandleIfFinished();   // 0x140668040
    void BlinkEyes(float afAmount);   // 0x1406683c0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateBlinking(float);
    static const BSFixedString &Tag();
    static float GetSpeechDelay();
    float GetMorphValue(unsigned int) const;
    void ResetCurrentMorphsForDeath(float);
    bool TransitionToExpression(const BSFixedString &);
    const BSFixedString &GetEmotionalExpression() const;
    const char *GetBlinkStateString();
};
