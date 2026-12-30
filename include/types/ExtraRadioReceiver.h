// ExtraRadioReceiver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSExtraData;

class ExtraRadioReceiver : public BSExtraData
{
public:
    virtual ~ExtraRadioReceiver();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t Data[0x18];   // TESObjectACTIDefs::RadioReceiverData, 0x18
};   // 0x30
