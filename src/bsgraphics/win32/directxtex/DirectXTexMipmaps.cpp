// Functions of bsgraphics/win32/directxtex/DirectXTexMipmaps in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <dxgiformat.h>
#include <wincodec.h>
#include <algorithm>
#include <xmmintrin.h>
#include <memory>
#include "MemoryManager.h"
#include <vector>
#include <stdexcept>

// @f4 0x141d51410  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:843
namespace ns_DirectX_GenerateMipMaps_bool {
// src: PC_PDB_2019 0x141d51410
// src: DirectXTex apr2013 DirectXTexMipmaps.cpp, GenerateMipMaps (MIT licence, Copyright (c) Microsoft Corporation)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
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

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;

namespace DirectX
{

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width, height, depth, arraySize, mipLevels;
    uint32_t miscFlags, miscFlags2;
    DXGI_FORMAT format;
    int dimension;
};

class ScratchImage
{
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }

    long Initialize1D(DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels);
    long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;

    const TexMetadata& GetMetadata() const { return _metadata; }
    const Image* GetImages() const { return _image; }
    size_t GetImageCount() const { return _nimages; }

private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
long _ConvertToR32G32B32A32(const Image& srcImage, ScratchImage& image);
long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata, DXGI_FORMAT outFormat, ScratchImage& result);

long _GenerateMipMapsUsingWIC(const Image& baseImage, unsigned long filter, size_t levels, const GUID& pfGUID, ScratchImage& mipChain, size_t item);

inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return true;

    default:
        return false;
    }
}

inline size_t _CountMips(size_t width, size_t height)
{
    size_t mipLevels = 1;

    while (height > 1 || width > 1)
    {
        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        ++mipLevels;
    }

    return mipLevels;
}

inline bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels)
{
    if (mipLevels > 1)
    {
        size_t maxMips = _CountMips(width, height);
        if (mipLevels > maxMips)
            return false;
    }
    else if (mipLevels == 0)
    {
        mipLevels = _CountMips(width, height);
    }
    else
    {
        mipLevels = 1;
    }
    return true;
}

long GenerateMipMaps(const Image& baseImage, unsigned long filter, size_t levels, ScratchImage& mipChain, bool allow1D)
{
    if (!IsValid(baseImage.format))
        return 0x80070057;

    if (!baseImage.pixels)
        return 0x80004003;

    if (!_CalculateMipLevels(baseImage.width, baseImage.height, levels))
        return 0x80070057;

    if (IsCompressed(baseImage.format))
    {
        return 0x80070032;
    }

    switch (filter & 0xF00000)
    {
    case 0:
    case 0x100000:
    case 0x200000:
    case 0x300000:
    case 0x400000:
        {
            GUID pfGUID;
            if (_DXGIToWIC(baseImage.format, pfGUID))
            {
                long hr = (baseImage.height > 1 || !allow1D)
                    ? mipChain.Initialize2D(baseImage.format, baseImage.width, baseImage.height, 1, levels)
                    : mipChain.Initialize1D(baseImage.format, baseImage.width, 1, levels);
                if (hr < 0)
                    return hr;

                return _GenerateMipMapsUsingWIC(baseImage, filter, levels, pfGUID, mipChain, 0);
            }
            else
            {
                ScratchImage temp;
                long hr = _ConvertToR32G32B32A32(baseImage, temp);
                if (hr < 0)
                    return hr;

                const Image* timg = temp.GetImage(0, 0, 0);
                if (!timg)
                    return 0x80004003;

                ScratchImage tMipChain;
                hr = _GenerateMipMapsUsingWIC(*timg, filter, levels, GUID_WICPixelFormat128bppRGBAFloat_2, tMipChain, 0);
                if (hr < 0)
                    return hr;

                temp.Release();

                return _ConvertFromR32G32B32A32(tMipChain.GetImages(), tMipChain.GetImageCount(), tMipChain.GetMetadata(), baseImage.format, mipChain);
            }
        }
        break;

    default:
        return 0x80070032;
    }
}

}
}   // namespace ns_DirectX_GenerateMipMaps_bool

// @f4 0x141d516b0  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:911
namespace ns_DirectX_GenerateMipMaps_TexMetadata {
// src: PC_PDB_2019 0x141d516b0 DirectX::GenerateMipMaps (BSGraphics/Win32/DirectXTex/DirectXTexMipmaps.cpp)
// src: DirectXTex dec2012 DirectXTexMipmaps.cpp, GenerateMipMaps(srcImages, nimages, metadata, ...)
//      (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2
};

struct _GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
};
typedef _GUID GUID;

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;   // GUID_WICPixelFormat128bppRGBAFloat

namespace DirectX
{

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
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

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;

    size_t ComputeIndex(size_t mip, size_t item, size_t slice) const;
};

class ScratchImage
{
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }

    long Initialize(const TexMetadata& mdata);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;

    const TexMetadata& GetMetadata() const { return _metadata; }
    const Image* GetImages() const { return _image; }
    size_t GetImageCount() const { return _nimages; }

private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
long _ConvertToR32G32B32A32(const Image& srcImage, ScratchImage& image);
long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                              DXGI_FORMAT outFormat, ScratchImage& result);
long _GenerateMipMapsUsingWIC(const Image& baseImage, unsigned long filter, size_t levels,
                              const GUID& targetGUID, ScratchImage& mipChain, size_t item);

inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78:
    case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;

    default:
        return false;
    }
}

const unsigned long TEX_FILTER_MASK = 0xF00000;

long GenerateMipMaps(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                     unsigned long filter, size_t levels, ScratchImage& mipChain)
{
    DXGI_FORMAT format;
    if (!srcImages || !nimages || !IsValid(format = metadata.format))
        return static_cast<long>(0x80070057);

    if (metadata.dimension == TEX_DIMENSION_TEXTURE3D || IsCompressed(format))
        return static_cast<long>(0x80070032);

    if (!_CalculateMipLevels(metadata.width, metadata.height, levels))
        return static_cast<long>(0x80070057);

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case 0x100000:
    case 0x200000:
    case 0x300000:
    case 0x400000:
        {
            GUID pfGUID;
            if (_DXGIToWIC(format, pfGUID))
            {
                const size_t nlevels = levels;
                TexMetadata mdata2 = metadata;
                mdata2.mipLevels = nlevels;
                hr = mipChain.Initialize(mdata2);
                if (hr < 0)
                    return hr;

                for (size_t item = 0; item < metadata.arraySize; ++item)
                {
                    size_t index = metadata.ComputeIndex(0, item, 0);
                    if (index >= nimages)
                    {
                        mipChain.Release();
                        return static_cast<long>(0x80004005);
                    }

                    const Image& baseImage = srcImages[index];

                    hr = _GenerateMipMapsUsingWIC(baseImage, filter, nlevels, pfGUID, mipChain, item);
                    if (hr < 0)
                    {
                        mipChain.Release();
                        return hr;
                    }
                }

                return 0;
            }
            else
            {
                TexMetadata mdata2 = metadata;
                mdata2.mipLevels = levels;
                mdata2.format = DXGI_FORMAT_R32G32B32A32_FLOAT;
                ScratchImage tMipChain;
                hr = tMipChain.Initialize(mdata2);
                if (hr < 0)
                    return hr;

                for (size_t item = 0; item < metadata.arraySize; ++item)
                {
                    size_t index = metadata.ComputeIndex(0, item, 0);
                    if (index >= nimages)
                        return static_cast<long>(0x80004005);

                    const Image& baseImage = srcImages[index];

                    ScratchImage temp;
                    hr = _ConvertToR32G32B32A32(baseImage, temp);
                    if (hr < 0)
                        return hr;

                    const Image* timg = temp.GetImage(0, 0, 0);
                    if (!timg)
                        return static_cast<long>(0x80004003);

                    hr = _GenerateMipMapsUsingWIC(*timg, filter, levels, GUID_WICPixelFormat128bppRGBAFloat_2, tMipChain, item);
                    if (hr < 0)
                        return hr;
                }

                return _ConvertFromR32G32B32A32(tMipChain.GetImages(), tMipChain.GetImageCount(),
                                                tMipChain.GetMetadata(), metadata.format, mipChain);
            }
        }
        break;

    default:
        return static_cast<long>(0x80070032);
    }
}

}
}   // namespace ns_DirectX_GenerateMipMaps_TexMetadata

