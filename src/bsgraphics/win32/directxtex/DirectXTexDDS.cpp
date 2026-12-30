// Functions of bsgraphics/win32/directxtex/DirectXTexDDS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <windows.h>
#include <dxgiformat.h>
#include <ole2.h>
#include <wincodec.h>
#include <memory>
#include <algorithm>
#include "shared/TexMetadata.h"

// @f4 0x141d388a0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:1154
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), GetMetadataFromDDSMemory
// in DirectXTexDDS.cpp: checks the arguments, then decodes the DDS header with no conversion flags.

struct TexMetadata;

// _DecodeDDSHeader
long DirectX_DecodeDDSHeader(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata, uint32_t* convFlags);

long DirectX_GetMetadataFromDDSMemory(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata)
{
    if (!source || size == 0)
        return 0x80070057; // E_INVALIDARG

    return DirectX_DecodeDDSHeader(source, size, flags, metadata, 0);
}

// @f4 0x141d38a30  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:1224
namespace ns_DirectX_LoadFromDDSMemory {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), LoadFromDDSMemory
// in DirectXTexDDS.cpp: decodes a DDS file held in memory into a scratch image.

typedef long HRESULT;

struct Image;

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void DirectX_ScratchImage_Release(ScratchImage* images);                             // ScratchImage::Release
HRESULT DirectX_ScratchImage_Initialize(ScratchImage* images, const TexMetadata& mdata); // ScratchImage::Initialize
HRESULT DirectX_DecodeDDSHeader(const void* source, size_t size, uint32_t flags, TexMetadata& metadata, uint32_t* convFlags); // _DecodeDDSHeader
HRESULT DirectX_CopyImage(const void* pixels, size_t size, const TexMetadata& metadata, uint32_t cpFlags,
    uint32_t convFlags, const uint32_t* pal8, const ScratchImage& image); // _CopyImage

HRESULT DirectX_LoadFromDDSMemory(const void* pSource, size_t size, unsigned long flags, TexMetadata* metadata, ScratchImage& image)
{
    if (!pSource || size == 0)
        return 0x80070057; // E_INVALIDARG

    DirectX_ScratchImage_Release(&image);

    uint32_t convFlagsOut = 0;
    TexMetadata mdata;
    HRESULT hr = DirectX_DecodeDDSHeader(pSource, size, flags, mdata, &convFlagsOut);
    if (hr < 0)
        return hr;
    uint32_t convFlags = convFlagsOut;

    size_t offset = sizeof(uint32_t) + 124; // magic + DDS_HEADER
    if (convFlags & 0x10000) // CONV_FLAGS_DX10
        offset += 20;        // DDS_HEADER_DXT10

    const uint32_t* pal8 = 0;
    if (convFlags & 0x8) // CONV_FLAGS_PAL8
    {
        pal8 = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(pSource) + offset);
        offset += (256 * sizeof(uint32_t));
        if (size < offset)
            return 0x80004005; // E_FAIL
    }

    hr = DirectX_ScratchImage_Initialize(&image, mdata);
    if (hr < 0)
        return hr;

    const void* pPixels = reinterpret_cast<const uint8_t*>(pSource) + offset;
    hr = DirectX_CopyImage(pPixels, size - offset, mdata, (flags & 0x1 /* DDS_FLAGS_LEGACY_DWORD */) ? 0x1 : 0,
        convFlags, pal8, image);
    if (hr < 0)
    {
        DirectX_ScratchImage_Release(&image);
        return hr;
    }
    if (metadata)
        memcpy(metadata, &mdata, sizeof(TexMetadata));

    return 0;
}
}   // namespace ns_DirectX_LoadFromDDSMemory

// @f4 0x141d390c0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:1450
namespace ns_DirectX_SaveToDDSMemory {
// src: PC_PDB_2019 0x141d390c0
// src: DirectXTex (MIT, Microsoft) DirectXTexDDS.cpp, 2012 release: SaveToDDSMemory

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  int format;
  TEX_DIMENSION dimension;
};

