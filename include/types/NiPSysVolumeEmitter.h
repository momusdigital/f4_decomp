// NiPSysVolumeEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysEmitter.h"

class NiAVObject;
class NiCloningProcess;
class NiPoint3;
class NiRTTI;
class NiTransform;

class NiPSysVolumeEmitter : public NiPSysEmitter
{
public:
    virtual ~NiPSysVolumeEmitter();
    virtual void SetEmitterObj(NiAVObject *);
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform &, NiPoint3 &, NiPoint3 &);
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysVolumeEmitter *, NiCloningProcess &);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void ComputeInitialPositionAndVelocity(NiPoint3 &, NiPoint3 &);

    NiAVObject *m_pkEmitterObj;   // 0x70
};   // 0x78