// @f4 0x141d519e0  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:1012
#pragma push_macro("E_FAIL")
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("E_NOTIMPL")
#pragma push_macro("E_POINTER")
#pragma push_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
namespace ns_DirectX_GenerateMipMaps3D_DirectXTexMipmaps {
// src: PC_PDB_2019 0x141d519e0, DirectXTex (DirectXTexMipmaps.cpp), DirectX::GenerateMipMaps3D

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
    DXGI_FORMAT_BC7_UNORM_SRGB = 99,
    DXGI_FORMAT_FORCE_UINT = 0xffffffff
};

#define E_FAIL ((long)0x80004005L)
#define E_NOTIMPL ((long)0x80004001L)
#define E_POINTER ((long)0x80004003L)
#define E_INVALIDARG ((long)0x80070057L)
#define HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED ((long)0x80070032L)

namespace DirectX
{
    struct Image
    {
        unsigned __int64 width;
        unsigned __int64 height;
        DXGI_FORMAT format;
        unsigned __int64 rowPitch;
        unsigned __int64 slicePitch;
        unsigned char* pixels;
    };

    class ScratchImage
    {
    public:
        void Release();
    };

    enum TEX_FILTER_FLAGS
    {
        TEX_FILTER_POINT = 0x100000,
        TEX_FILTER_LINEAR = 0x200000,
        TEX_FILTER_CUBIC = 0x300000,
        TEX_FILTER_FANT = 0x400000,
        TEX_FILTER_MASK = 0xF00000,
    };

    inline bool IsCompressed(DXGI_FORMAT fmt)
    {
        switch (fmt)
        {
        case DXGI_FORMAT_BC1_TYPELESS:
        case DXGI_FORMAT_BC1_UNORM:
        case DXGI_FORMAT_BC1_UNORM_SRGB:
        case DXGI_FORMAT_BC2_TYPELESS:
        case DXGI_FORMAT_BC2_UNORM:
        case DXGI_FORMAT_BC2_UNORM_SRGB:
        case DXGI_FORMAT_BC3_TYPELESS:
        case DXGI_FORMAT_BC3_UNORM:
        case DXGI_FORMAT_BC3_UNORM_SRGB:
        case DXGI_FORMAT_BC4_TYPELESS:
        case DXGI_FORMAT_BC4_UNORM:
        case DXGI_FORMAT_BC4_SNORM:
        case DXGI_FORMAT_BC5_TYPELESS:
        case DXGI_FORMAT_BC5_UNORM:
        case DXGI_FORMAT_BC5_SNORM:
        case DXGI_FORMAT_BC6H_TYPELESS:
        case DXGI_FORMAT_BC6H_UF16:
        case DXGI_FORMAT_BC6H_SF16:
        case DXGI_FORMAT_BC7_TYPELESS:
        case DXGI_FORMAT_BC7_UNORM:
        case DXGI_FORMAT_BC7_UNORM_SRGB:
            return true;
        default:
            return false;
        }
    }

    inline bool ispow2(unsigned __int64 x)
    {
        return ((x != 0) && !(x & (x - 1)));
    }

    bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels);

    long GenerateMipMaps3D(const Image* baseImages, unsigned __int64 depth, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain);
}

// _Setup3DMips only writes through the mip chain it is given (its body is visible in the original unit).
// src: PC_PDB_2019 (DirectX::_Setup3DMips, _Generate3DMipsPointFilter, _Generate3DMipsBoxFilter; static in their unit)
__declspec(noalias) long DirectX_Setup3DMips(const DirectX::Image* baseImages, unsigned __int64 depth, unsigned __int64 levels, DirectX::ScratchImage& mipChain);
long DirectX_Generate3DMipsPointFilter(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);
long DirectX_Generate3DMipsBoxFilter(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);

long DirectX::GenerateMipMaps3D(const Image* baseImages, unsigned __int64 depth, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain)
{
    if (!baseImages || !depth)
        return E_INVALIDARG;

    DXGI_FORMAT format = baseImages[0].format;
    unsigned __int64 width = baseImages[0].width;
    unsigned __int64 height = baseImages[0].height;

    if (!ispow2(width) || !ispow2(height) || !ispow2(depth))
        return E_INVALIDARG;

    if (!_CalculateMipLevels3D(width, height, depth, levels))
        return E_INVALIDARG;

    for (unsigned __int64 slice = 0; slice < depth; ++slice)
    {
        if (!baseImages[slice].pixels)
            return E_POINTER;

        if (baseImages[slice].format != format || baseImages[slice].width != width || baseImages[slice].height != height)
        {
            // All base images must be the same format, width, and height
            return E_FAIL;
        }
    }

    if (IsCompressed(format))
    {
        // We don't support generating mipmaps from compressed images, as those should be generated before compression
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;
    }

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case TEX_FILTER_FANT:
        hr = DirectX_Setup3DMips(baseImages, depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = DirectX_Generate3DMipsBoxFilter(depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_POINT:
        hr = DirectX_Setup3DMips(baseImages, depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = DirectX_Generate3DMipsPointFilter(depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_LINEAR:
        // Need to implement a 3D bi-linear filter (2x2x2)
        return E_NOTIMPL;

    case TEX_FILTER_CUBIC:
        // Need to implement a 3D bi-cubic filter (3x3x3)
        return E_NOTIMPL;

    default:
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;
    }
}
}   // namespace ns_DirectX_GenerateMipMaps3D_DirectXTexMipmaps
#pragma pop_macro("E_FAIL")
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("E_NOTIMPL")
#pragma pop_macro("E_POINTER")
#pragma pop_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")

// @f4 0x141d51ed0  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:55
bool DirectX_CalculateMipLevels(uint64_t width, uint64_t height, uint64_t* out)
{
    uint64_t n = *out;
    uint64_t count = 1;
    if (n > 1) {
        while (height > 1 || width > 1) {
            if (height > 1)
                height >>= 1;
            if (width > 1)
                width >>= 1;
            ++count;
        }
        if (n > count)
            return false;
    } else {
        if (n == 0) {
            while (height > 1 || width > 1) {
                if (height > 1)
                    height >>= 1;
                if (width > 1)
                    width >>= 1;
                ++count;
            }
        }
        *out = count;
    }
    return true;
}

// @f4 0x141d51f40  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:74
// src: DirectXTex (MIT License, Microsoft Corporation), _CountMips3D in
// DirectXTexMipmaps.cpp: number of mip levels down to 1x1x1.

size_t DirectX_CountMips3D(size_t width, size_t height, size_t depth)
{
    size_t mipLevels = 1;

    while (height > 1 || width > 1 || depth > 1)
    {
        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        if (depth > 1)
            depth >>= 1;

        ++mipLevels;
    }

    return mipLevels;
}

// @f4 0x141d51f80  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:95
namespace ns_DirectX_CalculateMipLevels3D {
namespace DirectX
{
    static unsigned __int64 DirectX_CountMips3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth)
    {
        if (width <= 1 && height <= 1 && depth <= 1)
            return 1;
        return 1 + DirectX_CountMips3D(width > 1 ? width >> 1 : width, height > 1 ? height >> 1 : height, depth > 1 ? depth >> 1 : depth);
    }

    static inline bool _IsPowerOf2(unsigned __int64 value)
    {
        return value != 0 && (value & (value - 1)) == 0;
    }

    // src: PC_PDB_2019 0x141d51f80
    bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels)
    {
        unsigned __int64 requested = mipLevels;
        if (requested > 1)
        {
            if (!_IsPowerOf2(width) || !_IsPowerOf2(height) || !_IsPowerOf2(depth))
                return false;
            if (requested > DirectX_CountMips3D(width, height, depth))
                return false;
        }
        else
        {
            if (requested == 0 && _IsPowerOf2(width) && _IsPowerOf2(height) && _IsPowerOf2(depth))
            {
                mipLevels = DirectX_CountMips3D(width, height, depth);
                return true;
            }
            mipLevels = 1;
        }
        return true;
    }
}
}   // namespace ns_DirectX_CalculateMipLevels3D

