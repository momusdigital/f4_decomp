// BGSSceneActionStartScene: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSSceneAction.h"

class BGSScene;
class BGSSceneAction;
struct STARTSCENEACTIONDATA;
class TESFile;

class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionStartScene();
    virtual void InitItem(BGSScene *);
    virtual bool Load(TESFile *);
    virtual void Copy(BGSSceneAction *);
    void FindScene();
    virtual void StartAction(BGSScene *);

    BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator> ScenesA;   // 0x20
    BGSScene *pScene;   // 0x38
    unsigned short usSceneStartPhase;   // 0x40
    bool bEndSceneSayGreeting;   // 0x42

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QRunEndEarly() const;
};   // 0x48
