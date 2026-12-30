// hclAabb16Sorter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hkVector4f.h"

class hkAabb;
struct hkAabb16;

class hclAabb16Sorter
{
public:
    void setAabb16(const hkAabb &, unsigned short, hkAabb16 &);
    static void sort(int, hkAabb16 *);

    hkAabb m_clothAabb;   // 0x0
    int m_majorAxis;   // 0x20
    hkVector4f m_factor;   // 0x30
};   // 0x40
