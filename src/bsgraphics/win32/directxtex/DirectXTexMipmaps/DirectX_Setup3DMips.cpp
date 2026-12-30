#define NDEBUG
#include "f4_common.h"
#include <windows.h>
#include <dxgiformat.h>
#include <assert.h>
#include <string.h>
#include <algorithm>
namespace DirectX {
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
    HRESULT Initialize3D(DXGI_FORMAT fmt, size_t width, size_t height, size_t depth, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
};
HRESULT _Setup3DMips(const Image* baseImages, size_t depth, size_t levels, ScratchImage& mipChain);
// src: PC_PDB_2019 0x141d52be0
HRESULT _Setup3DMips(const Image* baseImages, size_t depth, size_t levels, ScratchImage& mipChain)
{
    if ( !baseImages || !depth )
        return E_INVALIDARG;

    assert( levels > 1 );

    size_t width = baseImages[0].width;
    size_t height = baseImages[0].height;

    HRESULT hr = mipChain.Initialize3D( baseImages[0].format, width, height, depth, levels );
    if ( FAILED(hr) )
        return hr;

    // Copy base images to top slice
    for( size_t slice=0; slice < depth; ++slice )
    {
        const Image& src = baseImages[slice];

        const Image *dest = mipChain.GetImage( 0, 0, slice );
        if ( !dest )
        {
            mipChain.Release();
            return E_POINTER;
        }

        assert( src.format == dest->format );

        uint8_t* pDest = dest->pixels;
        if ( !pDest )
        {
            mipChain.Release();
            return E_POINTER;
        }

        const uint8_t *pSrc = src.pixels;
        size_t rowPitch = src.rowPitch;
        for( size_t y = 0; y < height; ++y )
        {
            size_t msize = std::min<size_t>( dest->rowPitch, rowPitch );
            memcpy_s( pDest, dest->rowPitch, pSrc, msize );
            pSrc += rowPitch;
            pDest += dest->rowPitch;
        }
    }

    return S_OK;
}
}
