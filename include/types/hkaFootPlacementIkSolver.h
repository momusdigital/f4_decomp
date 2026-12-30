// hkaFootPlacementIkSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    virtual ~hkaFootPlacementIkSolver();

    __declspec(align(8)) uint8_t m_setup[0x80];   // hkaFootPlacementIkSolver::Setup, 0x10
    float m_currentWeight;   // 0x90
    float m_previousGroundHeightWS;   // 0x94
    hkVector4f m_previousGroundNormalWS;   // 0xa0
    float m_previousVerticalDisplacement;   // 0xb0
    hkBool m_isFootLocked;   // 0xb4
    hkVector4f m_lockedFootPositionInWS;   // 0xc0
    float m_footLockUnlockFactor;   // 0xd0
    hkBool m_firstTime;   // 0xd4
    hkVector4f m_footUnlockingOffset;   // 0xe0
};   // 0xf0
