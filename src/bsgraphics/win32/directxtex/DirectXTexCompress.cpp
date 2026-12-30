// Functions of bsgraphics/win32/directxtex/DirectXTexCompress in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include "MemoryManager.h"
#include <stdexcept>
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "shared/TexMetadata.h"

// @f4 0x141d544f0  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:440
namespace ns_DirectX_Compress_DirectXTexCompress {
// src: DirectXTex (MIT License, Microsoft Corporation), Compress in
// DirectXTexCompress.cpp: block-compresses one image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

bool        DirectX_IsTypeless(DXGI_FORMAT fmt);                              // IsTypeless
void        DirectX_ScratchImage_Release(ScratchImage* images);                         // ScratchImage::Release
HRESULT     DirectX_ScratchImage_Initialize2D(ScratchImage* images, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D
const Image* DirectX_ScratchImage_GetImage(const ScratchImage* images, size_t mip, size_t item, size_t slice); // ScratchImage::GetImage
HRESULT     DirectX_CompressBC(const Image& image, const Image& result, uint32_t bcflags, float alphaRef, bool degenerate); // _CompressBC

static inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77:
    case 78: case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;
    default:
        return false;
    }
}

HRESULT DirectX_Compress_DirectXTexCompress(const Image& srcImage, DXGI_FORMAT format, unsigned long compress, float alphaRef, ScratchImage& image)
{
    if (IsCompressed(srcImage.format) || !IsCompressed(format) || DirectX_IsTypeless(format))
        return 0x80070057; // E_INVALIDARG

    // Image size must be a multiple of 4 (degenerate cases for mipmaps are allowed)
    bool degenerate = false;

    size_t width = srcImage.width;
    if ((width % 4) != 0)
    {
        if (width != 1 && width != 2)
            return 0x80070057;

        degenerate = true;
    }

    size_t height = srcImage.height;
    if ((height % 4) != 0)
    {
        if (height != 1 && height != 2)
            return 0x80070057;

        degenerate = true;
    }

    // Create compressed image
    HRESULT hr = DirectX_ScratchImage_Initialize2D(&image, format, width, height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = DirectX_ScratchImage_GetImage(&image, 0, 0, 0);
    if (!img)
    {
        DirectX_ScratchImage_Release(&image);
        return 0x80004003; // E_POINTER
    }

    // Compress single image
    if ((compress & 0x10000000) && !degenerate) // TEX_COMPRESS_PARALLEL
    {
        return 0x80004001; // E_NOTIMPL (built without OpenMP)
    }
    else
    {
        // _GetBCFlags: dither RGB, dither alpha, uniform
        hr = DirectX_CompressBC(srcImage, *img, compress & 0x70000, alphaRef, degenerate);
    }

    if (hr < 0)
        DirectX_ScratchImage_Release(&image);

    return hr;
}
}   // namespace ns_DirectX_Compress_DirectXTexCompress

// @f4 0x141d54650  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:499
namespace ns_DirectX_Compress_uint64 {
// src: DirectXTex (MIT License, Microsoft Corporation), Compress in
// DirectXTexCompress.cpp: block-compresses an array of images.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

bool        DirectX_IsTypeless(DXGI_FORMAT fmt);                              // IsTypeless
void        DirectX_ScratchImage_Release(ScratchImage* images);                         // ScratchImage::Release
HRESULT     DirectX_ScratchImage_Initialize(ScratchImage* images, const TexMetadata* mdata); // ScratchImage::Initialize
HRESULT     DirectX_CompressBC(const Image& image, const Image& result, uint32_t bcflags, float alphaRef, bool degenerate); // _CompressBC

static inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77:
    case 78: case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;
    default:
        return false;
    }
}

