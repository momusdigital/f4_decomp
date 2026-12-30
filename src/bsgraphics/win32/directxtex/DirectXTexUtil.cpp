// Functions of bsgraphics/win32/directxtex/DirectXTexUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>
#include <string.h>
#include <windows.h>
#include <ole2.h>
#include <wincodec.h>
#include "shared/TexMetadata.h"
#include "shared/ScopedObject.h"
#include "shared/VirtualObject.h"

// @f4 0x141d37f80  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:215
namespace ns_DirectX_BitsPerPixel {
// src: DirectXTex (MIT License, Microsoft Corporation), BitsPerPixel in
// DirectXTexUtil.cpp: bits per pixel for each DXGI format (0 if unknown).

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

size_t DirectX_BitsPerPixel(DXGI_FORMAT fmt)
{
    switch (static_cast<int>(fmt))
    {
    case 1: case 2: case 3: case 4: // R32G32B32A32_*
        return 128;

    case 5: case 6: case 7: case 8: // R32G32B32_*
        return 96;

    case 9: case 10: case 11: case 12: case 13: case 14: // R16G16B16A16_*
    case 15: case 16: case 17: case 18:                  // R32G32_*
    case 19: case 20: case 21: case 22:                  // R32G8X24 and depth views
        return 64;

    case 23: case 24: case 25: case 26:                  // R10G10B10A2_*
    case 27: case 28: case 29: case 30: case 31: case 32: // R8G8B8A8_*
    case 33: case 34: case 35: case 36: case 37: case 38: // R16G16_*
    case 39: case 40: case 41: case 42: case 43:          // R32_*
    case 44: case 45: case 46: case 47:                   // R24G8 and depth views
    case 67: case 68: case 69:                            // R9G9B9E5, R8G8_B8G8, G8R8_G8B8
    case 87: case 88: case 89: case 90: case 91: case 92: case 93: // B8G8R8A8/X8, XR_BIAS
        return 32;

    case 48: case 49: case 50: case 51: case 52:                   // R8G8_*
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: // R16_*
    case 85: case 86:                                              // B5G6R5, B5G5R5A1
        return 16;

    case 60: case 61: case 62: case 63: case 64: case 65: // R8_*, A8_UNORM
    case 73: case 74: case 75: case 76: case 77: case 78: // BC2, BC3
    case 82: case 83: case 84:                            // BC5
    case 94: case 95: case 96: case 97: case 98: case 99: // BC6H, BC7
        return 8;

    case 66: // R1_UNORM
        return 1;

    case 70: case 71: case 72: // BC1
    case 79: case 80: case 81: // BC4
        return 4;

    default:
        return 0;
    }
}
}   // namespace ns_DirectX_BitsPerPixel

// @f4 0x141d38070  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:355
namespace ns_DirectX_ComputePitch {
// src: DirectXTex (MIT License, Microsoft Corporation), ComputePitch in
// DirectXTexUtil.cpp: row and slice pitch in bytes for a format and size.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

size_t DirectX_BitsPerPixel(DXGI_FORMAT fmt); // BitsPerPixel

// same result as std::max (returns a reference to the larger value)
template <class T> static inline const T& MaxOf(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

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

static inline bool IsPacked(DXGI_FORMAT fmt)
{
    return ((fmt == DXGI_FORMAT_R8G8_B8G8_UNORM) || (fmt == DXGI_FORMAT_G8R8_G8B8_UNORM));
}

void DirectX_ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags)
{
    if (IsCompressed(fmt))
    {
        size_t bpb = (fmt == DXGI_FORMAT_BC1_TYPELESS
                     || fmt == DXGI_FORMAT_BC1_UNORM
                     || fmt == DXGI_FORMAT_BC1_UNORM_SRGB
                     || fmt == DXGI_FORMAT_BC4_TYPELESS
                     || fmt == DXGI_FORMAT_BC4_UNORM
                     || fmt == DXGI_FORMAT_BC4_SNORM) ? 8 : 16;
        size_t nbw = MaxOf<size_t>(1, (width + 3) / 4);
        size_t nbh = MaxOf<size_t>(1, (height + 3) / 4);
        rowPitch = nbw * bpb;

        slicePitch = rowPitch * nbh;
    }
    else if (IsPacked(fmt))
    {
        rowPitch = ((width + 1) >> 1) * 4;

        slicePitch = rowPitch * height;
    }
    else
    {
        size_t bpp;

        if (flags & 0x10000)      // CP_FLAGS_24BPP
            bpp = 24;
        else if (flags & 0x20000) // CP_FLAGS_16BPP
            bpp = 16;
        else if (flags & 0x40000) // CP_FLAGS_8BPP
            bpp = 8;
        else
            bpp = DirectX_BitsPerPixel(fmt);

        if (flags & 1) // CP_FLAGS_LEGACY_DWORD
        {
            // pitch rounded to DWORDs, as some legacy DDS files expect
            rowPitch = ((width * bpp + 31) / 32) * sizeof(uint32_t);
            slicePitch = rowPitch * height;
        }
        else
        {
            rowPitch = (width * bpp + 7) / 8;
            slicePitch = rowPitch * height;
        }
    }
}
}   // namespace ns_DirectX_ComputePitch

