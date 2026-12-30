// Functions of Scaleform/render/imagefiles/TGA_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14241fd80  Scaleform/render/imagefiles/TGA_ImageReader.cpp:151
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/TGA_ImageReader.cpp, TGAFileImageSource::Decode
// src: PC_PDB_2019 0x14241fd80

namespace Scaleform {

typedef unsigned int       UInt32;
typedef unsigned char      UByte;
typedef unsigned __int64   UPInt;

class MemoryHeap
{
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10();
    virtual void* Realloc(void* p, UPInt size);
    virtual void  Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;           // Memory::pGlobalHeap

namespace Render {

enum ImageFormat
{
    Image_None      = 0,
    Image_P8        = 100
};

class Palette
{
    long            RefCount;
public:
    void AddRef()  { _InterlockedExchangeAdd(&RefCount, 1); }
    void Release() { if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0) Scaleform_Memory_pGlobalHeap->Free(this); }
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
    C* GetPtr() const { return pObject; }
};

struct ImagePlane
{
    UInt32  Width, Height;
    UPInt   Pitch, DataSize;
    UByte*  pData;

    UByte* GetScanline(unsigned y) { return pData + Pitch * y; }
};

class ImageData
{
public:
    ImageFormat  Format;
    UInt32       Use;
    UByte        Flags;
    UByte        LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane*  pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane   Plane0;

    UByte* GetScanline(unsigned y) { return pPlanes[0].GetScanline(y); }
};

typedef void (*CopyScanlineFunc)(UByte*, const UByte*, UPInt, Palette*, void*);

class ImageScanlineBufferImpl
{
    ImageFormat ReadFormat, ConvertSourceFormat;
    unsigned    Width;
    UByte      *pReadScanline, *pConvertScanline;
    UPInt       ReadScanlineSize, ConvertScanlineSize;
    CopyScanlineFunc pConvertFunc;
    bool        BuffersAllocated;
public:
    ImageScanlineBufferImpl(ImageFormat readFormat,
                            unsigned width, ImageFormat convertSourceFormat,
                            UByte* tempBuffer = 0, UPInt tempBufferSize = 0);
    ~ImageScanlineBufferImpl();

    bool IsValid() const
    { return (ReadFormat != Image_None) && Width && pReadScanline; }
    UByte* GetReadBuffer() const    { return pReadScanline; }
    UPInt  GetReadSize() const      { return ReadScanlineSize; }
    void   ConvertReadBuffer(UByte* dest, Palette* pal,
                             CopyScanlineFunc copyScanline = 0,
                             void* scanlineArg = 0);
};

template<int SZ>
class ImageScanlineBuffer : public ImageScanlineBufferImpl
{
    UByte   TempBuffer[SZ];

public:
    ImageScanlineBuffer(ImageFormat readFormat, unsigned width,
        ImageFormat convertSourceFormat)
        : ImageScanlineBufferImpl(readFormat, width, convertSourceFormat,
        TempBuffer, SZ)
    { }
};

class File
{
public:
    virtual ~File();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual void Pad8();
    virtual void Pad9();
    virtual int Read(UByte* pbuffer, int numBytes);
};

template<class C>
class FilePtr
{
protected:
    C* pObject;
public:
    C* operator->() const { return pObject; }
};

class ImageSource
{
public:
    virtual ~ImageSource();
    UPInt RefCountPad;
};

class FileImageSource : public ImageSource
{
protected:
    bool            seekFileToDecodeStart() const;

    ImageFormat     Format;
    struct ImageSize { unsigned Width, Height; } Size;
    unsigned        Use;
    FilePtr<File>   pFile;
    UPInt           FilePos;
    UPInt           FileLen;
};

namespace TGA {

enum TGAImageDesc { TGAImageDesc_TopToBottom = 0x20 };

class TGAFileImageSource : public FileImageSource
{
    ImageFormat     SourceFormat;
    UByte           ImageDesc;
    Ptr<Palette>    pColorMap;
public:
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;
};

bool TGAFileImageSource::Decode(ImageData* pdest,
                                CopyScanlineFunc copyScanline, void* arg) const
{
    if (!seekFileToDecodeStart())
        return false;

    ImageScanlineBuffer<1024*4> scanline(SourceFormat, Size.Width, Format);
    if (!scanline.IsValid())
        return false;

    unsigned yindex, ydelta, y;
    bool     success = true;

    if (ImageDesc & TGAImageDesc_TopToBottom)
    {
        yindex = 0;
        ydelta = 1;
    }
    else
    {
        yindex = Size.Height-1;
        ydelta = (unsigned)-1;
    }

    int readSize = (int)scanline.GetReadSize();

    for (y = 0; y < Size.Height; y++, yindex += ydelta)
    {
        if (pFile->Read(scanline.GetReadBuffer(), readSize) != readSize)
        {
            success = false;
            break;
        }
        UByte* destScanline = pdest->GetScanline(yindex);
        scanline.ConvertReadBuffer(destScanline, pColorMap.GetPtr(), copyScanline, arg);
    }

    if (Format == Image_P8)
        pdest->pPalette = pColorMap;

    return success;
}

}}}
