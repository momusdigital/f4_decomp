// ID3D11DeviceChild: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct ID3D11Device;
struct IUnknown;
struct _GUID;

struct ID3D11DeviceChild : public IUnknown
{
public:
    virtual void GetDevice(ID3D11Device **);
    virtual long GetPrivateData(const _GUID &, unsigned int *, void *);
    virtual long SetPrivateData(const _GUID &, unsigned int, const void *);
    virtual long SetPrivateDataInterface(const _GUID &, const IUnknown *);
};   // 0x8
