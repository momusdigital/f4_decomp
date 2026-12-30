// Functions of bsgraphics/win32/directxtex/DirectXTexImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include <dxgiformat.h>
#include "MemoryManager.h"
#include "shared/TexMetadata.h"
#include "enums/DirectX.h"

// @f4 0x141d3ed90  bsgraphics/win32/directxtex/DirectXTexImage.cpp:238
namespace ns_DirectX_ScratchImage_Initialize {
// src: PC_PDB_2019 0x141d3ed90
// src: DirectXTex (MIT, Microsoft) DirectXTexImage.cpp, 2012 release: ScratchImage::Initialize

void* ourMemalign(unsigned int auiAlignment, size_t asSize);

namespace DirectX {

enum TEX_DIMENSION {
  TEX_DIMENSION_TEXTURE1D = 2,
  TEX_DIMENSION_TEXTURE2D = 3,
  TEX_DIMENSION_TEXTURE3D = 4
};

enum TEX_MISC_FLAG { TEX_MISC_TEXTURECUBE = 0x4 };
enum CP_FLAGS { CP_FLAGS_NONE = 0x0 };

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
  HRESULT Initialize(const TexMetadata& mdata);
  void Release();

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

inline bool IsVideo( DXGI_FORMAT fmt ) { return false; }
inline bool IsValid( DXGI_FORMAT fmt )
{
    return ( static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99 );
}

bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);
bool _CalculateMipLevels3D(size_t width, size_t height, size_t depth, size_t& mipLevels);
__declspec(noalias) void _DetermineImageArray(const TexMetadata& metadata, DWORD cpFlags, size_t& nImages, size_t& pixelSize);   // Q14: noalias chosen for the bytes
bool _SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, DWORD cpFlags, Image* images, size_t nImages);

HRESULT ScratchImage::Initialize( const TexMetadata& mdata )
{
    if ( !IsValid(mdata.format) || IsVideo(mdata.format) )
        return E_INVALIDARG;

    size_t mipLevels = mdata.mipLevels;

    switch( mdata.dimension )
    {
    case TEX_DIMENSION_TEXTURE1D:
        if ( !mdata.width || mdata.height != 1 || mdata.depth != 1 || !mdata.arraySize )
            return E_INVALIDARG;

        if ( !_CalculateMipLevels(mdata.width,1,mipLevels) )
            return E_INVALIDARG;
        break;

    case TEX_DIMENSION_TEXTURE2D:
        if ( !mdata.width || !mdata.height || mdata.depth != 1 || !mdata.arraySize )
            return E_INVALIDARG;

        if ( mdata.miscFlags & TEX_MISC_TEXTURECUBE )
        {
            if ( (mdata.arraySize % 6) != 0 )
                return E_INVALIDARG;
        }

        if ( !_CalculateMipLevels(mdata.width,mdata.height,mipLevels) )
            return E_INVALIDARG;
        break;

    case TEX_DIMENSION_TEXTURE3D:
        if ( !mdata.width || !mdata.height || !mdata.depth || mdata.arraySize != 1 )
            return E_INVALIDARG;

        if ( !_CalculateMipLevels3D(mdata.width,mdata.height,mdata.depth,mipLevels) )
            return E_INVALIDARG;
        break;

    default:
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    Release();

    _metadata.width = mdata.width;
    _metadata.height = mdata.height;
    _metadata.depth = mdata.depth;
    _metadata.arraySize = mdata.arraySize;
    _metadata.mipLevels = mipLevels;
    _metadata.miscFlags = mdata.miscFlags & TEX_MISC_TEXTURECUBE;
    _metadata.format = mdata.format;
    _metadata.dimension = mdata.dimension;

    size_t pixelSize, nimages;
    _DetermineImageArray( _metadata, CP_FLAGS_NONE, nimages, pixelSize );

    _image = new Image[ nimages ];
    if ( !_image )
        return E_OUTOFMEMORY;

    _nimages = nimages;
    memset( _image, 0, sizeof(Image) * nimages );

    _memory = reinterpret_cast<uint8_t*>( ourMemalign( 16, pixelSize ) );
    if ( !_memory )
    {
        Release();
        return E_OUTOFMEMORY;
    }
    _size = pixelSize;
    if ( !_SetupImageArray( _memory, pixelSize, _metadata, CP_FLAGS_NONE, _image, nimages ) )
    {
        Release();
        return E_FAIL;
    }

    return S_OK;
}

}
}   // namespace ns_DirectX_ScratchImage_Initialize

