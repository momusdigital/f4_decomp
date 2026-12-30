#pragma once
#include "f4_common.h"

class hkTransformf;
class hkVector4f;
struct hclCollidable
{
    char m_pad[0x90];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    hclCollidable *createCopy() const;
    void implicitSet(const hkTransformf &, const hkTransformf &, float, bool);
    void implicitSet(const hkTransformf &, const hkVector4f &, const hkVector4f &, float);
    void _stepForward(float);
};