struct Image {
  size_t width;
  size_t height;
  int format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class Blob {
public:
  HRESULT Initialize(size_t size);
  void Release();
  void* GetBufferPointer() const { return _buffer; }
  size_t GetBufferSize() const { return _size; }

private:
  void* _buffer;
  size_t _size;
};

__declspec(noalias) HRESULT _EncodeDDSHeader(const TexMetadata& metadata, DWORD flags, void* pDestination, size_t maxsize, size_t& required);   // Q14: noalias chosen for the bytes

HRESULT SaveToDDSMemory( const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, Blob& blob )
{
    if ( !images || (nimages == 0) )
        return E_INVALIDARG;

    // Determine memory required
    size_t required = 0;
    HRESULT hr = _EncodeDDSHeader( metadata, flags, 0, 0, required );
    if ( FAILED(hr) )
        return hr;

    for( size_t i = 0; i < nimages; ++i )
    {
        required += images[ i ].slicePitch;
        if ( !images[ i ].pixels )
            return E_POINTER;
    }


    blob.Release();

    hr = blob.Initialize( required );
    if ( FAILED(hr) )
        return hr;

    uint8_t* pDestination = reinterpret_cast<uint8_t*>( blob.GetBufferPointer() );

    hr = _EncodeDDSHeader( metadata, flags, pDestination, blob.GetBufferSize(), required );
    if ( FAILED(hr) )
    {
        blob.Release();
        return hr;
    }

    size_t remaining = blob.GetBufferSize() - required;
    pDestination += required;

    if ( !remaining )
    {
        blob.Release();
        return E_FAIL;
    }

    switch( metadata.dimension )
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        {
            size_t index = 0;
            for( size_t item = 0; item < metadata.arraySize; ++item )
            {
                for( size_t level = 0; level < metadata.mipLevels; ++level )
                {
                    if ( index >= nimages )
                    {
                        blob.Release();
                        return E_FAIL;
                    }

                    size_t pixsize = images[ index ].slicePitch;
                    if ( memcpy_s( pDestination, remaining, images[ index ].pixels, pixsize ) )
                    {
                        blob.Release();
                        return E_FAIL;
                    }
                    pDestination += pixsize;
                    remaining -= pixsize;

                    ++index;
                }
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        {
            if ( metadata.arraySize != 1 )
            {
                blob.Release();
                return E_FAIL;
            }

            size_t d = metadata.depth;

            size_t index = 0;
            for( size_t level = 0; level < metadata.mipLevels; ++level )
            {
                for( size_t slice = 0; slice < d; ++slice )
                {
                    if ( index >= nimages )
                    {
                        blob.Release();
                        return E_FAIL;
                    }

                    size_t pixsize = images[ index ].slicePitch;
                    if ( memcpy_s( pDestination, remaining, images[ index ].pixels, pixsize ) )
                    {
                        blob.Release();
                        return E_FAIL;
                    }
                    pDestination += pixsize;
                    remaining -= pixsize;

                    ++index;
                }

                if ( d > 1 )
                    d >>= 1;
            }
        }
        break;

    default:
        blob.Release();
        return E_FAIL;
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_SaveToDDSMemory

// @f4 0x141d393a0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:1577
namespace ns_DirectX_SaveToDDSFile_uint64 {
// src: PC_PDB_2019 0x141d393a0
// src: DirectXTex (MIT, Microsoft) DirectXTexDDS.cpp, 2012 release: SaveToDDSFile

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  int format;
  TEX_DIMENSION dimension;
};

struct Image {
  size_t width;
  size_t height;
  int format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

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

__declspec(noalias) HRESULT _EncodeDDSHeader(const TexMetadata& metadata, DWORD flags, void* pDestination, size_t maxsize, size_t& required);   // Q14: noalias chosen for the bytes

HRESULT SaveToDDSFile(const Image* images, size_t nimages, const TexMetadata& metadata, DWORD flags, const wchar_t* szFile) {
  if (!szFile)
    return E_INVALIDARG;

  const size_t MAX_HEADER_SIZE = 4 + 124 + 20;
  uint8_t header[MAX_HEADER_SIZE];
  size_t required;
  HRESULT hr = _EncodeDDSHeader(metadata, flags, header, MAX_HEADER_SIZE, required);
  if (FAILED(hr))
    return hr;

  ScopedHandle hFile(safe_handle(CreateFileW(szFile, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0)));
  if (!hFile) {
    return HRESULT_FROM_WIN32(GetLastError());
  }

  DWORD bytesWritten;
  if (!WriteFile(hFile.get(), header, static_cast<DWORD>(required), &bytesWritten, 0)) {
    return HRESULT_FROM_WIN32(GetLastError());
  }

  if (bytesWritten != required) {
    return E_FAIL;
  }

  switch (metadata.dimension) {
  case TEX_DIMENSION_TEXTURE1D:
  case TEX_DIMENSION_TEXTURE2D: {
    size_t index = 0;
    for (size_t item = 0; item < metadata.arraySize; ++item) {
      for (size_t level = 0; level < metadata.mipLevels; ++level, ++index) {
        if (index >= nimages)
          return E_FAIL;

        if (!images[index].pixels)
          return E_POINTER;

        size_t pixsize = images[index].slicePitch;

        if (!WriteFile(hFile.get(), images[index].pixels, static_cast<DWORD>(pixsize), &bytesWritten, 0)) {
          return HRESULT_FROM_WIN32(GetLastError());
        }

        if (bytesWritten != pixsize) {
          return E_FAIL;
        }
      }
    }
  } break;

  case TEX_DIMENSION_TEXTURE3D: {
    if (metadata.arraySize != 1)
      return E_FAIL;

    size_t d = metadata.depth;

    size_t index = 0;
    for (size_t level = 0; level < metadata.mipLevels; ++level) {
      for (size_t slice = 0; slice < d; ++slice, ++index) {
        if (index >= nimages)
          return E_FAIL;

        if (!images[index].pixels)
          return E_POINTER;

        size_t pixsize = images[index].slicePitch;

        if (!WriteFile(hFile.get(), images[index].pixels, static_cast<DWORD>(pixsize), &bytesWritten, 0)) {
          return HRESULT_FROM_WIN32(GetLastError());
        }

        if (bytesWritten != pixsize) {
          return E_FAIL;
        }
      }

      if (d > 1)
        d >>= 1;
    }
  } break;

  default:
    return E_FAIL;
  }

  return S_OK;
}

}
}   // namespace ns_DirectX_SaveToDDSFile_uint64

// @f4 0x141d396a0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:426
namespace ns_DirectX_EncodeDDSHeader {
enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R32G32_FLOAT = 16,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R16G16_UNORM = 35,
    DXGI_FORMAT_R32_FLOAT = 41,
    DXGI_FORMAT_R8G8_UNORM = 49,
    DXGI_FORMAT_R16_FLOAT = 54,
    DXGI_FORMAT_R16_UNORM = 56,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_A8_UNORM = 65,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct DDS_PIXELFORMAT {
    uint32_t size;
    uint32_t flags;
    uint32_t fourCC;
    uint32_t RGBBitCount;
    uint32_t RBitMask;
    uint32_t GBitMask;
    uint32_t BBitMask;
    uint32_t ABitMask;
};

struct DDS_HEADER {
    uint32_t size;
    uint32_t flags;
    uint32_t height;
    uint32_t width;
    uint32_t pitchOrLinearSize;
    uint32_t depth;
    uint32_t mipMapCount;
    uint32_t reserved1[11];
    DDS_PIXELFORMAT ddspf;
    uint32_t caps;
    uint32_t caps2;
    uint32_t caps3;
    uint32_t caps4;
    uint32_t reserved2;
};

struct DDS_HEADER_DXT10 {
    DXGI_FORMAT dxgiFormat;
    uint32_t resourceDimension;
    uint32_t miscFlag;
    uint32_t arraySize;
    uint32_t miscFlags2;
};

extern "C" {
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DXT1;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DXT3;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DXT5;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC4_UNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC4_SNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC5_UNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_BC5_SNORM;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_R8G8_B8G8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_G8R8_G8B8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8R8G8B8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_X8R8G8B8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8B8G8R8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_G16R16;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_R5G6B5;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A1R5G5B5;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_L8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_L16;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8L8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_A8;
    extern const DDS_PIXELFORMAT DirectX_DDSPF_DX10;
}

namespace DirectX {

enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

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

void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags);

static __forceinline bool IsCompressed(DXGI_FORMAT fmt) {
    return (fmt >= DXGI_FORMAT_BC1_TYPELESS && fmt <= DXGI_FORMAT_BC5_SNORM) ||
           (fmt >= DXGI_FORMAT_BC6H_TYPELESS && fmt <= DXGI_FORMAT_BC7_UNORM_SRGB);
}

// src: PC_PDB_2019 0x141d396a0
long _EncodeDDSHeader(const TexMetadata& metadata, unsigned long flags, void* pDestination, size_t maxsize, size_t& required) {
    if (metadata.arraySize > 1) {
        if ((metadata.arraySize != 6) || (metadata.dimension != TEX_DIMENSION_TEXTURE2D) || !(metadata.miscFlags & 4)) {
            flags |= 0x10000;
        }
    }

    DDS_PIXELFORMAT ddpf = { 0 };
    if (!(flags & 0x10000)) {
        switch (metadata.format) {
            case DXGI_FORMAT_R8G8B8A8_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8B8G8R8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R16G16_UNORM:          memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_G16R16, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R8G8_UNORM:            memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8L8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R16_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_L16, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R8_UNORM:              memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_L8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_A8_UNORM:              memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_R8G8_B8G8_UNORM:       memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_R8G8_B8G8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_G8R8_G8B8_UNORM:       memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_G8R8_G8B8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC1_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_DXT1, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC2_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_DXT3, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC3_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_DXT5, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC4_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC4_UNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC4_SNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC4_SNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC5_UNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC5_UNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_BC5_SNORM:             memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_BC5_SNORM, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B5G6R5_UNORM:          memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_R5G6B5, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B5G5R5A1_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A1R5G5B5, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B8G8R8A8_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_A8R8G8B8, sizeof(DDS_PIXELFORMAT)); break;
            case DXGI_FORMAT_B8G8R8X8_UNORM:        memcpy_s(&ddpf, sizeof(ddpf), &DirectX_DDSPF_X8R8G8B8, sizeof(DDS_PIXELFORMAT)); break;

            case DXGI_FORMAT_R32G32B32A32_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 116;
                break;
            case DXGI_FORMAT_R16G16B16A16_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 113;
                break;
            case DXGI_FORMAT_R16G16B16A16_UNORM:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 36;
                break;
            case DXGI_FORMAT_R16G16B16A16_SNORM:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 110;
                break;
            case DXGI_FORMAT_R32G32_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 115;
                break;
            case DXGI_FORMAT_R16G16_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 112;
                break;
            case DXGI_FORMAT_R32_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 114;
                break;
            case DXGI_FORMAT_R16_FLOAT:
                ddpf.size = sizeof(ddpf); ddpf.flags = 0x4; ddpf.fourCC = 111;
                break;
            default:
                break;
        }
    }

    required = sizeof(uint32_t) + sizeof(DDS_HEADER);
    if (ddpf.size == 0) {
        required += sizeof(DDS_HEADER_DXT10);
    }

    if (!pDestination) {
        return 0;
    }

    if (maxsize < required) {
        return static_cast<long>(0x8007007Au);
    }

    *reinterpret_cast<uint32_t*>(pDestination) = 0x20534444u;
    DDS_HEADER* header = reinterpret_cast<DDS_HEADER*>(reinterpret_cast<uint8_t*>(pDestination) + sizeof(uint32_t));
    memset(header, 0, sizeof(DDS_HEADER));
    header->size = sizeof(DDS_HEADER);
    header->flags = 0x1007u;
    header->caps = 0x1000u;

    if (metadata.mipLevels > 0) {
        header->flags |= 0x20000u;
        if (metadata.mipLevels > 0xFFFFFFFFu) {
            return static_cast<long>(0x80070057u);
        }
        header->mipMapCount = static_cast<uint32_t>(metadata.mipLevels);
        if (header->mipMapCount > 1) {
            header->caps |= 0x400008u;
        }
    }

    switch (metadata.dimension) {
        case TEX_DIMENSION_TEXTURE1D:
            if (metadata.height > 0xFFFFFFFFu) {
                return static_cast<long>(0x80070057u);
            }
            header->height = static_cast<uint32_t>(metadata.height);
            header->depth = 1;
            header->width = 1;
            break;

        case TEX_DIMENSION_TEXTURE2D:
            if (metadata.height > 0xFFFFFFFFu || metadata.width > 0xFFFFFFFFu) {
                return static_cast<long>(0x80070057u);
            }
            header->height = static_cast<uint32_t>(metadata.height);
            header->width = static_cast<uint32_t>(metadata.width);
            header->depth = 1;
            if (metadata.miscFlags & 4) {
                header->caps |= 0x8u;
                header->caps2 |= 0xFE00u;
            }
            break;

        case TEX_DIMENSION_TEXTURE3D:
            if (metadata.height > 0xFFFFFFFFu || metadata.width > 0xFFFFFFFFu || metadata.depth > 0xFFFFFFFFu) {
                return static_cast<long>(0x80070057u);
            }
            header->flags |= 0x800000u;
            header->caps2 |= 0x200000u;
            header->height = static_cast<uint32_t>(metadata.height);
            header->width = static_cast<uint32_t>(metadata.width);
            header->depth = static_cast<uint32_t>(metadata.depth);
            break;

        default:
            return static_cast<long>(0x80004005u);
    }

    size_t rowPitch, slicePitch;
    ComputePitch(metadata.format, metadata.width, metadata.height, rowPitch, slicePitch, 0);

    if (slicePitch > 0xFFFFFFFFu || rowPitch > 0xFFFFFFFFu) {
        return static_cast<long>(0x80004005u);
    }

    if (IsCompressed(metadata.format)) {
        header->flags |= 0x80000u;
        header->pitchOrLinearSize = static_cast<uint32_t>(slicePitch);
    } else {
        header->flags |= 0x8u;
        header->pitchOrLinearSize = static_cast<uint32_t>(rowPitch);
    }

    if (ddpf.size == 0) {
        memcpy_s(&header->ddspf, sizeof(header->ddspf), &DirectX_DDSPF_DX10, sizeof(DDS_PIXELFORMAT));

        DDS_HEADER_DXT10* ext = reinterpret_cast<DDS_HEADER_DXT10*>(
            reinterpret_cast<uint8_t*>(header) + sizeof(DDS_HEADER));
        memset(ext, 0, sizeof(DDS_HEADER_DXT10));
        ext->dxgiFormat = metadata.format;
        ext->resourceDimension = metadata.dimension;

        if (metadata.arraySize > 0xFFFFFFFFu) {
            return static_cast<long>(0x80070057u);
        }

        if (metadata.miscFlags & 4) {
            ext->miscFlag |= 4;
            ext->arraySize = static_cast<uint32_t>(metadata.arraySize / 6);
        } else {
            ext->arraySize = static_cast<uint32_t>(metadata.arraySize);
        }
    } else {
        memcpy_s(&header->ddspf, sizeof(header->ddspf), &ddpf, sizeof(ddpf));
    }

    return 0;
}

} // namespace DirectX
}   // namespace ns_DirectX_EncodeDDSHeader

// @f4 0x141d39d00  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:154
namespace ns_DirectX_GetDXGIFormat {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetDXGIFormat
// in DirectXTexDDS.cpp: looks a DDS pixel format up in the legacy format table.

struct DDS_PIXELFORMAT
{
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwFourCC;
    uint32_t dwRGBBitCount;
    uint32_t dwRBitMask;
    uint32_t dwGBitMask;
    uint32_t dwBBitMask;
    uint32_t dwABitMask;
};

struct LegacyDDS
{
    int32_t         format;
    uint32_t        convFlags;
    DDS_PIXELFORMAT ddpf;
};

extern const LegacyDDS g_LegacyDDSMap[44]; // g_LegacyDDSMap

int32_t DirectX_GetDXGIFormat(const DDS_PIXELFORMAT& ddpf, unsigned long flags, uint32_t* convFlags)
{
    const size_t MAP_SIZE = sizeof(g_LegacyDDSMap) / sizeof(LegacyDDS);
    size_t index = 0;
    for (index = 0; index < MAP_SIZE; ++index)
    {
        const LegacyDDS* entry = &g_LegacyDDSMap[index];

        if (ddpf.dwFlags & entry->ddpf.dwFlags)
        {
            if (entry->ddpf.dwFlags & 0x4 /* DDS_FOURCC */)
            {
                if (ddpf.dwFourCC == entry->ddpf.dwFourCC)
                    break;
            }
            else if (entry->ddpf.dwFlags & 0x20 /* DDS_PAL8 */)
            {
                if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
                    break;
            }
            else if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
            {
                // RGB, RGBA, ALPHA, LUMINANCE
                if (ddpf.dwRBitMask == entry->ddpf.dwRBitMask
                    && ddpf.dwGBitMask == entry->ddpf.dwGBitMask
                    && ddpf.dwBBitMask == entry->ddpf.dwBBitMask
                    && ddpf.dwABitMask == entry->ddpf.dwABitMask)
                    break;
            }
        }
    }

    if (index >= MAP_SIZE)
        return 0; // DXGI_FORMAT_UNKNOWN

    uint32_t cflags = g_LegacyDDSMap[index].convFlags;
    int32_t format = g_LegacyDDSMap[index].format;

    if ((cflags & 0x1 /* CONV_FLAGS_EXPAND */) && (flags & 0x2 /* DDS_FLAGS_NO_LEGACY_EXPANSION */))
        return 0;

    if ((format == 24 /* DXGI_FORMAT_R10G10B10A2_UNORM */) && (flags & 0x4 /* DDS_FLAGS_NO_R10B10G10A2_FIXUP */))
    {
        cflags ^= 0x4; // CONV_FLAGS_SWIZZLE
    }

    if (convFlags)
        *convFlags = cflags;

    return format;
}
}   // namespace ns_DirectX_GetDXGIFormat

// @f4 0x141d39dd0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:211
namespace ns_DirectX_DecodeDDSHeader {
// src: PC_PDB_2019 0x141d39dd0 DirectX::_DecodeDDSHeader (BSGraphics/Win32/DirectXTex/DirectXTexDDS.cpp)
// src: DirectXTex dec2012 DirectXTexDDS.cpp, _DecodeDDSHeader and DDS.h
//      (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_TYPELESS = 92,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93
};

namespace DirectX
{

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

enum TEX_MISC_FLAG
{
    TEX_MISC_TEXTURECUBE = 0x4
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
};

enum DDS_FLAGS
{
    DDS_FLAGS_FORCE_RGB = 0x8,
    DDS_FLAGS_NO_16BPP = 0x10
};

enum CONV_FLAGS
{
    CONV_FLAGS_EXPAND = 0x1,
    CONV_FLAGS_NOALPHA = 0x2,
    CONV_FLAGS_SWIZZLE = 0x4,
    CONV_FLAGS_DX10 = 0x10000
};

const uint32_t DDS_MAGIC = 0x20534444;
const uint32_t DDS_FOURCC = 0x4;
const uint32_t DDS_HEIGHT = 0x2;
const uint32_t DDS_HEADER_FLAGS_VOLUME = 0x800000;
const uint32_t DDS_CUBEMAP = 0x200;
const uint32_t DDS_CUBEMAP_ALLFACES = 0xfe00;
const uint32_t DDS_DX10 = 0x30315844;

enum DDS_RESOURCE_DIMENSION
{
    DDS_DIMENSION_TEXTURE1D = 2,
    DDS_DIMENSION_TEXTURE2D = 3,
    DDS_DIMENSION_TEXTURE3D = 4
};

enum DDS_RESOURCE_MISC_FLAG
{
    DDS_RESOURCE_MISC_TEXTURECUBE = 0x4
};

struct DDS_PIXELFORMAT
{
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwFourCC;
    uint32_t dwRGBBitCount;
    uint32_t dwRBitMask;
    uint32_t dwGBitMask;
    uint32_t dwBBitMask;
    uint32_t dwABitMask;
};

struct DDS_HEADER
{
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwHeight;
    uint32_t dwWidth;
    uint32_t dwPitchOrLinearSize;
    uint32_t dwDepth;
    uint32_t dwMipMapCount;
    uint32_t dwReserved1[11];
    DDS_PIXELFORMAT ddspf;
    uint32_t dwCaps;
    uint32_t dwCaps2;
    uint32_t dwCaps3;
    uint32_t dwCaps4;
    uint32_t dwReserved2;
};

struct DDS_HEADER_DXT10
{
    DXGI_FORMAT dxgiFormat;
    uint32_t resourceDimension;
    uint32_t miscFlag;
    uint32_t arraySize;
    uint32_t reserved;
};

struct LegacyDDS
{
    DXGI_FORMAT format;
    unsigned long convFlags;
    DDS_PIXELFORMAT ddpf;
};

extern const LegacyDDS g_LegacyDDSMap[44];   // g_LegacyDDSMap

const uint32_t DDS_PAL8 = 0x20;
const uint32_t DDS_FLAGS_NO_LEGACY_EXPANSION = 0x1;
const uint32_t DDS_FLAGS_NO_R10B10G10A2_FIXUP = 0x2;

static DXGI_FORMAT _GetDXGIFormat(const DDS_PIXELFORMAT& ddpf, unsigned long flags, unsigned long* convFlags)
{
    const size_t MAP_SIZE = sizeof(g_LegacyDDSMap) / sizeof(LegacyDDS);
    size_t index = 0;
    for (index = 0; index < MAP_SIZE; ++index)
    {
        const LegacyDDS* entry = &g_LegacyDDSMap[index];

        if (ddpf.dwFlags & entry->ddpf.dwFlags)
        {
            if (entry->ddpf.dwFlags & DDS_FOURCC)
            {
                if (ddpf.dwFourCC == entry->ddpf.dwFourCC)
                    break;
            }
            else if (entry->ddpf.dwFlags & DDS_PAL8)
            {
                if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
                    break;
            }
            else if (ddpf.dwRGBBitCount == entry->ddpf.dwRGBBitCount)
            {
                if (ddpf.dwRBitMask == entry->ddpf.dwRBitMask
                    && ddpf.dwGBitMask == entry->ddpf.dwGBitMask
                    && ddpf.dwBBitMask == entry->ddpf.dwBBitMask
                    && ddpf.dwABitMask == entry->ddpf.dwABitMask)
                    break;
            }
        }
    }

    if (index >= MAP_SIZE)
        return DXGI_FORMAT_UNKNOWN;

    unsigned long cflags = g_LegacyDDSMap[index].convFlags;
    DXGI_FORMAT format = g_LegacyDDSMap[index].format;

    if ((cflags & CONV_FLAGS_EXPAND) && (flags & DDS_FLAGS_NO_LEGACY_EXPANSION))
        return DXGI_FORMAT_UNKNOWN;

    if ((format == 24) && (flags & DDS_FLAGS_NO_R10B10G10A2_FIXUP))
    {
        cflags ^= CONV_FLAGS_SWIZZLE;
    }

    if (convFlags)
        *convFlags = cflags;

    return format;
}

long _DecodeDDSHeader(const void* pSource, size_t size, unsigned long flags, TexMetadata& metadata,
                      unsigned long* convFlags)
{
    if (!pSource)
        return static_cast<long>(0x80070057);

    memset(&metadata, 0, sizeof(TexMetadata));

    if (size < (sizeof(DDS_HEADER) + sizeof(uint32_t)))
    {
        return static_cast<long>(0x8007000d);
    }

    uint32_t dwMagicNumber = *reinterpret_cast<const uint32_t*>(pSource);
    if (dwMagicNumber != DDS_MAGIC)
    {
        return static_cast<long>(0x80004005);
    }

    const DDS_HEADER* pHeader = reinterpret_cast<const DDS_HEADER*>((const uint8_t*)pSource + sizeof(uint32_t));

    if (pHeader->dwSize != sizeof(DDS_HEADER)
        || pHeader->ddspf.dwSize != sizeof(DDS_PIXELFORMAT))
    {
        return static_cast<long>(0x80004005);
    }

    metadata.mipLevels = pHeader->dwMipMapCount;
    if (metadata.mipLevels == 0)
        metadata.mipLevels = 1;

    if ((pHeader->ddspf.dwFlags & DDS_FOURCC)
        && (DDS_DX10 == pHeader->ddspf.dwFourCC))
    {
        if (size < (sizeof(DDS_HEADER) + sizeof(uint32_t) + sizeof(DDS_HEADER_DXT10)))
        {
            return static_cast<long>(0x80004005);
        }

        const DDS_HEADER_DXT10* d3d10ext = reinterpret_cast<const DDS_HEADER_DXT10*>((const uint8_t*)pSource + sizeof(uint32_t) + sizeof(DDS_HEADER));
        if (convFlags)
            *convFlags |= CONV_FLAGS_DX10;

        metadata.arraySize = d3d10ext->arraySize;
        if (metadata.arraySize == 0)
        {
            return static_cast<long>(0x8007000d);
        }

        metadata.format = d3d10ext->dxgiFormat;

        switch (d3d10ext->resourceDimension)
        {
        case DDS_DIMENSION_TEXTURE1D:
            if ((pHeader->dwFlags & DDS_HEIGHT) && pHeader->dwHeight != 1)
            {
                return static_cast<long>(0x8007000d);
            }

            metadata.width = pHeader->dwWidth;
            metadata.height = 1;
            metadata.depth = 1;
            metadata.dimension = TEX_DIMENSION_TEXTURE1D;
            break;

        case DDS_DIMENSION_TEXTURE2D:
            if (d3d10ext->miscFlag & DDS_RESOURCE_MISC_TEXTURECUBE)
            {
                metadata.miscFlags |= TEX_MISC_TEXTURECUBE;
                metadata.arraySize *= 6;
            }

            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = 1;
            metadata.dimension = TEX_DIMENSION_TEXTURE2D;
            break;

        case DDS_DIMENSION_TEXTURE3D:
            if (!(pHeader->dwFlags & DDS_HEADER_FLAGS_VOLUME))
            {
                return static_cast<long>(0x8007000d);
            }

            if (metadata.arraySize > 1)
                return static_cast<long>(0x80070032);

            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = pHeader->dwDepth;
            metadata.dimension = TEX_DIMENSION_TEXTURE3D;
            break;

        default:
            return static_cast<long>(0x8007000d);
        }
    }
    else
    {
        metadata.arraySize = 1;

        if (pHeader->dwFlags & DDS_HEADER_FLAGS_VOLUME)
        {
            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = pHeader->dwDepth;
            metadata.dimension = TEX_DIMENSION_TEXTURE3D;
        }
        else
        {
            if (pHeader->dwCaps2 & DDS_CUBEMAP)
            {
                if ((pHeader->dwCaps2 & DDS_CUBEMAP_ALLFACES) != DDS_CUBEMAP_ALLFACES)
                    return static_cast<long>(0x80070032);

                metadata.arraySize = 6;
                metadata.miscFlags |= TEX_MISC_TEXTURECUBE;
            }

            metadata.width = pHeader->dwWidth;
            metadata.height = pHeader->dwHeight;
            metadata.depth = 1;
            metadata.dimension = TEX_DIMENSION_TEXTURE2D;
        }

        metadata.format = _GetDXGIFormat(pHeader->ddspf, flags, convFlags);

        if (metadata.format == DXGI_FORMAT_UNKNOWN)
            return static_cast<long>(0x80070032);
    }

    if (flags & DDS_FLAGS_FORCE_RGB)
    {
        switch (metadata.format)
        {
        case DXGI_FORMAT_B8G8R8A8_UNORM:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE;
            break;

        case DXGI_FORMAT_B8G8R8X8_UNORM:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE | CONV_FLAGS_NOALPHA;
            break;

        case DXGI_FORMAT_B8G8R8A8_TYPELESS:
            metadata.format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE;
            break;

        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE;
            break;

        case DXGI_FORMAT_B8G8R8X8_TYPELESS:
            metadata.format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE | CONV_FLAGS_NOALPHA;
            break;

        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
            if (convFlags)
                *convFlags |= CONV_FLAGS_SWIZZLE | CONV_FLAGS_NOALPHA;
            break;
        }
    }

    if (flags & DDS_FLAGS_NO_16BPP)
    {
        switch (metadata.format)
        {
        case DXGI_FORMAT_B5G6R5_UNORM:
        case DXGI_FORMAT_B5G5R5A1_UNORM:
            metadata.format = DXGI_FORMAT_R8G8B8A8_UNORM;
            if (convFlags)
            {
                *convFlags |= CONV_FLAGS_EXPAND;
                if (metadata.format == DXGI_FORMAT_B5G6R5_UNORM)
                    *convFlags |= CONV_FLAGS_NOALPHA;
            }
        }
    }

    return 0;
}

}
}   // namespace ns_DirectX_DecodeDDSHeader

