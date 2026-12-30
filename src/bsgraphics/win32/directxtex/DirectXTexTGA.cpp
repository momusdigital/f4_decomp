// Functions of bsgraphics/win32/directxtex/DirectXTexTGA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <dxgiformat.h>
#include <wincodec.h>
#include "shared/TexMetadata.h"
#include "types/TGA_HEADER.h"
#include "enums/DirectX.h"

// @f4 0x141d3b340  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:853
namespace ns_DirectX_GetMetadataFromTGAFile {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), GetMetadataFromTGAFile
// in DirectXTexTGA.cpp: reads the TGA header from a file and decodes its metadata.

typedef long HRESULT;

typedef void* HANDLE;

union LARGE_INTEGER
{
    struct
    {
        uint32_t LowPart;
        int32_t  HighPart;
    };
    int64_t QuadPart;
};

struct FILE_STANDARD_INFO
{
    LARGE_INTEGER AllocationSize;
    LARGE_INTEGER EndOfFile;
    uint32_t      NumberOfLinks;
    uint8_t       DeletePending;
    uint8_t       Directory;
};

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(const wchar_t* name, uint32_t access,
    uint32_t share, void* security, uint32_t creation, uint32_t flags, HANDLE templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandleEx(HANDLE file, int infoClass,
    void* info, uint32_t size);
extern "C" __declspec(dllimport) int __stdcall ReadFile(HANDLE file, void* buffer, uint32_t toRead,
    uint32_t* read, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE object);

static inline long HResultFromWin32(uint32_t error)
{
    return (long)error <= 0 ? (long)error : (long)((error & 0x0000FFFF) | 0x80070000);
}

static inline HANDLE SafeHandle(HANDLE h)
{
    return (h == (HANDLE)-1) ? 0 : h;
}

class ScopedHandle
{
public:
    explicit ScopedHandle(HANDLE handle) : _handle(handle) {}
    ~ScopedHandle() { if (_handle) CloseHandle(_handle); }

    HANDLE get() const { return _handle; }
    bool operator!() const { return _handle == 0; }

private:
    HANDLE _handle;
};

// TGA_HEADER is an 18-byte packed record; its 16-bit fields are read through ReadWord.
struct TGA_HEADER
{
    uint8_t bIDLength;       // 0
    uint8_t bColorMapType;   // 1
    uint8_t bImageType;      // 2
    uint8_t wColorMapFirst[2];  // 3
    uint8_t wColorMapLength[2]; // 5
    uint8_t bColorMapSize;   // 7
    uint8_t wXOrigin[2];     // 8
    uint8_t wYOrigin[2];     // 10
    uint8_t wWidth[2];       // 12
    uint8_t wHeight[2];      // 14
    uint8_t bBitsPerPixel;   // 16
    uint8_t bDescriptor;     // 17
};

static inline uint16_t ReadWord(const uint8_t* field)
{
    return *reinterpret_cast<const uint16_t*>(field);
}

enum TGAImageType
{
    TGA_NO_IMAGE            = 0,
    TGA_COLOR_MAPPED        = 1,
    TGA_TRUECOLOR           = 2,
    TGA_BLACK_AND_WHITE     = 3,
    TGA_COLOR_MAPPED_RLE    = 9,
    TGA_TRUECOLOR_RLE       = 10,
    TGA_BLACK_AND_WHITE_RLE = 11,
};

enum TGADescriptorFlags
{
    TGA_FLAGS_INVERTX           = 0x10,
    TGA_FLAGS_INVERTY           = 0x20,
    TGA_FLAGS_INTERLEAVED_2WAY  = 0x40,
    TGA_FLAGS_INTERLEAVED_4WAY  = 0x80,
};

enum CONVERSION_FLAGS
{
    CONV_FLAGS_EXPAND  = 0x1,
    CONV_FLAGS_INVERTX = 0x2,
    CONV_FLAGS_INVERTY = 0x4,
    CONV_FLAGS_RLE     = 0x8,
};

static HRESULT _DecodeTGAHeader(const void* pSource, size_t size, TexMetadata& metadata, size_t& offset, uint32_t* convFlags)
{
    if (!pSource)
        return 0x80070057; // E_INVALIDARG

    memset(&metadata, 0, sizeof(TexMetadata));

    if (size < sizeof(TGA_HEADER))
    {
        return 0x8007000d; // HRESULT_FROM_WIN32(ERROR_INVALID_DATA)
    }

    const TGA_HEADER* pHeader = reinterpret_cast<const TGA_HEADER*>(pSource);

    if (pHeader->bColorMapType != 0
        || ReadWord(pHeader->wColorMapLength) != 0)
    {
        return 0x80070032; // HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)
    }

    if (pHeader->bDescriptor & (TGA_FLAGS_INTERLEAVED_2WAY | TGA_FLAGS_INTERLEAVED_4WAY))
    {
        return 0x80070032;
    }

    if (!ReadWord(pHeader->wWidth) || !ReadWord(pHeader->wHeight))
    {
        return 0x8007000d;
    }

    switch (pHeader->bImageType)
    {
    case TGA_TRUECOLOR:
    case TGA_TRUECOLOR_RLE:
        switch (pHeader->bBitsPerPixel)
        {
        case 16:
            metadata.format = 86; // DXGI_FORMAT_B5G5R5A1_UNORM
            break;

        case 24:
            metadata.format = 28; // DXGI_FORMAT_R8G8B8A8_UNORM
            if (convFlags)
                *convFlags |= CONV_FLAGS_EXPAND;
            break;

        case 32:
            metadata.format = 28; // DXGI_FORMAT_R8G8B8A8_UNORM
            break;
        }

        if (convFlags && (pHeader->bImageType == TGA_TRUECOLOR_RLE))
        {
            *convFlags |= CONV_FLAGS_RLE;
        }
        break;

    case TGA_BLACK_AND_WHITE:
    case TGA_BLACK_AND_WHITE_RLE:
        switch (pHeader->bBitsPerPixel)
        {
        case 8:
            metadata.format = 61; // DXGI_FORMAT_R8_UNORM
            break;

        default:
            return 0x80070032;
        }

        if (convFlags && (pHeader->bImageType == TGA_BLACK_AND_WHITE_RLE))
        {
            *convFlags |= CONV_FLAGS_RLE;
        }
        break;

    case TGA_NO_IMAGE:
    case TGA_COLOR_MAPPED:
    case TGA_COLOR_MAPPED_RLE:
        return 0x80070032;

    default:
        return 0x8007000d;
    }

    metadata.width = ReadWord(pHeader->wWidth);
    metadata.height = ReadWord(pHeader->wHeight);
    metadata.depth = metadata.arraySize = metadata.mipLevels = 1;
    metadata.dimension = 3; // TEX_DIMENSION_TEXTURE2D

    if (convFlags)
    {
        if (pHeader->bDescriptor & TGA_FLAGS_INVERTX)
            *convFlags |= CONV_FLAGS_INVERTX;

        if (pHeader->bDescriptor & TGA_FLAGS_INVERTY)
            *convFlags |= CONV_FLAGS_INVERTY;
    }

    offset = sizeof(TGA_HEADER);

    if (pHeader->bIDLength != 0)
    {
        offset += pHeader->bIDLength;
    }

    return 0;
}

HRESULT DirectX_GetMetadataFromTGAFile(const wchar_t* szFile, TexMetadata& metadata)
{
    if (!szFile)
        return 0x80070057; // E_INVALIDARG

    ScopedHandle hFile(SafeHandle(CreateFileW(szFile, 0x80000000 /* GENERIC_READ */, 1 /* FILE_SHARE_READ */, 0,
        3 /* OPEN_EXISTING */, 0x08000000 /* FILE_FLAG_SEQUENTIAL_SCAN */, 0)));
    if (!hFile)
        return HResultFromWin32(GetLastError());

    // Get the file size
    LARGE_INTEGER fileSize;
    fileSize.QuadPart = 0;

    FILE_STANDARD_INFO fileInfo;
    if (!GetFileInformationByHandleEx(hFile.get(), 1 /* FileStandardInfo */, &fileInfo, sizeof(fileInfo)))
        return HResultFromWin32(GetLastError());
    fileSize = fileInfo.EndOfFile;

    // File is too big for 32-bit allocation, so reject read
    if (fileSize.HighPart > 0)
        return HResultFromWin32(223); // ERROR_FILE_TOO_LARGE

    // Need at least enough data to fill the header to be a valid TGA
    if (fileSize.LowPart < sizeof(TGA_HEADER))
        return 0x80004005; // E_FAIL

    // Read the header
    uint8_t header[sizeof(TGA_HEADER)];
    uint32_t bytesRead = 0;

    if (!ReadFile(hFile.get(), header, sizeof(TGA_HEADER), &bytesRead, 0))
        return HResultFromWin32(GetLastError());

    size_t offset;
    return _DecodeTGAHeader(header, bytesRead, metadata, offset, 0);
}
}   // namespace ns_DirectX_GetMetadataFromTGAFile

