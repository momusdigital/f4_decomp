// hkMassProperties: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMatrix3f.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;

struct hkMassProperties
{
public:
    void scaleToDensity(const hkSimdFloat32 &);
    void scaleToMass(const hkSimdFloat32 &);

    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
};   // 0x50