// @f4 0x141d3f000  bsgraphics/win32/directxtex/DirectXTexImage.cpp:318
namespace ns_DirectX_ScratchImage_Initialize1D {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize1D in
// DirectXTexImage.cpp: sets up a scratch 1D texture (array) image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT Initialize1D(DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels);
};

HRESULT DirectX_ScratchImage_Initialize2D(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT ScratchImage::Initialize1D(DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !length || !arraySize)
        return 0x80070057; // E_INVALIDARG

    // 1D is a special case of the 2D case
    HRESULT hr = DirectX_ScratchImage_Initialize2D(this, fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;

    metadata.dimension = DirectX::TEX_DIMENSION_TEXTURE1D; // TEX_DIMENSION_TEXTURE1D

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_Initialize1D

// @f4 0x141d3f060  bsgraphics/win32/directxtex/DirectXTexImage.cpp:333
namespace ns_DirectX_ScratchImage_Initialize2D {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize2D in
// DirectXTexImage.cpp: sets up a scratch 2D texture (array) image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
};

void DirectX_ScratchImage_Release(ScratchImage* images); // ScratchImage::Release
bool DirectX_CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);               // _CalculateMipLevels
void DirectX_DetermineImageArray(const TexMetadata& metadata, uint32_t cpFlags, size_t& nImages, size_t& pixelSize); // _DetermineImageArray
bool DirectX_SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, uint32_t cpFlags, Image* images, size_t nImages); // _SetupImageArray
void* ourMemalign(size_t alignment, size_t size); // aligned allocation

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT ScratchImage::Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !width || !height || !arraySize)
        return 0x80070057; // E_INVALIDARG

    if (!DirectX_CalculateMipLevels(width, height, mipLevels))
        return 0x80070057;

    DirectX_ScratchImage_Release(this);

    metadata.width = width;
    metadata.height = height;
    metadata.depth = 1;
    metadata.arraySize = arraySize;
    metadata.mipLevels = mipLevels;
    metadata.miscFlags = 0;
    metadata.format = fmt;
    metadata.dimension = DirectX::TEX_DIMENSION_TEXTURE2D; // TEX_DIMENSION_TEXTURE2D

    size_t pixelSizeOut, nimagesOut;
    DirectX_DetermineImageArray(metadata, 0, nimagesOut, pixelSizeOut);
    size_t nimages = nimagesOut;

    image = new Image[nimages];
    if (!image)
        return 0x8007000e; // E_OUTOFMEMORY

    this->nimages = nimages;
    memset(image, 0, sizeof(Image) * nimages);
    size_t pixelSize = pixelSizeOut;

    memory = reinterpret_cast<uint8_t*>(ourMemalign(16, pixelSize));
    if (!memory)
    {
        DirectX_ScratchImage_Release(this);
        return 0x8007000e;
    }
    size = pixelSize;
    if (!DirectX_SetupImageArray(memory, pixelSize, metadata, 0, image, nimages))
    {
        DirectX_ScratchImage_Release(this);
        return 0x80004005; // E_FAIL
    }

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_Initialize2D

// @f4 0x141d3f1e0  bsgraphics/win32/directxtex/DirectXTexImage.cpp:378
namespace ns_DirectX_ScratchImage_Initialize3D {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize3D in
// DirectXTexImage.cpp: sets up a scratch volume texture image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT Initialize3D(DXGI_FORMAT fmt, size_t width, size_t height, size_t depth, size_t mipLevels);
};

