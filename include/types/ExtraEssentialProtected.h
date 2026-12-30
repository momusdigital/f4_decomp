// ExtraEssentialProtected: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraEssentialProtected : public BSExtraData
{
public:
    virtual ~ExtraEssentialProtected();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    char Essential;   // 0x18
    char Protected;   // 0x19

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetEssential(char);
    void SetProtected(char);
};   // 0x20