// @f4 0x141d52020  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:119
namespace ns_DirectX_EnsureWicBitmapPixelFormat {
// src: Windows SDK (GUID)
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: Windows SDK (IUnknown, reduced)
struct IUnknown
{
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: Windows SDK (IWICBitmapSource)
struct IWICBitmapSource : public IUnknown
{
    virtual long __stdcall GetSize(unsigned int* puiWidth, unsigned int* puiHeight) = 0;
    virtual long __stdcall GetPixelFormat(_GUID* pPixelFormat) = 0;
};

// src: Windows SDK (IWICBitmap, reduced)
struct IWICBitmap : public IWICBitmapSource
{
};

// src: Windows SDK (IWICFormatConverter)
struct IWICFormatConverter : public IWICBitmapSource
{
    virtual long __stdcall GetResolution(double* pDpiX, double* pDpiY) = 0;
    virtual long __stdcall CopyPalette(void* pIPalette) = 0;
    virtual long __stdcall CopyPixels(const void* prc, unsigned int cbStride, unsigned int cbBufferSize, unsigned char* pbBuffer) = 0;
    virtual long __stdcall Initialize(IWICBitmapSource* pISource, const _GUID& dstFormat, int dither, void* pIPalette,
                                      double alphaThresholdPercent, int paletteTranslate) = 0;
};

// src: Windows SDK (IWICImagingFactory, up to CreateBitmapFromSource)
struct IWICImagingFactory : public IUnknown
{
    virtual long __stdcall CreateDecoderFromFilename() = 0;
    virtual long __stdcall CreateDecoderFromStream() = 0;
    virtual long __stdcall CreateDecoderFromFileHandle() = 0;
    virtual long __stdcall CreateComponentInfo() = 0;
    virtual long __stdcall CreateDecoder() = 0;
    virtual long __stdcall CreateEncoder() = 0;
    virtual long __stdcall CreatePalette() = 0;
    virtual long __stdcall CreateFormatConverter(IWICFormatConverter** ppIFormatConverter) = 0;
    virtual long __stdcall CreateBitmapScaler() = 0;
    virtual long __stdcall CreateBitmapClipper() = 0;
    virtual long __stdcall CreateBitmapFlipRotator() = 0;
    virtual long __stdcall CreateStream() = 0;
    virtual long __stdcall CreateColorContext() = 0;
    virtual long __stdcall CreateColorTransformer() = 0;
    virtual long __stdcall CreateBitmap() = 0;
    virtual long __stdcall CreateBitmapFromSource(IWICBitmapSource* pIBitmapSource, int option, IWICBitmap** ppIBitmap) = 0;
};

enum WICBitmapDitherType
{
    WICBitmapDitherTypeNone = 0,
    WICBitmapDitherTypeOrdered4x4 = 1,
    WICBitmapDitherTypeErrorDiffusion = 8
};

enum
{
    WICBitmapCacheOnDemand = 1,
    WICBitmapPaletteTypeCustom = 0
};

namespace DirectX
{
    enum TEX_FILTER_FLAGS
    {
        TEX_FILTER_DITHER = 0x10000,
        TEX_FILTER_DITHER_DIFFUSION = 0x20000,
        TEX_FILTER_DITHER_MASK = 0xF0000
    };

    // src: DirectXTex (ScopedObject, COM smart pointer)
    template<class T> class ScopedObject
    {
    public:
        explicit ScopedObject(T* p = 0) : _pointer(p) {}
        ~ScopedObject()
        {
            if (_pointer)
            {
                _pointer->Release();
                _pointer = 0;
            }
        }
        T* operator->() const { return _pointer; }
        T** operator&() { return &_pointer; }
        T* Get() const { return _pointer; }
    private:
        T* _pointer;
    };

    // src: DirectXTex
    inline WICBitmapDitherType _GetWICDither(unsigned long flags)
    {
        switch (flags & TEX_FILTER_DITHER_MASK)
        {
        case TEX_FILTER_DITHER:
            return WICBitmapDitherTypeOrdered4x4;
        case TEX_FILTER_DITHER_DIFFUSION:
            return WICBitmapDitherTypeErrorDiffusion;
        default:
            return WICBitmapDitherTypeNone;
        }
    }

    // src: PC_PDB_2019 0x141d52020
    long _EnsureWicBitmapPixelFormat(IWICImagingFactory* pWIC, IWICBitmap* src, unsigned long filter,
                                     const _GUID& desiredPixelFormat, IWICBitmap** dest)
    {
        if (!pWIC || !src || !dest)
            return (long)0x80004003L;

        *dest = 0;

        _GUID actualPixelFormat;
        long hr = src->GetPixelFormat(&actualPixelFormat);

        if (hr >= 0)
        {
            if (memcmp(&actualPixelFormat, &desiredPixelFormat, sizeof(_GUID)) == 0)
            {
                src->AddRef();
                *dest = src;
            }
            else
            {
                ScopedObject<IWICFormatConverter> converter;
                hr = pWIC->CreateFormatConverter(&converter);
                if (hr >= 0)
                {
                    hr = converter->Initialize(src, desiredPixelFormat, _GetWICDither(filter), 0, 0, WICBitmapPaletteTypeCustom);
                }

                if (hr >= 0)
                {
                    hr = pWIC->CreateBitmapFromSource(converter.Get(), WICBitmapCacheOnDemand, dest);
                }
            }
        }

        return hr;
    }
}
}   // namespace ns_DirectX_EnsureWicBitmapPixelFormat

// @f4 0x141d52180  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:156
namespace ns_DirectX_ResizeSeparateColorAndAlpha {
// src: PC_PDB_2019 0x141d52180
// src: DirectXTex apr2014 DirectXTexMipmaps.cpp, _ResizeSeparateColorAndAlpha; DirectXTexP.h _GetWICInterp (MIT licence, Copyright (c) Microsoft Corporation)

struct __declspec(align(8)) _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IWICBitmapSource
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
    virtual long GetPixelFormat(GUID* fmt) = 0;
    virtual long GetResolution(double* x, double* y) = 0;
    virtual long CopyPalette(void* palette) = 0;
    virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};

struct IWICBitmapLock
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
    virtual long GetStride(unsigned int* stride) = 0;
    virtual long GetDataPointer(unsigned int* size, uint8_t** data) = 0;
};

