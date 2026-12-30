// NiBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class NiStream;
class NiBox
{
public:
    void GetPoint(NiPoint3 &, float, float, float) const;
    void CreateFromData(unsigned short, const NiPoint3 *);

    NiPoint3 m_kCenter;   // 0x0
    NiPoint3 m_akAxis[3];   // 0xc
    float m_afExtent[3];   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x3c