HRESULT DirectX_Compress_uint64(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                      DXGI_FORMAT format, unsigned long compress, float alphaRef, ScratchImage& cImages)
{
    if (!srcImages || !nimages)
        return 0x80070057; // E_INVALIDARG

    if (!IsCompressed(format) || DirectX_IsTypeless(format))
        return 0x80070057;

    // Image size must be a multiple of 4 (degenerate cases for mipmaps are allowed)
    size_t width = srcImages[0].width;
    if ((width % 4) != 0)
    {
        if (width != 1 && width != 2)
            return 0x80070057;
    }

    size_t height = srcImages[0].height;
    if ((height % 4) != 0)
    {
        if (height != 1 && height != 2)
            return 0x80070057;
    }

    DirectX_ScratchImage_Release(&cImages);

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    HRESULT hr = DirectX_ScratchImage_Initialize(&cImages, &mdata2);
    if (hr < 0)
        return hr;

    if (nimages != cImages.nimages)
    {
        DirectX_ScratchImage_Release(&cImages);
        return 0x80004005; // E_FAIL
    }

    const Image* dest = cImages.image;
    if (!dest)
    {
        DirectX_ScratchImage_Release(&cImages);
        return 0x80004003; // E_POINTER
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = srcImages[index];

        height = src.height;
        width = src.width;
        if (width != dest[index].width || height != dest[index].height)
        {
            DirectX_ScratchImage_Release(&cImages);
            return 0x80004005;
        }

        bool degenerate = ((height < 4) || (width < 4)) != 0;

        if ((compress & 0x10000000) && !degenerate) // TEX_COMPRESS_PARALLEL
        {
            return 0x80004001; // E_NOTIMPL (built without OpenMP)
        }
        else
        {
            // _GetBCFlags: dither RGB, dither alpha, uniform
            hr = DirectX_CompressBC(src, dest[index], compress & 0x70000, alphaRef, degenerate);
            if (hr < 0)
            {
                DirectX_ScratchImage_Release(&cImages);
                return hr;
            }
        }
    }

    return 0;
}
}   // namespace ns_DirectX_Compress_uint64

// @f4 0x141d548b0  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:593
namespace ns_DirectX_Decompress_DirectXTexCompress {
// src: DirectXTex (MIT License, Microsoft Corporation), Decompress in
// DirectXTexCompress.cpp: decodes one block-compressed image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

bool        DirectX_IsTypeless(DXGI_FORMAT fmt);                              // IsTypeless
DXGI_FORMAT DirectX_DefaultDecompress(DXGI_FORMAT fmt);                              // _DefaultDecompress
void        DirectX_ScratchImage_Release(ScratchImage* images);                         // ScratchImage::Release
HRESULT     DirectX_ScratchImage_Initialize2D(ScratchImage* images, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D
const Image* DirectX_ScratchImage_GetImage(const ScratchImage* images, size_t mip, size_t item, size_t slice); // ScratchImage::GetImage
HRESULT     DirectX_DecompressBC(const Image& cImage, const Image& result);     // _DecompressBC

static inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77:
    case 78: case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;
    default:
        return false;
    }
}

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT DirectX_Decompress_DirectXTexCompress(const Image& cImage, DXGI_FORMAT format, ScratchImage& image)
{
    if (IsCompressed(format) || DirectX_IsTypeless(format))
        return 0x80070057; // E_INVALIDARG

    if (format == DXGI_FORMAT_UNKNOWN)
    {
        // Pick a default decompressed format based on BC input format
        format = DirectX_DefaultDecompress(cImage.format);
        if (format == DXGI_FORMAT_UNKNOWN)
            return 0x80070057;
    }
    else
    {
        if (!IsCompressed(cImage.format) || !IsValid(format))
            return 0x80070057;
    }

    // Create decompressed image
    HRESULT hr = DirectX_ScratchImage_Initialize2D(&image, format, cImage.width, cImage.height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = DirectX_ScratchImage_GetImage(&image, 0, 0, 0);
    if (!img)
    {
        DirectX_ScratchImage_Release(&image);
        return 0x80004003; // E_POINTER
    }

    // Decompress single image
    hr = DirectX_DecompressBC(cImage, *img);
    if (hr < 0)
        DirectX_ScratchImage_Release(&image);

    return hr;
}
}   // namespace ns_DirectX_Decompress_DirectXTexCompress

