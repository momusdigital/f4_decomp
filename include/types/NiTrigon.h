// NiTrigon: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class NiStream;
class NiTrigon
{
public:
    NiPoint3 GetPoint(float, float) const;
    NiPoint3 GetNormal() const;

    NiPoint3 m_kOrigin;   // 0x0
    NiPoint3 m_kEdge0;   // 0xc
    NiPoint3 m_kEdge1;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x24