// @f4 0x141d3b580  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:914
namespace ns_DirectX_LoadFromTGAMemory {
// src: PC_PDB_2019 0x141d3b580
// src: DirectXTex (MIT, Microsoft) DirectXTexTGA.cpp, 2012 release: LoadFromTGAMemory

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
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

enum CONVERSION_FLAGS { CONV_FLAGS_RLE = 0x8 };

__declspec(noalias) HRESULT _DecodeTGAHeader(const void* pSource, size_t size, TexMetadata& metadata, size_t& offset, DWORD* convFlags);   // Q14: noalias chosen for the bytes
HRESULT _UncompressPixels(const void* pSource, size_t size, const Image* image, DWORD convFlags);
HRESULT _CopyPixels(const void* pSource, size_t size, const Image* image, DWORD convFlags);

HRESULT LoadFromTGAMemory(const void* pSource, size_t size, TexMetadata* metadata, ScratchImage& image) {
  if (!pSource || size == 0)
    return E_INVALIDARG;

  image.Release();

  size_t offset;
  DWORD convFlags = 0;
  TexMetadata mdata;
  HRESULT hr = _DecodeTGAHeader(pSource, size, mdata, offset, &convFlags);
  if (FAILED(hr))
    return hr;

  if (offset > size)
    return E_FAIL;

  const void* pPixels = (reinterpret_cast<const uint8_t*>(pSource) + offset);

  size_t remaining = size - offset;
  if (remaining == 0)
    return E_FAIL;

  hr = image.Initialize2D(mdata.format, mdata.width, mdata.height, 1, 1);
  if (FAILED(hr))
    return hr;

  if (convFlags & CONV_FLAGS_RLE)
    hr = _UncompressPixels(pPixels, remaining, image.GetImage(0, 0, 0), convFlags);
  else
    hr = _CopyPixels(pPixels, remaining, image.GetImage(0, 0, 0), convFlags);

  if (FAILED(hr)) {
    image.Release();
    return hr;
  }

  if (metadata)
    memcpy(metadata, &mdata, sizeof(TexMetadata));

  return S_OK;
}

}
}   // namespace ns_DirectX_LoadFromTGAMemory

