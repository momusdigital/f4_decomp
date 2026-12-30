// hkIntSpaceUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hkVector4f.h"

class hkAabb;
struct hkAabb16;
class hkVector4f;

class hkIntSpaceUtil
{
public:
    void set(const hkAabb &);
    void convertAabb(const hkAabb &, hkAabb16 &) const;
    void restoreAabb(const hkAabb16 &, hkAabb &) const;
    void transformPositionIntoIntSpace(const hkVector4f &, hkVector4f &) const;
    void transformDirectionIntoIntSpace(const hkVector4f &, hkVector4f &) const;
    static void convertIntToFloatAabbIntSpace(const hkAabb16 &, hkAabb &);
    static void convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16 *, hkVector4f *, hkVector4f *);

    hkVector4f m_bitOffsetLow;   // 0x0
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};   // 0x60
