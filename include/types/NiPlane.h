// NiPlane: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class NiStream;
class NiPlane
{
public:
    const NiPoint3 &GetNormal() const;
    float GetConstant() const;
    float Distance(const NiPoint3 &) const;
    int WhichSide(const NiPoint3 &, float) const;
    int WhichSide(const NiPoint3 &) const;

    NiPoint3 m_kNormal;   // 0x0
    float m_fConstant;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int WhichSideDistance(float);
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x10