// @f4 0x141d3c140  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:125
namespace ns_DirectX_DecodeTGAHeader {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _DecodeTGAHeader
// in DirectXTexTGA.cpp: checks a TGA header and fills in the texture metadata.

typedef long HRESULT;

// TGA_HEADER is an 18-byte packed record; its 16-bit fields are read through ReadWord.
struct TGA_HEADER
{
    uint8_t bIDLength;       // 0
    uint8_t bColorMapType;   // 1
    uint8_t bImageType;      // 2
    uint8_t wColorMapFirst[2];  // 3
    uint8_t wColorMapLength[2]; // 5
    uint8_t bColorMapSize;   // 7
    uint8_t wXOrigin[2];     // 8
    uint8_t wYOrigin[2];     // 10
    uint8_t wWidth[2];       // 12
    uint8_t wHeight[2];      // 14
    uint8_t bBitsPerPixel;   // 16
    uint8_t bDescriptor;     // 17
};

static inline uint16_t ReadWord(const uint8_t* field)
{
    return *reinterpret_cast<const uint16_t*>(field);
}

enum TGAImageType
{
    TGA_NO_IMAGE            = 0,
    TGA_COLOR_MAPPED        = 1,
    TGA_TRUECOLOR           = 2,
    TGA_BLACK_AND_WHITE     = 3,
    TGA_COLOR_MAPPED_RLE    = 9,
    TGA_TRUECOLOR_RLE       = 10,
    TGA_BLACK_AND_WHITE_RLE = 11,
};

enum TGADescriptorFlags
{
    TGA_FLAGS_INVERTX           = 0x10,
    TGA_FLAGS_INVERTY           = 0x20,
    TGA_FLAGS_INTERLEAVED_2WAY  = 0x40,
    TGA_FLAGS_INTERLEAVED_4WAY  = 0x80,
};

enum CONVERSION_FLAGS
{
    CONV_FLAGS_EXPAND  = 0x1,
    CONV_FLAGS_INVERTX = 0x2,
    CONV_FLAGS_INVERTY = 0x4,
    CONV_FLAGS_RLE     = 0x8,
};

HRESULT DirectX_DecodeTGAHeader(const void* pSource, size_t size, TexMetadata& metadata, size_t& offset, uint32_t* convFlags)
{
    if (!pSource)
        return 0x80070057; // E_INVALIDARG

    memset(&metadata, 0, sizeof(TexMetadata));

    if (size < sizeof(TGA_HEADER))
    {
        return 0x8007000d; // HRESULT_FROM_WIN32(ERROR_INVALID_DATA)
    }

    const TGA_HEADER* pHeader = reinterpret_cast<const TGA_HEADER*>(pSource);

    if (pHeader->bColorMapType != 0
        || ReadWord(pHeader->wColorMapLength) != 0)
    {
        return 0x80070032; // HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)
    }

    if (pHeader->bDescriptor & (TGA_FLAGS_INTERLEAVED_2WAY | TGA_FLAGS_INTERLEAVED_4WAY))
    {
        return 0x80070032;
    }

    if (!ReadWord(pHeader->wWidth) || !ReadWord(pHeader->wHeight))
    {
        return 0x8007000d;
    }

    switch (pHeader->bImageType)
    {
    case TGA_TRUECOLOR:
    case TGA_TRUECOLOR_RLE:
        switch (pHeader->bBitsPerPixel)
        {
        case 16:
            metadata.format = 86; // DXGI_FORMAT_B5G5R5A1_UNORM
            break;

        case 24:
            metadata.format = 28; // DXGI_FORMAT_R8G8B8A8_UNORM
            if (convFlags)
                *convFlags |= CONV_FLAGS_EXPAND;
            break;

        case 32:
            metadata.format = 28; // DXGI_FORMAT_R8G8B8A8_UNORM
            break;
        }

        if (convFlags && (pHeader->bImageType == TGA_TRUECOLOR_RLE))
        {
            *convFlags |= CONV_FLAGS_RLE;
        }
        break;

    case TGA_BLACK_AND_WHITE:
    case TGA_BLACK_AND_WHITE_RLE:
        switch (pHeader->bBitsPerPixel)
        {
        case 8:
            metadata.format = 61; // DXGI_FORMAT_R8_UNORM
            break;

        default:
            return 0x80070032;
        }

        if (convFlags && (pHeader->bImageType == TGA_BLACK_AND_WHITE_RLE))
        {
            *convFlags |= CONV_FLAGS_RLE;
        }
        break;

    case TGA_NO_IMAGE:
    case TGA_COLOR_MAPPED:
    case TGA_COLOR_MAPPED_RLE:
        return 0x80070032;

    default:
        return 0x8007000d;
    }

    metadata.width = ReadWord(pHeader->wWidth);
    metadata.height = ReadWord(pHeader->wHeight);
    metadata.depth = metadata.arraySize = metadata.mipLevels = 1;
    metadata.dimension = DirectX::TEX_DIMENSION_TEXTURE2D; // TEX_DIMENSION_TEXTURE2D

    if (convFlags)
    {
        if (pHeader->bDescriptor & TGA_FLAGS_INVERTX)
            *convFlags |= CONV_FLAGS_INVERTX;

        if (pHeader->bDescriptor & TGA_FLAGS_INVERTY)
            *convFlags |= CONV_FLAGS_INVERTY;
    }

    offset = sizeof(TGA_HEADER);

    if (pHeader->bIDLength != 0)
    {
        offset += pHeader->bIDLength;
    }

    return 0;
}
}   // namespace ns_DirectX_DecodeTGAHeader

