// DialogueItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class DialogueResponse;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class TESTopicInfo;

class DialogueItem
{
public:
    bool FirstResponse();
    bool NextResponse();
    bool HasNextResponse() const;
    DialogueResponse *GetCurrentResponse() const;
    void RunResult(int, bool);
    void RunStartSceneOnEndResult();
    void SetCurrentResponse(DialogueResponse *);
    bool QOnLastResponse() const;
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<DialogueResponse *,BSTArrayHeapAllocator> lResponses;   // 0x0
    TESTopicInfo *pInfo;   // 0x18
    TESTopic *pTopic;   // 0x20
    TESQuest *pQuest;   // 0x28
    TESObjectREFR *pSpeaker;   // 0x30
    unsigned int CurrentResponse;   // 0x38
    bool bEndResponse;   // 0x3c
    bool bCanSkip;   // 0x3d
    bool bSubtitle;   // 0x3e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESQuest *GetQuest() const;
    short GetDialogueResponseIndex(DialogueResponse *) const;
    bool QSpeakingFirstResponse() const;
    void InsertResponse(DialogueResponse *);
    void SetCanSkip();
    bool QSubtitleShown() const;
    void LogDialogueItem();
};   // 0x40
