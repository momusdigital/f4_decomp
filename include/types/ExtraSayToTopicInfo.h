// ExtraSayToTopicInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSoundHandle.h"

class BGSDialogueBranch;
class BGSSoundCategory;
class BGSSoundOutput;
class DialogueItem;
class NiControllerSequence;
class TESTopic;

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    virtual ~ExtraSayToTopicInfo();
    void SetTopic(TESTopic *);

    TESTopic *pTopic;   // 0x18
    DialogueItem *pItem;   // 0x20
    BGSDialogueBranch *pExclusiveBranch;   // 0x28
    BSSoundHandle SoundHandle;   // 0x30
    const BGSSoundOutput *pSoundOutput;   // 0x38
    const BGSSoundCategory *pCategory;   // 0x40
    float fVoiceTimer;   // 0x48
    float fVoiceLengthTotal;   // 0x4c
    bool bVoicePaused;   // 0x50
    bool bVoiceDone;   // 0x51
    unsigned int SoundID;   // 0x54
    NiControllerSequence *pTalkingSequence;   // 0x58
    __declspec(align(8)) uint8_t hLipFile[0x8];   // BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync, 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetVoiceDone(bool);
    void SetSoundID(unsigned int);
};   // 0x68
