// NiParticleInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class NiStream;
class NiParticleInfo
{
public:
    const NiPoint3 &QVelocity() const;
    void SetVelocity(const NiPoint3 &);

    NiPoint3 m_kVelocity;   // 0x0
    float m_fAge;   // 0xc
    float m_fLifeSpan;   // 0x10
    float m_fLastUpdate;   // 0x14
    unsigned short m_usGeneration;   // 0x18
    unsigned short m_usCode;   // 0x1a
    short sSubTexFrame;   // 0x1c
    unsigned short sSubTexFrameCount;   // 0x1e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
    bool IsEqual(const NiParticleInfo &);
    NiPoint3 &QVelocityRef();
    float QAge() const;
    void SetAge(float);
    float QLifeSpan() const;
    void SetLifeSpan(float);
    float QLastUpdate() const;
    void SetLastUpdate(float);
};   // 0x20