// @f4 0x141d3a100  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:652
namespace ns_DirectX_FindLegacyFormat {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _FindLegacyFormat
// in DirectXTexDDS.cpp: picks the legacy DDS pixel layout from the conversion flags.

enum TEXP_LEGACY_FORMAT
{
    TEXP_LEGACY_UNKNOWN = 0,
    TEXP_LEGACY_R8G8B8,
    TEXP_LEGACY_R3G3B2,
    TEXP_LEGACY_A8R3G3B2,
    TEXP_LEGACY_P8,
    TEXP_LEGACY_A8P8,
    TEXP_LEGACY_A4L4,
    TEXP_LEGACY_B4G4R4A4,
};

enum CONVERSION_FLAGS
{
    CONV_FLAGS_PAL8 = 0x8,
    CONV_FLAGS_888  = 0x10,
    CONV_FLAGS_4444 = 0x80,
    CONV_FLAGS_44   = 0x100,
    CONV_FLAGS_332  = 0x200,
    CONV_FLAGS_8332 = 0x400,
    CONV_FLAGS_A8P8 = 0x800,
};

TEXP_LEGACY_FORMAT DirectX_FindLegacyFormat(unsigned long flags)
{
    TEXP_LEGACY_FORMAT lformat = TEXP_LEGACY_UNKNOWN;

    if (flags & CONV_FLAGS_PAL8)
    {
        lformat = (flags & CONV_FLAGS_A8P8) ? TEXP_LEGACY_A8P8 : TEXP_LEGACY_P8;
    }
    else if (flags & CONV_FLAGS_888)
        lformat = TEXP_LEGACY_R8G8B8;
    else if (flags & CONV_FLAGS_332)
        lformat = TEXP_LEGACY_R3G3B2;
    else if (flags & CONV_FLAGS_8332)
        lformat = TEXP_LEGACY_A8R3G3B2;
    else if (flags & CONV_FLAGS_44)
        lformat = TEXP_LEGACY_A4L4;
    else if (flags & CONV_FLAGS_4444)
        lformat = TEXP_LEGACY_B4G4R4A4;

    return lformat;
}
}   // namespace ns_DirectX_FindLegacyFormat

