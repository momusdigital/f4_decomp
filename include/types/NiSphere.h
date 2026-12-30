// NiSphere: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiStream;
class NiSphere
{
public:
    NiPoint3 m_kCenter;   // 0x0
    float m_fRadius;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x10
