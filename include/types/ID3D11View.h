// ID3D11View: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11DeviceChild.h"

struct ID3D11Resource;

struct ID3D11View : public ID3D11DeviceChild
{
public:
    virtual void GetResource(ID3D11Resource **);
};   // 0x8
