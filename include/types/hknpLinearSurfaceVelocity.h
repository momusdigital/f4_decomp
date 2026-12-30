// hknpLinearSurfaceVelocity: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hknpSurfaceVelocity.h"

class hkTransformf;
class hkVector4f;

class hkClass;
class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity
{
public:
    virtual ~hknpLinearSurfaceVelocity();
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const;

    uint8_t m_space[0x1];   // hkEnum<enum hknpSurfaceVelocity::Space,unsigned char>, 0x10
    uint8_t m_projectMethod[0x1];   // hkEnum<enum hknpLinearSurfaceVelocity::ProjectMethod,unsigned char>, 0x11
    float m_maxVelocityScale;   // 0x14
    hkVector4f m_velocityMeasurePlane;   // 0x20
    hkVector4f m_velocity;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x40
