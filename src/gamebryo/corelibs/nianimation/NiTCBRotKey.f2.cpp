// Functions of gamebryo/corelibs/nianimation/NiTCBRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "shared/NiAnimationKey.h"
#include "types/NiRotKey.h"

// @f4 0x141c54860  gamebryo/corelibs/nianimation/NiTCBRotKey.cpp:37
namespace ns_NiTCBRotKey_Equal {
class NiQuaternion {
public:
    bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW && m_fX == q.m_fX && m_fY == q.m_fY && m_fZ == q.m_fZ;
    }
    float m_fW, m_fX, m_fY, m_fZ;
};

bool NiQuaternion_operator_eq(const NiQuaternion& q0, const NiQuaternion& q1);



class NiTCBRotKey : public NiRotKey {
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// src: PC_PDB_2019 0x141c54860
bool NiTCBRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiRotKey::Equal(key0, key1))
        return false;

    const NiTCBRotKey& tcb0 = (const NiTCBRotKey&)key0;
    const NiTCBRotKey& tcb1 = (const NiTCBRotKey&)key1;

    return tcb0.m_fTension == tcb1.m_fTension &&
        tcb0.m_fContinuity == tcb1.m_fContinuity &&
        tcb0.m_fBias == tcb1.m_fBias &&
        tcb0.m_A == tcb1.m_A &&
        NiQuaternion_operator_eq(tcb0.m_B, tcb1.m_B);
}
}   // namespace ns_NiTCBRotKey_Equal

// @f4 0x142af2260  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiTCBRotKey;

void init_ISQRT_ADDITIVE_CONSTANT_NiTCBRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiTCBRotKey = result;
}

// @f4 0x142af2280  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiTCBRotKey;

void init_ISQRT_FACTOR_NiTCBRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiTCBRotKey = result;
}
