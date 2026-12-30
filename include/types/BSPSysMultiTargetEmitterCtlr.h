// BSPSysMultiTargetEmitterCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysEmitterCtlr.h"

class BSMasterParticleSystem;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    virtual ~BSPSysMultiTargetEmitterCtlr();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual void ProcessClone(NiCloningProcess &);
    virtual void Update(NiUpdateData &);
    void EmitParticles(float, float, float, float, float, float);

    BSMasterParticleSystem *pMasterParticleSystem;   // 0x80
    unsigned short usMaxFullEmitters;   // 0x88

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysMultiTargetEmitterCtlr *, NiCloningProcess &);
    unsigned int QMaxEmitters() const;
};   // 0x90