// @f4 0x141d381f0  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:411
namespace ns_DirectX_MakeSRGB {
// src: DirectXTex (MIT License, Microsoft Corporation), MakeSRGB in
// DirectXTexUtil.cpp: the sRGB twin of a DXGI format (or the format itself).

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

DXGI_FORMAT DirectX_MakeSRGB(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case DXGI_FORMAT_R8G8B8A8_UNORM:
        return DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    case DXGI_FORMAT_BC1_UNORM:
        return DXGI_FORMAT_BC1_UNORM_SRGB;

    case DXGI_FORMAT_BC2_UNORM:
        return DXGI_FORMAT_BC2_UNORM_SRGB;

    case DXGI_FORMAT_BC3_UNORM:
        return DXGI_FORMAT_BC3_UNORM_SRGB;

    case DXGI_FORMAT_B8G8R8A8_UNORM:
        return DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;

    case DXGI_FORMAT_B8G8R8X8_UNORM:
        return DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;

    case DXGI_FORMAT_BC7_UNORM:
        return DXGI_FORMAT_BC7_UNORM_SRGB;

    default:
        return fmt;
    }
}
}   // namespace ns_DirectX_MakeSRGB

// @f4 0x141d382c0  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:446
namespace ns_DirectX_TexMetadata_ComputeIndex {
// src: DirectXTex (MIT License, Microsoft Corporation), TexMetadata::ComputeIndex in
// DirectXTexUtil.cpp: position of one image in the image list, or -1.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};


size_t DirectX_TexMetadata_ComputeIndex(const TexMetadata* self, size_t mip, size_t item, size_t slice)
{
    if (mip >= self->mipLevels)
        return size_t(-1);

    switch (self->dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (slice > 0)
            return size_t(-1);

        if (item >= self->arraySize)
            return size_t(-1);

        return (item * (self->mipLevels) + mip);

    case TEX_DIMENSION_TEXTURE3D:
        if (item > 0)
        {
            // No support for arrays of volumes
            return size_t(-1);
        }
        else
        {
            size_t index = 0;
            size_t d = self->depth;

            for (size_t level = 0; level < mip; ++level)
            {
                index += d;
                if (d > 1)
                    d >>= 1;
            }

            if (slice >= d)
                return size_t(-1);

            index += slice;

            return index;
        }
        break;

    default:
        return size_t(-1);
    }
}
}   // namespace ns_DirectX_TexMetadata_ComputeIndex

// @f4 0x141d38330  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:511
namespace ns_DirectX_Blob_Initialize {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Blob
{
    void* _buffer;
    size_t _size;

    int32_t DirectX_Blob_Initialize(size_t bytes);
};

void DirectX_Blob_Release(Blob* buffer);

int32_t Blob::DirectX_Blob_Initialize(size_t size)
{
    const int32_t invalidArgument = static_cast<int32_t>(0x80070057u);
    const int32_t outOfMemory = static_cast<int32_t>(0x8007000eu);
    if (!size)
        return invalidArgument;

    DirectX_Blob_Release(this);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    _buffer = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
    if (!_buffer)
    {
        DirectX_Blob_Release(this);
        return outOfMemory;
    }

    _size = size;
    return 0;
}
}   // namespace ns_DirectX_Blob_Initialize

// @f4 0x141d383d0  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:500
namespace ns_DirectX_Blob_Release {
// src: DirectXTex (MIT License, Microsoft Corporation), Blob::Release in
// DirectXTexUtil.cpp: frees a memory blob.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

// _aligned_free through the game's memory manager
static inline void AlignedFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, true);
}

struct Blob
{
    void*  buffer;
    size_t size;
    void Release();
};

void Blob::Release()
{
    if (buffer)
    {
        AlignedFree(buffer);
        buffer = 0;
    }

    size = 0;
}
}   // namespace ns_DirectX_Blob_Release

