// PipboyLogData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "shared/PipboyDataGroup.h"

class BSFixedString;
struct TESTrackedStatsEvent;

class PipboyLogData : public PipboyDataGroup, public BSTEventSink<TESTrackedStatsEvent>
{
public:
    virtual ~PipboyLogData();
    virtual void DoClearData();
    void UpdateStat(const BSFixedString &, int);

    __declspec(align(8)) uint8_t rStatTypeArray[0x8];   // PipboyArray &, 0xa0
    __declspec(align(8)) uint8_t StatMap[0x30];   // BSTHashMap<BSFixedString,PipboyObject *,BSTDefaultScatterTable>, 0xa8
};   // 0xd8