void DirectX_ScratchImage_Release(ScratchImage* images); // ScratchImage::Release
bool DirectX_CalculateMipLevels3D(size_t width, size_t height, size_t depth, size_t& mipLevels); // _CalculateMipLevels3D
void DirectX_DetermineImageArray(const TexMetadata& metadata, uint32_t cpFlags, size_t& nImages, size_t& pixelSize); // _DetermineImageArray
bool DirectX_SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, uint32_t cpFlags, Image* images, size_t nImages); // _SetupImageArray
void* ourMemalign(size_t alignment, size_t size); // aligned allocation

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT ScratchImage::Initialize3D(DXGI_FORMAT fmt, size_t width, size_t height, size_t depth, size_t mipLevels)
{
    if (!IsValid(fmt) || !width || !height || !depth)
        return 0x80070057; // E_INVALIDARG

    if (!DirectX_CalculateMipLevels3D(width, height, depth, mipLevels))
        return 0x80070057;

    DirectX_ScratchImage_Release(this);

    metadata.width = width;
    metadata.height = height;
    metadata.depth = depth;
    metadata.arraySize = 1;
    metadata.mipLevels = mipLevels;
    metadata.miscFlags = 0;
    metadata.format = fmt;
    metadata.dimension = DirectX::TEX_DIMENSION_TEXTURE3D; // TEX_DIMENSION_TEXTURE3D

    size_t pixelSizeOut, nimagesOut;
    DirectX_DetermineImageArray(metadata, 0, nimagesOut, pixelSizeOut);
    size_t nimages = nimagesOut;

    image = new Image[nimages];
    if (!image)
    {
        DirectX_ScratchImage_Release(this);
        return 0x8007000e; // E_OUTOFMEMORY
    }

    this->nimages = nimages;
    memset(image, 0, sizeof(Image) * nimages);
    size_t pixelSize = pixelSizeOut;

    memory = reinterpret_cast<uint8_t*>(ourMemalign(16, pixelSize));
    if (!memory)
    {
        DirectX_ScratchImage_Release(this);
        return 0x8007000e;
    }
    size = pixelSize;
    if (!DirectX_SetupImageArray(memory, pixelSize, metadata, 0, image, nimages))
    {
        DirectX_ScratchImage_Release(this);
        return 0x80004005; // E_FAIL
    }

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_Initialize3D

// @f4 0x141d3f360  bsgraphics/win32/directxtex/DirectXTexImage.cpp:426
namespace ns_DirectX_ScratchImage_InitializeCube {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeCube in
// DirectXTexImage.cpp: sets up a scratch cube map (array) image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT InitializeCube(DXGI_FORMAT fmt, size_t width, size_t height, size_t nCubes, size_t mipLevels);
};

HRESULT DirectX_ScratchImage_Initialize2D(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT ScratchImage::InitializeCube(DXGI_FORMAT fmt, size_t width, size_t height, size_t nCubes, size_t mipLevels)
{
    if (!IsValid(fmt) || !width || !height || !nCubes)
        return 0x80070057; // E_INVALIDARG

    // A DirectX11 cubemap is just a 2D texture array that is a multiple of 6 for each cube
    HRESULT hr = DirectX_ScratchImage_Initialize2D(this, fmt, width, height, nCubes * 6, mipLevels);
    if (hr < 0)
        return hr;

    metadata.miscFlags |= 4; // TEX_MISC_TEXTURECUBE

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_InitializeCube

// @f4 0x141d3f3d0  bsgraphics/win32/directxtex/DirectXTexImage.cpp:441
namespace ns_DirectX_ScratchImage_InitializeFromImage {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeFromImage in
// DirectXTexImage.cpp: makes a scratch image holding a copy of one image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT InitializeFromImage(const Image& srcImage, bool allow1D);
};

HRESULT DirectX_ScratchImage_Initialize2D(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

void DirectX_CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags); // _CopyScanline

// ScratchImage::Initialize1D
static inline HRESULT Initialize1D(ScratchImage* self, DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !length || !arraySize)
        return 0x80070057; // E_INVALIDARG

    // 1D is a special case of the 2D case
    HRESULT hr = DirectX_ScratchImage_Initialize2D(self, fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;

    self->metadata.dimension = 2; // TEX_DIMENSION_TEXTURE1D

    return 0;
}

HRESULT ScratchImage::InitializeFromImage(const Image& srcImage, bool allow1D)
{
    HRESULT hr = (srcImage.height > 1 || !allow1D)
                 ? DirectX_ScratchImage_Initialize2D(this, srcImage.format, srcImage.width, srcImage.height, 1, 1)
                 : Initialize1D(this, srcImage.format, srcImage.width, 1, 1);

    if (hr < 0)
        return hr;

    const uint8_t* sptr = srcImage.pixels;
    if (!sptr)
        return 0x80004003; // E_POINTER

    uint8_t* dptr = image[0].pixels;
    if (!dptr)
        return 0x80004003;

    for (size_t y = 0; y < srcImage.height; ++y)
    {
        DirectX_CopyScanline(dptr, image[0].rowPitch, sptr, srcImage.rowPitch, srcImage.format, 0); // TEXP_SCANLINE_NONE
        sptr += srcImage.rowPitch;
        dptr += image[0].rowPitch;
    }

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_InitializeFromImage

// @f4 0x141d3f510  bsgraphics/win32/directxtex/DirectXTexImage.cpp:468
namespace ns_DirectX_ScratchImage_InitializeArrayFromImages {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeArrayFromImages in
// DirectXTexImage.cpp: makes a scratch texture array holding copies of several images.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT InitializeArrayFromImages(const Image* images, size_t nImages, bool allow1D);
};

HRESULT DirectX_ScratchImage_Initialize2D(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

void DirectX_CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags); // _CopyScanline

// ScratchImage::Initialize1D
static inline HRESULT Initialize1D(ScratchImage* self, DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !length || !arraySize)
        return 0x80070057; // E_INVALIDARG

    // 1D is a special case of the 2D case
    HRESULT hr = DirectX_ScratchImage_Initialize2D(self, fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;

    self->metadata.dimension = 2; // TEX_DIMENSION_TEXTURE1D

    return 0;
}

HRESULT ScratchImage::InitializeArrayFromImages(const Image* images, size_t nImages, bool allow1D)
{
    if (!images || !nImages)
        return 0x80070057; // E_INVALIDARG

    DXGI_FORMAT format = images[0].format;
    size_t width = images[0].width;
    size_t height = images[0].height;

    for (size_t index = 0; index < nImages; ++index)
    {
        if (!images[index].pixels)
            return 0x80004003; // E_POINTER

        if (images[index].format != format || images[index].width != width || images[index].height != height)
        {
            // All images must be the same format, width, and height
            return 0x80004005; // E_FAIL
        }
    }

    HRESULT hr = (height > 1 || !allow1D)
                 ? DirectX_ScratchImage_Initialize2D(this, format, width, height, nImages, 1)
                 : Initialize1D(this, format, width, nImages, 1);

    if (hr < 0)
        return hr;

    for (size_t index = 0; index < nImages; ++index)
    {
        const uint8_t* sptr = images[index].pixels;
        if (!sptr)
            return 0x80004003;

        uint8_t* dptr = image[index].pixels;
        if (!dptr)
            return 0x80004003;

        for (size_t y = 0; y < height; ++y)
        {
            DirectX_CopyScanline(dptr, image[index].rowPitch, sptr, images[index].rowPitch, format, 0); // TEXP_SCANLINE_NONE
            sptr += images[index].rowPitch;
            dptr += image[index].rowPitch;
        }
    }

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_InitializeArrayFromImages

// @f4 0x141d3f740  bsgraphics/win32/directxtex/DirectXTexImage.cpp:518
namespace ns_DirectX_ScratchImage_InitializeCubeFromImages {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeCubeFromImages in
// DirectXTexImage.cpp: makes a scratch cube map holding copies of 6*n images.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT InitializeCubeFromImages(const Image* images, size_t nImages);
};

HRESULT DirectX_ScratchImage_InitializeArrayFromImages(ScratchImage* self, const Image* images, size_t nImages, bool allow1D); // ScratchImage::InitializeArrayFromImages

HRESULT ScratchImage::InitializeCubeFromImages(const Image* images, size_t nImages)
{
    if (!images || !nImages)
        return 0x80070057; // E_INVALIDARG

    // A DirectX11 cubemap is just a 2D texture array that is a multiple of 6 for each cube
    if ((nImages % 6) != 0)
        return 0x80070057;

    HRESULT hr = DirectX_ScratchImage_InitializeArrayFromImages(this, images, nImages, false);
    if (hr < 0)
        return hr;

    metadata.miscFlags |= 4; // TEX_MISC_TEXTURECUBE
    return 0;
}
}   // namespace ns_DirectX_ScratchImage_InitializeCubeFromImages

// @f4 0x141d3f7b0  bsgraphics/win32/directxtex/DirectXTexImage.cpp:536
namespace ns_DirectX_ScratchImage_Initialize3DFromImages {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize3DFromImages in
// DirectXTexImage.cpp: makes a scratch volume texture holding copies of its depth slices.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* operator_new_array(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return operator_new_array(size); }
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    HRESULT Initialize3DFromImages(const Image* images, size_t depth);
};

HRESULT DirectX_ScratchImage_Initialize2D(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D


void DirectX_CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags); // _CopyScanline

HRESULT DirectX_ScratchImage_Initialize3D(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t depth, size_t mipLevels); // ScratchImage::Initialize3D

HRESULT ScratchImage::Initialize3DFromImages(const Image* images, size_t depth)
{
    if (!images || !depth)
        return 0x80070057; // E_INVALIDARG

    DXGI_FORMAT format = images[0].format;
    size_t width = images[0].width;
    size_t height = images[0].height;

    for (size_t slice = 0; slice < depth; ++slice)
    {
        if (!images[slice].pixels)
            return 0x80004003; // E_POINTER

        if (images[slice].format != format || images[slice].width != width || images[slice].height != height)
        {
            // All images must be the same format, width, and height
            return 0x80004005; // E_FAIL
        }
    }

    HRESULT hr = DirectX_ScratchImage_Initialize3D(this, format, width, height, depth, 1);

    if (hr < 0)
        return hr;

    for (size_t slice = 0; slice < depth; ++slice)
    {
        const uint8_t* sptr = images[slice].pixels;
        if (!sptr)
            return 0x80004003;

        uint8_t* dptr = image[slice].pixels;
        if (!dptr)
            return 0x80004003;

        for (size_t y = 0; y < height; ++y)
        {
            DirectX_CopyScanline(dptr, image[slice].rowPitch, sptr, images[slice].rowPitch, format, 0); // TEXP_SCANLINE_NONE
            sptr += images[slice].rowPitch;
            dptr += image[slice].rowPitch;
        }
    }

    return 0;
}
}   // namespace ns_DirectX_ScratchImage_Initialize3DFromImages

// @f4 0x141d3f990  bsgraphics/win32/directxtex/DirectXTexImage.cpp:583
namespace ns_DirectX_ScratchImage_Release {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Release in
// DirectXTexImage.cpp: frees a scratch image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static inline void GameFree(void* memory, bool aligned)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, aligned);
}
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
    void Release();
};

void ScratchImage::Release()
{
    nimages = 0;
    size = 0;

    if (image)
    {
        GameFree(image, false); // delete [] _image
        image = 0;
    }

    if (memory)
    {
        GameFree(memory, true); // _aligned_free
        memory = 0;
    }

    memset(&metadata, 0, sizeof(metadata));
}
}   // namespace ns_DirectX_ScratchImage_Release

// @f4 0x141d3fa60  bsgraphics/win32/directxtex/DirectXTexImage.cpp:603
namespace ns_DirectX_ScratchImage_GetImage {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::GetImage in
// DirectXTexImage.cpp: finds one image by mip level, array item and depth slice.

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

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};


struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
};