// @f4 0x141d3c2d0  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:240
// Clears each element of a typed array in place, using the element-type
// descriptor to choose the fill pattern.  src: reasoned name (in-place reset).
struct TypedArrayStorage {
    void* unk00;
    uint64_t count;
    uint32_t elementType;
    uint32_t unk14;
    uint64_t elementSize;
    void* unk20;
    void* elements;
};

extern "C" void DirectX_CopyScanline(void* dest, uint64_t byteCount, void* src,
                              uint64_t srcByteCount, uint32_t elementType,
                              uint32_t fill);

extern "C" int32_t ResetTypedArrayElements(TypedArrayStorage* array)
{
    void* element = array->elements;
    if (!element)
        return (int32_t)0x80004003;

    for (uint64_t i = 0; i < array->count; ++i) {
        DirectX_CopyScanline(element, array->elementSize, element,
                      array->elementSize, array->elementType, 1);
        element = (uint8_t*)element + array->elementSize;
    }
    return 0;
}

// @f4 0x141d3c360  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:261
namespace ns_DirectX_UncompressPixels {
// src: PC_PDB_2019 0x141d3c360 DirectX::_UncompressPixels (BSGraphics/Win32/DirectXTex/DirectXTexTGA.cpp), body from open-source DirectXTex (2012-13)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags);
}

