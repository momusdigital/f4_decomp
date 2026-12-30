// hknpSurfaceVelocity: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkTransformf;
class hkVector4f;

class hkClass;
class hknpSurfaceVelocity : public hkReferencedObject
{
public:
    virtual ~hknpSurfaceVelocity();
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
