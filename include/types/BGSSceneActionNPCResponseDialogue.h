// BGSSceneActionNPCResponseDialogue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSSceneActionConversationBase.h"

class BGSLoadFormBuffer;
class BGSScene;
class TESFile;
class TESTopic;
class TESTopicInfo;

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    virtual ~BGSSceneActionNPCResponseDialogue();
    virtual bool Load(TESFile *);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    TESTopic *GetCurrentTopic(BGSScene *) const;
    TESTopicInfo *GetCurrentTopicInfo(BGSScene *) const;
    virtual float GetActionPercentDone(const BGSScene *);
};   // 0x90
