// IWICFormatConverter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IWICBitmapSource.h"

struct IWICBitmapSource;
struct IWICPalette;
struct _GUID;

struct IWICFormatConverter : public IWICBitmapSource
{
public:
    virtual long Initialize(IWICBitmapSource *, const _GUID &, int, IWICPalette *, double, int);
    virtual long CanConvert(const _GUID &, const _GUID &, int *);
};   // 0x8