// @f4 0x141d38440  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:177
namespace ns_DirectX_GetWICCodec {
// src: DirectXTex (MIT License, Microsoft Corporation), _GetWICCodec in
// DirectXTexWIC.cpp: the WIC container GUID for a codec number.

struct _GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

extern "C" const _GUID GUID_ContainerFormatBmp_2; // GUID_ContainerFormatBmp
extern "C" const _GUID GUID_ContainerFormatJpeg_2; // GUID_ContainerFormatJpeg
extern "C" const _GUID GUID_ContainerFormatPng_2; // GUID_ContainerFormatPng
extern "C" const _GUID GUID_ContainerFormatTiff_2; // GUID_ContainerFormatTiff
extern "C" const _GUID GUID_ContainerFormatGif_2; // GUID_ContainerFormatGif
extern "C" const _GUID GUID_ContainerFormatWmp_2; // GUID_ContainerFormatWmp
extern "C" const _GUID GUID_ContainerFormatIco_2; // GUID_ContainerFormatIco
extern "C" const _GUID GUID_NULL_2; // GUID_NULL

enum WICCodecs
{
    WIC_CODEC_BMP = 1,
    WIC_CODEC_JPEG,
    WIC_CODEC_PNG,
    WIC_CODEC_TIFF,
    WIC_CODEC_GIF,
    WIC_CODEC_WMP,
    WIC_CODEC_ICO
};

const _GUID& DirectX_GetWICCodec(WICCodecs codec)
{
    switch (codec)
    {
    case WIC_CODEC_BMP:  return GUID_ContainerFormatBmp_2;
    case WIC_CODEC_JPEG: return GUID_ContainerFormatJpeg_2;
    case WIC_CODEC_PNG:  return GUID_ContainerFormatPng_2;
    case WIC_CODEC_TIFF: return GUID_ContainerFormatTiff_2;
    case WIC_CODEC_GIF:  return GUID_ContainerFormatGif_2;
    case WIC_CODEC_WMP:  return GUID_ContainerFormatWmp_2;
    case WIC_CODEC_ICO:  return GUID_ContainerFormatIco_2;
    default:             return GUID_NULL_2;
    }
}
}   // namespace ns_DirectX_GetWICCodec

// @f4 0x141d384d0  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:71
namespace ns_DirectX_WICToDXGI {
// src: DirectXTex (MIT License, Microsoft Corporation), _WICToDXGI in
// DirectXTexUtil.cpp: the DXGI format for a WIC pixel format GUID.

struct _GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

struct WICTranslate
{
    _GUID        wic;
    DXGI_FORMAT format;
};

extern WICTranslate g_WICFormats[17]; // g_WICFormats

DXGI_FORMAT DirectX_WICToDXGI(const _GUID& guid)
{
    for (size_t i = 0; i < 17; ++i)
    {
        if (memcmp(&g_WICFormats[i].wic, &guid, sizeof(_GUID)) == 0)
            return g_WICFormats[i].format;
    }

    return DXGI_FORMAT_UNKNOWN;
}
}   // namespace ns_DirectX_WICToDXGI

// @f4 0x141d38520  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:82
#pragma push_macro("NDEBUG")
namespace ns_DirectX_DXGIToWIC {
#define NDEBUG 1

struct WICTranslate
{
    GUID        wic;
    DXGI_FORMAT format;
};

extern "C" WICTranslate g_WICFormats[17];
extern "C" const uint64_t GUID_WICPixelFormat32bppRGBA_2[2];
extern "C" const uint64_t GUID_WICPixelFormat32bppGrayFloat[2];
extern "C" const uint64_t GUID_WICPixelFormat16bppGray[2];
extern "C" const uint64_t GUID_WICPixelFormat32bppBGRA_2[2];
extern "C" const uint64_t GUID_WICPixelFormat32bppBGR[2];
extern "C" const uint64_t GUID_NULL_2[2];

namespace DirectX
{
    // src: PC_PDB_2019 0x141d38520
    bool _DXGIToWIC( DXGI_FORMAT format, GUID& guid )
    {
        for( size_t i=0; i < 17; ++i )
        {
            if ( g_WICFormats[i].format == format )
            {
                uint64_t* dst = (uint64_t*)&guid;
                const uint64_t* src = (const uint64_t*)&g_WICFormats[i].wic;
                dst[0] = src[0];
                dst[1] = src[1];
                return true;
            }
        }

        switch( format )
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppRGBA_2[0];
                dst[1] = GUID_WICPixelFormat32bppRGBA_2[1];
            }
            return true;