struct IWICBitmap : public IWICBitmapSource
{
    virtual long Lock(const void* rect, unsigned long flags, IWICBitmapLock** lock) = 0;
};

struct IWICBitmapScaler : public IWICBitmapSource
{
    virtual long Initialize(IWICBitmapSource* source, unsigned int width, unsigned int height, int mode) = 0;
};

struct IWICComponentInfo
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct IWICPixelFormatInfo
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetComponentType() = 0;
    virtual long GetCLSID() = 0;
    virtual long GetSigningStatus() = 0;
    virtual long GetAuthor() = 0;
    virtual long GetVendorGUID() = 0;
    virtual long GetVersion() = 0;
    virtual long GetSpecVersion() = 0;
    virtual long GetFriendlyName() = 0;
    virtual long GetFormatGUID() = 0;
    virtual long GetColorContext() = 0;
    virtual long GetBitsPerPixel(unsigned int* puiBitsPerPixel) = 0;
};

struct IWICImagingFactory
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long CreateDecoderFromFilename() = 0;
    virtual long CreateDecoderFromStream() = 0;
    virtual long CreateDecoderFromFileHandle() = 0;
    virtual long CreateComponentInfo(const GUID& clsid, IWICComponentInfo** ppIInfo) = 0;
    virtual long CreateDecoder() = 0;
    virtual long CreateEncoder() = 0;
    virtual long CreatePalette() = 0;
    virtual long CreateFormatConverter() = 0;
    virtual long CreateBitmapScaler(IWICBitmapScaler** scaler) = 0;
    virtual long CreateBitmapClipper() = 0;
    virtual long CreateBitmapFlipRotator() = 0;
    virtual long CreateStream() = 0;
    virtual long CreateColorContext() = 0;
    virtual long CreateColorTransformer() = 0;
    virtual long CreateBitmap() = 0;
    virtual long CreateBitmapFromSource(IWICBitmapSource* source, int option, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormatDontCare;   // GUID_WICPixelFormatUndefined
extern const GUID GUID_WICPixelFormat24bppBGR_2;   // GUID_WICPixelFormat24bppBGR
extern const GUID GUID_WICPixelFormat32bppBGRA_2;   // GUID_WICPixelFormat32bppBGRA
extern const GUID GUID_WICPixelFormat128bppRGBFloat_2;   // GUID_WICPixelFormat128bppRGBFloat
extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;   // GUID_WICPixelFormat128bppRGBAFloat
extern const GUID GUID_e8eda601_3d48_431a_ab44_69059be88bbe;   // IID_IWICPixelFormatInfo

template <class T>
class ComPtr
{
public:
    ComPtr() : ptr_(0) {}
    ~ComPtr()
    {
        if (ptr_)
        {
            ptr_->Release();
            ptr_ = 0;
        }
    }
    T* Get() const { return ptr_; }
    T** GetAddressOf() { return &ptr_; }
    T* operator->() const { return ptr_; }

    template <class U>
    long As(U** p) const
    {
        return ptr_->QueryInterface(GUID_e8eda601_3d48_431a_ab44_69059be88bbe, reinterpret_cast<void**>(p));
    }

private:
    T* ptr_;
};

namespace DirectX
{

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

}

enum
{
    TEX_FILTER_POINT = 0x100000,
    TEX_FILTER_LINEAR = 0x200000,
    TEX_FILTER_CUBIC = 0x300000,
    TEX_FILTER_MASK = 0xF00000
};

inline int GetWICInterp(unsigned long flags)
{
    switch (flags & TEX_FILTER_MASK)
    {
    case TEX_FILTER_POINT:
        return 0;

    case TEX_FILTER_LINEAR:
        return 1;

    case TEX_FILTER_CUBIC:
        return 2;

    default:
        return 3;
    }
}

long DirectX_EnsureWicBitmapPixelFormat(IWICImagingFactory* pWIC, IWICBitmap* src, unsigned long filter, const GUID& desiredPixelFormat, IWICBitmap** dest);   // _EnsureWicBitmapPixelFormat

namespace DirectX
{

long _ResizeSeparateColorAndAlpha(IWICImagingFactory* pWIC, IWICBitmap* original, size_t newWidth, size_t newHeight, unsigned long filter, const Image* img)
{
    if (!pWIC || !original || !img)
        return static_cast<long>(0x80004003);

    const int interpolationMode = GetWICInterp(filter);

    GUID desiredPixelFormat = GUID_WICPixelFormatDontCare;
    long hr = original->GetPixelFormat(&desiredPixelFormat);

    size_t colorBytesInPixel = 0;
    size_t colorBytesPerPixel = 0;
    size_t colorWithAlphaBytesPerPixel = 0;
    GUID colorPixelFormat = GUID_WICPixelFormatDontCare;
    GUID colorWithAlphaPixelFormat = GUID_WICPixelFormatDontCare;

    if (hr >= 0)
    {
        ComPtr<IWICComponentInfo> componentInfo;
        hr = pWIC->CreateComponentInfo(desiredPixelFormat, componentInfo.GetAddressOf());

        ComPtr<IWICPixelFormatInfo> pixelFormatInfo;
        if (hr >= 0)
        {
            hr = componentInfo.As(pixelFormatInfo.GetAddressOf());
        }

        unsigned int bitsPerPixel = 0;
        if (hr >= 0)
        {
            hr = pixelFormatInfo->GetBitsPerPixel(&bitsPerPixel);
        }

        if (hr >= 0)
        {
            if (bitsPerPixel <= 32)
            {
                colorBytesInPixel = colorBytesPerPixel = 3;
                colorPixelFormat = GUID_WICPixelFormat24bppBGR_2;

                colorWithAlphaBytesPerPixel = 4;
                colorWithAlphaPixelFormat = GUID_WICPixelFormat32bppBGRA_2;
            }
            else
            {
                {
                    colorBytesInPixel = 12;
                    colorBytesPerPixel = 16;
                    colorPixelFormat = GUID_WICPixelFormat128bppRGBFloat_2;
                }

                colorWithAlphaBytesPerPixel = 16;
                colorWithAlphaPixelFormat = GUID_WICPixelFormat128bppRGBAFloat_2;
            }
        }
    }

    ComPtr<IWICBitmap> resizedColor;
    if (hr >= 0)
    {
        ComPtr<IWICBitmapScaler> colorScaler;
        hr = pWIC->CreateBitmapScaler(colorScaler.GetAddressOf());
        if (hr >= 0)
        {
            ComPtr<IWICBitmap> converted;
            hr = DirectX_EnsureWicBitmapPixelFormat(pWIC, original, filter, colorPixelFormat, converted.GetAddressOf());
            if (hr >= 0)
            {
                hr = colorScaler->Initialize(converted.Get(), static_cast<unsigned int>(newWidth), static_cast<unsigned int>(newHeight), interpolationMode);
            }
        }

        if (hr >= 0)
        {
            ComPtr<IWICBitmap> resized;
            hr = pWIC->CreateBitmapFromSource(colorScaler.Get(), 1, resized.GetAddressOf());
            if (hr >= 0)
            {
                hr = DirectX_EnsureWicBitmapPixelFormat(pWIC, resized.Get(), filter, colorPixelFormat, resizedColor.GetAddressOf());
            }
        }
    }

    ComPtr<IWICBitmap> resizedColorWithAlpha;
    if (hr >= 0)
    {
        ComPtr<IWICBitmapScaler> colorWithAlphaScaler;
        hr = pWIC->CreateBitmapScaler(colorWithAlphaScaler.GetAddressOf());
        if (hr >= 0)
        {
            ComPtr<IWICBitmap> converted;
            hr = DirectX_EnsureWicBitmapPixelFormat(pWIC, original, filter, colorWithAlphaPixelFormat, converted.GetAddressOf());
            if (hr >= 0)
            {
                hr = colorWithAlphaScaler->Initialize(converted.Get(), static_cast<unsigned int>(newWidth), static_cast<unsigned int>(newHeight), interpolationMode);
            }
        }

        if (hr >= 0)
        {
            ComPtr<IWICBitmap> resized;
            hr = pWIC->CreateBitmapFromSource(colorWithAlphaScaler.Get(), 1, resized.GetAddressOf());
            if (hr >= 0)
            {
                hr = DirectX_EnsureWicBitmapPixelFormat(pWIC, resized.Get(), filter, colorWithAlphaPixelFormat, resizedColorWithAlpha.GetAddressOf());
            }
        }
    }

    if (hr >= 0)
    {
        ComPtr<IWICBitmapLock> colorLock;
        ComPtr<IWICBitmapLock> colorWithAlphaLock;
        hr = resizedColor->Lock(0, 1, colorLock.GetAddressOf());
        if (hr >= 0)
        {
            hr = resizedColorWithAlpha->Lock(0, 2, colorWithAlphaLock.GetAddressOf());
        }

        if (hr >= 0)
        {
            uint8_t* colorWithAlphaData = 0;
            unsigned int colorWithAlphaSizeInBytes = 0;
            unsigned int colorWithAlphaStride = 0;

            hr = colorWithAlphaLock->GetDataPointer(&colorWithAlphaSizeInBytes, &colorWithAlphaData);
            if (hr >= 0)
            {
                if (!colorWithAlphaData)
                {
                    hr = static_cast<long>(0x80004003);
                }
                else
                {
                    hr = colorWithAlphaLock->GetStride(&colorWithAlphaStride);
                }
            }

            uint8_t* colorData = 0;
            unsigned int colorSizeInBytes = 0;
            unsigned int colorStride = 0;
            if (hr >= 0)
            {
                hr = colorLock->GetDataPointer(&colorSizeInBytes, &colorData);
                if (hr >= 0)
                {
                    if (!colorData)
                    {
                        hr = static_cast<long>(0x80004003);
                    }
                    else
                    {
                        hr = colorLock->GetStride(&colorStride);
                    }
                }
            }

            for (size_t j = 0; hr >= 0 && j < newHeight; j++)
            {
                for (size_t i = 0; hr >= 0 && i < newWidth; i++)
                {
                    size_t colorWithAlphaIndex = (j * colorWithAlphaStride) + (i * colorWithAlphaBytesPerPixel);
                    size_t colorIndex = (j * colorStride) + (i * colorBytesPerPixel);

                    if (((colorWithAlphaIndex + colorBytesInPixel) > colorWithAlphaSizeInBytes)
                        || ((colorIndex + colorBytesPerPixel) > colorSizeInBytes))
                    {
                        hr = static_cast<long>(0x80070057);
                    }
                    else
                    {
                        memcpy_s(colorWithAlphaData + colorWithAlphaIndex, colorWithAlphaBytesPerPixel, colorData + colorIndex, colorBytesInPixel);
                    }
                }
            }
        }
    }

    if (hr >= 0)
    {
        ComPtr<IWICBitmap> wicBitmap;
        hr = DirectX_EnsureWicBitmapPixelFormat(pWIC, resizedColorWithAlpha.Get(), filter, desiredPixelFormat, wicBitmap.GetAddressOf());
        if (hr >= 0)
        {
            hr = wicBitmap->CopyPixels(0, static_cast<unsigned int>(img->rowPitch), static_cast<unsigned int>(img->slicePitch), img->pixels);
        }
    }

    return hr;
}

}
}   // namespace ns_DirectX_ResizeSeparateColorAndAlpha

