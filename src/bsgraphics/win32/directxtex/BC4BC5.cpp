// Functions of bsgraphics/win32/directxtex/BC4BC5 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include <float.h>
#include <algorithm>

// @f4 0x141d59430  bsgraphics/win32/directxtex/BC4BC5.cpp:374
namespace ns_DirectX_D3DXDecodeBC4U {
// src: DirectXTex (BC4BC5.cpp), the public BC4 block decoder D3DXDecodeBC4U: for each of the 16 texels it
// reads the 3-bit palette index and expands the red value into (r, 0, 0, 1).

namespace DirectX
{
    typedef __m128 XMVECTOR;

    inline XMVECTOR XMVectorSet(float x, float y, float z, float w)
    {
        return _mm_set_ps(w, z, y, x);
    }

    struct BC4_UNORM
    {
        size_t GetIndex(size_t uOffset) const
        {
            return (size_t)((data >> (3 * uOffset + 16)) & 0x07);
        }

        union
        {
            struct
            {
                uint8_t red_0;
                uint8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };

    void D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

float DirectX_BC4_UNORM_DecodeFromIndex(const BC4_UNORM* block, size_t uOffset);   // BC4_UNORM::R (palette value for an index)

void DirectX::D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC)
{
    const BC4_UNORM* pBlock4 = reinterpret_cast<const BC4_UNORM*>(pBC);

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pColor[i] = XMVectorSet(DirectX_BC4_UNORM_DecodeFromIndex(pBlock4, pBlock4->GetIndex(i)), 0, 0, 1.0f);
    }
}
}   // namespace ns_DirectX_D3DXDecodeBC4U

// @f4 0x141d594a0  bsgraphics/win32/directxtex/BC4BC5.cpp:387
namespace ns_DirectX_D3DXDecodeBC4S {
// src: DirectXTex (BC4BC5.cpp), the public signed BC4 block decoder D3DXDecodeBC4S: for each of the 16 texels it
// reads the 3-bit palette index and expands the signed red value into (r, 0, 0, 1).

namespace DirectX
{
    typedef __m128 XMVECTOR;

    inline XMVECTOR XMVectorSet(float x, float y, float z, float w)
    {
        return _mm_set_ps(w, z, y, x);
    }

    struct BC4_SNORM
    {
        size_t GetIndex(size_t uOffset) const
        {
            return (size_t)((data >> (3 * uOffset + 16)) & 0x07);
        }

        union
        {
            struct
            {
                int8_t red_0;
                int8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };

    void D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

float DirectX_BC4_SNORM_DecodeFromIndex(const BC4_SNORM* block, size_t uOffset);   // BC4_SNORM::R (palette value for an index)

void DirectX::D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC)
{
    const BC4_SNORM* pBlock4 = reinterpret_cast<const BC4_SNORM*>(pBC);

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pColor[i] = XMVectorSet(DirectX_BC4_SNORM_DecodeFromIndex(pBlock4, pBlock4->GetIndex(i)), 0, 0, 1.0f);
    }
}
}   // namespace ns_DirectX_D3DXDecodeBC4S

// @f4 0x141d595c0  bsgraphics/win32/directxtex/BC4BC5.cpp:458
namespace ns_DirectX_D3DXDecodeBC5S {
struct Vec4
{
    __m128 v;
};

struct Packed
{
    uint64_t a;   // 0x00
    uint64_t b;   // 0x08
};

float DirectX_BC4_SNORM_DecodeFromIndex(Packed* self, uint32_t bits) throw();

void DirectX_D3DXDecodeBC5S(Vec4* pColor, Packed* pBC)
{
    for (uint64_t shift = 16; shift < 64; shift += 3)
    {
        pColor->v = _mm_set_ps(1.0f, 0.0f, (DirectX_BC4_SNORM_DecodeFromIndex((Packed*)&pBC->b, (uint32_t)(pBC->b >> shift) & 7)), (DirectX_BC4_SNORM_DecodeFromIndex(pBC, (uint32_t)(pBC->a >> shift) & 7)));
        ++pColor;
    }
}
}   // namespace ns_DirectX_D3DXDecodeBC5S

// @f4 0x141d59670  bsgraphics/win32/directxtex/BC4BC5.cpp:400
namespace ns_DirectX_D3DXEncodeBC4U {
// src: DirectXTex (BC4BC5.cpp), the public BC4 block encoder D3DXEncodeBC4U: takes the red channel of 16
// texels, finds the BC4 end points, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC4U(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4U(const float theTexelsU[], uint8_t& endpointU_0, uint8_t& endpointU_1);   // FindEndPointsBC4U
void DirectX_FindClosestUNORM(BC4_UNORM* pBC, const float theTexelsU[]);                              // FindClosestUNORM

void DirectX::D3DXEncodeBC4U(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM));
    BC4_UNORM* pBC4 = reinterpret_cast<BC4_UNORM*>(pBC);
    float theTexelsU[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
    }

