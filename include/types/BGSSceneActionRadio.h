// BGSSceneActionRadio: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSSceneAction.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class TESTopic;

class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual ~BGSSceneActionRadio();
    virtual void InitItem(BGSScene *);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);

    TESTopic *pTopic;   // 0x20
    BGSSoundDescriptorForm *pSound;   // 0x28
    BGSSoundOutput *pOutputModel;   // 0x30
    BGSKeyword *pSubtypeKeyword;   // 0x38
    BGSSoundDescriptorForm *pTopicSound;   // 0x40
    float fSoundDuration;   // 0x48
    unsigned int uiSoundID;   // 0x4c
    bool bSoundDone;   // 0x50
    TESTopic *pCurrentTopic;   // 0x58
    float fFailTimer;   // 0x60
};   // 0x68
