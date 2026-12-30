// BGSSceneActionPlayerDialogue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSSceneActionConversationBase.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSScene;
class TESFile;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;

class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual ~BGSSceneActionPlayerDialogue();
    virtual bool Load(TESFile *);
    virtual void InitItem(BGSScene *);
    void SendHasSpeechChallenge(BGSScene *);
    TESTopic *QNPCResponseTopic(int) const;
    bool QNPCResponseUsesSubtype(int) const;
    BGSKeyword *QNPCResponseSubtypeKeyword(int) const;
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    void ResetSpeechChallengeInfo();
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    void DisplaySpeechChallenge(BGSScene *);
    TESTopicInfo *GetCurrentTopicInfo(BGSScene *, TESObjectREFR *, int) const;

    unsigned int iDialogueTarget;   // 0x90
    TESTopic *pNPCResponseTopicsA[4];   // 0x98
    BGSKeyword *pNPCResponseSubtypeKeywordsA[4];   // 0xb8
    TESTopic *pTopic;   // 0xd8
    int ePlayerInput;   // 0xe0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESTopic *GetCurrentTopic(BGSScene *, TESObjectREFR *) const;
};   // 0xe8