long DirectX_SetAlphaChannelToOpaque(const DirectX::Image* image);  // src: reasoned (_SetAlphaChannelToOpaque, ICF-folded)

long DirectX_UncompressPixels(const void* pSource, size_t size, const DirectX::Image* image, unsigned long convFlags)
{
  if (!image || !image->pixels)
    return (long)0x80004003;

  size_t rowPitch;
  if (convFlags & 1) {
    rowPitch = image->width * 3;
  } else {
    size_t slicePitch;
    DirectX::ComputePitch(image->format, image->width, image->height, rowPitch, slicePitch, 0);
  }

  const uint8_t* sPtr = (const uint8_t*)pSource;
  const uint8_t* endPtr = sPtr + size;

  switch (image->format) {
  case 61:  // DXGI_FORMAT_R8_UNORM
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint8_t* dPtr = image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1))) + offset;
      for (size_t x = 0; x < image->width;) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        if (*sPtr & 0x80) {
          size_t j = (*sPtr & 0x7F) + 1;
          if (++sPtr >= endPtr)
            return (long)0x80004005;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = *sPtr;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
          ++sPtr;
        } else {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (sPtr + j > endPtr)
            return (long)0x80004005;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = *(sPtr++);
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        }
      }
    }
    break;

  case 86: {  // DXGI_FORMAT_B5G5R5A1_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint16_t* dPtr = (uint16_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width;) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        if (*sPtr & 0x80) {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (sPtr + 1 >= endPtr)
            return (long)0x80004005;
          uint16_t t = *sPtr | (*(sPtr + 1) << 8);
          if (t & 0x8000)
            nonzeroa = true;
          sPtr += 2;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = t;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        } else {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (sPtr + (j * 2) > endPtr)
            return (long)0x80004005;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            uint16_t t = *sPtr | (*(sPtr + 1) << 8);
            if (t & 0x8000)
              nonzeroa = true;
            sPtr += 2;
            *dPtr = t;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        }
      }
    }
    if (!nonzeroa) {
      long hr = DirectX_SetAlphaChannelToOpaque(image);
      if (hr < 0)
        return hr;
    }
  } break;

  case 28: {  // DXGI_FORMAT_R8G8B8A8_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint32_t* dPtr = (uint32_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width;) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        if (*sPtr & 0x80) {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          unsigned long t;
          if (convFlags & 1) {
            if (sPtr + 2 >= endPtr)
              return (long)0x80004005;
            t = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | 0xFF000000;
            sPtr += 3;
            nonzeroa = true;
          } else {
            if (sPtr + 3 >= endPtr)
              return (long)0x80004005;
            t = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | (*(sPtr + 3) << 24);
            if (*(sPtr + 3) > 0)
              nonzeroa = true;
            sPtr += 4;
          }
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = t;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        } else {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (convFlags & 1) {
            if (sPtr + (j * 3) > endPtr)
              return (long)0x80004005;
          } else {
            if (sPtr + (j * 4) > endPtr)
              return (long)0x80004005;
          }
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            if (convFlags & 1) {
              if (sPtr + 2 >= endPtr)
                return (long)0x80004005;
              *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | 0xFF000000;
              sPtr += 3;
              nonzeroa = true;
            } else {
              if (sPtr + 3 >= endPtr)
                return (long)0x80004005;
              *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | (*(sPtr + 3) << 24);
              if (*(sPtr + 3) > 0)
                nonzeroa = true;
              sPtr += 4;
            }
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        }
      }
    }
    if (!nonzeroa) {
      long hr = DirectX_SetAlphaChannelToOpaque(image);
      if (hr < 0)
        return hr;
    }
  } break;

  default:
    return (long)0x80004005;
  }

  return 0;
}
}   // namespace ns_DirectX_UncompressPixels

