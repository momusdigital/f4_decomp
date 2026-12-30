// CollectUsedUniqueIDsVisitor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CollectUsedUniqueIDsVisitor
{
public:
    __declspec(align(8)) uint8_t UsedIDMap[0x30];   // BSTHashMap<unsigned short,bool,BSTDefaultScatterTable>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short FindUnusedID() const;
};   // 0x30
