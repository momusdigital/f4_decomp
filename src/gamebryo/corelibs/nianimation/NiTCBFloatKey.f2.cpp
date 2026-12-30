// Functions of gamebryo/corelibs/nianimation/NiTCBFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiAnimationKey.h"
#include "types/NiFloatKey.h"
#include "types/NiTCBFloatKey.h"

// @f4 0x141c529b0  gamebryo/corelibs/nianimation/NiTCBFloatKey.cpp:40
// src: PC_PDB_2019 0x141c529b0




// Two TCB float keys are equal when the base float key matches and every
// tension/continuity/bias parameter and derived tangent matches.
bool NiTCBFloatKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiFloatKey::Equal(key0, key1))
        return false;

    const NiTCBFloatKey& tcb0 = static_cast<const NiTCBFloatKey&>(key0);
    const NiTCBFloatKey& tcb1 = static_cast<const NiTCBFloatKey&>(key1);

    return tcb0.m_fTension == tcb1.m_fTension
        && tcb0.m_fContinuity == tcb1.m_fContinuity
        && tcb0.m_fBias == tcb1.m_fBias
        && tcb0.m_fDS == tcb1.m_fDS
        && tcb0.m_fDD == tcb1.m_fDD;
}
