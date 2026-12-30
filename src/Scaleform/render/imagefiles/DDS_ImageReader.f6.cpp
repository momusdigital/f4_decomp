// Functions of Scaleform/render/imagefiles/DDS_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142420890  Scaleform/render/imagefiles/DDS_ImageReader.cpp:359
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/DDS_ImageReader.cpp, DDSFileImageSource::Decode
// src: PC_PDB_2019 0x142420890

namespace Scaleform {

typedef unsigned int       UInt32;
typedef unsigned char      UByte;
typedef unsigned __int64   UPInt;

namespace Alg {
template <typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
}

namespace Render {

enum ImageFormat
{
    Image_None      = 0,
    Image_R8G8B8A8  = 1,
    Image_R8G8B8    = 3
};

class Palette;

struct ImagePlane
{
    UInt32  Width, Height;
    UPInt   Pitch, DataSize;
    UByte*  pData;

    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
    void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;
    UByte* GetScanline(unsigned y) { return pData + Pitch * y; }
};

class ImageData
{
public:
    enum { Flag_SeparateMipmaps = 1 };
    ImageFormat Format;
    UInt32      Pad4;
    UByte       Flags;
    UByte       LevelCount;
    UByte       RawPlaneCount;
    ImagePlane* pPlanes;

    static unsigned GetFormatPlaneCount(ImageFormat fmt);
    static UPInt    GetFormatScanlineCount(ImageFormat fmt, unsigned long height, unsigned plane = 0);
    void            GetPlane(unsigned index, ImagePlane* pplane) const;

    unsigned        GetMipLevelCount() const { return LevelCount; }
    void            GetMipLevelPlane(unsigned mipLevel, unsigned plane, ImagePlane* pplane) const
    {
        GetPlane(mipLevel * GetFormatPlaneCount(Format) + plane, pplane);
    }
    ImagePlane&     GetPlaneRef(unsigned plane = 0) { return pPlanes[plane]; }
    ImageFormat     GetFormat() const { return Format; }
    bool            HasSeparateMipmaps() const { return (Flags & Flag_SeparateMipmaps) != 0; }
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
class Ptr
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
    Ptr<File>       pFile;
    UPInt           FilePos;
    UPInt           FileLen;
    UPInt           ImageId;
};

namespace DDS {

struct DDSDescr
{
    UInt32 Data[8];
};

struct DDSHeaderInfo
{
    ImageFormat Format;
    UInt32      Pad;
    DDSDescr    DDSFmt;
};

bool ProcessUDDSData(UByte* buffer, UPInt size, ImageFormat format, const DDSDescr& ddsFmt);

class DDSFileImageSource : public FileImageSource
{
    UPInt         Pad40;
    DDSHeaderInfo HeaderInfo;
public:
    virtual bool Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const;
};

bool DDSFileImageSource::Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const
{
    if (!seekFileToDecodeStart())
        return false;

    unsigned mipWidth = Size.Width;
    unsigned mipHeight = Size.Height;
    for (unsigned m = 0; m < pdest->GetMipLevelCount(); m++)
    {
        ImagePlane mipPlane;
        if (pdest->HasSeparateMipmaps())
            pdest->GetMipLevelPlane(m, 0, &mipPlane);
        else
            pdest->GetPlaneRef().GetMipLevel(pdest->GetFormat(), m, &mipPlane);

        ImageScanlineBuffer<1024*4> scanline(HeaderInfo.Format, mipWidth, Format);
        int readSize = (int)scanline.GetReadSize();
        if (!scanline.IsValid())
            return false;
        for (unsigned y = 0; y < ImageData::GetFormatScanlineCount(Format, mipHeight); y++)
        {
            if (pFile->Read(scanline.GetReadBuffer(), readSize) != readSize)
                return false;
            if (Format == Image_R8G8B8A8 || Format == Image_R8G8B8)
                ProcessUDDSData(scanline.GetReadBuffer(), readSize, Format, HeaderInfo.DDSFmt);
            UByte* destScanline = mipPlane.GetScanline(y);
            scanline.ConvertReadBuffer(destScanline, 0, copyScanline, arg);
        }

        mipWidth  = Alg::Max(1u, mipWidth / 2);
        mipHeight = Alg::Max(1u, mipHeight / 2);
    }
    return true;
}

}}}

