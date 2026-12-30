// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <windows.h>
#include <dxgiformat.h>
#include <algorithm>
#include <xmmintrin.h>
#include <intrin.h>
#include <memory>
#include <emmintrin.h>
#include "shared/ScopedObject.h"

// @f4 0x141d3ff50  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:2256
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("E_POINTER")
#pragma push_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
namespace ns_DirectX_Convert_Image_DXGI_FORMAT {
// src: PC_PDB_2019 0x141d3ff50, DirectXTex (DirectXTexConvert.cpp), DirectX::Convert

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

struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
typedef _GUID WICPixelFormatGUID;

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
        long Initialize2D(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 arraySize, unsigned __int64 mipLevels);
        void Release();
        const Image* GetImage(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const;
    };

    bool IsTypeless(DXGI_FORMAT fmt);
    bool _DXGIToWIC(DXGI_FORMAT format, _GUID& guid);

    inline bool IsValid(DXGI_FORMAT fmt)
    {
        return (static_cast<unsigned __int64>(fmt) >= 1 && static_cast<unsigned __int64>(fmt) <= 99);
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
}

// file-local converters of DirectXTexConvert.cpp
long DirectX_ConvertUsingWIC(const DirectX::Image& srcImage, const WICPixelFormatGUID& pfGUID, const WICPixelFormatGUID& targetGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertUsingWIC
long DirectX_ConvertFromWIC(const DirectX::Image& srcImage, const WICPixelFormatGUID& pfGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertFromWIC
long DirectX_ConvertToWIC(const DirectX::Image& srcImage, const WICPixelFormatGUID& targetGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertToWIC
long DirectX_Convert(const DirectX::Image& srcImage, unsigned long filter, const DirectX::Image& destImage);   // _Convert

namespace DirectX
{
    long Convert(const Image& srcImage, DXGI_FORMAT format, unsigned long filter, float threshold, ScratchImage& image)
    {
        if ((srcImage.format == format) || !IsValid(format))
            return E_INVALIDARG;

        if (!srcImage.pixels)
            return E_POINTER;

        if (IsCompressed(srcImage.format) || IsCompressed(format)
            || IsTypeless(srcImage.format) || IsTypeless(format))
            return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;

        if ((srcImage.width > 0xFFFFFFFF) || (srcImage.height > 0xFFFFFFFF))
            return E_INVALIDARG;

        long hr = image.Initialize2D(format, srcImage.width, srcImage.height, 1, 1);
        if (hr < 0)
            return hr;

        const Image* rimage = image.GetImage(0, 0, 0);
        if (!rimage)
        {
            image.Release();
            return E_POINTER;
        }

        WICPixelFormatGUID pfGUID;
        if (_DXGIToWIC(srcImage.format, pfGUID))
        {
            WICPixelFormatGUID targetGUID;
            if (_DXGIToWIC(format, targetGUID))
            {
                // both formats are WIC supported
                hr = DirectX_ConvertUsingWIC(srcImage, pfGUID, targetGUID, filter, threshold, *rimage);
            }
            else
            {
                // only the source format is WIC supported
                hr = DirectX_ConvertFromWIC(srcImage, pfGUID, filter, threshold, *rimage);
            }
        }
        else
        {
            WICPixelFormatGUID targetGUID;
            if (_DXGIToWIC(format, targetGUID))
            {
                // only the target format is WIC supported
                hr = DirectX_ConvertToWIC(srcImage, targetGUID, filter, threshold, *rimage);
            }
            else
            {
                // neither format is WIC supported
                hr = DirectX_Convert(srcImage, filter, *rimage);
            }
        }

        if (hr < 0)
        {
            image.Release();
            return hr;
        }

        return 0;
    }
}
}   // namespace ns_DirectX_Convert_Image_DXGI_FORMAT
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("E_POINTER")
#pragma pop_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")

// @f4 0x141d40140  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:2329
namespace ns_DirectX_Convert_uint64 {
typedef unsigned long long size_t_;
struct _GUID {
  unsigned Data1;
  unsigned short Data2, Data3;
  unsigned char Data4[8];
};
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN };

namespace DirectX {
struct TexMetadata {
  size_t_ width;
  size_t_ height;
  size_t_ depth;
  size_t_ arraySize;
  size_t_ mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  int dimension;
};
struct Image {
  size_t_ width;
  size_t_ height;
  DXGI_FORMAT format;
  size_t_ rowPitch;
  size_t_ slicePitch;
  unsigned char *pixels;
};
class ScratchImage {
public:
  size_t_ m_nimages;
  size_t_ m_size;
  TexMetadata m_metadata;
  Image *m_image;
  unsigned char *m_memory;
};
}  // namespace DirectX

extern bool DirectX_IsTypeless(int fmt);
extern long DirectX_ScratchImage_Initialize(void *self, const DirectX::TexMetadata &mdata);
extern void DirectX_ScratchImage_Release(void *self);
extern bool DirectX_DXGIToWIC(int format, _GUID &guid);
extern long DirectX_ConvertUsingWIC(const DirectX::Image &srcImage, const _GUID &pfGUID, const _GUID &targetGUID, unsigned filter, float threshold, const DirectX::Image &destImage);
extern long DirectX_ConvertFromWIC(const DirectX::Image &srcImage, const _GUID &pfGUID, unsigned filter, float threshold, const DirectX::Image &destImage);
extern long DirectX_ConvertToWIC(const DirectX::Image &srcImage, const _GUID &targetGUID, unsigned filter, float threshold, const DirectX::Image &destImage);
extern long DirectX_Convert(const DirectX::Image &srcImage, unsigned filter, const DirectX::Image &destImage);

static inline bool IsCompressed(DXGI_FORMAT fmt) {
  switch (fmt) {
  case 70:
  case 71:
  case 72:
  case 73:
  case 74:
  case 75:
  case 76:
  case 77:
  case 78:
  case 79:
  case 80:
  case 81:
  case 82:
  case 83:
  case 84:
  case 94:
  case 95:
  case 96:
  case 97:
  case 98:
  case 99:
    return true;
  default:
    return false;
  }
}

// src: PC_PDB_2019 0x141d40140
namespace DirectX {
long Convert(const Image *srcImages, size_t_ nimages, const TexMetadata &metadata, DXGI_FORMAT format, unsigned long filter, float threshold, ScratchImage &result) {
  if (!srcImages || !nimages || metadata.format == format || (size_t_)format - 1 > 98)
    return 0x80070057;
  if (IsCompressed(metadata.format) || IsCompressed(format) ||
      DirectX_IsTypeless(metadata.format) || DirectX_IsTypeless(format))
    return 0x80070032;
  if (metadata.width > 0xFFFFFFFF || metadata.height > 0xFFFFFFFF)
    return 0x80070057;

  TexMetadata mdata2 = metadata;
  mdata2.format = format;
  long hr = DirectX_ScratchImage_Initialize(&result, mdata2);
  if (hr < 0)
    return hr;
  if (nimages != result.m_nimages) {
    DirectX_ScratchImage_Release(&result);
    return 0x80004005;
  }
  const Image *dest = result.m_image;
  if (!dest) {
    DirectX_ScratchImage_Release(&result);
    return 0x80004003;
  }

  _GUID pfGUID, targetGUID;
  bool wicpf = DirectX_DXGIToWIC(metadata.format, pfGUID);
  bool wictargetpf = DirectX_DXGIToWIC(format, targetGUID);
  for (size_t_ index = 0; index < nimages; ++index) {
    const Image *img = &srcImages[index];
    if (img->format != metadata.format) {
      DirectX_ScratchImage_Release(&result);
      return 0x80004005;
    }
    if (img->width > 0xFFFFFFFF || img->height > 0xFFFFFFFF)
      return 0x80004005;
    const Image *dst = &dest[index];
    if (img->width != dst->width || img->height != dst->height) {
      DirectX_ScratchImage_Release(&result);
      return 0x80004005;
    }
    if (wicpf) {
      if (wictargetpf)
        hr = DirectX_ConvertUsingWIC(*img, pfGUID, targetGUID, filter, threshold, *dst);
      else
        hr = DirectX_ConvertFromWIC(*img, pfGUID, filter, threshold, *dst);
    } else {
      if (wictargetpf)
        hr = DirectX_ConvertToWIC(*img, targetGUID, filter, threshold, *dst);
      else
        hr = DirectX_Convert(*img, filter, *dst);
    }
    if (hr < 0) {
      DirectX_ScratchImage_Release(&result);
      return hr;
    }
  }
  return 0;
}
}  // namespace DirectX
}   // namespace ns_DirectX_Convert_uint64

// @f4 0x141d40460  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1825
#pragma push_macro("NDEBUG")
namespace ns_DirectX_GetConvertFlags {
#define NDEBUG 1

namespace DirectX
{
    struct ConvertData
    {
        DXGI_FORMAT format;
        size_t datasize;
        DWORD flags;
    };

    extern "C" const ConvertData g_ConvertTable[73];
    int __cdecl _ConvertCompare( void* context, const void* ptr1, const void* ptr2 );

    // src: PC_PDB_2019 0x141d40460
    DWORD _GetConvertFlags( DXGI_FORMAT format )
    {
        ConvertData key = { format, 0 };
        const ConvertData* in = (const ConvertData*) bsearch_s( &key, g_ConvertTable, 73, sizeof(ConvertData), _ConvertCompare, 0 );
        return (in) ? in->flags : 0;
    }
}
}   // namespace ns_DirectX_GetConvertFlags
#pragma pop_macro("NDEBUG")

// @f4 0x141d404c0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:39
namespace ns_DirectX_CopyScanline {
// src: PC_PDB_2019 0x141d404c0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R32G32B32A32_TYPELESS = 1,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R32G32B32A32_UINT = 3,
    DXGI_FORMAT_R32G32B32A32_SINT = 4,
    DXGI_FORMAT_R16G16B16A16_TYPELESS = 9,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_UINT = 12,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R16G16B16A16_SINT = 14,
    DXGI_FORMAT_R10G10B10A2_TYPELESS = 23,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R10G10B10A2_UINT = 25,
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8G8B8A8_UINT = 30,
    DXGI_FORMAT_R8G8B8A8_SNORM = 31,
    DXGI_FORMAT_R8G8B8A8_SINT = 32,
    DXGI_FORMAT_A8_UNORM = 65,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM = 89,
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91
};

namespace DirectX
{

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1
};

void _CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, unsigned long flags)
{
    if ( flags & TEXP_SCANLINE_SETALPHA )
    {
        switch( format )
        {
        case DXGI_FORMAT_R32G32B32A32_TYPELESS:
        case DXGI_FORMAT_R32G32B32A32_FLOAT:
        case DXGI_FORMAT_R32G32B32A32_UINT:
        case DXGI_FORMAT_R32G32B32A32_SINT:
            {
                uint32_t alpha;
                if ( format == DXGI_FORMAT_R32G32B32A32_FLOAT )
                    alpha = 0x3f800000;
                else if ( format == DXGI_FORMAT_R32G32B32A32_SINT )
                    alpha = 0x7fffffff;
                else
                    alpha = 0xffffffff;
                if ( pDestination == pSource )
                {
                    uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    for( size_t count = 0; count < outSize; count += 16 )
                    {
                        dPtr += 3;
                        *(dPtr++) = alpha;
                    }
                }
                else
                {
                    const uint32_t * __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                    uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    size_t size = std::min<size_t>( outSize, inSize );
                    for( size_t count = 0; count < size; count += 16 )
                    {
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = alpha;
                        sPtr++;
                    }
                }
            }
            return;
        case DXGI_FORMAT_R16G16B16A16_TYPELESS:
        case DXGI_FORMAT_R16G16B16A16_FLOAT:
        case DXGI_FORMAT_R16G16B16A16_UNORM:
        case DXGI_FORMAT_R16G16B16A16_UINT:
        case DXGI_FORMAT_R16G16B16A16_SNORM:
        case DXGI_FORMAT_R16G16B16A16_SINT:
            {
                uint16_t alpha;
                if ( format == DXGI_FORMAT_R16G16B16A16_FLOAT )
                    alpha = 0x3c00;
                else if ( format == DXGI_FORMAT_R16G16B16A16_SNORM || format == DXGI_FORMAT_R16G16B16A16_SINT )
                    alpha = 0x7fff;
                else
                    alpha = 0xffff;
                if ( pDestination == pSource )
                {
                    uint16_t *dPtr = reinterpret_cast<uint16_t*>(pDestination);
                    for( size_t count = 0; count < outSize; count += 8 )
                    {
                        dPtr += 3;
                        *(dPtr++) = alpha;
                    }
                }
                else
                {
                    const uint16_t * __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
                    uint16_t * __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);
                    size_t size = std::min<size_t>( outSize, inSize );
                    for( size_t count = 0; count < size; count += 8 )
                    {
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = alpha;
                        sPtr++;
                    }
                }
            }
            return;
        case DXGI_FORMAT_R10G10B10A2_TYPELESS:
        case DXGI_FORMAT_R10G10B10A2_UNORM:
        case DXGI_FORMAT_R10G10B10A2_UINT:
        case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
            if ( pDestination == pSource )
            {
                uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
                for( size_t count = 0; count < outSize; count += 4 )
                {
                    *dPtr |= 0xC0000000;
                    ++dPtr;
                }
            }
            else
            {
                const uint32_t * __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                size_t size = std::min<size_t>( outSize, inSize );
                for( size_t count = 0; count < size; count += 4 )
                {
                    *(dPtr++) = *(sPtr++) | 0xC0000000;
                }
            }
            return;
        case DXGI_FORMAT_R8G8B8A8_TYPELESS:
        case DXGI_FORMAT_R8G8B8A8_UNORM:
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
        case DXGI_FORMAT_R8G8B8A8_UINT:
        case DXGI_FORMAT_R8G8B8A8_SNORM:
        case DXGI_FORMAT_R8G8B8A8_SINT:
        case DXGI_FORMAT_B8G8R8A8_UNORM:
        case DXGI_FORMAT_B8G8R8A8_TYPELESS:
        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            {
                const uint32_t alpha = ( format == DXGI_FORMAT_R8G8B8A8_SNORM || format == DXGI_FORMAT_R8G8B8A8_SINT ) ? 0x7f000000 : 0xff000000;
                if ( pDestination == pSource )
                {
                    uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    for( size_t count = 0; count < outSize; count += 4 )
                    {
                        uint32_t t = *dPtr & 0xFFFFFF;
                        t |= alpha;
                        *(dPtr++) = t;
                    }
                }
                else
                {
                    const uint32_t * __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                    uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    size_t size = std::min<size_t>( outSize, inSize );
                    for( size_t count = 0; count < size; count += 4 )
                    {
                        uint32_t t = *(sPtr++) & 0xFFFFFF;
                        t |= alpha;
                        *(dPtr++) = t;
                    }
                }
            }
            return;
        case DXGI_FORMAT_B5G5R5A1_UNORM:
            if ( pDestination == pSource )
            {
                uint16_t *dPtr = reinterpret_cast<uint16_t*>(pDestination);
                for( size_t count = 0; count < outSize; count += 2 )
                {
                    *(dPtr++) |= 0x8000;
                }
            }
            else
            {
                const uint16_t * __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
                uint16_t * __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);
                size_t size = std::min<size_t>( outSize, inSize );
                for( size_t count = 0; count < size; count += 2 )
                {
                    *(dPtr++) = *(sPtr++) | 0x8000;
                }
            }
            return;
        case DXGI_FORMAT_A8_UNORM:
            memset( pDestination, 0xff, outSize );
            return;
        }
    }
    if ( pDestination == pSource )
        return;
    size_t size = std::min<size_t>( outSize, inSize );
    memcpy_s( pDestination, outSize, pSource, size );
}

}
}   // namespace ns_DirectX_CopyScanline