// @f4 0x141d527b0  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:364
namespace ns_DirectX_GenerateMipMapsUsingWIC {
// src: PC_PDB_2019 0x141d527b0
// src: DirectXTex (MIT, Microsoft) DirectXTexMipmaps.cpp, 2012 release: _GenerateMipMapsUsingWIC

namespace DirectX {

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  int dimension;
};

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class ScratchImage {
public:
  HRESULT Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
  uint8_t* GetPixels() const { return _memory; }

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

template <class T>
class ScopedObject {
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() {
    if (_pointer) {
      _pointer->Release();
      _pointer = nullptr;
    }
  }
  T* operator->() { return _pointer; }
  T** operator&() { return &_pointer; }
  T* Get() const { return _pointer; }

private:
  ScopedObject(const ScopedObject&);
  ScopedObject& operator=(const ScopedObject&);
  T* _pointer;
};

enum TEX_FILTER_FLAGS { TEX_FILTER_SEPARATE_ALPHA = 0x100 };

extern const GUID GUID_a9db33a2_af5f_43c7_b679_74f5984b5aa4;
IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
inline WICBitmapDitherType _GetWICDither(DWORD flags) {
  switch (flags & 0xF0000) {
  case 0x10000:
    return WICBitmapDitherTypeOrdered4x4;
  case 0x20000:
    return WICBitmapDitherTypeErrorDiffusion;
  default:
    return WICBitmapDitherTypeNone;
  }
}

inline WICBitmapInterpolationMode _GetWICInterp(DWORD flags) {
  switch (flags & 0xF00000) {
  case 0x100000:
    return WICBitmapInterpolationModeNearestNeighbor;
  case 0x200000:
    return WICBitmapInterpolationModeLinear;
  case 0x300000:
    return WICBitmapInterpolationModeCubic;
  case 0x400000:
  default:
    return WICBitmapInterpolationModeFant;
  }
}
HRESULT _ResizeSeparateColorAndAlpha(IWICImagingFactory* pWIC, IWICBitmap* original, size_t newWidth, size_t newHeight, DWORD filter, const Image* img);

HRESULT _GenerateMipMapsUsingWIC( const Image& baseImage, DWORD filter, size_t levels,
                                         const WICPixelFormatGUID& pfGUID, const ScratchImage& mipChain, size_t item )
{

    if ( !baseImage.pixels || !mipChain.GetPixels() )
        return E_POINTER;

    IWICImagingFactory* pWIC = _GetWIC();
    if ( !pWIC )
        return E_NOINTERFACE;

    size_t width = baseImage.width;
    size_t height = baseImage.height;

    ScopedObject<IWICBitmap> source;
    HRESULT hr = pWIC->CreateBitmapFromMemory( static_cast<UINT>( width ), static_cast<UINT>( height ), pfGUID,
                                               static_cast<UINT>( baseImage.rowPitch ), static_cast<UINT>( baseImage.slicePitch ),
                                               baseImage.pixels, &source );
    if ( FAILED(hr) )
        return hr;

    // Copy base image to top miplevel
    const Image *img0 = mipChain.GetImage( 0, item, 0 );
    if ( !img0 )
        return E_POINTER;

    uint8_t* pDest = img0->pixels;
    if ( !pDest )
        return E_POINTER;

    const uint8_t *pSrc = baseImage.pixels;
    for( size_t h=0; h < height; ++h )
    {
        size_t msize = std::min<size_t>( img0->rowPitch, baseImage.rowPitch );
        memcpy_s( pDest, img0->rowPitch, pSrc, msize );
        pSrc += baseImage.rowPitch;
        pDest += img0->rowPitch;
    }

    ScopedObject<IWICComponentInfo> componentInfo;
    hr = pWIC->CreateComponentInfo( pfGUID, &componentInfo );
    if ( FAILED(hr) )
        return hr;

    ScopedObject<IWICPixelFormatInfo2> pixelFormatInfo;
    hr = componentInfo->QueryInterface( GUID_a9db33a2_af5f_43c7_b679_74f5984b5aa4, (void**)&pixelFormatInfo );
    if ( FAILED(hr) )
        return hr;

    BOOL supportsTransparency = FALSE;
    hr = pixelFormatInfo->SupportsTransparency( &supportsTransparency );
    if ( FAILED(hr) )
        return hr;

    // Resize base image to each target mip level
    for( size_t level = 1; level < levels; ++level )
    {
        const Image *img = mipChain.GetImage( level, item, 0 );
        if ( !img )
            return E_POINTER;

        if ( height > 1 )
            height >>= 1;

        if ( width > 1 )
            width >>= 1;

        if ( (filter & TEX_FILTER_SEPARATE_ALPHA) && supportsTransparency )
        {
            hr = _ResizeSeparateColorAndAlpha( pWIC, source.Get(), width, height, filter, img );
            if ( FAILED(hr) )
                return hr;
        }
        else
        {
            ScopedObject<IWICBitmapScaler> scaler;
            hr = pWIC->CreateBitmapScaler( &scaler );
            if ( FAILED(hr) )
                return hr;

            hr = scaler->Initialize( source.Get(), static_cast<UINT>( width ), static_cast<UINT>( height ), _GetWICInterp( filter ) );
            if ( FAILED(hr) )
                return hr;

            WICPixelFormatGUID pfScaler;
            hr = scaler->GetPixelFormat( &pfScaler );
            if ( FAILED(hr) )
                return hr;

            if ( memcmp( &pfScaler, &pfGUID, sizeof(WICPixelFormatGUID) ) == 0 )
            {
                hr = scaler->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
            else
            {
                // The WIC bitmap scaler is free to return a different pixel format than the source image, so here we
                // convert it back
                ScopedObject<IWICFormatConverter> FC;
                hr = pWIC->CreateFormatConverter( &FC );
                if ( FAILED(hr) )
                    return hr;

                hr = FC->Initialize( scaler.Get(), pfGUID, _GetWICDither( filter ), 0, 0, WICBitmapPaletteTypeCustom );
                if ( FAILED(hr) )
                    return hr;

                hr = FC->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
        }
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_GenerateMipMapsUsingWIC

// @f4 0x141d52d40  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:538
namespace ns_DirectX_Generate3DMipsPointFilter {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
namespace DirectX {
struct Image {
  size_t width, height;
  int format;
  size_t rowPitch, slicePitch;
  unsigned char *pixels;
};
struct ScratchImage {
  size_t _nimages, _size, width, height;
  char formatState[40];
  Image *_image;
  const Image *GetImage(size_t, size_t, size_t) const;
};
extern bool _LoadScanline(__m128 *, size_t, const void *, size_t, int);
extern bool _StoreScanline(void *, size_t, int, const __m128 *, size_t);
struct ScanlineDeleter {
  void operator()(__m128 *ptr) const {
    if (ptr) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), ptr,
                    true);
    }
  }
};
// src: PC_PDB_2019 0x141d52d40
long _Generate3DMipsPointFilter(size_t depth, size_t levels,
                                const ScratchImage &mipChain) {
  if (!depth || !mipChain._image)
    return 0x80070057L;
  size_t width = mipChain.width, height = mipChain.height;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  std::unique_ptr<__m128, ScanlineDeleter> scanline(static_cast<__m128 *>(
      MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                    width * 2 * sizeof(__m128), 16, true)));
  if (!scanline)
    return 0x8007000eL;
  __m128 *target = scanline.get();
  __m128 *source = target + width;
  for (size_t level = 1; level < levels; ++level) {
    if (depth > 1) {
      for (size_t slice = 0; slice < depth; slice += 2) {
        const Image *src = mipChain.GetImage(level - 1, 0, slice);
        const Image *dst = mipChain.GetImage(level, 0, slice / 2);
        if (!src || !dst)
          return 0x80004003L;
        const unsigned char *in = src->pixels;
        unsigned char *out = dst->pixels;
        size_t pitch = src->rowPitch;
        size_t nheight = height >> 1;
        for (size_t y = 0; y < nheight; ++y) {
          if (!_LoadScanline(source, width, in, pitch, src->format))
            return 0x80004005L;
          in += pitch * 2;
          size_t nwidth = width >> 1;
          for (size_t x = 0; x < nwidth; ++x)
            target[x] = source[x * 2];
          if (!_StoreScanline(out, dst->rowPitch, dst->format, target, nwidth))
            return 0x80004005L;
          out += dst->rowPitch;
        }
      }
    } else {
      const Image *src = mipChain.GetImage(level - 1, 0, 0);
      const Image *dst = mipChain.GetImage(level, 0, 0);
      if (!src || !dst)
        return 0x80004003L;
      const unsigned char *in = src->pixels;
      unsigned char *out = dst->pixels;
      size_t pitch = src->rowPitch;
      size_t nheight = height >> 1;
      for (size_t y = 0; y < nheight; ++y) {
        if (!_LoadScanline(source, width, in, pitch, src->format))
          return 0x80004005L;
        in += pitch * 2;
        size_t nwidth = width >> 1;
        for (size_t x = 0; x < nwidth; ++x)
          target[x] = source[x * 2];
        if (!_StoreScanline(out, dst->rowPitch, dst->format, target, nwidth))
          return 0x80004005L;
        out += dst->rowPitch;
      }
    }
    if (height > 1)
      height /= 2;
    if (width > 1)
      width /= 2;
    if (depth > 1)
      depth /= 2;
  }
  return 0;
}
} // namespace DirectX
}   // namespace ns_DirectX_Generate3DMipsPointFilter

// @f4 0x141d53100  bsgraphics/win32/directxtex/DirectXTexMipmaps.cpp:651
namespace ns_DirectX_Generate3DMipsBoxFilter {
// src: PC_PDB_2019 0x141d53100 DirectX::_Generate3DMipsBoxFilter (BSGraphics/Win32/DirectXTex/DirectXTexMipmaps.cpp)
// src: DirectXTex jan2013 DirectXTexMipmaps.cpp, _Generate3DMipsBoxFilter (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

extern const __m128 s_boxScale;
extern const __m128 s_boxScale3D;

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

namespace DirectX
{

typedef __m128 XMVECTOR;

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    int dimension;
};

class ScratchImage
{
public:
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
    const Image* GetImages() const { return _image; }
    const TexMetadata& GetMetadata() const { return _metadata; }
private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);

class ScopedAlignedArrayXMVECTOR
{
public:
    explicit ScopedAlignedArrayXMVECTOR(XMVECTOR* p) : _pointer(p) {}
    ~ScopedAlignedArrayXMVECTOR()
    {
        if (_pointer)
            MemoryManager::GetSingleton().Deallocate(_pointer, true);
    }

    bool operator!() const { return (_pointer == 0); }
    XMVECTOR* get() const { return _pointer; }

private:
    XMVECTOR* _pointer;
};

long _Generate3DMipsBoxFilter(size_t depth, size_t levels, const ScratchImage& mipChain)
{
    if (!depth || !mipChain.GetImages())
        return 0x80070057;

    size_t width = mipChain.GetMetadata().width;
    size_t height = mipChain.GetMetadata().height;

    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::GetSingleton().Allocate((sizeof(XMVECTOR) * width * 5), 16, true)));
    if (!scanline)
        return 0x8007000e;

    XMVECTOR* target = scanline.get();

    XMVECTOR* urow0 = target + width;
    XMVECTOR* urow1 = target + width * 2;
    XMVECTOR* vrow0 = target + width * 3;
    XMVECTOR* vrow1 = target + width * 4;

    const XMVECTOR* urow2 = urow0 + 1;
    const XMVECTOR* urow3 = urow1 + 1;
    const XMVECTOR* vrow2 = vrow0 + 1;
    const XMVECTOR* vrow3 = vrow1 + 1;

    for (size_t level = 1; level < levels; ++level)
    {
        if (height == 1)
        {
            urow0 = vrow0;
            urow1 = vrow1;
        }

        if (width == 1)
        {
            urow2 = urow0;
            urow3 = urow1;
            vrow2 = vrow0;
            vrow3 = vrow1;
        }

        if (depth > 1)
        {
            for (size_t slice = 0; slice < depth; slice += 2)
            {
                const Image* srca = mipChain.GetImage(level - 1, 0, slice);
                const Image* srcb = mipChain.GetImage(level - 1, 0, slice + 1);
                const Image* dest = mipChain.GetImage(level, 0, slice >> 1);

                if (!srca || !srcb || !dest)
                    return 0x80004003;

                const uint8_t* pSrc1 = srca->pixels;
                const uint8_t* pSrc2 = srcb->pixels;
                uint8_t* pDest = dest->pixels;

                size_t aRowPitch = srca->rowPitch;
                size_t bRowPitch = srcb->rowPitch;

                size_t nheight = height >> 1;

                for (size_t y = 0; y < nheight; ++y)
                {
                    if (!_LoadScanline(urow0, width, pSrc1, aRowPitch, srca->format))
                        return 0x80004005;
                    pSrc1 += aRowPitch;

                    if (urow0 != urow1)
                    {
                        if (!_LoadScanline(urow1, width, pSrc1, aRowPitch, srca->format))
                            return 0x80004005;
                        pSrc1 += aRowPitch;
                    }

                    if (urow0 != vrow0)
                    {
                        if (!_LoadScanline(vrow0, width, pSrc2, bRowPitch, srcb->format))
                            return 0x80004005;
                        pSrc2 += bRowPitch;
                    }

                    if (urow0 != vrow1 && vrow0 != vrow1)
                    {
                        if (!_LoadScanline(vrow1, width, pSrc2, bRowPitch, srcb->format))
                            return 0x80004005;
                        pSrc2 += bRowPitch;
                    }

                    size_t nwidth = width >> 1;

                    for (size_t x = 0; x < nwidth; ++x)
                    {
                        size_t x2 = x * 2;

                        XMVECTOR v = _mm_add_ps(urow0[x2], urow1[x2]);
                        v = _mm_add_ps(v, urow2[x2]);
                        v = _mm_add_ps(v, urow3[x2]);
                        v = _mm_add_ps(v, vrow0[x2]);
                        v = _mm_add_ps(v, vrow1[x2]);
                        v = _mm_add_ps(v, vrow2[x2]);
                        v = _mm_add_ps(v, vrow3[x2]);

                        target[x] = _mm_mul_ps(v, s_boxScale3D);
                    }

                    if (!_StoreScanline(pDest, dest->rowPitch, dest->format, target, nwidth))
                        return 0x80004005;
                    pDest += dest->rowPitch;
                }
            }
        }
        else
        {
            const Image* src = mipChain.GetImage(level - 1, 0, 0);
            const Image* dest = mipChain.GetImage(level, 0, 0);

            if (!src || !dest)
                return 0x80004003;

            const uint8_t* pSrc = src->pixels;
            uint8_t* pDest = dest->pixels;

            size_t rowPitch = src->rowPitch;

            size_t nheight = height >> 1;

            for (size_t y = 0; y < nheight; ++y)
            {
                if (!_LoadScanline(urow0, width, pSrc, rowPitch, src->format))
                    return 0x80004005;
                pSrc += rowPitch;

                if (urow0 != urow1)
                {
                    if (!_LoadScanline(urow1, width, pSrc, rowPitch, src->format))
                        return 0x80004005;
                    pSrc += rowPitch;
                }

                size_t nwidth = width >> 1;

                for (size_t x = 0; x < nwidth; ++x)
                {
                    size_t x2 = x * 2;

                    XMVECTOR v = _mm_add_ps(urow0[x2], urow1[x2]);
                    v = _mm_add_ps(v, urow2[x2]);
                    v = _mm_add_ps(v, urow3[x2]);

                    target[x] = _mm_mul_ps(v, s_boxScale);
                }

                if (!_StoreScanline(pDest, dest->rowPitch, dest->format, target, nwidth))
                    return 0x80004005;
                pDest += dest->rowPitch;
            }
        }

        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        if (depth > 1)
            depth >>= 1;
    }

    return 0;
}

}
}   // namespace ns_DirectX_Generate3DMipsBoxFilter

