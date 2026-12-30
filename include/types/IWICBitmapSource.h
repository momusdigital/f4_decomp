// IWICBitmapSource: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct IWICPalette;
struct WICRect;
struct _GUID;

struct IWICBitmapSource : public IUnknown
{
public:
    virtual long GetSize(unsigned int *, unsigned int *);
    virtual long GetPixelFormat(_GUID *);
    virtual long GetResolution(double *, double *);
    virtual long CopyPalette(IWICPalette *);
    virtual long CopyPixels(const WICRect *, unsigned int, unsigned int, unsigned char *);
};   // 0x8