// @f4 0x141d408b0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:262
namespace ns_DirectX_SwizzleScanline {
// src: PC_PDB_2019 0x141d408b0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R10G10B10A2_TYPELESS = 23,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R10G10B10A2_UINT = 25,
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM = 89,
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_TYPELESS = 92,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93
};

namespace DirectX
{

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1,
    TEXP_SCANLINE_LEGACY = 0x2
};

void _SwizzleScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, unsigned long flags)
{
    switch (format)
    {
    case DXGI_FORMAT_R10G10B10A2_TYPELESS:
    case DXGI_FORMAT_R10G10B10A2_UNORM:
    case DXGI_FORMAT_R10G10B10A2_UINT:
    case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
        if (flags & TEXP_SCANLINE_LEGACY)
        {
            if (pDestination == pSource)
            {
                uint32_t* dPtr = reinterpret_cast<uint32_t*>(pDestination);
                for (size_t count = 0; count < outSize; count += 4)
                {
                    uint32_t t = *dPtr;

                    uint32_t t1 = (t & 0x3ff00000) >> 20;
                    uint32_t t2 = (t & 0x000003ff) << 20;
                    uint32_t t3 = (t & 0x000ffc00);
                    uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xC0000000 : (t & 0xC0000000);

                    *(dPtr++) = t1 | t2 | t3 | ta;
                }
            }
            else
            {
                const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                size_t size = std::min<size_t>(outSize, inSize);
                for (size_t count = 0; count < size; count += 4)
                {
                    uint32_t t = *(sPtr++);

                    uint32_t t1 = (t & 0x3ff00000) >> 20;
                    uint32_t t2 = (t & 0x000003ff) << 20;
                    uint32_t t3 = (t & 0x000ffc00);
                    uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xC0000000 : (t & 0xC0000000);

                    *(dPtr++) = t1 | t2 | t3 | ta;
                }
            }
            return;
        }
        break;

    case DXGI_FORMAT_R8G8B8A8_TYPELESS:
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_TYPELESS:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
    case DXGI_FORMAT_B8G8R8X8_TYPELESS:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        if (pDestination == pSource)
        {
            uint32_t* dPtr = reinterpret_cast<uint32_t*>(pDestination);
            for (size_t count = 0; count < outSize; count += 4)
            {
                uint32_t t = *dPtr;

                uint32_t t1 = (t & 0x00ff0000) >> 16;
                uint32_t t2 = (t & 0x000000ff) << 16;
                uint32_t t3 = (t & 0x0000ff00);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (t & 0xFF000000);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        else
        {
            const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
            size_t size = std::min<size_t>(outSize, inSize);
            for (size_t count = 0; count < size; count += 4)
            {
                uint32_t t = *(sPtr++);

                uint32_t t1 = (t & 0x00ff0000) >> 16;
                uint32_t t2 = (t & 0x000000ff) << 16;
                uint32_t t3 = (t & 0x0000ff00);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (t & 0xFF000000);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return;
    }

    if (pDestination == pSource)
        return;

    size_t size = std::min<size_t>(outSize, inSize);
    memcpy_s(pDestination, outSize, pSource, size);
}

}
}   // namespace ns_DirectX_SwizzleScanline

// @f4 0x141d40b80  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:375
namespace ns_DirectX_ExpandScanline {
// src: PC_PDB_2019 0x141d40b80
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86
};

namespace DirectX
{

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1
};

bool _ExpandScanline(void* pDestination, size_t outSize, DXGI_FORMAT outFormat, const void* pSource, size_t inSize, DXGI_FORMAT inFormat, unsigned long flags)
{
    switch (inFormat)
    {
    case DXGI_FORMAT_B5G6R5_UNORM:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = ((t & 0xf800) >> 8) | ((t & 0xe000) >> 13);
                uint32_t t2 = ((t & 0x07e0) << 5) | ((t & 0x0600) >> 5);
                uint32_t t3 = ((t & 0x001f) << 19) | ((t & 0x001c) << 14);

                *(dPtr++) = t1 | t2 | t3 | 0xff000000;
            }
        }
        return true;

    case DXGI_FORMAT_B5G5R5A1_UNORM:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = ((t & 0x7c00) >> 7) | ((t & 0x7000) >> 12);
                uint32_t t2 = ((t & 0x03e0) << 6) | ((t & 0x0380) << 1);
                uint32_t t3 = ((t & 0x001f) << 19) | ((t & 0x001c) << 14);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : ((t & 0x8000) ? 0xff000000 : 0);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return true;

    default:
        return false;
    }
}

}
}   // namespace ns_DirectX_ExpandScanline

