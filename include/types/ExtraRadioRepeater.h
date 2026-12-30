// ExtraRadioRepeater: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESObjectREFR;

class ExtraRadioRepeater : public BSExtraData
{
public:
    virtual ~ExtraRadioRepeater();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(TESObjectREFR &);

    __declspec(align(4)) uint8_t TransmitterToRepeat[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    float InnerRadius;   // 0x1c
    float OuterRadius;   // 0x20
    bool UnlimitedRange;   // 0x24
};   // 0x28
