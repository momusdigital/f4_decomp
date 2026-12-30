// ExtraGIDBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraGIDBuffer : public BSExtraData
{
public:
    virtual ~ExtraGIDBuffer();

    unsigned char *pBuffer;   // 0x18
    unsigned int uiBufferSize;   // 0x20
};   // 0x28