// @f4 0x141d44370  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1443
namespace ns_DirectX_ConvertToR32G32B32A32 {
extern "C" int DirectX_ScratchImage_Initialize2D(void* self, uint32_t a, void* b, void* c, uint64_t d, uint64_t e);
extern "C" void* DirectX_ScratchImage_GetImage(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void DirectX_ScratchImage_Release(void* self);
extern "C" bool DirectX_LoadScanline(void* a, void* b, void* c, void* d, uint32_t e);

struct Image {
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint8_t unk20[8];
    void* unk28;
};

struct Src {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    void* unk28;
};

extern "C" int DirectX_ConvertToR32G32B32A32(Image* srcImage, void* image)
{
    if (srcImage->unk28 == nullptr) {
        return static_cast<int>(0x80004003);
    }
    int r = DirectX_ScratchImage_Initialize2D(image, 2, srcImage->unk00, reinterpret_cast<void*>(srcImage->unk08), 1, 1);
    if (r < 0) {
        return r;
    }
    Src* src = static_cast<Src*>(DirectX_ScratchImage_GetImage(image, 0, 0, 0));
    if (src == nullptr) {
        DirectX_ScratchImage_Release(image);
        return static_cast<int>(0x80004003);
    }
    void* rsi = src->unk28;
    if (rsi == nullptr) {
        DirectX_ScratchImage_Release(image);
        return static_cast<int>(0x80004003);
    }
    uint8_t* rbp = static_cast<uint8_t*>(srcImage->unk28);
    uint64_t i = 0;
    if (srcImage->unk08 > i) {
        do {
            if (!DirectX_LoadScanline(rsi, srcImage->unk00, rbp, reinterpret_cast<void*>(srcImage->unk18), srcImage->unk10)) {
                DirectX_ScratchImage_Release(image);
                return static_cast<int>(0x80004005);
            }
            rbp += srcImage->unk18;
            rsi = static_cast<uint8_t*>(rsi) + src->unk18;
            ++i;
        } while (i < srcImage->unk08);
    }
    return 0;
}
}   // namespace ns_DirectX_ConvertToR32G32B32A32

// @f4 0x141d444b0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1482
namespace ns_DirectX_ConvertFromR32G32B32A32_DirectXTexConvert {
// src: PC_PDB_2019 0x141d444b0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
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

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

long _ConvertFromR32G32B32A32(const Image& srcImage, const Image& destImage)
{
    if (!srcImage.pixels || !destImage.pixels)
        return static_cast<long>(0x80004003);

    if (srcImage.width != destImage.width || srcImage.height != destImage.height)
        return static_cast<long>(0x80004005);

    const uint8_t* pSrc = srcImage.pixels;
    uint8_t* pDest = destImage.pixels;

    for (size_t h = 0; h < srcImage.height; ++h)
    {
        if (!_StoreScanline(pDest, destImage.rowPitch, destImage.format, reinterpret_cast<const __m128*>(pSrc), srcImage.width))
            return static_cast<long>(0x80004005);

        pSrc += srcImage.rowPitch;
        pDest += destImage.rowPitch;
    }

    return 0;
}

}
}   // namespace ns_DirectX_ConvertFromR32G32B32A32_DirectXTexConvert

