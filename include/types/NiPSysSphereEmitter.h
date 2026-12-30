// NiPSysSphereEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysVolumeEmitter.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiPSysSphereEmitter : public NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysSphereEmitter();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();

    float m_fEmitterRadius;   // 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysSphereEmitter *, NiCloningProcess &);
};   // 0x80
