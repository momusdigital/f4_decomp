#include "f4_common.h"
#include <emmintrin.h>
#include "hkAabb16.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

template<class T0>
class NiPointer
{
public:
    T0* m_pObject;   // 0x0
};

class hknpBSWorld
{
public:
    unsigned char unk00[0x180];
    __m128 m_bitOffsetLow;    // 0x180 (hkIntSpaceUtil::m_bitOffsetLow)
    __m128 m_bitOffsetHigh;   // 0x190 (hkIntSpaceUtil::m_bitOffsetHigh)
    __m128 m_bitScale;        // 0x1a0 (hkIntSpaceUtil::m_bitScale)
    __m128 m_bitScaleInv;     // 0x1b0 (hkIntSpaceUtil::m_bitScaleInv)
};

class bhkWorld
{
public:
    unsigned char unk00[0x60];
    hknpBSWorld* spWorldNP;   // 0x60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();   // 0x1403b49a0
};

class PlayerCharacter : public TESObjectREFR
{
};

extern NiPointer<PlayerCharacter> pPlayer;
extern const __m128 hkVector4fComparison_maskToComparison_4_utility;   // hkVector4fComparison mask X
extern const __m128 hkVector4fComparison_maskToComparison_8_utility;   // hkVector4fComparison mask Y
extern const __m128 hkVector4fComparison_maskToComparison_16_utility;   // hkVector4fComparison mask Z

static const float fHk2BSScaleSC = 69.99125f;

// Q14: mirrors hkVector4f::getComponent(int) with separate mask symbols so lower.y stays in xmm0/xmm1.
static inline float extractLane(__m128 mask, __m128 v)
{
    __m128 selected = _mm_and_ps(mask, v);
    __m128 zwxy = _mm_shuffle_ps(selected, selected, 0x4e);
    selected = _mm_or_ps(selected, zwxy);
    __m128 yxwz = _mm_shuffle_ps(selected, selected, 0xb1);
    selected = _mm_or_ps(selected, yxwz);
    return _mm_cvtss_f32(selected);
}

namespace NVFlex
{
    // Inlined body of NVFlex::getHavokWorld (0x140274b10).
    static inline const hknpBSWorld* getHavokWorldImpl()
    {
        if (!pPlayer.m_pObject)
            return 0;
        TESObjectCELL* cell = pPlayer.m_pObject->pParentCell;
        if (!cell)
            return 0;
        bhkWorld* world = cell->GetHavokWorld();
        if (!world)
            return 0;
        return world->spWorldNP;
    }

    // src: PC_PDB_2019 0x140274960
    bool getBounds(hkAabb16 const& b16, NiPoint3& lower, NiPoint3& upper)
    {
        const hknpBSWorld* world = getHavokWorldImpl();
        if (!world)
            return false;

        __m128i zero = _mm_setzero_si128();
        __m128i packed = _mm_load_si128(reinterpret_cast<const __m128i*>(&b16));
        __m128i minInt = _mm_unpacklo_epi16(packed, zero);
        __m128i maxInt = _mm_unpackhi_epi16(packed, zero);
        __m128 minF = _mm_cvtepi32_ps(minInt);
        __m128 maxF = _mm_cvtepi32_ps(maxInt);
        __m128 scale = world->m_bitScaleInv;
        __m128 offset = world->m_bitOffsetLow;
        __m128 lo = _mm_sub_ps(_mm_mul_ps(minF, scale), offset);
        __m128 hi = _mm_sub_ps(_mm_mul_ps(maxF, scale), offset);

        lower.x = extractLane(hkVector4fComparison_maskToComparison_4_utility, lo) * fHk2BSScaleSC;
        lower.y = extractLane(hkVector4fComparison_maskToComparison_8_utility, lo) * fHk2BSScaleSC;
        lower.z = extractLane(hkVector4fComparison_maskToComparison_16_utility, lo) * fHk2BSScaleSC;
        upper.x = extractLane(hkVector4fComparison_maskToComparison_4_utility, hi) * fHk2BSScaleSC;
        upper.y = extractLane(hkVector4fComparison_maskToComparison_8_utility, hi) * fHk2BSScaleSC;
        upper.z = extractLane(hkVector4fComparison_maskToComparison_16_utility, hi) * fHk2BSScaleSC;
        return true;
    }
}