// @f4 0x141d44570  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1507
namespace ns_DirectX_ConvertFromR32G32B32A32_DXGI_FORMAT_ScratchImage {
// src: PC_PDB_2019 0x141d44570
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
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

class ScratchImage
{
public:
    long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
};

long _ConvertFromR32G32B32A32(const Image& srcImage, const Image& destImage);

long _ConvertFromR32G32B32A32(const Image& srcImage, DXGI_FORMAT format, ScratchImage& image)
{
    if (!srcImage.pixels)
        return static_cast<long>(0x80004003);

    long hr = image.Initialize2D(format, srcImage.width, srcImage.height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = image.GetImage(0, 0, 0);
    if (!img)
    {
        image.Release();
        return static_cast<long>(0x80004003);
    }

    hr = _ConvertFromR32G32B32A32(srcImage, *img);
    if (hr < 0)
    {
        image.Release();
        return hr;
    }

    return 0;
}

}
}   // namespace ns_DirectX_ConvertFromR32G32B32A32_DXGI_FORMAT_ScratchImage

// @f4 0x141d44620  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1533
namespace ns_DirectX_ConvertFromR32G32B32A32_uint64 {
// src: PC_PDB_2019 0x141d44620
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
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

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    uint32_t dimension;
};

class ScratchImage
{
public:
    long Initialize(const TexMetadata& mdata);
    void Release();
    size_t GetImageCount() const { return m_nimages; }
    const Image* GetImages() const { return m_image; }

private:
    size_t m_nimages;
    size_t m_size;
    TexMetadata m_metadata;
    Image* m_image;
    uint8_t* m_memory;
};

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata, DXGI_FORMAT format, ScratchImage& result)
{
    if (!srcImages)
        return static_cast<long>(0x80004003);

    result.Release();

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    long hr = result.Initialize(mdata2);
    if (hr < 0)
        return hr;

    if (nimages != result.GetImageCount())
    {
        result.Release();
        return static_cast<long>(0x80004005);
    }

    const Image* dest = result.GetImages();
    if (!dest)
    {
        result.Release();
        return static_cast<long>(0x80004003);
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = srcImages[index];
        const Image& dst = dest[index];

        if (src.width != dst.width || src.height != dst.height)
        {
            result.Release();
            return static_cast<long>(0x80004005);
        }

        const uint8_t* pSrc = src.pixels;
        uint8_t* pDest = dst.pixels;
        if (!pSrc || !pDest)
        {
            result.Release();
            return static_cast<long>(0x80004003);
        }

        for (size_t h = 0; h < src.height; ++h)
        {
            if (!_StoreScanline(pDest, dst.rowPitch, format, reinterpret_cast<const __m128*>(pSrc), src.width))
            {
                result.Release();
                return static_cast<long>(0x80004005);
            }

            pSrc += src.rowPitch;
            pDest += dst.rowPitch;
        }
    }

    return 0;
}

}
}   // namespace ns_DirectX_ConvertFromR32G32B32A32_uint64

// @f4 0x141d44ef0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:1816
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


int DirectX_ConvertCompare(void* apArg1, Object* apArg2, Object2* apArg3)
{
    if (apArg2->m0 == apArg3->m0)
    {
        return 0;
    }
    return (apArg2->m0 < apArg3->m0 ? -1 : 1);
}

// @f4 0x141d44f20  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:2026
namespace ns_DirectX_ConvertUsingWIC {
// src: PC_PDB_2019 0x141d44f20 DirectX::_ConvertUsingWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long DirectX_ConvertUsingWIC(const DirectX::Image& srcImage, const GUID& pfGUID, const GUID& targetGUID,
                   unsigned long filter, float threshold, const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(pfGUID, targetGUID, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)srcImage.width, (unsigned int)srcImage.height, pfGUID,
                                    (unsigned int)srcImage.rowPitch, (unsigned int)srcImage.slicePitch,
                                    srcImage.pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), targetGUID, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)destImage.rowPitch, (unsigned int)destImage.slicePitch, destImage.pixels);
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_ConvertUsingWIC

