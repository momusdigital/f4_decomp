// Functions of bshavok/bhkWorldM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141db5110  bshavok/bhkWorldM.cpp:29

extern const __m128 xmm_3f0000003f0000003f0000003f000000;

class bhkWorld
{
public:
    virtual ~bhkWorld();

    void SethkOrigin(const hkVector4f& arOrigin);

    uint8_t unk08[0x48];
    hkVector4f hkOrigin;
    uint8_t unk60[0x120];
};

class bhkWorldM : public bhkWorld
{
public:
    bool CheckForMove(const hkVector4f& arPos);

protected:
    void CalcNewCenter(hkVector4f& arCenter);

public:
    hkVector4f WorldTotalSize;
    hkVector4f BorderSize;
    hkVector4f BroadPhaseSize;
};

// src: PC_PDB_2019 0x141db5110
bool bhkWorldM::CheckForMove(const hkVector4f& arPos)
{
    hkVector4f origin = hkOrigin;
    hkVector4f diff;
    diff.m_quad = _mm_sub_ps(arPos.m_quad, origin.m_quad);
    bool bMove = false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (bMove)
            break;
        bMove = fabsf(diff(i)) >= BorderSize(i);
    }
    if (bMove)
    {
        hkVector4f center = arPos;
        CalcNewCenter(center);
        __m128 delta = _mm_sub_ps(center.m_quad, origin.m_quad);
        __m128 absDelta = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
        bMove = (_mm_movemask_ps(_mm_cmple_ps(absDelta, xmm_3f0000003f0000003f0000003f000000)) & 7) != 7;
        if (bMove)
            SethkOrigin(center);
    }
    return bMove;
}

// @f4 0x141db51e0  bshavok/bhkWorldM.cpp:69
namespace ns_bhkWorldM_CalcNewCenter {
class bhkWorld
{
public:
    virtual ~bhkWorld();
    char pad08[0x178];
};

class bhkWorldM : public bhkWorld
{
public:
    static void ClampAxis(float& arCoord, float afSlack)
    {
        float fOver = arCoord;
        float fSign = (float)(fOver < 0.0f ? -1 : 1);
        fOver += afSlack * fSign;
        if (fSign * fOver > 0.0f)
            arCoord -= fOver;
    }
protected:
    void CalcNewCenter(hkVector4f& arCenter);
public:
    hkVector4f WorldTotalSize;
    hkVector4f BorderSize;
    hkVector4f BroadPhaseSize;
};

// Pulls each coordinate of the new world centre back so the broadphase stays inside the world's total extent.
// src: PC_PDB_2019 0x141db51e0
void bhkWorldM::CalcNewCenter(hkVector4f& arCenter)
{
        ClampAxis(arCenter(0), BroadPhaseSize(0) - WorldTotalSize(0));
        ClampAxis(arCenter(1), BroadPhaseSize(1) - WorldTotalSize(1));
        ClampAxis(arCenter(2), BroadPhaseSize(2) - WorldTotalSize(2));
}
}   // namespace ns_bhkWorldM_CalcNewCenter