// @f4 0x141d3c910  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:581
namespace ns_DirectX_CopyPixels {
// src: PC_PDB_2019 0x141d3c910 DirectX::_CopyPixels (BSGraphics/Win32/DirectXTex/DirectXTexTGA.cpp), body from open-source DirectXTex (2012-13)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags);
}

long DirectX_SetAlphaChannelToOpaque(const DirectX::Image* image);  // src: reasoned (_SetAlphaChannelToOpaque, ICF-folded)

long DirectX_CopyPixels(const void* pSource, size_t size, const DirectX::Image* image, unsigned long convFlags)
{
  if (!image || !image->pixels)
    return (long)0x80004003;

  size_t rowPitch;
  if (convFlags & 1) {
    rowPitch = image->width * 3;
  } else {
    size_t slicePitch;
    DirectX::ComputePitch(image->format, image->width, image->height, rowPitch, slicePitch, 0);
  }

  const uint8_t* sPtr = (const uint8_t*)pSource;
  const uint8_t* endPtr = sPtr + size;

  switch (image->format) {
  case 61:  // DXGI_FORMAT_R8_UNORM
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint8_t* dPtr = image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1))) + offset;
      for (size_t x = 0; x < image->width; ++x) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        *dPtr = *(sPtr++);
        if (convFlags & 2)
          --dPtr;
        else
          ++dPtr;
      }
    }
    break;

  case 86: {  // DXGI_FORMAT_B5G5R5A1_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint16_t* dPtr = (uint16_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width; ++x) {
        if (sPtr + 1 >= endPtr)
          return (long)0x80004005;
        uint16_t t = *sPtr | (*(sPtr + 1) << 8);
        sPtr += 2;
        *dPtr = t;
        if (t & 0x8000)
          nonzeroa = true;
        if (convFlags & 2)
          --dPtr;
        else
          ++dPtr;
      }
    }
    if (!nonzeroa) {
      long hr = DirectX_SetAlphaChannelToOpaque(image);
      if (hr < 0)
        return hr;
    }
  } break;

  case 28: {  // DXGI_FORMAT_R8G8B8A8_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint32_t* dPtr = (uint32_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width; ++x) {
        if (convFlags & 1) {
          if (sPtr + 2 >= endPtr)
            return (long)0x80004005;
          *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | 0xFF000000;
          sPtr += 3;
          nonzeroa = true;
        } else {
          if (sPtr + 3 >= endPtr)
            return (long)0x80004005;
          *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | (*(sPtr + 3) << 24);
          if (*(sPtr + 3) > 0)
            nonzeroa = true;
          sPtr += 4;
        }
        if (convFlags & 2)
          --dPtr;
        else
          ++dPtr;
      }
    }
    if (!nonzeroa) {
      long hr = DirectX_SetAlphaChannelToOpaque(image);
      if (hr < 0)
        return hr;
    }
  } break;

  default:
    return (long)0x80004005;
  }

  return 0;
}
}   // namespace ns_DirectX_CopyPixels

