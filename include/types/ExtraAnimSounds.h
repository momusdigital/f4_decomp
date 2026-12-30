// ExtraAnimSounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSExtraData;

class ExtraAnimSounds : public BSExtraData
{
public:
    virtual ~ExtraAnimSounds();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t SoundsMap[0x30];   // BSTHashMap<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusi, 0x18
};   // 0x48
