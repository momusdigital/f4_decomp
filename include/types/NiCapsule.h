// NiCapsule: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiSegment.h"

class NiStream;
class NiCapsule
{
public:
    NiSegment m_kSegment;   // 0x0
    float m_fRadius;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x1c
