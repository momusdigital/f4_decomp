// BGSDecalGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class DECAL_CREATION_DATA;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSDecalGroup
{
public:
    void AddDecalID(unsigned int);
    void RemoveAllDecals();

    bool bPermanentGroup;   // 0x0
    bool bManualSaveLoad;   // 0x1
    BSTArray<unsigned int,BSTArrayHeapAllocator> kDecalGroupA;   // 0x8
    BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator> PendingDecalsA;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveDecalGroup(BGSSaveGameBuffer *);
    void LoadDecalGroup(BGSLoadGameBuffer *);
};   // 0x38
