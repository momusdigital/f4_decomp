// ExtraAttachedArrows3D: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSExtraData;
class NiAVObject;

class BGSProjectile;
class ExtraAttachedArrows3D : public BSExtraData
{
public:
    virtual ~ExtraAttachedArrows3D();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(NiAVObject *);
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t DataArray[0x18];   // BSTArray<ExtraAttachedArrows3D::DataItem,BSTArrayHeapAllocator>, 0x18
    unsigned short usNextStorage;   // 0x30
    unsigned short usOldestStorage;   // 0x32

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Add(NiAVObject *, BGSProjectile *);
    void Update(bool);
};   // 0x38
