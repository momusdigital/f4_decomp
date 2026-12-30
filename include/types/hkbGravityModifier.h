// hkbGravityModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class hkbGravityModifier : public hkbModifier
{
public:
    virtual ~hkbGravityModifier();
    virtual void activate(const hkbContext &);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    hkVector4f m_initialVelocityInMS;   // 0x60
    float m_gravityConstant;   // 0x70
    hkVector4f m_currentVelocityInMS;   // 0x80
    float m_secondsElapsed;   // 0x90
};   // 0xa0
