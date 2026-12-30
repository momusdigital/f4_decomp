// hkpVelocityAccumulator2: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkpVelocityAccumulator.h"

class hkpVelocityAccumulator2 : public hkpVelocityAccumulator
{
public:
    hkQuaternionf m_coreQworld;   // 0x80
    hkVector4f m_prevIntegrationLinearVelocity;   // 0x90
    hkVector4f m_prevIntegrationAngularVelocity;   // 0xa0
};   // 0xb0