        case DXGI_FORMAT_D32_FLOAT:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppGrayFloat[0];
                dst[1] = GUID_WICPixelFormat32bppGrayFloat[1];
            }
            return true;

        case DXGI_FORMAT_D16_UNORM:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat16bppGray[0];
                dst[1] = GUID_WICPixelFormat16bppGray[1];
            }
            return true;

        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppBGRA_2[0];
                dst[1] = GUID_WICPixelFormat32bppBGRA_2[1];
            }
            return true;

        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = GUID_WICPixelFormat32bppBGR[0];
                dst[1] = GUID_WICPixelFormat32bppBGR[1];
            }
            return true;

        default:
            break;
        }

        {
            uint64_t* dst = (uint64_t*)&guid;
            dst[0] = GUID_NULL_2[0];
            dst[1] = GUID_NULL_2[1];
        }
        return false;
    }
}
}   // namespace ns_DirectX_DXGIToWIC
#pragma pop_macro("NDEBUG")

// @f4 0x141d38620  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:121
#pragma push_macro("NDEBUG")
#pragma push_macro("NOMINMAX")
namespace ns_DirectX_WICBitsPerPixel {
#define NDEBUG 1
#define NOMINMAX


extern "C" IWICImagingFactory* s_Factory;
extern "C" const GUID CLSID_WICImagingFactory_2;
extern "C" const GUID GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70;
extern "C" const GUID GUID_e8eda601_3d48_431a_ab44_69059be88bbe;

namespace DirectX
{
    inline IWICImagingFactory* _GetWIC()
    {
        if ( s_Factory )
            return s_Factory;

        HRESULT hr = CoCreateInstance( CLSID_WICImagingFactory_2, nullptr, CLSCTX_INPROC_SERVER, GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70, (LPVOID*)&s_Factory );

        if ( FAILED(hr) )
        {
            s_Factory = nullptr;
            return nullptr;
        }

        return s_Factory;
    }

    // src: PC_PDB_2019 0x141d38620
    size_t _WICBitsPerPixel( REFGUID targetGuid )
    {
        IWICImagingFactory* pWIC = _GetWIC();
        if ( !pWIC )
            return 0;

        ScopedObject<IWICComponentInfo> cinfo;
        if ( FAILED( pWIC->CreateComponentInfo( targetGuid, &cinfo ) ) )
            return 0;

        WICComponentType type;
        if ( FAILED( cinfo->GetComponentType( &type ) ) )
            return 0;

        if ( type != WICPixelFormat )
            return 0;

        ScopedObject<IWICPixelFormatInfo> pfinfo;
        if ( FAILED( cinfo->QueryInterface( GUID_e8eda601_3d48_431a_ab44_69059be88bbe, reinterpret_cast<void**>( &pfinfo ) ) ) )
            return 0;

        UINT bpp;
        if ( FAILED( pfinfo->GetBitsPerPixel( &bpp ) ) )
            return 0;

        return bpp;
    }
}
}   // namespace ns_DirectX_WICBitsPerPixel
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NOMINMAX")

// @f4 0x141d38740  bsgraphics/win32/directxtex/DirectXTexUtil.cpp:149
namespace ns_DirectX_GetWIC {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetWIC in
// DirectXTexUtil.cpp: returns the shared WIC imaging factory, creating it on first use.

struct GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& rclsid, void* outer,
    unsigned long context, const GUID& riid, void** object);

struct IWICImagingFactory;

extern const GUID CLSID_WICImagingFactory_2; // CLSID_WICImagingFactory
extern const GUID GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70; // IID_IWICImagingFactory
extern IWICImagingFactory* s_Factory;

IWICImagingFactory* DirectX_GetWIC()
{
    if (s_Factory)
        return s_Factory;

    long hr = CoCreateInstance(CLSID_WICImagingFactory_2, 0, 1 /* CLSCTX_INPROC_SERVER */, GUID_ec5ec8a9_c395_4314_9c77_54d7a935ff70,
        (void**)&s_Factory);
    if (hr < 0)
    {
        s_Factory = 0;
        return 0;
    }

    return s_Factory;
}
}   // namespace ns_DirectX_GetWIC

// @f4 0x141d387d0  bsgraphics/win32/directxtex/scoped.h:48

struct ObjectHolder
{
    VirtualObject* object;
};

void ScopedObject_IWICComponentInfo_dtor(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown010();
        holder->object = NULL;
    }
}

// @f4 0x141d38800  bsgraphics/win32/directxtex/scoped.h:48
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICPixelFormatInfo_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
