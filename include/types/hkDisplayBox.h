// hkDisplayBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkTransformf;
class hkVector4f;
class hkDisplayBox : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayBox();
    virtual void buildGeometry();

    hkVector4f m_halfExtents;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setParameters(const hkVector4f &, const hkTransformf &);
};   // 0x80
