// hkpVelocityAccumulator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkMatrix3f;
class hkRotationf;
class hkVector4f;

class hkpVelocityAccumulator
{
public:
    void setCenterOfMassInWorld(const hkVector4f &);
    const hkVector4f &getCenterOfMassInWorld() const;
    void setCoreFromWorldMatrix(const hkMatrix3f &);
    const hkRotationf &getCoreFromWorldMatrix() const;
    void setFixed();

    uint8_t m_type[0x1];   // hkEnum<enum hkpVelocityAccumulator::hkpAccumulatorType,unsigned char>, 0x0
    uint8_t m_context[0x1];   // hkEnum<enum hkpVelocityAccumulator::hkpAccumulatorContext,unsigned char>, 0x1
    unsigned int m_deactivationClass;   // 0x4
    float m_gravityFactor;   // 0x8
    hkVector4f m_linearVel;   // 0x10
    hkVector4f m_angularVel;   // 0x20
    hkVector4f m_invMasses;   // 0x30
    hkVector4f m_scratch0;   // 0x40
    hkVector4f m_scratch1;   // 0x50
    hkVector4f m_scratch2;   // 0x60
    hkVector4f m_scratch3;   // 0x70
};   // 0x80
