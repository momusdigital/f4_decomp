// ID3D11Texture2D: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11Resource.h"

struct D3D11_TEXTURE2D_DESC;

struct ID3D11Texture2D : public ID3D11Resource
{
public:
    virtual void GetDesc(D3D11_TEXTURE2D_DESC *);
};   // 0x8
