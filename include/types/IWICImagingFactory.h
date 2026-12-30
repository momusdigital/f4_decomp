// IWICImagingFactory: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct HBITMAP__;
struct HICON__;
struct HPALETTE__;
struct IEnumUnknown;
struct IStream;
struct IWICBitmap;
struct IWICBitmapClipper;
struct IWICBitmapDecoder;
struct IWICBitmapEncoder;
struct IWICBitmapFlipRotator;
struct IWICBitmapFrameDecode;
struct IWICBitmapScaler;
struct IWICBitmapSource;
struct IWICColorContext;
struct IWICColorTransform;
struct IWICComponentInfo;
struct IWICFastMetadataEncoder;
struct IWICFormatConverter;
struct IWICMetadataQueryReader;
struct IWICMetadataQueryWriter;
struct IWICPalette;
struct IWICStream;
struct _GUID;

struct IWICImagingFactory : public IUnknown
{
public:
    virtual long CreateDecoderFromFilename(const wchar_t *, const _GUID *, unsigned long, int, IWICBitmapDecoder **);
    virtual long CreateDecoderFromStream(IStream *, const _GUID *, int, IWICBitmapDecoder **);
    virtual long CreateDecoderFromFileHandle(unsigned __int64, const _GUID *, int, IWICBitmapDecoder **);
    virtual long CreateComponentInfo(const _GUID &, IWICComponentInfo **);
    virtual long CreateDecoder(const _GUID &, const _GUID *, IWICBitmapDecoder **);
    virtual long CreateEncoder(const _GUID &, const _GUID *, IWICBitmapEncoder **);
    virtual long CreatePalette(IWICPalette **);
    virtual long CreateFormatConverter(IWICFormatConverter **);
    virtual long CreateBitmapScaler(IWICBitmapScaler **);
    virtual long CreateBitmapClipper(IWICBitmapClipper **);
    virtual long CreateBitmapFlipRotator(IWICBitmapFlipRotator **);
    virtual long CreateStream(IWICStream **);
    virtual long CreateColorContext(IWICColorContext **);
    virtual long CreateColorTransformer(IWICColorTransform **);
    virtual long CreateBitmap(unsigned int, unsigned int, const _GUID &, int, IWICBitmap **);
    virtual long CreateBitmapFromSource(IWICBitmapSource *, int, IWICBitmap **);
    virtual long CreateBitmapFromSourceRect(IWICBitmapSource *, unsigned int, unsigned int, unsigned int, unsigned int, IWICBitmap **);
    virtual long CreateBitmapFromMemory(unsigned int, unsigned int, const _GUID &, unsigned int, unsigned int, unsigned char *, IWICBitmap **);
    virtual long CreateBitmapFromHBITMAP(HBITMAP__ *, HPALETTE__ *, int, IWICBitmap **);
    virtual long CreateBitmapFromHICON(HICON__ *, IWICBitmap **);
    virtual long CreateComponentEnumerator(unsigned long, unsigned long, IEnumUnknown **);
    virtual long CreateFastMetadataEncoderFromDecoder(IWICBitmapDecoder *, IWICFastMetadataEncoder **);
    virtual long CreateFastMetadataEncoderFromFrameDecode(IWICBitmapFrameDecode *, IWICFastMetadataEncoder **);
    virtual long CreateQueryWriter(const _GUID &, const _GUID *, IWICMetadataQueryWriter **);
    virtual long CreateQueryWriterFromReader(IWICMetadataQueryReader *, const _GUID *, IWICMetadataQueryWriter **);
};   // 0x8