// @f4 0x141d549b0  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:632
namespace ns_DirectX_Decompress_uint64 {
// src: DirectXTex (MIT License, Microsoft Corporation), Decompress in
// DirectXTexCompress.cpp: decodes an array of block-compressed images.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

bool        DirectX_IsTypeless(DXGI_FORMAT fmt);                              // IsTypeless
DXGI_FORMAT DirectX_DefaultDecompress(DXGI_FORMAT fmt);                              // _DefaultDecompress
void        DirectX_ScratchImage_Release(ScratchImage* images);                         // ScratchImage::Release
HRESULT     DirectX_ScratchImage_Initialize(ScratchImage* images, const TexMetadata* mdata); // ScratchImage::Initialize
HRESULT     DirectX_DecompressBC(const Image& cImage, const Image& result);     // _DecompressBC

static inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77:
    case 78: case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;
    default:
        return false;
    }
}

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT DirectX_Decompress_uint64(const Image* cImages, size_t nimages, const TexMetadata& metadata,
                      DXGI_FORMAT format, ScratchImage& images)
{
    if (!cImages || !nimages)
        return 0x80070057; // E_INVALIDARG

    if (IsCompressed(format) || DirectX_IsTypeless(format))
        return 0x80070057;

    if (format == DXGI_FORMAT_UNKNOWN)
    {
        format = DirectX_DefaultDecompress(cImages[0].format);
        if (format == DXGI_FORMAT_UNKNOWN)
            return 0x80004005; // E_FAIL
    }
    else
    {
        if (!IsValid(format))
            return 0x80070057;
    }

    DirectX_ScratchImage_Release(&images);

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    HRESULT hr = DirectX_ScratchImage_Initialize(&images, &mdata2);
    if (hr < 0)
        return hr;

    if (nimages != images.nimages)
    {
        DirectX_ScratchImage_Release(&images);
        return 0x80004005;
    }

    const Image* dest = images.image;
    if (!dest)
    {
        DirectX_ScratchImage_Release(&images);
        return 0x80004003; // E_POINTER
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = cImages[index];
        if (!IsCompressed(src.format))
        {
            DirectX_ScratchImage_Release(&images);
            return 0x80004005;
        }

        if (src.width != dest[index].width || src.height != dest[index].height)
        {
            DirectX_ScratchImage_Release(&images);
            return 0x80004005;
        }

        hr = DirectX_DecompressBC(src, dest[index]);
        if (hr < 0)
        {
            DirectX_ScratchImage_Release(&images);
            return hr;
        }
    }

    return 0;
}
}   // namespace ns_DirectX_Decompress_uint64

