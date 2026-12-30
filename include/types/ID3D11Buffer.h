// ID3D11Buffer: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11Resource.h"

struct D3D11_BUFFER_DESC;

struct ID3D11Buffer : public ID3D11Resource
{
public:
    virtual void GetDesc(D3D11_BUFFER_DESC *);
};   // 0x8
