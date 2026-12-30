// IWICBitmapFrameDecode: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IWICBitmapSource.h"

struct IWICBitmapSource;
struct IWICColorContext;
struct IWICMetadataQueryReader;

struct IWICBitmapFrameDecode : public IWICBitmapSource
{
public:
    virtual long GetMetadataQueryReader(IWICMetadataQueryReader **);
    virtual long GetColorContexts(unsigned int, IWICColorContext **, unsigned int *);
    virtual long GetThumbnail(IWICBitmapSource **);
};   // 0x8
