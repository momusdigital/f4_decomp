// ExtraPreVisRefs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraPreVisRefs : public BSExtraData
{
public:
    virtual ~ExtraPreVisRefs();
    void Clear();

    __declspec(align(8)) uint8_t PreVisRefIDSet[0x30];   // BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>, 0x18
};   // 0x48
