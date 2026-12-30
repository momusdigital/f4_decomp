// NiParticleMeshes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiParticles.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class NiParticleMeshes : public NiParticles
{
public:
    virtual ~NiParticleMeshes();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void UpdateWorldData(NiUpdateData *);

    float m_fTime;   // 0x170
    bool m_bUpdateControllers;   // 0x174
};   // 0x180