// @f4 0x141d3a160  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:678
#pragma push_macro("TEXP_SCANLINE_SETALPHA")
namespace ns_DirectX_LegacyExpandScanline {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _LegacyExpandScanline
// in DirectXTexDDS.cpp (DirectX_LegacyExpandScanline): expands one scanline of a legacy DDS pixel layout to a DXGI format.

enum TEXP_LEGACY_FORMAT
{
    TEXP_LEGACY_UNKNOWN = 0,
    TEXP_LEGACY_R8G8B8,
    TEXP_LEGACY_R3G3B2,
    TEXP_LEGACY_A8R3G3B2,
    TEXP_LEGACY_P8,
    TEXP_LEGACY_A8P8,
    TEXP_LEGACY_A4L4,
    TEXP_LEGACY_B4G4R4A4,
};

enum
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
};

#define TEXP_SCANLINE_SETALPHA 0x1

bool _LegacyExpandScanline(void* pDestination, size_t outSize, int outFormat,
                   const void* pSource, size_t inSize, TEXP_LEGACY_FORMAT inFormat,
                   const uint32_t* pal8, unsigned long flags)
{
    switch (inFormat)
    {
    case TEXP_LEGACY_R8G8B8:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 3, ocount += 4)
            {
                uint32_t t1 = (*(sPtr) << 16);
                uint32_t t2 = (*(sPtr + 1) << 8);
                uint32_t t3 = *(sPtr + 2);

                *(dPtr++) = t1 | t2 | t3 | 0xff000000;
                sPtr += 3;
            }
        }
        return true;

    case TEXP_LEGACY_R3G3B2:
        switch (outFormat)
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM:
            {
                const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
                uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

                for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 4)
                {
                    uint8_t t = *(sPtr++);

                    uint32_t t1 = (t & 0xe0) | ((t & 0xe0) >> 3) | ((t & 0xc0) >> 6);
                    uint32_t t2 = ((t & 0x1c) << 11) | ((t & 0x1c) << 8) | ((t & 0x18) << 5);
                    uint32_t t3 = ((t & 0x03) << 22) | ((t & 0x03) << 20) | ((t & 0x03) << 18) | ((t & 0x03) << 16);

                    *(dPtr++) = t1 | t2 | t3 | 0xff000000;
                }
            }
            return true;

        case DXGI_FORMAT_B5G6R5_UNORM:
            {
                const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
                uint16_t* __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);

                for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 2)
                {
                    uint8_t t = *(sPtr++);

                    uint16_t t1 = ((t & 0xe0) << 8) | ((t & 0xc0) << 5);
                    uint16_t t2 = ((t & 0x1c) << 6) | ((t & 0x1c) << 3);
                    uint16_t t3 = ((t & 0x03) << 3) | ((t & 0x03) << 1) | ((t & 0x02) >> 1);

                    *(dPtr++) = t1 | t2 | t3;
                }
            }
            return true;
        }
        break;

    case TEXP_LEGACY_A8R3G3B2:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = (t & 0x00e0) | ((t & 0x00e0) >> 3) | ((t & 0x00c0) >> 6);
                uint32_t t2 = ((t & 0x001c) << 11) | ((t & 0x001c) << 8) | ((t & 0x0018) << 5);
                uint32_t t3 = ((t & 0x0003) << 22) | ((t & 0x0003) << 20) | ((t & 0x0003) << 18) | ((t & 0x0003) << 16);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : ((t & 0xff00) << 16);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return true;

    case TEXP_LEGACY_P8:
        if ((outFormat != DXGI_FORMAT_R8G8B8A8_UNORM) || !pal8)
            return false;

        {
            const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 4)
            {
                uint8_t t = *(sPtr++);

                *(dPtr++) = pal8[t];
            }
        }
        return true;

    case TEXP_LEGACY_A8P8:
        if ((outFormat != DXGI_FORMAT_R8G8B8A8_UNORM) || !pal8)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = pal8[t & 0xff];
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : ((t & 0xff00) << 16);

                *(dPtr++) = t1 | ta;
            }
        }
        return true;

    case TEXP_LEGACY_A4L4:
        switch (outFormat)
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM:
            {
                const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
                uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

                for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 4)
                {
                    uint8_t t = *(sPtr++);

                    uint32_t t1 = ((t & 0x0f) << 4) | (t & 0x0f);
                    uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (((t & 0xf0) << 24) | ((t & 0xf0) << 20));

                    *(dPtr++) = t1 | (t1 << 8) | (t1 << 16) | ta;
                }
            }
            return true;
        }
        break;

    case TEXP_LEGACY_B4G4R4A4:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = ((t & 0x0f00) >> 4) | ((t & 0x0f00) >> 8);
                uint32_t t2 = ((t & 0x00f0) << 8) | ((t & 0x00f0) << 4);
                uint32_t t3 = ((t & 0x000f) << 20) | ((t & 0x000f) << 16);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (((t & 0xf000) << 16) | ((t & 0xf000) << 12));

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return true;
    }

    return false;
}
}   // namespace ns_DirectX_LegacyExpandScanline
#pragma pop_macro("TEXP_SCANLINE_SETALPHA")

