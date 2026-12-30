// hkCompressedMassProperties: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkPackedVector3.h"

struct hkDiagonalizedMassProperties;
struct hkMassProperties;

struct hkCompressedMassProperties
{
public:
    void pack(const hkDiagonalizedMassProperties &);
    void pack(const hkMassProperties &);
    void unpack(hkDiagonalizedMassProperties *) const;
    void unpack(hkMassProperties &) const;

    hkPackedVector3 m_centerOfMass;   // 0x0
    hkPackedVector3 m_inertia;   // 0x8
    __declspec(align(8)) uint8_t m_majorAxisSpace[0x8];   // hkPackedUnitVector<4>, 0x10
    float m_mass;   // 0x18
    float m_volume;   // 0x1c
};   // 0x20
