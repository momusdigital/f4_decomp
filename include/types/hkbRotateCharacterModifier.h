// hkbRotateCharacterModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbContext;
class hkbGeneratorOutput;

class hkbRotateCharacterModifier : public hkbModifier
{
public:
    virtual ~hkbRotateCharacterModifier();
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void setInternalState(const hkReferencedObject &);

    float m_degreesPerSecond;   // 0x58
    float m_speedMultiplier;   // 0x5c
    hkVector4f m_axisOfRotation;   // 0x60
    float m_angle;   // 0x70
};   // 0x80
