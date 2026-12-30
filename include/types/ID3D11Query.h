// ID3D11Query: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11Asynchronous.h"

struct D3D11_QUERY_DESC;

struct ID3D11Query : public ID3D11Asynchronous
{
public:
    virtual void GetDesc(D3D11_QUERY_DESC *);
};   // 0x8
