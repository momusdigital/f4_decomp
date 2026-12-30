// hkContactPoint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hkContactPoint
{
public:
    const hkVector4f &getPosition() const;
    void setPosition(const hkVector4f &);
    const hkVector4f &getNormal() const;
    const hkVector4f &getSeparatingNormal() const;
    void setSeparatingNormal(const hkVector4f &);
    void setSeparatingNormal(const hkVector4f &, const hkSimdFloat32 &);
    void setSeparatingNormal(const hkVector4f &, float);
    void setNormalOnly(const hkVector4f &);
    float getDistance() const;
    hkSimdFloat32 getDistanceSimdReal() const;
    void setDistance(float);
    void setDistanceSimdReal(const hkSimdFloat32 &);
    void setFlipped(const hkContactPoint &);

    hkVector4f m_position;   // 0x0
    hkVector4f m_separatingNormal;   // 0x10
};   // 0x20
