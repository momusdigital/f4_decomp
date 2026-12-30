// IUnknown: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _GUID;

struct IUnknown
{
public:
    virtual long QueryInterface(const _GUID &, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};   // 0x8
