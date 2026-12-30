// hkDisplaySphere: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkSphere.h"

struct hkGeometry;
class hkSimdFloat32;

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    virtual ~hkDisplaySphere();
    virtual void buildGeometry();
    static void buildIcosahedron(hkGeometry &, const hkSimdFloat32 &);

    hkSphere m_sphere;   // 0x70
    int m_subdivisions;   // 0x80
};   // 0x90
