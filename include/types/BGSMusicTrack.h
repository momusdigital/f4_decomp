// BGSMusicTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "CHUNK_ID.h"
#include "types/BSIMusicTrack.h"

class TESCondition;
class TESFile;
class TESForm;

class BGSMusicTrack : public BSIMusicTrack
{
public:
    virtual ~BGSMusicTrack();
    virtual void InitItem(TESForm *);
    virtual void Load(TESFile *);
    virtual bool TestCanPlay() const;
    bool IsConditionChunk(CHUNK_ID);
    void LoadConditions(TESFile *);

    TESCondition *pConditions;   // 0x10
};   // 0x18
