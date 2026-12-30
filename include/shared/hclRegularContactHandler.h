#pragma once
#include "f4_common.h"

class hclCollidable;
class hkSimdFloat32;
class hkVector4f;
class hclRegularContactHandler
{

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void handle1Contact(unsigned short, float, const hclCollidable *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f *, hkVector4f *, const hkSimdFloat32 &);
};
