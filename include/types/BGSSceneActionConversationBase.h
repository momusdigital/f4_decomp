// BGSSceneActionConversationBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSSceneAction.h"

class Actor;
class BGSKeyword;
class BGSScene;
class BGSSceneAction;
class BGSSoundOutput;
class TESTopic;

class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionConversationBase();
    virtual void InitItem(BGSScene *);
    virtual void Copy(BGSSceneAction *);
    void CopyHeadTrackArray(BSTArray<unsigned int,BSTArrayHeapAllocator> &);
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    void ComputeCurrentHeadtrackTarget(BGSScene *, Actor *);
    TESTopic *QResponseTopic(int) const;
    bool QResponseUsesSubtype(int) const;
    BGSKeyword *QResponseSubtypeKeyword(int) const;

    TESTopic *pResponseTopicsA[4];   // 0x20
    BGSKeyword *pResponseSubtypeKeywordsA[4];   // 0x40
    BGSSoundOutput *pOutputModel;   // 0x60
    BSTArray<unsigned int,BSTArrayHeapAllocator> iHeadTrackTargetA;   // 0x68
    unsigned int iHeadTargetValue;   // 0x80
    float fHeadTrackChangeTimer;   // 0x84
    TESTopic *pCurrentTopic;   // 0x88

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSSoundOutput *QSoundOutputModel() const;
    TESTopic *QCurrentTopic() const;
};   // 0x90
