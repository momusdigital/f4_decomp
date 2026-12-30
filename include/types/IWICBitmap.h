// IWICBitmap: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IWICBitmapSource.h"

struct IWICBitmapLock;
struct IWICPalette;
struct WICRect;

struct IWICBitmap : public IWICBitmapSource
{
public:
    virtual long Lock(const WICRect *, unsigned long, IWICBitmapLock **);
    virtual long SetPalette(IWICPalette *);
    virtual long SetResolution(double, double);
};   // 0x8
