// HolotapeDataManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
struct HolotapeSaveData;

class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~HolotapeDataManager();
    bool QueryHolotapeData(const BSFixedString &, BSFixedString &);
    void SetHolotapeData(const BSFixedString &, BSFixedString &);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<HolotapeSaveData,BSTArrayHeapAllocator> HolotapesDataA;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Revert();
};   // 0x28