// @f4 0x141d3a6f0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:890
namespace ns_DirectX_CopyImage {

// src: PC_PDB_2019 0x141d3a6f0 DirectX::_CopyImage (BSGraphics/Win32/DirectXTex/DirectXTexDDS.cpp)
// src: DirectXTex jan2013 DirectXTexDDS.cpp, _CopyImage (MIT, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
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
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86
};

enum TEXP_LEGACY_FORMAT
{
    TEXP_LEGACY_UNKNOWN = 0,
    TEXP_LEGACY_R8G8B8,
    TEXP_LEGACY_R3G3B2,
    TEXP_LEGACY_A8R3G3B2,
    TEXP_LEGACY_P8,
    TEXP_LEGACY_A8P8,
    TEXP_LEGACY_A4L4,
    TEXP_LEGACY_B4G4R4A4
};

void* operator new[](size_t size);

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
    int dimension;
};

class ScratchImage
{
public:
    size_t GetImageCount() const { return _nimages; }
    const Image* GetImages() const { return _image; }
private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

enum CONV_FLAGS
{
    CONV_FLAGS_EXPAND = 0x1,
    CONV_FLAGS_NOALPHA = 0x2,
    CONV_FLAGS_SWIZZLE = 0x4,
    CONV_FLAGS_PAL8 = 0x8,
    CONV_FLAGS_888 = 0x10,
    CONV_FLAGS_565 = 0x20,
    CONV_FLAGS_5551 = 0x40,
    CONV_FLAGS_4444 = 0x80,
    CONV_FLAGS_44 = 0x100,
    CONV_FLAGS_332 = 0x200,
    CONV_FLAGS_8332 = 0x400,
    CONV_FLAGS_A8P8 = 0x800
};

enum
{
    CP_FLAGS_24BPP = 0x10000,
    CP_FLAGS_16BPP = 0x20000,
    CP_FLAGS_8BPP = 0x40000
};

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1,
    TEXP_SCANLINE_LEGACY = 0x2
};

