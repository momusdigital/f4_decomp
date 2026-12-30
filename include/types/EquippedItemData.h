// EquippedItemData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EquippedItem;

class EquippedItemData : public NiRefObject
{
public:
    virtual ~EquippedItemData();
    virtual void SaveGame(BGSSaveFormBuffer *, const EquippedItem &) const;
    virtual void LoadGame(BGSLoadFormBuffer *, const EquippedItem &);
    virtual unsigned int GetObjectType() const;
};   // 0x10
