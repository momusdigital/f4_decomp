// NiPSysSpawnModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;

class NiPSysSpawnModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysSpawnModifier();
    virtual void SpawnParticles(float, float, unsigned short, NiParticleSystem *, const NiPoint3 *, const NiColorA *);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);

    unsigned short m_usNumSpawnGenerations;   // 0x30
    float m_fPercentageSpawned;   // 0x34
    unsigned short m_usMinNumToSpawn;   // 0x38
    unsigned short m_usMaxNumToSpawn;   // 0x3a
    float m_fSpawnSpeedChaos;   // 0x3c
    float m_fSpawnDirChaos;   // 0x40
    float m_fLifeSpan;   // 0x44
    float m_fLifeSpanVar;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysSpawnModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x50