// @f4 0x141d450e0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:2073
namespace ns_DirectX_ConvertFromWIC {
// src: PC_PDB_2019 0x141d450e0 DirectX::_ConvertFromWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long DirectX_ConvertFromWIC(const DirectX::Image& srcImage, const GUID& pfGUID, unsigned long filter, float threshold,
                   const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(pfGUID, GUID_WICPixelFormat128bppRGBAFloat_2, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  DirectX::ScratchImage temp;
  hr = temp.Initialize2D(DXGI_FORMAT_R32G32B32A32_FLOAT, srcImage.width, srcImage.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* timg = temp.GetImage(0, 0, 0);
  if (!timg) return (long)0x80004003;

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)srcImage.width, (unsigned int)srcImage.height, pfGUID,
                                    (unsigned int)srcImage.rowPitch, (unsigned int)srcImage.slicePitch,
                                    srcImage.pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), GUID_WICPixelFormat128bppRGBAFloat_2, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)timg->rowPitch, (unsigned int)timg->slicePitch, timg->pixels);
  if (hr < 0) return hr;

  uint8_t* pSrc = timg->pixels;
  uint8_t* pDest = destImage.pixels;
  if (!pSrc || !pDest) return (long)0x80004003;

  for (size_t h = 0; h < srcImage.height; ++h) {
    DirectX::_ConvertScanline((DirectX::XMVECTOR*)pSrc, srcImage.width, destImage.format,
                              DXGI_FORMAT_R32G32B32A32_FLOAT, filter);
    if (!DirectX::_StoreScanline(pDest, destImage.rowPitch, destImage.format, (const DirectX::XMVECTOR*)pSrc,
                                 srcImage.width))
      return (long)0x80004005;
    pSrc += timg->rowPitch;
    pDest += destImage.rowPitch;
  }
  return 0;
}
}   // namespace ns_DirectX_ConvertFromWIC

// @f4 0x141d453b0  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:2144
namespace ns_DirectX_ConvertToWIC {
// src: PC_PDB_2019 0x141d453b0 DirectX::_ConvertToWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID GUID_WICPixelFormat128bppRGBAFloat_2;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long DirectX_ConvertToWIC(const DirectX::Image& srcImage, const GUID& targetGUID, unsigned long filter, float threshold,
                   const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(GUID_WICPixelFormat128bppRGBAFloat_2, targetGUID, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  DirectX::ScratchImage temp;
  hr = temp.Initialize2D(DXGI_FORMAT_R32G32B32A32_FLOAT, srcImage.width, srcImage.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* timg = temp.GetImage(0, 0, 0);
  if (!timg) return (long)0x80004003;

  const uint8_t* pSrc = srcImage.pixels;
  if (!pSrc) return (long)0x80004003;

  uint8_t* pDest = timg->pixels;
  if (!pDest) return (long)0x80004003;

  for (size_t h = 0; h < srcImage.height; ++h) {
    if (!DirectX::_LoadScanline((DirectX::XMVECTOR*)pDest, srcImage.width, pSrc, srcImage.rowPitch, srcImage.format))
      return (long)0x80004005;
    DirectX::_ConvertScanline((DirectX::XMVECTOR*)pDest, srcImage.width, DXGI_FORMAT_R32G32B32A32_FLOAT,
                              srcImage.format, filter);
    pSrc += srcImage.rowPitch;
    pDest += timg->rowPitch;
  }

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)timg->width, (unsigned int)timg->height, GUID_WICPixelFormat128bppRGBAFloat_2,
                                    (unsigned int)timg->rowPitch, (unsigned int)timg->slicePitch,
                                    timg->pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), targetGUID, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)destImage.rowPitch, (unsigned int)destImage.slicePitch, destImage.pixels);
  if (hr < 0) return hr;

  return 0;
}
}   // namespace ns_DirectX_ConvertToWIC

// @f4 0x141d45680  bsgraphics/win32/directxtex/DirectXTexConvert.cpp:2217
namespace ns_DirectX_Convert_DirectXTexConvert {
typedef long HRESULT;
typedef unsigned long DWORD;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

struct aligned_deleter
{
    void operator()(void* p) throw() { MemoryManager::Instance().Deallocate(p, true); }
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

typedef std::unique_ptr<XMVECTOR, aligned_deleter> ScopedAlignedArrayXMVECTOR;

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format) throw();
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count) throw();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, DWORD flags) throw();

// src: PC_PDB_2019 0x141d45680
HRESULT _Convert(const Image& srcImage, DWORD filter, const Image& destImage) throw()
{
    const size_t scanlineSize = sizeof(XMVECTOR) * srcImage.width;
    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::Instance().Allocate(scanlineSize, 16, true)));
    if (!scanline)
        return static_cast<HRESULT>(0x8007000eL);

    const uint8_t* pSrc = srcImage.pixels;
    uint8_t* pDest = destImage.pixels;
    if (!pSrc || !pDest)
        return static_cast<HRESULT>(0x80004003L);

    for (size_t h = 0; h < srcImage.height; ++h)
    {
        if (!_LoadScanline(scanline.get(), srcImage.width, pSrc, srcImage.rowPitch, srcImage.format))
            return static_cast<HRESULT>(0x80004005L);

        _ConvertScanline(scanline.get(), srcImage.width, destImage.format, srcImage.format, filter);

        if (!_StoreScanline(pDest, destImage.rowPitch, destImage.format, scanline.get(), srcImage.width))
            return static_cast<HRESULT>(0x80004005L);

        pSrc += srcImage.rowPitch;
        pDest += destImage.rowPitch;
    }

    return 0;
}
}
}   // namespace ns_DirectX_Convert_DirectXTexConvert

// @f4 0x141d458d0  VC/Memory:1398
namespace ns_std_unique_ptr_m128_aligned_deleter_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint8_t* heap, uint32_t* state);
void MemoryManager_Deallocate(uint8_t* heap, void* block, bool flag);

