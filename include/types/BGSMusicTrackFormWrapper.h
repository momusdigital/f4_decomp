// BGSMusicTrackFormWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BSIMusicTrack.h"

class BGSMusicTrack;
class TESFile;

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    virtual ~BGSMusicTrackFormWrapper();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    BGSMusicTrack *pTrackImpl;   // 0x30
};   // 0x38