const Image* ScratchImage::GetImage(size_t mip, size_t item, size_t slice) const
{
    if (mip >= metadata.mipLevels)
        return 0;

    size_t index = 0;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (slice > 0)
            return 0;

        if (item >= metadata.arraySize)
            return 0;

        index = item * (metadata.mipLevels) + mip;
        break;

    case TEX_DIMENSION_TEXTURE3D:
        if (item > 0)
        {
            // No support for arrays of volumes
            return 0;
        }
        else
        {
            size_t d = metadata.depth;

            for (size_t level = 0; level < mip; ++level)
            {
                index += d;
                if (d > 1)
                    d >>= 1;
            }

            if (slice >= d)
                return 0;

            index += slice;
        }
        break;

    default:
        return 0;
    }

    return &image[index];
}
}   // namespace ns_DirectX_ScratchImage_GetImage

// @f4 0x141d3faf0  bsgraphics/win32/directxtex/DirectXTexImage.cpp:34
namespace ns_DirectX_DetermineImageArray {
// src: DirectXTex (MIT License, Microsoft Corporation), _DetermineImageArray in
// DirectXTexImage.cpp: counts the images and pixel bytes a texture needs.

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

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void DirectX_ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, uint32_t flags); // ComputePitch

void DirectX_DetermineImageArray(const TexMetadata& metadata, unsigned long cpFlags, size_t& nImages, size_t& pixelSize)
{
    size_t totalPixelSize = 0;
    size_t nimages = 0;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        for (size_t item = 0; item < metadata.arraySize; ++item)
        {
            size_t w = metadata.width;
            size_t h = metadata.height;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                size_t rowPitch, slicePitch;
                DirectX_ComputePitch(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                totalPixelSize += slicePitch;
                ++nimages;

                if (h > 1)
                    h >>= 1;
                if (w > 1)
                    w >>= 1;
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        {
            size_t w = metadata.width;
            size_t h = metadata.height;
            size_t d = metadata.depth;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                size_t rowPitch, slicePitch;
                DirectX_ComputePitch(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                for (size_t slice = 0; slice < d; ++slice)
                {
                    totalPixelSize += slicePitch;
                    ++nimages;
                }

                if (h > 1)
                    h >>= 1;
                if (w > 1)
                    w >>= 1;
                if (d > 1)
                    d >>= 1;
            }
        }
        break;

    default:
        break;
    }

    nImages = nimages;
    pixelSize = totalPixelSize;
}
}   // namespace ns_DirectX_DetermineImageArray

