#include "f4_common.h"
#include "types/TGA_HEADER.h"
// src: PC_PDB_2019 0x141d3bc20 DirectX::SaveToTGAMemory (BSGraphics/Win32/DirectXTex/DirectXTexTGA.cpp)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

#pragma pack(push, 1)
#pragma pack(pop)

struct Image;  // the header encoder's symbol names a global Image // src: reasoned

namespace DirectX {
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
  long Initialize(size_t size);
  void Release();
  void* GetBufferPointer() const { return _buffer; }
  size_t GetBufferSize() const { return _size; }
private:
  void* _buffer;
  size_t _size;
};

int _EncodeTGAHeader(const ::Image& image, TGA_HEADER& header, unsigned int& convFlags);
void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch,
                  unsigned long flags);
void _SwizzleScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format,
                      unsigned long flags);
void _CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format,
                   unsigned long flags);
}

static inline void Copy24bppScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize)  // src: reasoned
{
  const uint32_t* sPtr = (const uint32_t*)pSource;
  uint8_t* dPtr = (uint8_t*)pDestination;
  const uint8_t* endPtr = dPtr + outSize;
  for (size_t count = 0; count < inSize; count += 4) {
    uint32_t t = *(sPtr++);
    if (dPtr + 2 > endPtr) return;
    *(dPtr++) = (uint8_t)(t & 0xFF);
    *(dPtr++) = (uint8_t)((t & 0xFF00) >> 8);
    *(dPtr++) = (uint8_t)((t & 0xFF0000) >> 16);
  }
}

long DirectX_SaveToTGAMemory(const DirectX::Image& image, DirectX::Blob& blob)
{
  if (!image.pixels) return (long)0x80004003;

  TGA_HEADER tga_header;
  unsigned int convFlags = 0;
  long hr = DirectX::_EncodeTGAHeader(*(const ::Image*)&image, tga_header, convFlags);
  if (hr < 0) return hr;

  blob.Release();

  unsigned int flags = convFlags;  // src: reasoned
  unsigned int is888 = flags & 0x20000;  // src: reasoned

  size_t rowPitch, slicePitch;
  if (is888) {
    rowPitch = image.width * 3;
    slicePitch = image.height * rowPitch;
  } else {
    DirectX::ComputePitch(image.format, image.width, image.height, rowPitch, slicePitch, 0);
  }

  hr = blob.Initialize(sizeof(TGA_HEADER) + slicePitch);
  if (hr < 0) return hr;

  uint8_t* dPtr = (uint8_t*)blob.GetBufferPointer();
  memcpy_s(dPtr, blob.GetBufferSize(), &tga_header, sizeof(TGA_HEADER));
  dPtr += sizeof(TGA_HEADER);

  const uint8_t* pPixels = image.pixels;

  for (size_t y = 0; y < image.height; ++y) {
    if (is888) {
      Copy24bppScanline(dPtr, rowPitch, pPixels, image.rowPitch);
    } else if (flags & 0x10000) {
      DirectX::_SwizzleScanline(dPtr, rowPitch, pPixels, image.rowPitch, image.format, 0);
    } else {
      DirectX::_CopyScanline(dPtr, rowPitch, pPixels, image.rowPitch, image.format, 0);
    }
    dPtr += rowPitch;
    pPixels += image.rowPitch;
  }

  return 0;
}
