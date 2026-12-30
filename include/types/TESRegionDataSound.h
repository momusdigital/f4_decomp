// TESRegionDataSound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/TESRegionData.h"

class BGSMusicType;
class TESFile;
class TESRegionData;
struct TESRegionSound;

class TESRegionDataSound : public TESRegionData
{
public:
    virtual ~TESRegionDataSound();
    virtual bool LoadRegionDataSound(TESFile *);
    void ClearSoundList();
    bool SetMusicType(BGSMusicType *);
    virtual TESRegionData *Copy() const;
    virtual void BlendInto(const TESRegionData *, unsigned int);

    BGSMusicType *pMusicType;   // 0x10
    BSTArray<TESRegionSound *,BSTArrayHeapAllocator> SoundsA;   // 0x18
};   // 0x30
