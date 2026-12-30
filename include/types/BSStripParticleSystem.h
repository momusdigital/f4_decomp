// BSStripParticleSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiParticleSystem.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSStripParticleSystem : public NiParticleSystem
{
public:
    virtual ~BSStripParticleSystem();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x1a0