void std_unique_ptr_m128_aligned_deleter_dtor(void** blockHolder) {
    void* block = *blockHolder;
    if (block == nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_std_unique_ptr_m128_aligned_deleter_dtor

// @f4 0x141d45930  bsgraphics/win32/directxtex/scoped.h:24
namespace ns_aligned_deleter_operator_call {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void aligned_deleter_operator_call(void*, void* p)
{
    if (p != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, true);
    }
}
}   // namespace ns_aligned_deleter_operator_call

// @f4 0x141d45980  bsgraphics/win32/directxtex/directxtex.inl:127
namespace ns_DirectX_IsTypeless {
// src: DirectXTex (MIT License, Microsoft Corporation), IsTypeless in
// DirectXTex.inl: true for the DXGI formats without a fixed number type.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

bool DirectX_IsTypeless(DXGI_FORMAT fmt)
{
    switch (static_cast<int>(fmt))
    {
    case 1:  // R32G32B32A32_TYPELESS
    case 5:  // R32G32B32_TYPELESS
    case 9:  // R16G16B16A16_TYPELESS
    case 15: // R32G32_TYPELESS
    case 19: // R32G8X24_TYPELESS
    case 21: // R32_FLOAT_X8X24_TYPELESS
    case 22: // X32_TYPELESS_G8X24_UINT
    case 23: // R10G10B10A2_TYPELESS
    case 27: // R8G8B8A8_TYPELESS
    case 33: // R16G16_TYPELESS
    case 39: // R32_TYPELESS
    case 44: // R24G8_TYPELESS
    case 46: // R24_UNORM_X8_TYPELESS
    case 47: // X24_TYPELESS_G8_UINT
    case 48: // R8G8_TYPELESS
    case 53: // R16_TYPELESS
    case 60: // R8_TYPELESS
    case 70: // BC1_TYPELESS
    case 73: // BC2_TYPELESS
    case 76: // BC3_TYPELESS
    case 79: // BC4_TYPELESS
    case 82: // BC5_TYPELESS
    case 90: // B8G8R8A8_TYPELESS
    case 92: // B8G8R8X8_TYPELESS
    case 94: // BC6H_TYPELESS
    case 97: // BC7_TYPELESS
        return true;

    default:
        return false;
    }
}
}   // namespace ns_DirectX_IsTypeless

// @f4 0x141d45a20  WindowsKits/8.0/include/um/directxmath.h:1380
extern "C" {
    extern __m128 DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask;
}

extern "C" __m128 DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute(__m128 a1, __m128 a2)
{
    __m128 mask = DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask;
    __m128 v0 = _mm_load_ps(reinterpret_cast<float*>(&a2));
    __m128 v1 = _mm_load_ps(reinterpret_cast<float*>(&a1));
    __m128 v2 = _mm_shuffle_ps(v0, v0, 0xC6);
    __m128 v3 = _mm_shuffle_ps(v1, v1, 0xC6);
    __m128 v4 = _mm_and_ps(v2, mask);
    __m128 v5 = _mm_andnot_ps(mask, v3);
    __m128 res = _mm_or_ps(v5, v4);
    return res;
}

// @f4 0x141d45a50  WindowsKits/8.0/include/um/directxmathconvert.inl:70
namespace ns_DirectX_XMConvertVectorFloatToInt {
// src: PC_PDB_2019 0x141d45a50
// src: Windows SDK 8.0 DirectXMathConvert.inl (DirectXMath 3.03); DirectXTex jan2013 DirectXTexConvert.cpp

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };

    inline operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 DirectX_g_XMMaxInt;
extern const XMVECTORF32 DirectX_g_XMAbsMask;

XMVECTOR XMConvertVectorFloatToInt(FXMVECTOR VFloat, uint32_t MulExponent)
{
    XMVECTOR vResult = _mm_set_ps1((float)(1U << MulExponent));
    vResult = _mm_mul_ps(vResult, VFloat);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult, DirectX_g_XMMaxInt);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResult = _mm_and_ps(vOverflow, DirectX_g_XMAbsMask);
    vOverflow = _mm_andnot_ps(vOverflow, _mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow, vResult);
    return vOverflow;
}

}
}   // namespace ns_DirectX_XMConvertVectorFloatToInt

// @f4 0x141d45a90  WindowsKits/8.0/include/um/directxmathconvert.inl:168
namespace ns_DirectX_XMConvertVectorFloatToUInt {
// src: PC_PDB_2019 0x141d45a90
// src: Windows SDK 8.0 DirectXMathConvert.inl (DirectXMath 3.03); DirectXTex jan2013 DirectXTexConvert.cpp

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };

    inline operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 DirectX_g_XMZero;
extern const XMVECTORF32 DirectX_g_XMMaxUInt;
extern const XMVECTORF32 DirectX_g_XMUnsignedFix;
extern const XMVECTORF32 DirectX_g_XMNegativeZero;

XMVECTOR XMConvertVectorFloatToUInt(FXMVECTOR VFloat, uint32_t MulExponent)
{
    XMVECTOR vResult = _mm_set_ps1(static_cast<float>(1U << MulExponent));
    vResult = _mm_mul_ps(vResult, VFloat);
    vResult = _mm_max_ps(vResult, DirectX_g_XMZero);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult, DirectX_g_XMMaxUInt);
    XMVECTOR vValue = DirectX_g_XMUnsignedFix;
    XMVECTOR vMask = _mm_cmpge_ps(vResult, vValue);
    vValue = _mm_and_ps(vValue, vMask);
    vResult = _mm_sub_ps(vResult, vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask, DirectX_g_XMNegativeZero);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti), vMask);
    vResult = _mm_or_ps(vResult, vOverflow);
    return vResult;
}

}
}   // namespace ns_DirectX_XMConvertVectorFloatToUInt

// @f4 0x141d45af0  WindowsKits/8.0/include/um/directxmathconvert.inl:35
// Reasoned: four fixed-point integers to floats, scaled by 2^-shift (the scale built from its float bits).
__m128 DirectX_XMConvertVectorIntToFloat(const __m128i& value, int32_t shift)
{
    __m128 scale = _mm_castsi128_ps(_mm_set1_epi32(0x3F800000 - (shift << 23)));
    return _mm_mul_ps(scale, _mm_cvtepi32_ps(value));
}

// @f4 0x141d45b10  WindowsKits/8.0/include/um/directxpackedvector.inl:394
namespace ns_DirectX_PackedVector_XMLoadByte2 {
struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

__m128 DirectX_PackedVector_XMLoadByte2(const int8_t* pSource)
{
    Vec4 vResult;
    vResult.z = 0.0f;
    vResult.w = 0.0f;
    vResult.x = (float)pSource[0];
    vResult.y = (float)pSource[1];
    return _mm_load_ps(&vResult.x);
}
}   // namespace ns_DirectX_PackedVector_XMLoadByte2

// @f4 0x141d45b80  WindowsKits/8.0/include/um/directxpackedvector.inl:377
extern "C" float real_3c010204;

extern "C" __m128 DirectX_PackedVector_XMLoadByteN2(const uint8_t* self)
{
    __declspec(align(16)) float buf[4];
    if (self[0] == 0x80) {
        buf[0] = -1.0f;
    } else {
        buf[0] = static_cast<float>(static_cast<int8_t>(self[0])) * real_3c010204;
    }
    if (self[1] == 0x80) {
        buf[1] = -1.0f;
    } else {
        buf[1] = static_cast<float>(static_cast<int8_t>(self[1])) * real_3c010204;
    }
    buf[2] = 0.0f;
    buf[3] = 0.0f;
    return _mm_load_ps(buf);
}

// @f4 0x141d45c40  WindowsKits/8.0/include/um/directxpackedvector.inl:476
namespace ns_DirectX_PackedVector_XMLoadFloat3PK {
// src: PC_PDB_2019 0x141d45c40
// src: DirectXMath mar2013 DirectXPackedVector.inl

namespace DirectX
{

typedef __m128 XMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };
};

