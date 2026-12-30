// ExtraLinkedRefChildren: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    virtual ~ExtraLinkedRefChildren();

    __declspec(align(8)) uint8_t LinkedChildrenA[0x20];   // BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild,1>, 0x18
};   // 0x38
