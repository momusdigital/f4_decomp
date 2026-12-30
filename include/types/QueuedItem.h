// QueuedItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"
#include "types/ObjectEquipParams.h"

class Actor;
class BGSLoadFormBuffer;
class TESBoundObject;

class QueuedItem
{
public:
    bool QueueFiles(Actor *);
    void LoadGame(BGSLoadFormBuffer *);

    QueuedItem *pNext;   // 0x0
    TESBoundObject *pObject;   // 0x8
    ObjectEquipParams EquipParams;   // 0x10
    NiPointer<QueuedFile> spQueuedFiles;   // 0x30
    bool bEquip;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitLoadGame(BGSLoadFormBuffer *);
};   // 0x40
