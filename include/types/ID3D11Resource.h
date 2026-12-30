// ID3D11Resource: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ID3D11DeviceChild.h"

struct ID3D11Resource : public ID3D11DeviceChild
{
public:
    virtual void GetType(int *);
    virtual void SetEvictionPriority(unsigned int);
    virtual unsigned int GetEvictionPriority();
};   // 0x8