enum
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

void _DetermineImageArray(const TexMetadata& metadata, unsigned long cpFlags, size_t& nImages, size_t& pixelSize);
bool _SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, unsigned long cpFlags, Image* images, size_t nImages);
bool _ExpandScanline(void* pDestination, size_t outSize, DXGI_FORMAT outFormat, const void* pSource, size_t inSize, DXGI_FORMAT inFormat, unsigned long flags);
void _SwizzleScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, unsigned long flags);
void _CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, unsigned long flags);
}

bool _LegacyExpandScanline(void* pDestination, size_t outSize, int outFormat, const void* pSource, size_t inSize, TEXP_LEGACY_FORMAT inFormat, const uint32_t* pal8, unsigned int flags);

// src: PDB 1.10.155 0x141d3a100 (DirectX::_FindLegacyFormat)
static TEXP_LEGACY_FORMAT DirectX_FindLegacyFormat(unsigned long flags)
{
    TEXP_LEGACY_FORMAT lformat = TEXP_LEGACY_UNKNOWN;

    if (flags & 0x8)
    {
        lformat = (flags & 0x800) ? TEXP_LEGACY_A8P8 : TEXP_LEGACY_P8;
    }
    else if (flags & 0x10)
        lformat = TEXP_LEGACY_R8G8B8;
    else if (flags & 0x200)
        lformat = TEXP_LEGACY_R3G3B2;
    else if (flags & 0x400)
        lformat = TEXP_LEGACY_A8R3G3B2;
    else if (flags & 0x100)
        lformat = TEXP_LEGACY_A4L4;
    else if (flags & 0x80)
        lformat = TEXP_LEGACY_B4G4R4A4;

    return lformat;
}

