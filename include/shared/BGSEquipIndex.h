#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSEquipIndex
{
public:
    unsigned int uiIndex;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QIndex() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
};
