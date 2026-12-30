// IWICBitmapDecoder: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct IStream;
struct IWICBitmapDecoderInfo;
struct IWICBitmapFrameDecode;
struct IWICBitmapSource;
struct IWICColorContext;
struct IWICMetadataQueryReader;
struct IWICPalette;
struct _GUID;

struct IWICBitmapDecoder : public IUnknown
{
public:
    virtual long QueryCapability(IStream *, unsigned long *);
    virtual long Initialize(IStream *, int);
    virtual long GetContainerFormat(_GUID *);
    virtual long GetDecoderInfo(IWICBitmapDecoderInfo **);
    virtual long CopyPalette(IWICPalette *);
    virtual long GetMetadataQueryReader(IWICMetadataQueryReader **);
    virtual long GetPreview(IWICBitmapSource **);
    virtual long GetColorContexts(unsigned int, IWICColorContext **, unsigned int *);
    virtual long GetThumbnail(IWICBitmapSource **);
    virtual long GetFrameCount(unsigned int *);
    virtual long GetFrame(unsigned int, IWICBitmapFrameDecode **);
};   // 0x8
