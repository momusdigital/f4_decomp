// BSRootTwistModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQsTransformf.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class BSRootTwistModifier : public hkbModifier
{
public:
    virtual ~BSRootTwistModifier();
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    float m_rootTwistAngle;   // 0x58
    uint8_t m_twistType[0x1];   // hkEnum<enum BSRootTwistModifier::SetTwistMethod,signed char>, 0x5c
    hkQsTransformf m_calculatedRotation;   // 0x60
};   // 0x90
