// PipboyDataManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "BSTEventSink.h"
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/PipboyLogData.h"
#include "types/PipboyThrottleManager.h"

class BSBinarySerializer;
class PipboyDataGroup;
class PipboyMapData;

struct PipboyValueChangedEvent;
class PipboyDataManager : public BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019
    enum DATA_GROUP
    {
        STATS,
        SPECIAL,
        PERKS,
        INVENTORY,
        QUEST,
        WORKSHOP,
        LOG,
        MAP,
        RADIO,
        PLAYER_INFO,
        STATUS,
        DATA_GROUP_COUNT,
    };

    void Clear();
    void SerializeChanges(BSBinarySerializer &, bool);
    const PipboyMapData &QMapData() const;

    __declspec(align(8)) uint8_t RootObject[0x98];   // PipboyObject, 0x8
    __declspec(align(8)) uint8_t StatsData[0x138];   // PipboyStatsData, 0xa0
    __declspec(align(8)) uint8_t SpecialData[0xa8];   // PipboySpecialData, 0x1d8
    __declspec(align(8)) uint8_t PerksData[0xd8];   // PipboyPerksData, 0x280
    __declspec(align(8)) uint8_t InventoryData[0x198];   // PipboyInventoryData, 0x358
    __declspec(align(8)) uint8_t QuestData[0xe8];   // PipboyQuestData, 0x4f0
    __declspec(align(8)) uint8_t WorkshopData[0x140];   // PipboyWorkshopData, 0x5d8
    PipboyLogData LogData;   // 0x718
    __declspec(align(8)) uint8_t MapData[0x238];   // PipboyMapData, 0x7f0
    __declspec(align(8)) uint8_t RadioData[0xb0];   // PipboyRadioData, 0xa28
    __declspec(align(8)) uint8_t PlayerInfoData[0x108];   // PipboyPlayerInfoData, 0xad8
    __declspec(align(8)) uint8_t StatusData[0xe0];   // PipboyStatusData, 0xbe0
    PipboyDataGroup *DataGroups[11];   // 0xcc0
    PipboyThrottleManager ThrottleManager;   // 0xd18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update();
    void Populate(bool);
    bool IsDataAvailable() const;
    bool IsReadOnly() const;
    void RegisterSink(BSTEventSink<PipboyValueChangedEvent> &, int);
    void UnregisterSink(BSTEventSink<PipboyValueChangedEvent> &, int);
    void LockData();
    void UnlockData();
};   // 0xd48