// @f4 0x141d537b0  VC/xmemory0:22
namespace ns_std_Allocate_DirectX_Image {
// std_Allocate_DirectX_Image: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Image {
    uint64_t width;  // 00
    uint64_t height;  // 08
    uint64_t unk10;  // 10
    uint64_t rowPitch;  // 18
    uint64_t slicePitch;  // 20
    uint64_t pixels;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Image* std_Allocate_DirectX_Image(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Image) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Image))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Image*>(block);
}
}   // namespace ns_std_Allocate_DirectX_Image

// @f4 0x141d53cc0  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICBitmapLock_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICBitmapLock_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapLock_dtor

// @f4 0x141d53cf0  bsgraphics/win32/directxtex/scoped.h:48
namespace ns_ScopedObject_IWICPixelFormatInfo2_dtor {
struct IUnknown
{
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

void ScopedObject_IWICPixelFormatInfo2_dtor(IUnknown** apObject)
{
	if (*apObject)
	{
		(*apObject)->Release();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICPixelFormatInfo2_dtor

// @f4 0x141d53d20  VC/vector:899
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_dtor(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_dtor

// @f4 0x141d53e20  VC/vector:1484
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to {
struct Image { uint64_t a, b, c, d, e, f; };
struct Vec {
    Image* first;
    Image* last;
    Image* endCap;
    size_t std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(size_t count) const;
};
size_t Vec::std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(size_t _Count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < _Count) {
        cap = _Count;
    }
    return cap;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to

// @f4 0x141d53e80  VC/vector:1495
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool std_vector_DirectX_Image_std_allocator_DirectX_Image_Inside(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}

// @f4 0x141d53ea0  VC/vector:1693
// Does nothing (an empty override or callback).
void std_vector_DirectX_Image_std_allocator_DirectX_Image_Orphan_range()
{
}

// @f4 0x141d53eb0  VC/vector:1500
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t flags, bool aligned);
void MemoryManager_Deallocate(uint64_t* heap, void* memory, int flags);

struct Image {
    uint64_t width;
    uint64_t height;
    uint64_t unk10;
    uint64_t rowPitch;
    uint64_t slicePitch;
    uint64_t pixels;
};

struct Vector : std::_Container_base0 {
    Image* begin;
    Image* end;
    Image* capacity;
};

void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(Vector* vector, size_t _Count)
{
    Image* buffer = 0;
    if (_Count != 0) {
        void* raw = 0;
        if (_Count <= 0x555555555555555ULL) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * sizeof(Image), 0, false);
            buffer = static_cast<Image*>(raw);
        }
        if (!raw)
            std::_Xbad_alloc();
    }

    Image* last = vector->end;
    Image* current = vector->begin;
    Image* destination = buffer;
    while (current != last) {
        if (destination)
            *destination = *current;
        ++current;
        ++destination;
    }

    Image* oldBegin = vector->begin;
    ptrdiff_t oldCount = vector->end - oldBegin;

    if (oldBegin) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldBegin, 0);
    }