    DirectX_FindEndPointsBC4U(theTexelsU, pBC4->red_0, pBC4->red_1);
    DirectX_FindClosestUNORM(pBC4, theTexelsU);
}
}   // namespace ns_DirectX_D3DXEncodeBC4U

// @f4 0x141d596c0  bsgraphics/win32/directxtex/BC4BC5.cpp:420
namespace ns_DirectX_D3DXEncodeBC4S {
// src: DirectXTex (BC4BC5.cpp), the public signed BC4 block encoder D3DXEncodeBC4S: takes the red channel
// of 16 texels, finds the BC4 end points, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    struct BC4_SNORM
    {
        int8_t red_0;
        int8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC4S(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4S(const float theTexelsU[], int8_t& endpointU_0, int8_t& endpointU_1);   // FindEndPointsBC4S
void DirectX_FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[]);                            // FindClosestSNORM

void DirectX::D3DXEncodeBC4S(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM));
    BC4_SNORM* pBC4 = reinterpret_cast<BC4_SNORM*>(pBC);
    float theTexelsU[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
    }

    DirectX_FindEndPointsBC4S(theTexelsU, pBC4->red_0, pBC4->red_1);
    DirectX_FindClosestSNORM(pBC4, theTexelsU);
}
}   // namespace ns_DirectX_D3DXEncodeBC4S

// @f4 0x141d59710  bsgraphics/win32/directxtex/BC4BC5.cpp:472
namespace ns_DirectX_D3DXEncodeBC5U {
// src: DirectXTex (BC4BC5.cpp), the public BC5 block encoder D3DXEncodeBC5U: splits 16 texels into their
// red and green channels, finds BC4 end points per channel, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC5U(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4U(const float theTexelsU[], uint8_t& endpointU_0, uint8_t& endpointU_1);   // FindEndPointsBC4U
void DirectX_FindClosestUNORM(BC4_UNORM* pBC, const float theTexelsU[]);                              // FindClosestUNORM

void DirectX::D3DXEncodeBC5U(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM) * 2);
    BC4_UNORM* pBCR = reinterpret_cast<BC4_UNORM*>(pBC);
    BC4_UNORM* pBCG = reinterpret_cast<BC4_UNORM*>(pBC + sizeof(BC4_UNORM));
    float theTexelsU[NUM_PIXELS_PER_BLOCK];
    float theTexelsV[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
        theTexelsV[i] = clr.y;
    }

    DirectX_FindEndPointsBC4U(theTexelsU, pBCR->red_0, pBCR->red_1);
    DirectX_FindEndPointsBC4U(theTexelsV, pBCG->red_0, pBCG->red_1);

    DirectX_FindClosestUNORM(pBCR, theTexelsU);
    DirectX_FindClosestUNORM(pBCG, theTexelsV);
}
}   // namespace ns_DirectX_D3DXEncodeBC5U

