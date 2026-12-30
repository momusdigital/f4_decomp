// BGSSceneActionDialogue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSSceneAction.h"

class Actor;
class BGSKeyword;
class BGSScene;
class BGSSoundOutput;
class TESFile;
class TESTopic;

class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionDialogue();
    virtual bool Load(TESFile *);
    void CopyHeadTrackArray(BSTArray<unsigned int,BSTArrayHeapAllocator> &);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    float GetMaxDialogueFOV();
    void SetMaxDialogueFOV(float);
    float GetFOVChangeRate();
    void SetFOVChangeRate(float);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    void ComputeCurrentHeadtrackTarget(BGSScene *, Actor *);
    virtual float GetActionPercentDone(const BGSScene *);

    TESTopic *pTopic;   // 0x20
    float fMaxLoopTime;   // 0x28
    float fMinLoopTime;   // 0x2c
    BSTArray<unsigned int,BSTArrayHeapAllocator> iHeadTrackTargetA;   // 0x30
    float fCurrentLoopTimer;   // 0x48
    BGSKeyword *pAnimFaceArchType;   // 0x50
    BGSKeyword *pSubtypeKeyword;   // 0x58
    BGSSoundOutput *pOutputModel;   // 0x60
    __declspec(align(8)) uint8_t pInputLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0x68
    unsigned int iHeadTargetValue;   // 0x70
    float fHeadTrackChangeTimer;   // 0x74

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    BGSSoundOutput *QSoundOutputModel() const;
    float QMaxLoopTime() const;
    float QMinLoopTime() const;
    bool QHeadtrackPlayer() const;
    bool QKeepHeadtrackTarget() const;
    bool QFaceTargetComplete() const;
    bool QStartedTalking() const;
    bool QUseSubtype() const;
    bool QLockPlayerControls() const;
    BGSKeyword *QSubtypeKeyword() const;
    BGSKeyword *QDialogueAnimFaceArchType() const;
    bool QCameraSpeakerTarget() const;
};   // 0x78
