// hkSphere: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hkClass;
class hkSphere
{
public:
    float getRadius() const;
    hkSimdFloat32 getRadiusSimdReal() const;
    void setRadius(const hkSimdFloat32 &);
    void setRadius(float);
    const hkVector4f &getPosition() const;
    void setPosition(const hkVector4f &);

    hkVector4f m_pos;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
