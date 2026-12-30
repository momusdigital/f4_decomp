// Functions of Scaleform/gfx/GFx_ImageSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142303090  Scaleform/gfx/GFx_ImageSupport.cpp:415
namespace ns_Scaleform_GFx_ZlibDecodeRGB16 {
namespace Scaleform
{
    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath() = 0;
        virtual bool IsValid() = 0;
        virtual bool IsWritable() = 0;
        virtual int Tell() = 0;
        virtual int64_t LTell() = 0;
        virtual int GetLength() = 0;
        virtual int64_t LGetLength() = 0;
        virtual int GetErrorCode() = 0;
        virtual int Write(const uint8_t* pbuffer, int numBytes) = 0;
        virtual int Read(uint8_t* pbuffer, int numBytes) = 0;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_R8G8B8A8 = 1,
            Image_A8 = 9
        };

        class Palette;

        struct ImagePlane
        {
            uint32_t Width;
            uint32_t Height;
            uint64_t Pitch;
            uint64_t DataSize;
            uint8_t* pData;
        };

        struct ImageData
        {
            typedef void (*CopyScanlineFunc)(uint8_t* pd, const uint8_t* ps, uint64_t size, Palette* pal, void* arg);

            ImageFormat Format;
            uint32_t uiUnknown04;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
            ImagePlane* pPlanes;

            uint8_t* GetScanline(unsigned y) { return pPlanes[0].pData + pPlanes[0].Pitch * y; }
        };

        class ImageScanlineBufferImpl
        {
        public:
            typedef void (*ConvertFunc)(uint8_t* pd, const uint8_t* ps, uint64_t size, Palette* pal, void* arg);

            ImageScanlineBufferImpl(ImageFormat sourceFormat, unsigned width, ImageFormat destFormat,
                                    uint8_t* buffer, uint64_t bufferSize);
            ~ImageScanlineBufferImpl();

            uint8_t* GetReadBuffer() const { return pReadBuffer; }
            void ConvertReadBuffer(uint8_t* pdest, Palette* psrcPalette,
                                   ImageData::CopyScanlineFunc copyScanline, void* arg);

        private:
            ImageFormat SourceFormat;
            ImageFormat DestFormat;
            unsigned Width;
            uint8_t* pReadBuffer;
            uint8_t* pConvertBuffer;
            uint64_t ReadSize;
            uint64_t ConvertSize;
            ConvertFunc pConvertFunc;
            bool BufferAllocated;
        };

        template<uint64_t BufferSize>
        class ImageScanlineBuffer : public ImageScanlineBufferImpl
        {
        public:
            ImageScanlineBuffer(ImageFormat sourceFormat, unsigned width, ImageFormat destFormat)
                : ImageScanlineBufferImpl(sourceFormat, width, destFormat, Buffer, BufferSize)
            {
            }