// @f4 0x141d3cc70  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:745
namespace ns_DirectX_EncodeTGAHeader {
// src: PC_PDB_2019 0x141d3cc70
// src: DirectXTex jan2013 DirectXTexTGA.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_A8_UNORM = 65,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93
};

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
};


enum
{
    TGA_TRUECOLOR = 2,
    TGA_BLACK_AND_WHITE = 3,
    TGA_FLAGS_INVERTY = 0x20,
    CONV_FLAGS_SWIZZLE = 0x10000,
    CONV_FLAGS_888 = 0x20000
};

namespace DirectX
{

int32_t _EncodeTGAHeader(const Image& image, TGA_HEADER& header, uint32_t& convFlags)
{
    memset(&header, 0, sizeof(TGA_HEADER));

    if ((image.width > 0xFFFF) || (image.height > 0xFFFF))
    {
        return static_cast<int32_t>(0x80070032);
    }

    header.wWidth = static_cast<uint16_t>(image.width);
    header.wHeight = static_cast<uint16_t>(image.height);

    switch (image.format)
    {
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 32;
        header.bDescriptor = TGA_FLAGS_INVERTY | 8;
        convFlags |= CONV_FLAGS_SWIZZLE;
        break;

    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 32;
        header.bDescriptor = TGA_FLAGS_INVERTY | 8;
        break;

    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 24;
        header.bDescriptor = TGA_FLAGS_INVERTY;
        convFlags |= CONV_FLAGS_888;
        break;

    case DXGI_FORMAT_R8_UNORM:
    case DXGI_FORMAT_A8_UNORM:
        header.bImageType = TGA_BLACK_AND_WHITE;
        header.bBitsPerPixel = 8;
        header.bDescriptor = TGA_FLAGS_INVERTY;
        break;

    case DXGI_FORMAT_B5G5R5A1_UNORM:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 16;
        header.bDescriptor = TGA_FLAGS_INVERTY | 1;
        break;

    default:
        return static_cast<int32_t>(0x80070032);
    }

    return 0;
}

}
}   // namespace ns_DirectX_EncodeTGAHeader

// @f4 0x141d3cd90  bsgraphics/win32/directxtex/DirectXTexTGA.cpp:811
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _Copy24bppScanline
// in DirectXTexTGA.cpp: packs 32-bit BGRX pixels into a 24-bit scanline.

void DirectX_Copy24bppScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize)
{
    const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
    uint8_t* __restrict dPtr = reinterpret_cast<uint8_t*>(pDestination);

    const uint8_t* endPtr = dPtr + outSize;

    for (size_t count = 0; count < inSize; count += 4)
    {
        uint32_t t = *(sPtr++);

        if (dPtr + 2 > endPtr)
            return;

        *(dPtr++) = uint8_t(t & 0xFF);             // Blue
        *(dPtr++) = uint8_t((t & 0xFF00) >> 8);    // Green
        *(dPtr++) = uint8_t((t & 0xFF0000) >> 16); // Red
    }
}

// @f4 0x141d3ce00  bsgraphics/win32/directxtex/directxtex.h:222
void DirectX_Blob_Release();

void DirectX_Blob_dtor(void)
{
    DirectX_Blob_Release();
    return;
}
