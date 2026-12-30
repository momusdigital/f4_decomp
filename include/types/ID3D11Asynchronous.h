// ID3D11Asynchronous: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11DeviceChild.h"

struct ID3D11Asynchronous : public ID3D11DeviceChild
{
public:
    virtual unsigned int GetDataSize();
};   // 0x8
