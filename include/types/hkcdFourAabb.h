// hkcdFourAabb: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkAabb;

struct hkcdFourAabb
{
public:
    void setEmpty();
    void getAabb(int, hkAabb *) const;
    void getCompoundAabb(hkAabb *) const;
    void setAabb(int, const hkAabb &);

    hkVector4f m_lx;   // 0x0
    hkVector4f m_hx;   // 0x10
    hkVector4f m_ly;   // 0x20
    hkVector4f m_hy;   // 0x30
    hkVector4f m_lz;   // 0x40
    hkVector4f m_hz;   // 0x50
};   // 0x60
