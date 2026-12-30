#include "f4_common.h"

namespace Scaleform {

class File {
public:
    virtual ~File();
    virtual const char* GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual long long LTell() = 0;
    virtual int GetLength() = 0;
    virtual long long LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const unsigned char* buffer, int count) = 0;
    virtual int Read(unsigned char* buffer, int count) = 0;
};

namespace Render {

enum ImageFormat { Image_R8G8B8 = 3, Image_P8 = 9 };

class Palette;
typedef void (*CopyScanlineFunc)(unsigned char*, const unsigned char*, size_t, Palette*, void*);

class ImageScanlineBufferImpl {
public:
    ImageScanlineBufferImpl(ImageFormat sourceFormat, unsigned width, ImageFormat destFormat,
                            unsigned char* buffer, size_t bufferSize);
    ~ImageScanlineBufferImpl();
    void ConvertReadBuffer(unsigned char* dest, Palette* palette, CopyScanlineFunc copy, void* arg);

    unsigned char formatInfo[0x10];
    unsigned char* readBuffer;
    unsigned char conversionState[0x28];
};

template <size_t Size>
class ImageScanlineBuffer : public ImageScanlineBufferImpl {
    unsigned char storage[Size];

public:
    ImageScanlineBuffer(ImageFormat sourceFormat, unsigned width, ImageFormat destFormat)
        : ImageScanlineBufferImpl(sourceFormat, width, destFormat, storage, Size) {}
};

struct ImagePlane {
    unsigned Width;
    unsigned Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

struct ImageData {
    unsigned char formatInfo[0x10];
    ImagePlane* pPlanes;
};

}  // namespace Render

namespace GFx {

struct ZlibDecodeParams {
    Render::ImageFormat Format;
    unsigned Flags;
    unsigned Width;
    unsigned Height;
    File* pFile;
    unsigned ColorTableSize;
};

// src: PC_PDB_2019 0x142302b10
bool ZlibDecodeColorMapped(const ZlibDecodeParams& params, Render::ImageData* pdest,
                          Render::CopyScanlineFunc copyScanline, void* arg)
{
    using namespace Render;
    ImageScanlineBuffer<0x300> colorMap(Image_R8G8B8, params.ColorTableSize, Image_R8G8B8);
    ImageScanlineBuffer<0x400> sourceScanline(Image_P8, params.Width, Image_P8);
    ImageScanlineBuffer<0x800> finalScanline(Image_R8G8B8, params.Width, params.Format);

    const int colorMapBytes = params.ColorTableSize * 3;
    const int scanlineBytes = (params.Width + 3) & ~3u;
    if (params.pFile->Read(colorMap.readBuffer, colorMapBytes) != colorMapBytes)
        return false;

    unsigned char* source = sourceScanline.readBuffer;
    unsigned char* dest = finalScanline.readBuffer;
    const unsigned char* colors = colorMap.readBuffer;
    for (unsigned y = 0; y < params.Height; ++y) {
        if (params.pFile->Read(source, scanlineBytes) != scanlineBytes)
            return false;

        for (unsigned x = 0; x < params.Width; x++) {
            const size_t index = source[x];
            dest[3 * x] = colors[3 * index];
            dest[3 * x + 1] = colors[3 * index + 1];
            dest[3 * x + 2] = colors[3 * index + 2];
        }

        const ImagePlane* plane = pdest->pPlanes;
        finalScanline.ConvertReadBuffer(plane->pData + plane->Pitch * y, 0, copyScanline, arg);
    }
    return true;
}

}  // namespace GFx
}  // namespace Scaleform
