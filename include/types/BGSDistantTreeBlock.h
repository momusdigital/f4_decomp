// BGSDistantTreeBlock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSTerrainNode;
class NiBinaryStream;
class TESWorldSpace;

class BGSDistantTreeBlock
{
public:
    void ClearTrees();
    void Attach();
    void Read(NiBinaryStream &);
    static void ReadTypes(NiBinaryStream &);
    void CullTrees(const bool);
    static void DeallocateStaticData();
    static void AllocateStaticData(TESWorldSpace *);

    __declspec(align(8)) uint8_t TreeGroups[0x18];   // BSTArray<BGSDistantTreeBlock::TreeGroup *,BSTArrayHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t InstanceMap[0x30];   // BSTHashMap<unsigned int,BGSDistantTreeBlock::InstanceData *,BSTDefaultScatterTable>, 0x18
    __declspec(align(8)) uint8_t NextGroup[0x30];   // BSTHashMap<unsigned int,BGSDistantTreeBlock::TreeGroup *,BSTDefaultScatterTable>, 0x48
    BGSTerrainNode *pNode;   // 0x78
    bool bDoneLoading;   // 0x80
    bool bAttached;   // 0x81
    bool bAllVisible;   // 0x82

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void OnLoadFinished();
    void Detach();
    void UpdateShaderProperties();
    void UpdateTreeVisibility();
};   // 0x88
