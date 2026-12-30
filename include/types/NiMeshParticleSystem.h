// NiMeshParticleSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiParticleSystem.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class NiMeshParticleSystem : public NiParticleSystem
{
public:
    virtual ~NiMeshParticleSystem();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateWorldData(NiUpdateData *);
    virtual void UpdateWorldBound();

    float m_fTime;   // 0x1a0
    bool m_bUpdateControllers;   // 0x1a4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiMeshParticleSystem *, NiCloningProcess &);
};   // 0x1b0