extern const XMVECTORF32 DirectX_g_XMMask3;

struct XMFLOAT3PK
{
    uint32_t xm : 6;
    uint32_t xe : 5;
    uint32_t ym : 6;
    uint32_t ye : 5;
    uint32_t zm : 5;
    uint32_t ze : 5;
};

namespace PackedVector
{

XMVECTOR XMLoadFloat3PK(const XMFLOAT3PK* pSource)
{
    __declspec(align(16)) uint32_t Result[4];
    uint32_t Mantissa;
    uint32_t Exponent;

    Mantissa = pSource->xm;

    if (pSource->xe == 0x1f)
    {
        Result[0] = 0x7f800000 | (pSource->xm << 17);
    }
    else
    {
        if (pSource->xe != 0)
        {
            Exponent = pSource->xe;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x40) == 0);

            Mantissa &= 0x3F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[0] = ((Exponent + 112) << 23) | (Mantissa << 17);
    }

    Mantissa = pSource->ym;

    if (pSource->ye == 0x1f)
    {
        Result[1] = 0x7f800000 | (pSource->ym << 17);
    }
    else
    {
        if (pSource->ye != 0)
        {
            Exponent = pSource->ye;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x40) == 0);

            Mantissa &= 0x3F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[1] = ((Exponent + 112) << 23) | (Mantissa << 17);
    }

    Mantissa = pSource->zm;

    if (pSource->ze == 0x1f)
    {
        Result[2] = 0x7f800000 | (pSource->zm << 17);
    }
    else
    {
        if (pSource->ze != 0)
        {
            Exponent = pSource->ze;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x20) == 0);

            Mantissa &= 0x1F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[2] = ((Exponent + 112) << 23) | (Mantissa << 18);
    }

    XMVECTOR V = _mm_load_ps(reinterpret_cast<const float*>(Result));
    return _mm_and_ps(V, DirectX_g_XMMask3.v);
}

}

}
}   // namespace ns_DirectX_PackedVector_XMLoadFloat3PK

// @f4 0x141d45d70  WindowsKits/8.0/include/um/directxpackedvector.inl:594
namespace ns_DirectX_PackedVector_XMLoadFloat3SE {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

extern const XMVECTOR DirectX_g_XMMask3;   // g_XMMask3

inline XMVECTOR XMLoadFloat3A(const XMFLOAT3A* pSource)
{
    __m128 V = _mm_load_ps(&pSource->x);
    return _mm_and_ps(V, DirectX_g_XMMask3);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3SE
{
    union
    {
        struct
        {
            uint32_t xm : 9;
            uint32_t ym : 9;
            uint32_t zm : 9;
            uint32_t e : 5;
        };
        uint32_t v;
    };
};

XMVECTOR XMLoadFloat3SE(const XMFLOAT3SE* pSource);

// src: PC_PDB_2019 0x141d45d70
XMVECTOR XMLoadFloat3SE(const XMFLOAT3SE* pSource)
{
    __declspec(align(16)) uint32_t Result[4];
    uint32_t Mantissa;
    uint32_t Exponent, ExpBits;

    if (pSource->e == 0x1f) // INF or NAN
    {
        Result[0] = 0x7f800000 | (pSource->xm << 14);
        Result[1] = 0x7f800000 | (pSource->ym << 14);
        Result[2] = 0x7f800000 | (pSource->zm << 14);
    }
    else if (pSource->e != 0) // The values are all normalized
    {
        Exponent = pSource->e;

        ExpBits = (Exponent + 112) << 23;

        Mantissa = pSource->xm;
        Result[0] = ExpBits | (Mantissa << 14);

        Mantissa = pSource->ym;
        Result[1] = ExpBits | (Mantissa << 14);

        Mantissa = pSource->zm;
        Result[2] = ExpBits | (Mantissa << 14);
    }
    else
    {
        // X Channel
        Mantissa = pSource->xm;

        if (Mantissa != 0) // The value is denormalized
        {
            // Normalize the value in the resulting float
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[0] = ((Exponent + 112) << 23) | (Mantissa << 14);

        // Y Channel
        Mantissa = pSource->ym;

        if (Mantissa != 0) // The value is denormalized
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[1] = ((Exponent + 112) << 23) | (Mantissa << 14);

        // Z Channel
        Mantissa = pSource->zm;

        if (Mantissa != 0) // The value is denormalized
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[2] = ((Exponent + 112) << 23) | (Mantissa << 14);
    }

    return XMLoadFloat3A(reinterpret_cast<const XMFLOAT3A*>(&Result));
}
}
}
}   // namespace ns_DirectX_PackedVector_XMLoadFloat3SE

// @f4 0x141d46000  WindowsKits/8.0/include/um/directxpackedvector.inl:428
struct Color
{
    uint8_t red;
    uint8_t green;
};

__m128 DirectX_PackedVector_XMLoadUByte2(const Color* color)
{
    __m128 result;
    result.m128_f32[0] = (float)color->red;
    result.m128_f32[1] = (float)color->green;
    result.m128_f32[2] = 0.0f;
    result.m128_f32[3] = 0.0f;
    return result;
}

// @f4 0x141d46070  WindowsKits/8.0/include/um/directxpackedvector.inl:411
// The floating point view of a four-byte colour.  src: reasoned name
union ColorVector
{
    struct
    {
        float x;  // 0x00
        float y;  // 0x04
        float z;  // 0x08
        float w;  // 0x0c
    } f;
    __m128 v;
};

// Converts a colour byte to the 0..1 range.  src: reasoned name
extern "C" float real_3b808081;

// Converts the first two colour bytes to floats and clears the other two
// components.  src: reasoned name
__m128 DirectX_PackedVector_XMLoadUByteN2(const uint8_t* bytes)
{
    ColorVector result;
    result.f.z = 0.0f;
    result.f.w = 0.0f;
    result.f.x = bytes[0] * real_3b808081;
    result.f.y = bytes[1] * real_3b808081;
    return result.v;
}