// @f4 0x141d597b0  bsgraphics/win32/directxtex/BC4BC5.cpp:505
namespace ns_DirectX_D3DXEncodeBC5S {
// src: DirectXTex (BC4BC5.cpp), the public signed BC5 block encoder D3DXEncodeBC5S: splits 16 texels into their
// red and green channels, finds BC4 end points per channel, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    struct BC4_SNORM
    {
        int8_t red_0;
        int8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC5S(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4S(const float theTexelsU[], int8_t& endpointU_0, int8_t& endpointU_1);   // FindEndPointsBC4S
void DirectX_FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[]);                            // FindClosestSNORM

void DirectX::D3DXEncodeBC5S(uint8_t* pBC, const XMVECTOR* pColor, unsigned long flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM) * 2);
    BC4_SNORM* pBCR = reinterpret_cast<BC4_SNORM*>(pBC);
    BC4_SNORM* pBCG = reinterpret_cast<BC4_SNORM*>(pBC + sizeof(BC4_UNORM));
    float theTexelsU[NUM_PIXELS_PER_BLOCK];
    float theTexelsV[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
        theTexelsV[i] = clr.y;
    }

    DirectX_FindEndPointsBC4S(theTexelsU, pBCR->red_0, pBCR->red_1);
    DirectX_FindEndPointsBC4S(theTexelsV, pBCG->red_0, pBCG->red_1);

    DirectX_FindClosestSNORM(pBCR, theTexelsU);
    DirectX_FindClosestSNORM(pBCG, theTexelsV);
}
}   // namespace ns_DirectX_D3DXEncodeBC5S

// @f4 0x141d59850  bsgraphics/win32/directxtex/BC4BC5.cpp:163
extern const float real_3f800000;  // upper bound
extern const float real_bf800000;  // lower bound
extern const float real_42fe0000;  // scale
extern const float real_3f000000;  // rounding for positive values
extern const float real_bf000000;  // rounding for negative values

// Packs a normalised float into a signed byte: NaN becomes 0, the value is clamped, scaled and rounded.
void DirectX_FloatToSNorm(float value, int8_t* packed)
{
    if (_isnan(value))
        value = 0.0f;
    else if (value > real_3f800000)
        value = real_3f800000;
    else if (!(value >= real_bf800000))
        value = real_bf800000;
    value *= real_42fe0000;
    if (value >= 0.0f)
        value += real_3f000000;
    else
        value += real_bf000000;
    *packed = static_cast<int8_t>(value);
}

// @f4 0x141d5a7b0  bsgraphics/win32/directxtex/BC4BC5.cpp:299
// DirectX_FindEndPointsBC5U: applies the same operation to two targets, each with its own pair of
// arguments.

void* DirectX_FindEndPointsBC4U(void* a_target, void* a_first, void* a_second);

void* DirectX_FindEndPointsBC5U(void* a_targetA, void* a_targetB, void* a_firstA, void* a_secondA, void* a_firstB,
                    void* a_secondB)
{
    DirectX_FindEndPointsBC4U(a_targetA, a_firstA, a_secondA);
    return DirectX_FindEndPointsBC4U(a_targetB, a_firstB, a_secondB);
}

// @f4 0x141d5a7f0  bsgraphics/win32/directxtex/BC4BC5.cpp:307
void DirectX_FindEndPointsBC4S(unsigned __int64, unsigned __int64, unsigned __int64);

void DirectX_FindEndPointsBC5S(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	DirectX_FindEndPointsBC4S(auiArg0, auiArg2, auiArg3);
	DirectX_FindEndPointsBC4S(auiArg1, auiArg4, auiArg5);
}

// @f4 0x141d5b3b0  bsgraphics/win32/directxtex/BC4BC5.cpp:53
namespace ns_DirectX_BC4_UNORM_DecodeFromIndex {
// src: PC_PDB_2019 0x141d5b3b0

namespace DirectX
{
    class BC4_UNORM
    {
    public:
        float DecodeFromIndex(unsigned long long index) const;

