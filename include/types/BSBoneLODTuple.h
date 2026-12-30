// BSBoneLODTuple: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;
class NiStream;
class BSBoneLODTuple
{
public:
    unsigned int uiDistance;   // 0x0
    BSFixedString BoneName;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const unsigned int QDistance() const;
    const BSFixedString &QBoneName() const;
    void SaveBinary(NiStream &);
    void LoadBinary(NiStream &);
};   // 0x10