    vector->_Orphan_all();
    vector->begin = buffer;
    vector->capacity = buffer + _Count;
    vector->end = buffer + oldCount;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate

// @f4 0x141d54020  VC/vector:1525
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve {
namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

// A three-pointer view of the vector's storage. Each element occupies 48 bytes.
struct ElementVector {
    char* first;       // +0x00
    char* last;        // +0x08
    char* storageEnd;  // +0x10
};

void* std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(ElementVector* self, size_t count);
void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(ElementVector* self, void* fresh);

// std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve: reserve room for `count` additional elements when the current
// capacity is too small, then grow through the two helper routines.
// src: reasoned name from the MSVC std::vector<T>::reserve shape (max_size magic
// and the "vector<T> too long" length check).
void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve(ElementVector* self, size_t _Count)
{
    ptrdiff_t availableBytes = self->storageEnd - self->last;
    size_t available = (size_t)(availableBytes / (ptrdiff_t)48);
    if (available >= _Count)
        return;

    ptrdiff_t usedBytes = self->last - self->first;
    size_t used = (size_t)(usedBytes / (ptrdiff_t)48);
    if (0x555555555555555ULL - used < _Count)
        std::_Xlength_error("vector<T> too long");

    void* fresh = std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(self, used + _Count);
    std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(self, fresh);
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve

// @f4 0x141d540c0  VC/vector:1535
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Tidy {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_Tidy(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Tidy

// @f4 0x141d54160  VC/vector:1666
// std_vector_DirectX_Image_std_allocator_DirectX_Image_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_DirectX_Image_std_allocator_DirectX_Image_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x141d54180  VC/xmemory0:875
namespace ns_std_Wrap_alloc_std_allocator_DirectX_Image_allocate {
// std_Wrap_alloc_std_allocator_DirectX_Image_allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Image {
    uint64_t width;  // 00
    uint64_t height;  // 08
    uint64_t unk10;  // 10
    uint64_t rowPitch;  // 18
    uint64_t slicePitch;  // 20
    uint64_t pixels;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Image* std_Wrap_alloc_std_allocator_DirectX_Image_allocate(size_t a_count);
};

Image* Allocator::std_Wrap_alloc_std_allocator_DirectX_Image_allocate(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Image) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Image))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Image*>(block);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_DirectX_Image_allocate

// @f4 0x141d541f0  VC/xmemory0:590
namespace ns_std_allocator_DirectX_Image_allocate {
// std_allocator_DirectX_Image_allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Image {
    uint64_t width;  // 00
    uint64_t height;  // 08
    uint64_t unk10;  // 10
    uint64_t rowPitch;  // 18
    uint64_t slicePitch;  // 20
    uint64_t pixels;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Image* std_allocator_DirectX_Image_allocate(size_t a_count);
};

Image* Allocator::std_allocator_DirectX_Image_allocate(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Image) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Image))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Image*>(block);
}
}   // namespace ns_std_allocator_DirectX_Image_allocate