namespace DirectX
{
namespace
{
class ImageArray
{
public:
    explicit ImageArray(Image* p) : _p(p) {}
    ~ImageArray() { MemoryManager::Instance().Deallocate(_p, false); }
    Image* get() const { return _p; }
    Image& operator[](size_t i) const { return _p[i]; }
private:
    Image* _p;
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
}

long _CopyImage(const void* pPixels, size_t size, const TexMetadata& metadata, unsigned long cpFlags, unsigned long convFlags, const uint32_t* pal8, const ScratchImage& image)
{
    if (!size)
        return 0x80004005;

    if (convFlags & CONV_FLAGS_EXPAND)
    {
        if (convFlags & CONV_FLAGS_888)
            cpFlags |= CP_FLAGS_24BPP;
        else if (convFlags & (CONV_FLAGS_565 | CONV_FLAGS_5551 | CONV_FLAGS_4444 | CONV_FLAGS_8332 | CONV_FLAGS_A8P8))
            cpFlags |= CP_FLAGS_16BPP;
        else if (convFlags & (CONV_FLAGS_44 | CONV_FLAGS_332 | CONV_FLAGS_PAL8))
            cpFlags |= CP_FLAGS_8BPP;
    }

    size_t pixelSize, nimages;
    _DetermineImageArray(metadata, cpFlags, nimages, pixelSize);
    if ((nimages == 0) || (nimages != image.GetImageCount()))
    {
        return 0x80004005;
    }

    ImageArray timages(new Image[nimages]);
    if (!_SetupImageArray((uint8_t*)pPixels, size, metadata, cpFlags, timages.get(), nimages))
    {
        return 0x80004005;
    }

    if (nimages != image.GetImageCount())
    {
        return 0x80004005;
    }

    const Image* images = image.GetImages();
    if (!images)
    {
        return 0x80004005;
    }

    unsigned long tflags = (convFlags & CONV_FLAGS_NOALPHA) ? TEXP_SCANLINE_SETALPHA : 0;
    if (convFlags & CONV_FLAGS_SWIZZLE)
        tflags |= TEXP_SCANLINE_LEGACY;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        {
            size_t index = 0;
            for (size_t item = 0; item < metadata.arraySize; ++item)
            {
                for (size_t level = 0; level < metadata.mipLevels; ++level, ++index)
                {
                    if (index >= nimages)
                        return 0x80004005;

                    if (images[index].height != timages[index].height)
                        return 0x80004005;

                    size_t dpitch = images[index].rowPitch;
                    size_t spitch = timages[index].rowPitch;

                    const uint8_t* pSrc = timages[index].pixels;
                    if (!pSrc)
                        return 0x80004003;

                    uint8_t* pDest = images[index].pixels;
                    if (!pDest)
                        return 0x80004003;

                    if (IsCompressed(metadata.format))
                    {
                        size_t csize = std::min<size_t>(images[index].slicePitch, timages[index].slicePitch);
                        memcpy_s(pDest, images[index].slicePitch, pSrc, csize);
                    }
                    else
                    {
                        for (size_t h = 0; h < images[index].height; ++h)
                        {
                            if (convFlags & CONV_FLAGS_EXPAND)
                            {
                                if (convFlags & (CONV_FLAGS_565 | CONV_FLAGS_5551))
                                {
                                    if (!_ExpandScanline(pDest, dpitch, DXGI_FORMAT_R8G8B8A8_UNORM,
                                                         pSrc, spitch,
                                                         (convFlags & CONV_FLAGS_565) ? DXGI_FORMAT_B5G6R5_UNORM : DXGI_FORMAT_B5G5R5A1_UNORM,
                                                         tflags))
                                        return 0x80004005;
                                }
                                else
                                {
                                    TEXP_LEGACY_FORMAT lformat = DirectX_FindLegacyFormat(convFlags);
                                    if (!_LegacyExpandScanline(pDest, dpitch, metadata.format,
                                                               pSrc, spitch, lformat, pal8,
                                                               tflags))
                                        return 0x80004005;
                                }
                            }
                            else if (convFlags & CONV_FLAGS_SWIZZLE)
                            {
                                _SwizzleScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }
                            else
                            {
                                _CopyScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }

                            pSrc += spitch;
                            pDest += dpitch;
                        }
                    }
                }
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        {
            size_t index = 0;
            size_t d = metadata.depth;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                for (size_t slice = 0; slice < d; ++slice, ++index)
                {
                    if (index >= nimages)
                        return 0x80004005;

                    if (images[index].height != timages[index].height)
                        return 0x80004005;

                    size_t dpitch = images[index].rowPitch;
                    size_t spitch = timages[index].rowPitch;

                    const uint8_t* pSrc = timages[index].pixels;
                    if (!pSrc)
                        return 0x80004003;

                    uint8_t* pDest = images[index].pixels;
                    if (!pDest)
                        return 0x80004003;

                    if (IsCompressed(metadata.format))
                    {
                        size_t csize = std::min<size_t>(images[index].slicePitch, timages[index].slicePitch);
                        memcpy_s(pDest, images[index].slicePitch, pSrc, csize);
                    }
                    else
                    {
                        for (size_t h = 0; h < images[index].height; ++h)
                        {
                            if (convFlags & CONV_FLAGS_EXPAND)
                            {
                                if (convFlags & (CONV_FLAGS_565 | CONV_FLAGS_5551))
                                {
                                    if (!_ExpandScanline(pDest, dpitch, DXGI_FORMAT_R8G8B8A8_UNORM,
                                                         pSrc, spitch,
                                                         (convFlags & CONV_FLAGS_565) ? DXGI_FORMAT_B5G6R5_UNORM : DXGI_FORMAT_B5G5R5A1_UNORM,
                                                         tflags))
                                        return 0x80004005;
                                }
                                else
                                {
                                    TEXP_LEGACY_FORMAT lformat = DirectX_FindLegacyFormat(convFlags);
                                    if (!_LegacyExpandScanline(pDest, dpitch, metadata.format,
                                                               pSrc, spitch, lformat, pal8,
                                                               tflags))
                                        return 0x80004005;
                                }
                            }
                            else if (convFlags & CONV_FLAGS_SWIZZLE)
                            {
                                _SwizzleScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }
                            else
                            {
                                _CopyScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }

                            pSrc += spitch;
                            pDest += dpitch;
                        }
                    }
                }

                if (d > 1)
                    d >>= 1;
            }
        }
        break;

    default:
        return 0x80004005;
    }

    return 0;
}
}
}   // namespace ns_DirectX_CopyImage

