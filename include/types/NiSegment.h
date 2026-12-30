// NiSegment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;
class NiStream;
class NiSegment
{
public:
    NiPoint3 m_kOrigin;   // 0x0
    NiPoint3 m_kDirection;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiPoint3 GetPoint(float) const;
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x18