// @f4 0x141d463e0  WindowsKits/8.0/include/um/directxpackedvector.inl:1689
namespace ns_DirectX_PackedVector_XMStoreFloat3PK {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3PK
{
    union
    {
        struct
        {
            uint32_t xm : 6;
            uint32_t xe : 5;
            uint32_t ym : 6;
            uint32_t ye : 5;
            uint32_t zm : 5;
            uint32_t ze : 5;
        };
        uint32_t v;
    };
};

void XMStoreFloat3PK(XMFLOAT3PK* pDestination, FXMVECTOR V);

// src: PC_PDB_2019 0x141d463e0
void XMStoreFloat3PK(XMFLOAT3PK* pDestination, FXMVECTOR V)
{
    __declspec(align(16)) uint32_t IValue[4];
    XMStoreFloat3A(reinterpret_cast<XMFLOAT3A*>(&IValue), V);

    uint32_t Result[3];

    // X & Y Channels (5-bit exponent, 6-bit mantissa)
    for (uint32_t j = 0; j < 2; ++j)
    {
        uint32_t Sign = IValue[j] & 0x80000000;
        uint32_t I = IValue[j] & 0x7FFFFFFF;

        if ((I & 0x7F800000) == 0x7F800000)
        {
            // INF or NAN
            Result[j] = 0x7c0;
            if ((I & 0x7FFFFF) != 0)
            {
                Result[j] = 0x7c0 | (((I >> 17) | (I > 11) | (I >> 6) | (I)) & 0x3f);
            }
            else if (Sign)
            {
                // -INF is clamped to 0 since 3PK is positive only
                Result[j] = 0;
            }
        }
        else if (Sign)
        {
            // 3PK is positive only, so clamp to zero
            Result[j] = 0;
        }
        else if (I > 0x477E0000U)
        {
            // The number is too large to be represented as a float11, set to max
            Result[j] = 0x7BF;
        }
        else
        {
            if (I < 0x38800000U)
            {
                // Too small for a normalized float11: convert it to a denormalized value
                uint32_t Shift = 113U - (I >> 23U);
                I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
            }
            else
            {
                // Rebias the exponent to represent the value as a normalized float11
                I += 0xC8000000U;
            }

            Result[j] = ((I + 0xFFFFU + ((I >> 17U) & 1U)) >> 17U) & 0x7ff;
        }
    }

    // Z Channel (5-bit exponent, 5-bit mantissa)
    uint32_t Sign = IValue[2] & 0x80000000;
    uint32_t I = IValue[2] & 0x7FFFFFFF;

    if ((I & 0x7F800000) == 0x7F800000)
    {
        // INF or NAN
        Result[2] = 0x3e0;
        if (I & 0x7FFFFF)
        {
            Result[2] = 0x3e0 | (((I >> 18) | (I > 13) | (I >> 3) | (I)) & 0x1f);
        }
        else if (Sign)
        {
            // -INF is clamped to 0 since 3PK is positive only
            Result[2] = 0;
        }
    }
    else if (Sign)
    {
        // 3PK is positive only, so clamp to zero
        Result[2] = 0;
    }
    else if (I > 0x477C0000U)
    {
        // The number is too large to be represented as a float10, set to max
        Result[2] = 0x3df;
    }
    else
    {
        if (I < 0x38800000U)
        {
            // Too small for a normalized float10: convert it to a denormalized value
            uint32_t Shift = 113U - (I >> 23U);
            I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
        }
        else
        {
            // Rebias the exponent to represent the value as a normalized float10
            I += 0xC8000000U;
        }

        Result[2] = ((I + 0x1FFFFU + ((I >> 18U) & 1U)) >> 18U) & 0x3ff;
    }

    // Pack Result into memory
    pDestination->v = (Result[0] & 0x7ff) | ((Result[1] & 0x7ff) << 11) | ((Result[2] & 0x3ff) << 22);
}
}
}
}   // namespace ns_DirectX_PackedVector_XMStoreFloat3PK

// @f4 0x141d465b0  WindowsKits/8.0/include/um/directxpackedvector.inl:1805
namespace ns_DirectX_PackedVector_XMStoreFloat3SE {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3SE
{
    union
    {
        struct
        {
            uint32_t xm : 9;
            uint32_t ym : 9;
            uint32_t zm : 9;
            uint32_t e : 5;
        };
        uint32_t v;
    };
};

void XMStoreFloat3SE(XMFLOAT3SE* pDestination, FXMVECTOR V);

// src: PC_PDB_2019 0x141d465b0
void XMStoreFloat3SE(XMFLOAT3SE* pDestination, FXMVECTOR V)
{
    __declspec(align(16)) uint32_t IValue[4];
    XMStoreFloat3A(reinterpret_cast<XMFLOAT3A*>(&IValue), V);

    uint32_t Frac[3];
    uint32_t Exp[3];

    for (uint32_t j = 0; j < 3; ++j)
    {
        uint32_t Sign = IValue[j] & 0x80000000;
        uint32_t I = IValue[j] & 0x7FFFFFFF;

        if ((I & 0x7F800000) == 0x7F800000)
        {
            Exp[j] = 0x1f;
            if ((I & 0x7FFFFF) != 0)
            {
                Frac[j] = ((I >> 14) | (I > 5) | (I)) & 0x1ff;
            }
            else if (Sign)
            {
                Exp[j] = Frac[j] = 0;
            }
        }
        else if (Sign)
        {
            Exp[j] = Frac[j] = 0;
        }
        else if (I > 0x477FC000U)
        {
            Exp[j] = 0x1e;
            Frac[j] = 0x1ff;
        }
        else
        {
            if (I < 0x38800000U)
            {
                uint32_t Shift = 113U - (I >> 23U);
                I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
            }
            else
            {
                I += 0xC8000000U;
            }

            uint32_t T = ((I + 0x1FFFU + ((I >> 14U) & 1U)) >> 14U) & 0x3fff;

            Exp[j] = (T & 0x3E00) >> 9;
            Frac[j] = T & 0x1ff;
        }
    }

    uint32_t T = XMMax(Exp[0], XMMax(Exp[1], Exp[2]));

    Frac[0] = Frac[0] >> (T - Exp[0]);
    Frac[1] = Frac[1] >> (T - Exp[1]);
    Frac[2] = Frac[2] >> (T - Exp[2]);

    pDestination->xm = Frac[0];
    pDestination->ym = Frac[1];
    pDestination->zm = Frac[2];
    pDestination->e = T;
}
}
}
}   // namespace ns_DirectX_PackedVector_XMStoreFloat3SE

// @f4 0x141d46740  WindowsKits/8.0/include/um/directxpackedvector.inl:1888
namespace ns_DirectX_PackedVector_XMStoreHalf4 {
// src: PC_PDB_2019 0x141d46740
// src: DirectXMath mar2013 DirectXPackedVector.inl

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};

namespace PackedVector
{

struct XMHALF4
{
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

uint16_t XMConvertFloatToHalf(float Value);

void XMStoreHalf4(XMHALF4* pDestination, FXMVECTOR V)
{
    XMFLOAT4A t;
    _mm_store_ps(&t.x, V);

    pDestination->x = XMConvertFloatToHalf(t.x);
    pDestination->y = XMConvertFloatToHalf(t.y);
    pDestination->z = XMConvertFloatToHalf(t.z);
    pDestination->w = XMConvertFloatToHalf(t.w);
}

}

}
}   // namespace ns_DirectX_PackedVector_XMStoreHalf4

// @f4 0x141d46d30  VC/Memory:1442
namespace ns_std_unique_ptr_m128_aligned_deleter_Delete {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void std_unique_ptr_m128_aligned_deleter_Delete(void** self)
{
    void* ptr = *self;
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
    }
}
}   // namespace ns_std_unique_ptr_m128_aligned_deleter_Delete
