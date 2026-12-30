// ExtraActorValueStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ActorValueStorage.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraActorValueStorage : public BSExtraData
{
public:
    virtual ~ExtraActorValueStorage();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void Revert();

    ActorValueStorage kStorage;   // 0x18
};   // 0x50
