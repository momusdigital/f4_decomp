#include "f4_common.h"

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game's global operator delete frees through the MemoryManager.
inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// src: VS2012 <vector>, reduced to what this function uses (the game's build calls _Orphan_all through msvcp).
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T> class allocator {};

    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    template <class T, class A = allocator<T> >
    class vector : public _Container_base0
    {
    public:
        vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~vector() { _Tidy(); }

        size_t capacity() const { return _Myend - _Myfirst; }
        size_t max_size() const { return (size_t)-1 / sizeof(T); }

        void reserve(size_t _Count)
        {
            if (capacity() < _Count)
            {
                if (max_size() < _Count)
                    _Xlen();
                _Reallocate(_Count);
            }
        }

        void push_back(const T& _Val);
        T& operator[](size_t _Pos) { return _Myfirst[_Pos]; }

    protected:
        void _Reallocate(size_t _Count);
        void _Xlen() const { _Xlength_error("vector<T> too long"); }
        void _Tidy()
        {
            if (_Myfirst != 0)
            {
                this->_Orphan_all();
                ::operator delete((void*)_Myfirst);
            }
            _Myfirst = 0;
            _Mylast = 0;
            _Myend = 0;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

// src: PC_PDB_2019 0x141d51bb0, DirectXTex (DirectXTexMipmaps.cpp), DirectX::GenerateMipMaps3D (metadata overload)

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

    enum TEX_DIMENSION
    {
        TEX_DIMENSION_TEXTURE1D = 2,
        TEX_DIMENSION_TEXTURE2D = 3,
        TEX_DIMENSION_TEXTURE3D = 4,
    };

    struct TexMetadata
    {
        size_t ComputeIndex(size_t mip, size_t item, size_t slice) const;

        unsigned __int64 width;         // 00
        unsigned __int64 height;        // 08
        unsigned __int64 depth;         // 10
        unsigned __int64 arraySize;     // 18
        unsigned __int64 mipLevels;     // 20
        unsigned int miscFlags;         // 28
        DXGI_FORMAT format;             // 2c
        TEX_DIMENSION dimension;        // 30
    };

    inline bool IsValid(DXGI_FORMAT fmt)
    {
        return (static_cast<unsigned __int64>(fmt) >= 1 && static_cast<unsigned __int64>(fmt) <= 99);
    }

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

    // only writes mipLevels (its body is visible in the original unit)
    __declspec(noalias) bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels);

    long GenerateMipMaps3D(const Image* srcImages, unsigned __int64 nimages, const TexMetadata& metadata, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain);
}

// _Setup3DMips only writes through the mip chain it is given (its body is visible in the original unit).
// src: PC_PDB_2019 (DirectX::_Setup3DMips, _Generate3DMipsPointFilter, _Generate3DMipsBoxFilter; static in their unit)
__declspec(noalias) long DirectX_Setup3DMips(const DirectX::Image* baseImages, unsigned __int64 depth, unsigned __int64 levels, DirectX::ScratchImage& mipChain);
long DirectX_Generate3DMipsPointFilter(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);
long DirectX_Generate3DMipsBoxFilter(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);

long DirectX::GenerateMipMaps3D(const Image* srcImages, unsigned __int64 nimages, const TexMetadata& metadata, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain)
{
    if (!srcImages || !nimages || !IsValid(metadata.format)
        || !ispow2(metadata.width) || !ispow2(metadata.height) || !ispow2(metadata.depth))
        return E_INVALIDARG;

    if (metadata.dimension != TEX_DIMENSION_TEXTURE3D
        || IsCompressed(metadata.format))
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;

    if (!_CalculateMipLevels3D(metadata.width, metadata.height, metadata.depth, levels))
        return E_INVALIDARG;

    std::vector<const Image> baseImages;
    baseImages.reserve(metadata.depth);
    for (unsigned __int64 slice = 0; slice < metadata.depth; ++slice)
    {
        unsigned __int64 index = metadata.ComputeIndex(0, 0, slice);
        if (index >= nimages)
            return E_FAIL;

        const Image& src = srcImages[index];
        if (!src.pixels)
            return E_POINTER;

        if (src.format != metadata.format || src.width != metadata.width || src.height != metadata.height)
        {
            // All base images must be the same format, width, and height
            return E_FAIL;
        }

        baseImages.push_back(src);
    }

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case TEX_FILTER_FANT:
        hr = DirectX_Setup3DMips(&baseImages[0], metadata.depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = DirectX_Generate3DMipsBoxFilter(metadata.depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_POINT:
        hr = DirectX_Setup3DMips(&baseImages[0], metadata.depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = DirectX_Generate3DMipsPointFilter(metadata.depth, levels, mipChain);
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