        private:
            uint8_t Buffer[BufferSize];   // fixed-size local scanline storage
        };
    }

    namespace GFx
    {
        struct ZlibDecodeParams
        {
            Render::ImageFormat Format;
            uint32_t uiUnknown04;   // meaning unknown
            uint32_t Width;         // name guessed
            uint32_t Height;        // name guessed
            File* pZlibFile;        // name guessed
        };

        // src: PC_PDB_2019 0x142303090
        bool ZlibDecodeRGB16(const ZlibDecodeParams* params, Render::ImageData* pdest,
                             Render::ImageData::CopyScanlineFunc copyScanline, void* arg)
        {
            Render::ImageScanlineBuffer<2048> sourceScanline(Render::Image_A8, params->Width * 2, Render::Image_A8);
            Render::ImageScanlineBuffer<4096> finalScanline(Render::Image_R8G8B8A8, params->Width, params->Format);

            uint8_t* psource = sourceScanline.GetReadBuffer();
            uint8_t* pfinal = finalScanline.GetReadBuffer();
            unsigned pitch = (params->Width * 2 + 3) & ~3;

            for (unsigned y = 0; y < params->Height; y++)
            {
                if (params->pZlibFile->Read(psource, pitch) != (int)pitch)
                    return false;

                for (unsigned x = 0; x < params->Width; x++)
                {
                    uint16_t pixel = (uint16_t)(psource[x * 2] | (psource[x * 2 + 1] << 8));
                    pfinal[x * 4 + 0] = (uint8_t)((pixel >> 7) & 0xF8);
                    pfinal[x * 4 + 1] = (uint8_t)((pixel >> 2) & 0xF8);
                    pfinal[x * 4 + 2] = (uint8_t)(pixel << 3);
                    pfinal[x * 4 + 3] = 0xFF;
                }

                finalScanline.ConvertReadBuffer(pdest->GetScanline(y), 0, copyScanline, arg);
            }
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ZlibDecodeRGB16

// @f4 0x142303260  Scaleform/gfx/GFx_ImageSupport.cpp:448
namespace ns_Scaleform_GFx_ZlibDecodeRGB24 {
namespace Scaleform
{
namespace Render
{
enum ImageFormat
{
    Image_None = 0,
    Image_R8G8B8A8 = 1
};

class Palette;
typedef void (*CopyScanlineFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* psim, void* arg);

struct ImagePlane
{
    uint32_t Width;
    uint32_t Height;
    size_t Pitch;      // +0x08
    size_t DataSize;   // +0x10
    uint8_t* pData;    // +0x18

    uint8_t* GetScanline(uint32_t y) const
    {
        return pData + Pitch * y;
    }
};

struct ImageData
{
    uint8_t pad00[0x10];
    ImagePlane* pPlanes; // +0x10

    uint8_t* GetScanline(uint32_t y) const
    {
        return pPlanes->GetScanline(y);
    }
};

struct ImageScanlineBufferImpl
{
    uint8_t pad00[0x10];
    uint8_t* pReadBuffer; // +0x10
    uint8_t pad18[0x28];  // total 0x40

    void Scaleform_Render_ImageScanlineBufferImpl_ctor(ImageFormat readFormat, uint32_t width, ImageFormat convertSourceFormat, uint8_t* ptempBuffer, size_t tempBufferSize);
    void Scaleform_Render_ImageScanlineBufferImpl_dtor();
    void Scaleform_Render_ImageScanlineBufferImpl_ConvertReadBuffer(uint8_t* pdest, Palette* psim, CopyScanlineFunc copyScanline, void* arg);

    ImageScanlineBufferImpl(ImageFormat readFormat, uint32_t width, ImageFormat convertSourceFormat, uint8_t* ptempBuffer, size_t tempBufferSize)
    {
        Scaleform_Render_ImageScanlineBufferImpl_ctor(readFormat, width, convertSourceFormat, ptempBuffer, tempBufferSize);
    }

    ~ImageScanlineBufferImpl()
    {
        Scaleform_Render_ImageScanlineBufferImpl_dtor();
    }

    uint8_t* GetReadBuffer() const { return pReadBuffer; }

    void ConvertReadBuffer(uint8_t* pdest, Palette* psim, CopyScanlineFunc copyScanline, void* arg)
    {
        Scaleform_Render_ImageScanlineBufferImpl_ConvertReadBuffer(pdest, psim, copyScanline, arg);
    }
};

template <size_t N>
struct ImageScanlineBuffer : public ImageScanlineBufferImpl
{
    uint8_t TempBuffer[N];

    ImageScanlineBuffer(ImageFormat readFormat, uint32_t width, ImageFormat convertSourceFormat)
        : ImageScanlineBufferImpl(readFormat, width, convertSourceFormat, TempBuffer, N)
    {
    }
};
} // namespace Render

class File
{
public:
    virtual ~File();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int Read(uint8_t* pbuf, int numBytes); // +0x50
};

namespace GFx
{
struct ZlibDecodeParams
{
    Render::ImageFormat Format; // +0x00
    uint32_t ColorTableSize;    // +0x04
    uint32_t Width;             // +0x08
    uint32_t Height;            // +0x0c
    File* pZlib;                // +0x10
};

// src: PC_PDB_2019 0x142303260
bool ZlibDecodeRGB24(const ZlibDecodeParams* params, Render::ImageData* pdest, Render::CopyScanlineFunc copyScanline, void* arg)
{
    Render::ImageScanlineBuffer<4096> scanline(Render::Image_R8G8B8A8, params->Width, params->Format);
    uint8_t* pscanline = scanline.GetReadBuffer();
    uint32_t pitch = (params->Width * 4 + 3) & ~3u;

    for (uint32_t y = 0; y < params->Height; ++y)
    {
        if (params->pZlib->Read(pscanline, static_cast<int>(pitch)) != static_cast<int>(pitch))
            return false;

        for (uint32_t x = 0; x < params->Width; ++x)
        {
            pscanline[x * 4 + 0] = pscanline[x * 4 + 1];
            pscanline[x * 4 + 1] = pscanline[x * 4 + 2];
            pscanline[x * 4 + 2] = pscanline[x * 4 + 3];
            pscanline[x * 4 + 3] = 0xff;
        }

        scanline.ConvertReadBuffer(pdest->GetScanline(y), 0, copyScanline, arg);
    }

    return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ZlibDecodeRGB24

// @f4 0x1423033b0  Scaleform/gfx/GFx_ImageSupport.cpp:481
namespace ns_Scaleform_GFx_ZlibDecodeRGBA {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void Release();
};

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
};

class File
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual int Read(unsigned char* pbuffer, int numBytes) = 0;
};

namespace Render
{
enum ImageFormat
{
    Image_None = 0
};

class Palette : public RefCountVImpl
{
};

struct ImagePlane
{
    uint64_t unk00;
    uint64_t Pitch;
    uint64_t unk10;
    uint8_t* pData;
};

struct ImageData
{
    void* unk00;
    void* unk08;
    ImagePlane* pPlanes;
};

typedef void (*CopyScanlineFunc)(unsigned char* pd, const unsigned char* ps, unsigned __int64 size, Palette* pal, void* arg);

class ImageScanlineBufferImpl
{
public:
    void* unk00;
    void* unk08;
    uint32_t* pReadBuffer;
    uint64_t unk18;
    uint64_t ReadBufferSize;
    uint8_t unk28[0x18];

    ~ImageScanlineBufferImpl();
    void ConvertReadBuffer(unsigned char* pdest, Palette* ppalette, CopyScanlineFunc copyScanline, void* arg);
};

template <unsigned N>
class ImageScanlineBuffer : public ImageScanlineBufferImpl
{
public:
    uint8_t TempBuffer[N];
};
} // namespace Render

namespace GFx
{
struct ZlibDecodeParams
{
    Render::ImageFormat Format;
    uint32_t unk04;
    uint32_t Width;
    uint32_t Height;
    File* pFile;
};

void Scaleform_GFx_Params_ctor(void* pThis, void** pparg, unsigned width, Render::ImageFormat format);
void Scaleform_GFx_UndoPremultiplyAlphaScanline(void* params);

namespace
{
struct Params
{
    Render::ImageScanlineBuffer<2048> buf0;
    Render::ImageScanlineBuffer<1024> buf1;
    Render::ImageScanlineBuffer<2048> buf2;
    Render::ImageScanlineBuffer<2048> buf3;
    Render::ImageScanlineBuffer<2048> buf4;
    Render::ImageScanlineBufferImpl* rows[3];
    Render::ImageScanlineBuffer<4096> outBuf;
    Ptr<Render::Palette> pPalette;
    void** ppArg;
    uint32_t width;
    bool someFlag;

    Params(void** pparg, unsigned width, Render::ImageFormat format)
    {
        Scaleform_GFx_Params_ctor(this, pparg, width, format);
    }
};
} // namespace

// src: PC_PDB_2019 0x1423033b0
bool ZlibDecodeRGBA(ZlibDecodeParams* params, Render::ImageData* pdest,
                    Render::CopyScanlineFunc copyScanline, void* arg)
{
    Params data(0, params->Width, params->Format);
    uint32_t linesRead = 0;
    uint32_t curRow = 1;
    for (uint32_t y = 0; y < params->Height + 1; ++y)
    {
        Render::ImageScanlineBufferImpl** ppRow = &data.rows[curRow];
        uint32_t* pRow = (*ppRow)->pReadBuffer;
        pRow[0] = 0;
        pRow[params->Width + 1] = 0;
        if (y < params->Height)
        {
            int byteCount = static_cast<int>(params->Width * 4);
            uint8_t* pPixels = reinterpret_cast<uint8_t*>(pRow + 1);
            if (params->pFile->Read(pPixels, byteCount) != byteCount)
                return false;
            for (uint32_t x = 0; x < params->Width; ++x)
            {
                uint8_t a = pPixels[x * 4];
                pPixels[x * 4] = pPixels[x * 4 + 1];
                pPixels[x * 4 + 1] = pPixels[x * 4 + 2];
                pPixels[x * 4 + 2] = pPixels[x * 4 + 3];
                pPixels[x * 4 + 3] = a;
            }
        }
        else
        {
            memset(pRow, 0, (*ppRow)->ReadBufferSize);
        }
        if (++linesRead >= 2)
        {
            Scaleform_GFx_UndoPremultiplyAlphaScanline(&data);
            uint8_t* dstLine = pdest->pPlanes[0].pData + (y - 1) * pdest->pPlanes[0].Pitch;
            data.outBuf.ConvertReadBuffer(dstLine, 0, copyScanline, arg);
        }
        if (curRow == 2)
        {
            Render::ImageScanlineBufferImpl* tmp0 = data.rows[0];
            Render::ImageScanlineBufferImpl* tmp2 = data.rows[2];
            data.rows[2] = tmp0;
            Render::ImageScanlineBufferImpl* tmp1 = data.rows[1];
            data.rows[1] = tmp2;
            data.rows[0] = tmp1;
        }
        else
        {
            ++curRow;
        }
    }
    return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ZlibDecodeRGBA