// @f4 0x141d3fc80  bsgraphics/win32/directxtex/DirectXTexImage.cpp:113
namespace ns_DirectX_SetupImageArray {
// src: DirectXTex (MIT License, Microsoft Corporation), _SetupImageArray in
// DirectXTexImage.cpp: fills in the image list over one block of pixel memory.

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

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void DirectX_ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, uint32_t flags); // ComputePitch

bool DirectX_SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, unsigned long cpFlags, Image* images, size_t nImages)
{
    if (!images)
        return false;

    size_t index = 0;
    uint8_t* pixels = pMemory;
    const uint8_t* pEndBits = pMemory + pixelSize;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (metadata.arraySize == 0 || metadata.mipLevels == 0)
            return false;

        for (size_t item = 0; item < metadata.arraySize; ++item)
        {
            size_t w = metadata.width;
            size_t h = metadata.height;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                if (index >= nImages)
                    return false;

                size_t rowPitch, slicePitch;
                DirectX_ComputePitch(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                images[index].width = w;
                images[index].height = h;
                images[index].format = metadata.format;
                images[index].rowPitch = rowPitch;
                images[index].slicePitch = slicePitch;
                images[index].pixels = pixels;
                ++index;

                pixels += slicePitch;
                if (pixels > pEndBits)
                    return false;

                if (h > 1)
                    h >>= 1;

                if (w > 1)
                    w >>= 1;
            }
        }
        return true;

    case TEX_DIMENSION_TEXTURE3D:
        {
            if (metadata.mipLevels == 0 || metadata.depth == 0)
                return false;

            size_t w = metadata.width;
            size_t h = metadata.height;
            size_t d = metadata.depth;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                size_t rowPitch, slicePitch;
                DirectX_ComputePitch(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                for (size_t slice = 0; slice < d; ++slice)
                {
                    if (index >= nImages)
                        return false;

                    // all slices of one mip level sit next to each other in memory
                    images[index].width = w;
                    images[index].height = h;
                    images[index].format = metadata.format;
                    images[index].rowPitch = rowPitch;
                    images[index].slicePitch = slicePitch;
                    images[index].pixels = pixels;
                    ++index;

                    pixels += slicePitch;
                    if (pixels > pEndBits)
                        return false;
                }

                if (h > 1)
                    h >>= 1;

                if (w > 1)
                    w >>= 1;

                if (d > 1)
                    d >>= 1;
            }
        }
        return true;

    default:
        return false;
    }
}
}   // namespace ns_DirectX_SetupImageArray
