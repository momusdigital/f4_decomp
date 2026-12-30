// NiPSysBoxEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysVolumeEmitter.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiTransform;

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysBoxEmitter();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform &, NiPoint3 &, NiPoint3 &);

    float m_fEmitterWidth;   // 0x78
    float m_fEmitterHeight;   // 0x7c
    float m_fEmitterDepth;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysBoxEmitter *, NiCloningProcess &);
};   // 0x88