// @f4 0x141d3ad20  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:1103
struct ResourceEntry {
    uint64_t field_00;
    uint64_t count;
    uint64_t field_10;
    uint64_t elementSize;
    uint64_t field_20;
    uint8_t* data;
};

struct ResourceSet {
    uint64_t entryCount;
    uint8_t field_08[0x34];
    int32_t sharedParam;
    uint8_t field_40[8];
    ResourceEntry* entries;
    void* field_50;
};

extern int32_t DirectX_CopyScanline(uint8_t* data, uint64_t size, uint8_t* data2, uint64_t size2, int32_t param, int32_t flags);
extern int32_t DirectX_SwizzleScanline(uint8_t* data, uint64_t size, uint8_t* data2, uint64_t size2, int32_t param, int32_t flags);

int32_t DirectX_CopyImageInPlace(uint32_t options, ResourceSet* set)
{
    if (set->field_50 == 0) {
        return 0x80004005;
    }
    ResourceEntry* entry = set->entries;
    if (entry == 0) {
        return 0x80004005;
    }
    int32_t flags = (options >> 1) & 1;
    if (options & 4) {
        flags |= 2;
    }
    for (uint64_t i = 0; i < set->entryCount; ++i, ++entry) {
        uint8_t* data = entry->data;
        if (data == 0) {
            return 0x80004003;
        }
        uint64_t size = entry->elementSize;
        for (uint64_t j = 0; j < entry->count; ++j) {
            if (options & 4) {
                DirectX_SwizzleScanline(data, size, data, size, set->sharedParam, flags);
            } else {
                DirectX_CopyScanline(data, size, data, size, set->sharedParam, flags);
            }
            data += size;
        }
    }
    return 0;
}

// @f4 0x141d3aed0  VC/Memory:1555
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d3af10  VC/Memory:1555
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_DirectX_Image_0_std_default_delete_DirectX_Image_0_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d3af50  VC/Memory:1398
extern "C" __declspec(dllimport) int32_t __stdcall CloseHandle(void* handle);

void std_unique_ptr_void_handle_closer_dtor(void* const* ownedHandle)
{
    if (void* handle = *ownedHandle)
        CloseHandle(handle);
}

// @f4 0x141d3af70  VC/Memory:1560
struct Element {
    char data[0x30];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* std_unique_ptr_operator_index(const Array* array, unsigned long long i)
{
    return &array->elements[i];
}

// @f4 0x141d3af80  VC/Memory:1572
namespace ns_std_unique_ptr_operator_int_std_Bool_struct_ptr64_uchar {
// An object whose first member is a pointer that is null until it is set up.
struct PointerStatus
{
	void* m_pointer;  // 00

	int std_unique_ptr_operator_int_std_Bool_struct_ptr64_uchar() const;
};

// Returns 0 when the pointer is set, -1 when it is null.
int PointerStatus::std_unique_ptr_operator_int_std_Bool_struct_ptr64_uchar() const
{
	return m_pointer ? 0 : -1;
}
}   // namespace ns_std_unique_ptr_operator_int_std_Bool_struct_ptr64_uchar

// @f4 0x141d3af90  VC/Memory:1572
namespace ns_std_unique_ptr_operator_int_std_Bool_struct_ptr64_uint {
// An object whose first member is a pointer that is null until it is set up.
struct PointerStatus
{
	void* m_pointer;  // 00

	int std_unique_ptr_operator_int_std_Bool_struct_ptr64_uint() const;
};

// Returns 0 when the pointer is set, -1 when it is null.
int PointerStatus::std_unique_ptr_operator_int_std_Bool_struct_ptr64_uint() const
{
	return m_pointer ? 0 : -1;
}
}   // namespace ns_std_unique_ptr_operator_int_std_Bool_struct_ptr64_uint

// @f4 0x141d3afa0  VC/Memory:1420
namespace ns_std_unique_ptr_operator_int_std_Bool_struct_ptr64_handle_closer {
// An object whose first member is a pointer that is null until it is set up.
struct PointerStatus
{
	void* m_pointer;  // 00

	int std_unique_ptr_operator_int_std_Bool_struct_ptr64_handle_closer() const;
};

// Returns 0 when the pointer is set, -1 when it is null.
int PointerStatus::std_unique_ptr_operator_int_std_Bool_struct_ptr64_handle_closer() const
{
	return m_pointer ? 0 : -1;
}
}   // namespace ns_std_unique_ptr_operator_int_std_Bool_struct_ptr64_handle_closer

// @f4 0x141d3afb0  VC/Memory:1169
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_unsigned_int_0_operator_call(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d3aff0  VC/Memory:1169
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_DirectX_Image_0_operator_call(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d3b0a0  VC/Memory:1614
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d3b0e0  VC/Memory:1614
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_DirectX_Image_0_std_default_delete_DirectX_Image_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d3b1a0  VC/Memory:1584
namespace ns_std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Buffer
{
    void std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset(void* newData);

    void* data;
};

void Buffer::std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset(void* _Ptr)
{
    void* old = data;
    if (_Ptr != old)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        data = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_unsigned_int_0_std_default_delete_unsigned_int_0_reset
