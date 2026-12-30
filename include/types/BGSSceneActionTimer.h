// BGSSceneActionTimer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSSceneAction.h"

class BGSLoadFormBuffer;
class BGSScene;
class TESFile;

class BGSSceneActionTimer : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionTimer();
    virtual bool Load(TESFile *);
    unsigned short GetQuestStage() const;
    void SetQuestStage(unsigned short);
    virtual int GetActionType() const;
    virtual void EndAction(BGSScene *);
    virtual void ResetActionData(BGSScene *);
    virtual void Revert(BGSLoadFormBuffer *);

    float fSeconds;   // 0x20
    float fMinSeconds;   // 0x24
    float fTimer;   // 0x28
    bool bScriptEndRun;   // 0x2c
    bool bRunEnd;   // 0x2d
    float fCurrentSeconds;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void ScriptCallback(unsigned int, unsigned int);
    void ComputeSeconds();
    float QSeconds() const;
};   // 0x38
