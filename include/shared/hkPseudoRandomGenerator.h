#pragma once
#include "f4_common.h"

// Havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h:15  (size 0x8)
class hkQuaternionf;
class hkRotationf;
class hkVector4f;
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int getRand32();
    float getRandReal01();
    float getRandReal11();
    float getRandRange(float, float);
    void getRandomRotation(hkQuaternionf &);
    void getRandomRotation(hkRotationf &);
    void getRandomVector11(hkVector4f &);
    void getRandomVectorRange(const hkVector4f &, const hkVector4f &, hkVector4f &);
    void getRandomVectorRange(float, hkVector4f &);
    void getRandomVector01(hkVector4f &);
    void getRandomPointInTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
};