// @f4 0x141d54bb0  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:45
namespace ns_DirectX_CompressBC {
// Block-compresses one image into a BC1-BC7 destination image, four rows of pixels at a time.

typedef int32_t HRESULT;
typedef __m128 XMVECTOR;

enum DXGI_FORMAT
{
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

typedef void (*BC_ENCODE)(uint8_t* block, const XMVECTOR* colors, uint32_t flags);

size_t DirectX_BitsPerPixel(DXGI_FORMAT format);
bool DirectX_LoadScanline(XMVECTOR* destination, size_t count, const void* source, size_t size, DXGI_FORMAT format);
void DirectX_ConvertScanline(XMVECTOR* pixels, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, uint32_t flags);
void DirectX_D3DXEncodeBC1(uint8_t* block, const XMVECTOR* colors, float alphaRef, uint32_t flags);

void DirectX_D3DXEncodeBC2(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC3(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC4U(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC4S(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC5U(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC5S(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC6HU(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC6HS(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DirectX_D3DXEncodeBC7(uint8_t* block, const XMVECTOR* colors, uint32_t flags);

static const HRESULT kResultOk = 0;
static const HRESULT kResultFail = (HRESULT)0x80004005;
static const HRESULT kResultPointer = (HRESULT)0x80004003;
static const HRESULT kResultNotSupported = (HRESULT)0x80070032;

HRESULT DirectX_CompressBC(const Image& image, const Image& result, unsigned long bcflags, float alphaRef, bool degenerate)
{
    if (!image.pixels || !result.pixels)
        return kResultPointer;

    const DXGI_FORMAT format = image.format;
    size_t sbpp = DirectX_BitsPerPixel(format);
    if (!sbpp)
        return kResultFail;

    if (sbpp < 8)
        return kResultNotSupported;

    sbpp = (sbpp + 7) / 8;

    uint8_t* pDest = result.pixels;

    BC_ENCODE pfEncode;
    size_t blocksize;
    switch (result.format)
    {
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB: pfEncode = 0; blocksize = 8; break;
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB: pfEncode = DirectX_D3DXEncodeBC2; blocksize = 16; break;
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB: pfEncode = DirectX_D3DXEncodeBC3; blocksize = 16; break;
    case DXGI_FORMAT_BC4_UNORM: pfEncode = DirectX_D3DXEncodeBC4U; blocksize = 8; break;
    case DXGI_FORMAT_BC4_SNORM: pfEncode = DirectX_D3DXEncodeBC4S; blocksize = 8; break;
    case DXGI_FORMAT_BC5_UNORM: pfEncode = DirectX_D3DXEncodeBC5U; blocksize = 16; break;
    case DXGI_FORMAT_BC5_SNORM: pfEncode = DirectX_D3DXEncodeBC5S; blocksize = 16; break;
    case DXGI_FORMAT_BC6H_UF16: pfEncode = DirectX_D3DXEncodeBC6HU; blocksize = 16; break;
    case DXGI_FORMAT_BC6H_SF16: pfEncode = DirectX_D3DXEncodeBC6HS; blocksize = 16; break;
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB: pfEncode = DirectX_D3DXEncodeBC7; blocksize = 16; break;
    default:
        return kResultNotSupported;
    }

    XMVECTOR temp[16];
    const uint8_t* pSrc = image.pixels;
    const size_t rowPitch = image.rowPitch;
    for (size_t h = 0; h < image.height; h += 4)
    {
        const uint8_t* sptr = pSrc;
        uint8_t* dptr = pDest;
        for (size_t count = 0; count < rowPitch; count += sbpp * 4)
        {
            if (!DirectX_LoadScanline(&temp[0], 4, sptr, rowPitch, format))
                return kResultFail;

            if (image.height > 1)
            {
                if (!DirectX_LoadScanline(&temp[4], 4, sptr + rowPitch, rowPitch, format))
                    return kResultFail;

                if (image.height > 2)
                {
                    if (!DirectX_LoadScanline(&temp[8], 4, sptr + rowPitch * 2, rowPitch, format))
                        return kResultFail;

                    if (!DirectX_LoadScanline(&temp[12], 4, sptr + rowPitch * 3, rowPitch, format))
                        return kResultFail;
                }
            }

            if (degenerate)
            {
                const size_t uSrc[] = { 0, 0, 0, 1 };

                if (image.width < 4)
                {
                    for (size_t t = 0; t < image.height && t < 4; ++t)
                    {
                        for (size_t s = image.width; s < 4; ++s)
                            temp[t * 4 + s] = temp[t * 4 + uSrc[s]];
                    }
                }

                if (image.height < 4)
                {
                    for (size_t t = image.height; t < 4; ++t)
                    {
                        for (size_t s = 0; s < 4; ++s)
                            temp[t * 4 + s] = temp[uSrc[t] * 4 + s];
                    }
                }
            }

            DirectX_ConvertScanline(temp, 16, result.format, format, 0);

            if (pfEncode)
                pfEncode(dptr, temp, bcflags);
            else
                DirectX_D3DXEncodeBC1(dptr, temp, alphaRef, bcflags);

            sptr += sbpp * 4;
            dptr += blocksize;
        }

        pSrc += rowPitch * 4;
        pDest += result.rowPitch;
    }

    return kResultOk;
}
}   // namespace ns_DirectX_CompressBC

// @f4 0x141d55040  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:265
namespace ns_DirectX_DefaultDecompress {
// src: DirectXTex (MIT License, Microsoft Corporation), _DefaultDecompress in
// DirectXTexCompress.cpp: picks a plain format to decode a block-compressed one into.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8G8_UNORM = 49,
    DXGI_FORMAT_R8G8_SNORM = 51,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_R8_SNORM = 63,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

DXGI_FORMAT DirectX_DefaultDecompress(DXGI_FORMAT format)
{
    switch (format)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
        return DXGI_FORMAT_R8G8B8A8_UNORM;

    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
        return DXGI_FORMAT_R8_UNORM;

    case DXGI_FORMAT_BC4_SNORM:
        return DXGI_FORMAT_R8_SNORM;

    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
        return DXGI_FORMAT_R8G8_UNORM;

    case DXGI_FORMAT_BC5_SNORM:
        return DXGI_FORMAT_R8G8_SNORM;

    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
        // BC6H is always alpha 1.0, but this format is more widely supported
        return DXGI_FORMAT_R32G32B32A32_FLOAT;

    default:
        return DXGI_FORMAT_UNKNOWN;
    }
}
}   // namespace ns_DirectX_DefaultDecompress

// @f4 0x141d550e0  bsgraphics/win32/directxtex/DirectXTexCompress.cpp:313
namespace ns_DirectX_DecompressBC {
// src: DirectXTex (MIT License, Microsoft Corporation), _DecompressBC in
// DirectXTexCompress.cpp: decodes a block-compressed image into a plain one.

typedef __m128 XMVECTOR;
typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

typedef void (*BC_DECODE)(XMVECTOR* pColor, const uint8_t* pBC);

extern "C" void DirectX_D3DXDecodeBC1_address(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC2(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC3(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC5U(XMVECTOR* pColor, const uint8_t* pBC);
void DirectX_D3DXDecodeBC5S(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DirectX_D3DXDecodeBC6HU(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DirectX_D3DXDecodeBC6HS(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DirectX_D3DXDecodeBC7(XMVECTOR* pColor, const uint8_t* pBC);

size_t DirectX_BitsPerPixel(DXGI_FORMAT fmt);
bool   DirectX_StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
void   DirectX_ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, uint32_t flags);

HRESULT DecompressBC(const Image& cImage, const Image& result)
{
    if (!cImage.pixels || !result.pixels)
        return 0x80004003;

    // Image must be a multiple of 4 (degenerate sizes 1 and 2 are allowed)
    size_t width = cImage.width;
    if ((width % 4) != 0) {
        if (width != 1 && width != 2)
            return 0x80070057;
    }
    size_t height = cImage.height;
    if ((height % 4) != 0) {
        if (height != 1 && height != 2)
            return 0x80070057;
    }

    DXGI_FORMAT format = result.format;
    size_t dbpp = DirectX_BitsPerPixel(format);
    if (!dbpp)
        return 0x80004005;

    if (dbpp < 8)
        return 0x80070032;

    dbpp = (dbpp + 7) / 8;

    uint8_t* pDest = result.pixels;
    if (!pDest)
        return 0x80004003;

    DXGI_FORMAT cformat;
    switch (cImage.format) {
    case DXGI_FORMAT_BC1_TYPELESS:  cformat = DXGI_FORMAT_BC1_UNORM; break;
    case DXGI_FORMAT_BC2_TYPELESS:  cformat = DXGI_FORMAT_BC2_UNORM; break;
    case DXGI_FORMAT_BC3_TYPELESS:  cformat = DXGI_FORMAT_BC3_UNORM; break;
    case DXGI_FORMAT_BC4_TYPELESS:  cformat = DXGI_FORMAT_BC4_UNORM; break;
    case DXGI_FORMAT_BC5_TYPELESS:  cformat = DXGI_FORMAT_BC5_UNORM; break;
    case DXGI_FORMAT_BC6H_TYPELESS: cformat = DXGI_FORMAT_BC6H_UF16; break;
    case DXGI_FORMAT_BC7_TYPELESS:  cformat = DXGI_FORMAT_BC7_UNORM; break;
    default:                        cformat = cImage.format;         break;
    }

    BC_DECODE pfDecode;
    size_t sbpp;
    switch (cformat) {
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC1_address; sbpp = 8;  break;
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC2; sbpp = 16; break;
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC3; sbpp = 16; break;
    case DXGI_FORMAT_BC4_UNORM:         pfDecode = DirectX_D3DXDecodeBC4U; sbpp = 8;  break;
    case DXGI_FORMAT_BC4_SNORM:         pfDecode = DirectX_D3DXDecodeBC4S; sbpp = 8;  break;
    case DXGI_FORMAT_BC5_UNORM:         pfDecode = DirectX_D3DXDecodeBC5U; sbpp = 16; break;
    case DXGI_FORMAT_BC5_SNORM:         pfDecode = DirectX_D3DXDecodeBC5S; sbpp = 16; break;
    case DXGI_FORMAT_BC6H_UF16:         pfDecode = DirectX_D3DXDecodeBC6HU; sbpp = 16; break;
    case DXGI_FORMAT_BC6H_SF16:         pfDecode = DirectX_D3DXDecodeBC6HS; sbpp = 16; break;
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:    pfDecode = DirectX_D3DXDecodeBC7; sbpp = 16; break;
    default:
        return 0x80070032;
    }

    XMVECTOR temp[16];
    const uint8_t* pSrc = cImage.pixels;
    const size_t rowPitch = result.rowPitch;
    for (size_t h = 0; h < cImage.height; h += 4) {
        const uint8_t* sptr = pSrc;
        uint8_t* dptr = pDest;
        for (size_t count = 0; count < cImage.rowPitch; count += sbpp) {
            pfDecode(temp, sptr);
            DirectX_ConvertScanline(temp, 16, format, cformat, 0);

            if (!DirectX_StoreScanline(dptr, rowPitch, format, &temp[0], 4))
                return 0x80004005;

            if (result.height > 1) {
                if (!DirectX_StoreScanline(dptr + rowPitch, rowPitch, format, &temp[4], 4))
                    return 0x80004005;

                if (result.height > 2) {
                    if (!DirectX_StoreScanline(dptr + rowPitch * 2, rowPitch, format, &temp[8], 4))
                        return 0x80004005;

                    if (!DirectX_StoreScanline(dptr + rowPitch * 3, rowPitch, format, &temp[12], 4))
                        return 0x80004005;
                }
            }

            sptr += sbpp;
            dptr += dbpp * 4;
        }

        pSrc += cImage.rowPitch;
        pDest += rowPitch * 4;
    }

    return 0;
}
}   // namespace ns_DirectX_DecompressBC
