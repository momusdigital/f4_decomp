// ID3D11UnorderedAccessView: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11View.h"

struct D3D11_UNORDERED_ACCESS_VIEW_DESC;

struct ID3D11UnorderedAccessView : public ID3D11View
{
public:
    virtual void GetDesc(D3D11_UNORDERED_ACCESS_VIEW_DESC *);
};   // 0x8