        unsigned char m_data[8];
    };
}

float DirectX::BC4_UNORM::DecodeFromIndex(unsigned long long uIndex) const
{
    if (uIndex == 0)
        return static_cast<float>(m_data[0]) * (1.0f / 255.0f);

    if (uIndex == 1)
        return static_cast<float>(m_data[1]) * (1.0f / 255.0f);

    float const value0 = static_cast<float>(m_data[0]) * (1.0f / 255.0f);
    float const value1 = static_cast<float>(m_data[1]) * (1.0f / 255.0f);

    if (m_data[0] > m_data[1])
    {
        unsigned long long const step = uIndex - 1;
        return (static_cast<float>(7 - step) * value0 + static_cast<float>(step) * value1) * (1.0f / 7.0f);
    }

    if (uIndex == 6)
        return 0.0f;

    if (uIndex == 7)
        return 1.0f;

    unsigned long long const step = uIndex - 1;
    return (static_cast<float>(5 - step) * value0 + static_cast<float>(step) * value1) * (1.0f / 5.0f);
}
}   // namespace ns_DirectX_BC4_UNORM_DecodeFromIndex

// @f4 0x141d5b4c0  bsgraphics/win32/directxtex/BC4BC5.cpp:136
uint32_t DirectX_BC4_SNORM_GetIndex(uint64_t* bits, uint8_t index)
{
    uint8_t scaled = (uint8_t)(index * 3);
    uint8_t shift = (uint8_t)(scaled + 0x10);
    return (uint32_t)(*bits >> shift) & 7;
}

// @f4 0x141d5b4e0  bsgraphics/win32/directxtex/BC4BC5.cpp:77
uint32_t DirectX_BC4_UNORM_GetIndex(uint64_t* bits, uint8_t index)
{
    uint8_t doubled = (uint8_t)(index + index);
    index = (uint8_t)(index + doubled);
    uint32_t shift = (uint8_t)(index + 16);
    return (uint32_t)((*bits >> shift) & 7);
}

// @f4 0x141d5b500  bsgraphics/win32/directxtex/BC4BC5.cpp:103
namespace ns_DirectX_BC4_SNORM_R {
class BitPacked;

uint32_t DirectX_BC4_SNORM_DecodeFromIndex(BitPacked* self, uint32_t bits);

class BitPacked {
public:
    uint64_t words;

    uint32_t ExtractField(uint8_t value);
};

uint32_t BitPacked::ExtractField(uint8_t uOffset)
{
    uint8_t doubled = uOffset + uOffset;
    uint8_t shift = uOffset + doubled + 0x10;
    uint32_t bits = (uint32_t)((words >> shift) & 7);
    return DirectX_BC4_SNORM_DecodeFromIndex(this, bits);
}
}   // namespace ns_DirectX_BC4_SNORM_R

// @f4 0x141d5b520  bsgraphics/win32/directxtex/BC4BC5.cpp:47
void DirectX_BC4_UNORM_DecodeFromIndex(void *object, uint32_t value);

void DirectX_BC4_UNORM_R(void *object, unsigned char index) {
  unsigned char doubled = index + index;
  index += doubled;
  unsigned char shift = index + 0x10;
  uint64_t bits = *static_cast<uint64_t *>(object);
  DirectX_BC4_UNORM_DecodeFromIndex(object, static_cast<uint32_t>((bits >> shift) & 7));
}

// @f4 0x141d5b540  bsgraphics/win32/directxtex/BC4BC5.cpp:141
void DirectX_BC4_SNORM_SetIndex(uint64_t* value, uint64_t bitOffset, uint64_t bits)
{
    uint64_t mask = ~(7ULL << (bitOffset * 3 + 16));
    *value = (*value & mask) | (bits << (bitOffset * 3 + 16));
}

// @f4 0x141d5b570  bsgraphics/win32/directxtex/BC4BC5.cpp:82
void DirectX_BC4_UNORM_SetIndex(uint64_t* value, uint64_t bitOffset, uint64_t bits)
{
    uint64_t mask = ~(7ULL << (bitOffset * 3 + 16));
    *value = (*value & mask) | (bits << (bitOffset * 3 + 16));
}
