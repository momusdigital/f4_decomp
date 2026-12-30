// ExtraCulledBone: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;

class ExtraCulledBone : public BSExtraData
{
public:
    virtual ~ExtraCulledBone();
    void AddCulledBone(const BSFixedString &, const BSFixedString &);
    void RemoveCulledBone(const BSFixedString &);
    void RemoveCulledBonesForParent(const BSFixedString &);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t CulledBoneA[0x18];   // BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>, 0x18
};   // 0x30
