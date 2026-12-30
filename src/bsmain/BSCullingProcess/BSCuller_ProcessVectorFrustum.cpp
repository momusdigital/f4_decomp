#include "f4_common.h"
#define NDEBUG
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <intrin.h>

using namespace DirectX;
using namespace DirectX::PackedVector;

class NiAVObject;
class BSCompoundFrustum;

extern const __m128 DirectX_g_XMZero;
extern const __m128 DirectX_g_XMOne; // DirectX::g_XMOne
extern const __m128 DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4;
extern const __m128i DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4;

// src: PC_PDB_2019 0x141ccbdd0
class BSCuller
{
public:
    struct GeometryFlags
    {
        bool bCullResults;
        bool bAlwaysRender;
        bool bBeginGroupingAlphas;
        bool bEndGroupingAlphas;
        bool bNoSortGroupedAlphas;
    };

    XMFLOAT4A kPlanes[6];
    XMFLOAT4A fpSphereBounds[512];
    NiAVObject* pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned int uiSize;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
    bool bIgnorePrecull;

private:
    void ProcessVectorFrustum(bool abUsePreviousResults);
};

// src: PC_PDB_2019 0x141ccbdd0
void BSCuller::ProcessVectorFrustum(bool abUsePreviousResults)
{
    __m128 planes[6];
    __m128 wideplanes[6][4];
    bool btempresult[4];
    const __m128 vZero = DirectX_g_XMZero;
    const __m128 vOne = DirectX_g_XMOne;

    planes[0] = XMLoadFloat4A(&kPlanes[0]);
    planes[1] = XMLoadFloat4A(&kPlanes[1]);
    planes[2] = XMLoadFloat4A(&kPlanes[2]);
    planes[3] = XMLoadFloat4A(&kPlanes[3]);
    planes[4] = XMLoadFloat4A(&kPlanes[4]);
    planes[5] = XMLoadFloat4A(&kPlanes[5]);

    for (int i = 0; i < 6; ++i)
    {
        wideplanes[i][0] = _mm_shuffle_ps(planes[i], planes[i], 0);
        wideplanes[i][1] = _mm_shuffle_ps(planes[i], planes[i], 0x55);
        wideplanes[i][2] = _mm_shuffle_ps(planes[i], planes[i], 0xaa);
        wideplanes[i][3] = _mm_shuffle_ps(planes[i], planes[i], 0xff);
    }

    bool& rUsePrevious = abUsePreviousResults; // Q14: alias for the flag, kept for the bytes (the PDB lists no such local)
    bool usePreviousResults = rUsePrevious; // Q14: snapshot of the flag at entry, kept for the bytes (the PDB lists no such local); without the snapshot and alias the text is still 946 B but the final test combines in the wrong register

    for (unsigned int i = 0; i < uiSize; i += 4)
    {
        rUsePrevious = !usePreviousResults;
        bool bTest = false;
        for (int j = 0; j < 4; ++j)
            bTest |= !(pFlags[i + j].bCullResults | pFlags[i + j].bAlwaysRender);
        bTest |= rUsePrevious;
        if (bTest)
        {
            // Q14: keep four bounds together for the bytes. Separate locals give 945 vs 946 bytes and change the first multiply.
            __m128 bounds[4];
            bounds[0] = XMLoadFloat4A(&fpSphereBounds[i]);
            bounds[1] = XMLoadFloat4A(&fpSphereBounds[i + 1]);
            bounds[2] = XMLoadFloat4A(&fpSphereBounds[i + 2]);
            bounds[3] = XMLoadFloat4A(&fpSphereBounds[i + 3]);
            __m128 result = vOne;
            for (int j = 0; j < 6; ++j)
            {
                __m128 dist = _mm_add_ps(_mm_mul_ps(bounds[0], wideplanes[j][0]),
                                         _mm_mul_ps(wideplanes[j][1], bounds[1]));
                dist = _mm_add_ps(dist, _mm_mul_ps(wideplanes[j][2], bounds[2]));
                dist = _mm_sub_ps(dist, wideplanes[j][3]);
                dist = _mm_add_ps(dist, bounds[3]);

                __m128 inside = _mm_cmple_ps(vZero, dist);
                result = _mm_mul_ps(result, _mm_or_ps(_mm_andnot_ps(inside, vZero),
                                                      _mm_and_ps(inside, vOne)));
            }

            __m128 clamped = _mm_max_ps(result, DirectX_g_XMZero);
            clamped = _mm_min_ps(clamped, DirectX_g_XMOne);
            clamped = _mm_mul_ps(clamped, DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4);
            __m128i packed = _mm_cvttps_epi32(clamped);
            packed = _mm_and_si128(packed, DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4);
            __m128i halves = _mm_shuffle_epi32(packed, 0xEE);
            packed = _mm_or_si128(packed, halves);
            halves = _mm_shuffle_epi32(packed, 0x55);
            halves = _mm_add_epi32(halves, halves);
            packed = _mm_or_si128(packed, halves);
            _mm_store_ss((float*)btempresult, _mm_castsi128_ps(packed));

            pFlags[i].bCullResults = pFlags[i].bAlwaysRender | btempresult[0];
            pFlags[i + 1].bCullResults = pFlags[i + 1].bAlwaysRender | btempresult[1];
            pFlags[i + 2].bCullResults = pFlags[i + 2].bAlwaysRender | btempresult[2];
            pFlags[i + 3].bCullResults = btempresult[3] | pFlags[i + 3].bAlwaysRender;
        }
    }
}
