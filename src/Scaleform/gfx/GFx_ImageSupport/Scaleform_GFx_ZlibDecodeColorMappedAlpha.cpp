#include "f4_common.h"
#include <string.h>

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
    Image_None = 0,
    Image_R8G8B8A8 = 1,
    Image_R8G8B8 = 3,
    Image_P8 = 9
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

    ImageScanlineBufferImpl() {}
    ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width, ImageFormat convertSourceFormat,
                            unsigned char* tempBuf, unsigned __int64 tempBufSize);
    ~ImageScanlineBufferImpl();
    void ConvertReadBuffer(unsigned char* pdest, Palette* ppalette, CopyScanlineFunc copyScanline, void* arg);
};

template <unsigned N>
class ImageScanlineBuffer : public ImageScanlineBufferImpl
{
public:
    uint8_t TempBuffer[N];

    ImageScanlineBuffer() {}
    ImageScanlineBuffer(ImageFormat rf, unsigned w, ImageFormat cf)
        : ImageScanlineBufferImpl(rf, w, cf, TempBuffer, N) {}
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
    uint32_t ColorTableSize;
};

void Scaleform_GFx_Params_ctor(void* pThis, void** pparg, unsigned width, Render::ImageFormat format);
void UndoPremultiplyAlphaScanline(void* params);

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

// src: PC_PDB_2019 0x142302d30
bool ZlibDecodeColorMappedAlpha(ZlibDecodeParams* params, Render::ImageData* pdest,
                                 Render::CopyScanlineFunc copyScanline, void* arg)
{
    Render::ImageScanlineBuffer<1024> colorMap(Render::Image_R8G8B8A8, params->ColorTableSize, Render::Image_R8G8B8A8);
    Params data(0, params->Width, params->Format);

    uint32_t linesRead = 0;
    int colorTableBytes = static_cast<int>(params->ColorTableSize * 4);
    uint32_t pitch = (params->Width + 3) & ~3u;
    uint8_t* pColorTable = reinterpret_cast<uint8_t*>(colorMap.pReadBuffer);
    if (params->pFile->Read(pColorTable, colorTableBytes) != colorTableBytes)
        return false;

    uint32_t curRow = 1;
    for (uint32_t y = 0; y < params->Height + 1; ++y)
    {
        Render::ImageScanlineBufferImpl** ppRow = &data.rows[curRow];
        uint32_t* pRow = (*ppRow)->pReadBuffer;
        pRow[0] = 0;
        pRow[params->Width + 1] = 0;
        if (y < params->Height)
        {
            uint8_t* pRead = reinterpret_cast<uint8_t*>(data.buf1.pReadBuffer);
            if (params->pFile->Read(pRead, static_cast<int>(pitch)) != static_cast<int>(pitch))
                return false;
            uint8_t* pDst = reinterpret_cast<uint8_t*>(pRow + 1);
            for (uint32_t x = 0; x < params->Width; ++x)
            {
                uint8_t* pColor = &pColorTable[static_cast<size_t>(pRead[x]) * 4];
                pDst[x * 4 + 0] = pColor[0];
                pDst[x * 4 + 1] = pColor[1];
                pDst[x * 4 + 2] = pColor[2];
                pDst[x * 4 + 3] = pColor[3];
            }
        }
        else
        {
            memset(pRow, 0, (*ppRow)->ReadBufferSize);
        }
        if (++linesRead >= 2)
        {
            UndoPremultiplyAlphaScanline(&data);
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