// @f4 0x141d54290  VC/xmemory0:886
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_DirectX_Image_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d542d0  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_DirectX_Image_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d54350  VC/vector:1184
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_push_back {
extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve(void* self, uint32_t count);

struct Image {
    uint64_t width;
    uint64_t height;
    uint64_t f10;
    uint64_t rowPitch;
    uint64_t slicePitch;
    uint64_t pixels;
};

struct Cls {
    Image* begin;
    Image* end;
    Image* capacityEnd;
};

extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_push_back(Cls* self, Image* _Val)
{
    Image* end = self->end;
    if (_Val < end && self->begin <= _Val) {
        int64_t diff = reinterpret_cast<int64_t>(_Val) - reinterpret_cast<int64_t>(self->begin);
        int64_t idx = diff / 0x30;
        if (end == self->capacityEnd) {
            std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve(self, 1);
        }
        Image* dst = self->end;
        Image* src = self->begin + idx;
        if (dst != nullptr) {
            dst->width = src->width;
            dst->height = src->height;
            dst->f10 = src->f10;
            dst->rowPitch = src->rowPitch;
            dst->slicePitch = src->slicePitch;
            dst->pixels = src->pixels;
        }
        self->end = reinterpret_cast<Image*>(reinterpret_cast<uint8_t*>(self->end) + 0x30);
        return;
    }
    if (end == self->capacityEnd) {
        std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve(self, 1);
    }
    Image* dst = self->end;
    if (dst != nullptr) {
        dst->width = _Val->width;
        dst->height = _Val->height;
        dst->f10 = _Val->f10;
        dst->rowPitch = _Val->rowPitch;
        dst->slicePitch = _Val->slicePitch;
        dst->pixels = _Val->pixels;
    }
    self->end = reinterpret_cast<Image*>(reinterpret_cast<uint8_t*>(self->end) + 0x30);
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_push_back

// @f4 0x141d54460  VC/vector:956
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve {
// src: reasoned (a 48-byte element)
struct Image
{
    uint64_t q[6];
};

// src: reasoned (VS2012 std::vector layout)
struct Vector
{
    void std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve(size_t count);
    void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(size_t count); // _Reallocate

    Image* first; // 0x00
    Image* last;  // 0x08
    Image* end;   // 0x10
};

// reserve(count).
void Vector::std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve(size_t _Count)
{
    if ((size_t)(end - first) < _Count)
    {
        if (_Count > (size_t)-1 / sizeof(Image))
            std::_Xlength_error("vector<T> too long");
        std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(_Count);
    }
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve
