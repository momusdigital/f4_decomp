// Functions of bsgraphics/win32/directxtex/DirectXTexMisc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <memory>
#include <dxgiformat.h>
#include <new>

// @f4 0x141d46da0  bsgraphics/win32/directxtex/DirectXTexMisc.cpp:97
namespace ns_DirectX_CopyRectangle {
// src: PC_PDB_2019 0x141d46da0
// src: DirectXTex (MIT, Microsoft) DirectXTexMisc.cpp, 2012 release: CopyRectangle

void* ourMemalign(unsigned int auiAlignment, size_t asSize);

namespace DirectX {

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct Rect {
  size_t x;
  size_t y;
  size_t w;
  size_t h;
};

inline bool IsCompressed( DXGI_FORMAT fmt )
{
    switch ( fmt )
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

// the game's aligned free goes to its memory manager
struct aligned_deleter {
  void operator()(void* p) { MemoryManager::Instance().Deallocate(p, true); }
};

typedef std::unique_ptr<__m128, aligned_deleter> ScopedAlignedArrayXMVECTOR;

size_t BitsPerPixel(DXGI_FORMAT fmt);
bool _LoadScanline(__m128* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
void _ConvertScanline(__m128* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, DWORD flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

HRESULT CopyRectangle( const Image& srcImage, const Rect& srcRect, const Image& dstImage, DWORD filter, size_t xOffset, size_t yOffset )
{
    if ( !srcImage.pixels || !dstImage.pixels )
        return E_POINTER;

    if ( IsCompressed( srcImage.format ) || IsCompressed( dstImage.format ) )
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );

    // Validate rectangle/offset
    if ( !srcRect.w || !srcRect.h || ( (srcRect.x + srcRect.w) > srcImage.width ) || ( (srcRect.y + srcRect.h) > srcImage.height ) )
    {
        return E_INVALIDARG;
    }

    if ( ( (xOffset + srcRect.w) > dstImage.width ) || ( (yOffset + srcRect.h) > dstImage.height ) )
    {
        return E_INVALIDARG;
    }

    // Compute source bytes-per-pixel
    size_t sbpp = BitsPerPixel( srcImage.format );
    if ( !sbpp )
        return E_FAIL;

    if ( sbpp < 8 )
    {
        // We don't support monochrome (DXGI_FORMAT_R1_UNORM)
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    const uint8_t* pEndSrc = srcImage.pixels + srcImage.rowPitch*srcImage.height;
    const uint8_t* pEndDest = dstImage.pixels + dstImage.rowPitch*dstImage.height;

    // Round to bytes
    sbpp = ( sbpp + 7 ) / 8;

    const uint8_t* pSrc = srcImage.pixels + (srcRect.y * srcImage.rowPitch) + (srcRect.x * sbpp);

    if ( srcImage.format == dstImage.format )
    {
        // Direct copy case (avoid intermediate conversions)
        uint8_t* pDest = dstImage.pixels + (yOffset * dstImage.rowPitch) + (xOffset * sbpp);
        const size_t copyW = srcRect.w * sbpp;
        for( size_t h=0; h < srcRect.h; ++h )
        {
            if ( ( (pSrc+copyW) > pEndSrc ) || (pDest > pEndDest) )
                return E_FAIL;

            memcpy_s( pDest, pEndDest - pDest, pSrc, copyW );

            pSrc += srcImage.rowPitch;
            pDest += dstImage.rowPitch;
        }

        return S_OK;
    }

    // Compute destination bytes-per-pixel (not the same format as source)
    size_t dbpp = BitsPerPixel( dstImage.format );
    if ( !dbpp )
        return E_FAIL;

    if ( dbpp < 8 )
    {
        // We don't support monochrome (DXGI_FORMAT_R1_UNORM)
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    // Round to bytes
    dbpp = ( dbpp + 7 ) / 8;

    uint8_t* pDest = dstImage.pixels + (yOffset * dstImage.rowPitch) + (xOffset * dbpp);

    ScopedAlignedArrayXMVECTOR scanline( reinterpret_cast<__m128*>( ourMemalign( 16, sizeof(__m128)*srcRect.w ) ) );
    if ( !scanline )
        return E_OUTOFMEMORY;

    const size_t copyS = srcRect.w * sbpp;
    const size_t copyD = srcRect.w * dbpp;

    for( size_t h=0; h < srcRect.h; ++h )
    {
        if ( ( (pSrc+copyS) > pEndSrc) || ((pDest+copyD) > pEndDest) )
            return E_FAIL;

        if ( !_LoadScanline( scanline.get(), srcRect.w, pSrc, copyS, srcImage.format ) )
            return E_FAIL;

        _ConvertScanline( scanline.get(), srcRect.w, dstImage.format, srcImage.format, filter );

        if ( !_StoreScanline( pDest, copyD, dstImage.format, scanline.get(), srcRect.w ) )
            return E_FAIL;

        pSrc += srcImage.rowPitch;
        pDest += dstImage.rowPitch;
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_CopyRectangle

// @f4 0x141d47120  bsgraphics/win32/directxtex/DirectXTexMisc.cpp:201
namespace ns_DirectX_ComputeMSE_Image {
// src: PC_PDB_2019 0x141d47120 DirectX::ComputeMSE (BSGraphics/Win32/DirectXTex/DirectXTexMisc.cpp)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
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
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

inline bool IsCompressed(DXGI_FORMAT fmt)
{
  switch (fmt) {
  case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78:
  case 79: case 80: case 81: case 82: case 83: case 84:
  case 94: case 95: case 96: case 97: case 98: case 99:
    return true;
  default:
    return false;
  }
}

long Decompress(const Image& cImage, DXGI_FORMAT format, ScratchImage& image);
long ComputeMSE(const Image& image1, const Image& image2, float& mse, float* mseV);
}

// static _ComputeMSE
long DirectX_ComputeMSE(const DirectX::Image& image1, const DirectX::Image& image2, float& mse, float* mseV);

namespace DirectX {
long ComputeMSE(const Image& image1, const Image& image2, float& mse, float* mseV)
{
  if (!image1.pixels || !image2.pixels)
    return (long)0x80004003;

  if (image1.width != image2.width || image1.height != image2.height)
    return (long)0x80070057;

  if (IsCompressed(image1.format)) {
    if (IsCompressed(image2.format)) {
      ScratchImage temp1;
      long hr = Decompress(image1, DXGI_FORMAT_R32G32B32A32_FLOAT, temp1);
      if (hr < 0)
        return hr;

      ScratchImage temp2;
      hr = Decompress(image2, DXGI_FORMAT_R32G32B32A32_FLOAT, temp2);
      if (hr < 0)
        return hr;

      const Image* img1 = temp1.GetImage(0, 0, 0);
      const Image* img2 = temp2.GetImage(0, 0, 0);
      if (!img1 || !img2)
        return (long)0x80004003;

      return DirectX_ComputeMSE(*img1, *img2, mse, mseV);
    } else {
      ScratchImage temp;
      long hr = Decompress(image1, DXGI_FORMAT_R32G32B32A32_FLOAT, temp);
      if (hr < 0)
        return hr;

      const Image* img = temp.GetImage(0, 0, 0);
      if (!img)
        return (long)0x80004003;

      return DirectX_ComputeMSE(*img, image2, mse, mseV);
    }
  } else {
    if (IsCompressed(image2.format)) {
      ScratchImage temp;
      long hr = Decompress(image2, DXGI_FORMAT_R32G32B32A32_FLOAT, temp);
      if (hr < 0)
        return hr;

      const Image* img = temp.GetImage(0, 0, 0);
      if (!img)
        return (long)0x80004003;

      return DirectX_ComputeMSE(image1, *img, mse, mseV);
    } else {
      return DirectX_ComputeMSE(image1, image2, mse, mseV);
    }
  }
}
}
}   // namespace ns_DirectX_ComputeMSE_Image

// @f4 0x141d473a0  bsgraphics/win32/directxtex/DirectXTexMisc.cpp:28
namespace ns_DirectX_ComputeMSE_DirectXTexMisc {
// src: PC_PDB_2019 0x141d473a0
// src: DirectXTex jan2013 DirectXTexMisc.cpp, _ComputeMSE (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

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

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);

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

long _ComputeMSE(const Image& image1, const Image& image2, float& mse, float* mseV)
{
    if (!image1.pixels || !image2.pixels)
        return 0x80004003;

    const size_t width = image1.width;

    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::GetSingleton().Allocate((sizeof(XMVECTOR) * width) * 2, 16, true)));
    if (!scanline)
        return 0x8007000e;

    const uint8_t* pSrc1 = image1.pixels;
    const size_t rowPitch1 = image1.rowPitch;

    const uint8_t* pSrc2 = image2.pixels;
    const size_t rowPitch2 = image2.rowPitch;

    XMVECTOR acc = _mm_setzero_ps();

    for (size_t h = 0; h < image1.height; ++h)
    {
        XMVECTOR* ptr1 = scanline.get();
        if (!_LoadScanline(ptr1, width, pSrc1, rowPitch1, image1.format))
            return 0x80004005;

        XMVECTOR* ptr2 = scanline.get() + width;
        if (!_LoadScanline(ptr2, width, pSrc2, rowPitch2, image2.format))
            return 0x80004005;

        for (size_t i = 0; i < width; ++i, ++ptr1, ++ptr2)
        {
            XMVECTOR v = _mm_sub_ps(*ptr1, *ptr2);
            XMVECTOR vv = _mm_mul_ps(v, v);
            acc = _mm_add_ps(vv, acc);
        }

        pSrc1 += rowPitch1;
        pSrc2 += rowPitch2;
    }

    XMVECTOR d = _mm_set_ps1(float(image1.width * image1.height));
    XMVECTOR v = _mm_div_ps(acc, d);
    if (mseV)
    {
        _mm_storeu_ps(mseV, v);
        mse = mseV[0] + mseV[1] + mseV[2] + mseV[3];
    }
    else
    {
        float t[4];
        _mm_storeu_ps(t, v);
        mse = t[0] + t[1] + t[2] + t[3];
    }

    return 0;
}

}
}   // namespace ns_DirectX_ComputeMSE_DirectXTexMisc
