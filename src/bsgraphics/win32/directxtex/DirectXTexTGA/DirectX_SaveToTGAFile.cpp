// src: PC_PDB_2019 0x141d3be10
// src: DirectXTex (MIT, Microsoft) DirectXTexTGA.cpp, 2012 release: SaveToTGAFile
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <memory>
#include <dxgiformat.h>

// the game's array delete goes to its memory manager
inline void operator delete[](void* apMemory) {
  MemoryManager::Instance().Deallocate(apMemory, false);
}

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TGA_HEADER {
  uint8_t bIDLength;
  uint8_t bColorMapType;
  uint8_t bImageType;
  uint8_t wColorMapFirstLo, wColorMapFirstHi;
  uint8_t wColorMapLengthLo, wColorMapLengthHi;
  uint8_t bColorMapSize;
  uint8_t wXOriginLo, wXOriginHi;
  uint8_t wYOriginLo, wYOriginHi;
  uint8_t wWidthLo, wWidthHi;
  uint8_t wHeightLo, wHeightHi;
  uint8_t bBitsPerPixel;
  uint8_t bDescriptor;
};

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

class Blob {
public:
  Blob() : _buffer(0), _size(0) {}
  ~Blob() { Release(); }
  void Release();
  void* GetBufferPointer() const { return _buffer; }
  size_t GetBufferSize() const { return _size; }

private:
  void* _buffer;
  size_t _size;
};


enum CONVERSION_FLAGS { CONV_FLAGS_SWIZZLE = 0x10000, CONV_FLAGS_888 = 0x20000 };
enum CP_FLAGS { CP_FLAGS_NONE = 0x0 };
enum TEXP_SCANLINE_FLAGS { TEXP_SCANLINE_NONE = 0 };

struct handle_closer {
  void operator()(HANDLE h) {
    if (h)
      CloseHandle(h);
  }
};

typedef std::unique_ptr<void, handle_closer> ScopedHandle;

inline HANDLE safe_handle(HANDLE h) {
  return (h == INVALID_HANDLE_VALUE) ? 0 : h;
}

inline static int _EncodeTGAHeader(const ::Image& image, TGA_HEADER& header, unsigned int& convFlags) {
  memset(&header, 0, sizeof(TGA_HEADER));
  if ((image.width > 0xFFFF) || (image.height > 0xFFFF))
    return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
  *&header.wWidthLo = static_cast<uint16_t>(image.width);
  *&header.wHeightLo = static_cast<uint16_t>(image.height);
  switch (image.format) {
  case DXGI_FORMAT_R8G8B8A8_UNORM:
  case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
    header.bImageType = 2;
    header.bBitsPerPixel = 32;
    header.bDescriptor = 0x20 | 8;
    convFlags |= CONV_FLAGS_SWIZZLE;
    break;
  case DXGI_FORMAT_B8G8R8A8_UNORM:
  case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
    header.bImageType = 2;
    header.bBitsPerPixel = 32;
    header.bDescriptor = 0x20 | 8;
    break;
  case DXGI_FORMAT_B8G8R8X8_UNORM:
  case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
    header.bImageType = 2;
    header.bBitsPerPixel = 24;
    header.bDescriptor = 0x20;
    convFlags |= CONV_FLAGS_888;
    break;
  case DXGI_FORMAT_R8_UNORM:
  case DXGI_FORMAT_A8_UNORM:
    header.bImageType = 3;
    header.bBitsPerPixel = 8;
    header.bDescriptor = 0x20;
    break;
  case DXGI_FORMAT_B5G5R5A1_UNORM:
    header.bImageType = 2;
    header.bBitsPerPixel = 16;
    header.bDescriptor = 0x20 | 1;
    break;
  default:
    return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
  }
  return S_OK;
}
void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, DWORD flags);
HRESULT SaveToTGAMemory(const Image& image, Blob& blob);
void _Copy24bppScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize);
void _SwizzleScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, DWORD flags);
void _CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, DWORD flags);

HRESULT SaveToTGAFile( const Image& image, LPCWSTR szFile )
{
    if ( !szFile )
        return E_INVALIDARG;

    if ( !image.pixels )
        return E_POINTER;

    TGA_HEADER tga_header;
    unsigned int convFlags = 0;
    HRESULT hr = _EncodeTGAHeader( reinterpret_cast<const ::Image&>(image), tga_header, convFlags );
    if ( FAILED(hr) )
        return hr;

    // Create file and write header
    ScopedHandle hFile( safe_handle( CreateFileW( szFile, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0 ) ) );

    if ( !hFile )
    {
        return HRESULT_FROM_WIN32( GetLastError() );
    }

    // Determine size for TGA pixel data
    size_t rowPitch, slicePitch;
    if ( convFlags & CONV_FLAGS_888 )
    {
        rowPitch = image.width * 3;
        slicePitch = image.height * rowPitch;
    }
    else
    {
        ComputePitch( image.format, image.width, image.height, rowPitch, slicePitch, CP_FLAGS_NONE );
    }

    if ( slicePitch < 65535 )
    {
        // For small images, it is better to create an in-memory file and write it out
        Blob blob;

        hr = SaveToTGAMemory( image, blob );
        if ( FAILED(hr) )
            return hr;

        // Write blob
        const DWORD bytesToWrite = static_cast<DWORD>( blob.GetBufferSize() );
        DWORD bytesWritten;
        if ( !WriteFile( hFile.get(), blob.GetBufferPointer(), bytesToWrite,
                         &bytesWritten, 0 ) )
        {
            return HRESULT_FROM_WIN32( GetLastError() );
        }

        if ( bytesWritten != bytesToWrite )
        {
            return E_FAIL;
        }
    }
    else
    {
        // Otherwise, write the image one scanline at a time...
        std::unique_ptr<uint8_t[]> temp( new uint8_t[ rowPitch ] );
        if ( !temp )
            return E_OUTOFMEMORY;

        // Write header
        DWORD bytesWritten;
        if ( !WriteFile( hFile.get(), &tga_header, sizeof(TGA_HEADER), &bytesWritten, 0 ) )
        {
            return HRESULT_FROM_WIN32( GetLastError() );
        }

        if ( bytesWritten != sizeof(TGA_HEADER) )
            return E_FAIL;

        // Write pixels
        const uint8_t* pPixels = image.pixels;

        for( size_t y = 0; y < image.height; ++y )
        {
            // Copy pixels
            if ( convFlags & CONV_FLAGS_888 )
            {
                _Copy24bppScanline( temp.get(), rowPitch, pPixels, image.rowPitch );
            }
            else if ( convFlags & CONV_FLAGS_SWIZZLE )
            {
                _SwizzleScanline( temp.get(), rowPitch, pPixels, image.rowPitch, image.format, TEXP_SCANLINE_NONE );
            }
            else
            {
                _CopyScanline( temp.get(), rowPitch, pPixels, image.rowPitch, image.format, TEXP_SCANLINE_NONE );
            }

            pPixels += image.rowPitch;

            if ( !WriteFile( hFile.get(), temp.get(), static_cast<DWORD>( rowPitch ), &bytesWritten, 0 ) )
            {
                return HRESULT_FROM_WIN32( GetLastError() );
            }

            if ( bytesWritten != rowPitch )
                return E_FAIL;
        }
    }

    return S_OK;
}

}
