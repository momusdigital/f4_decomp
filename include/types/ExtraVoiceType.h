// ExtraVoiceType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSVoiceType;

class ExtraVoiceType : public BSExtraData
{
public:
    virtual ~ExtraVoiceType();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    BGSVoiceType *pVoiceType;   // 0x18
};   // 0x20
