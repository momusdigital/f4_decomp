// NiPSysFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiAVObject;
class NiCloningProcess;
class NiRTTI;
class NiStream;

class NiPSysFieldModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysFieldModifier *, NiCloningProcess &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);

    NiAVObject *m_pkFieldObj;   // 0x30
    float m_fMagnitude;   // 0x38
    float m_fAttenuation;   // 0x3c
    bool m_bUseMaxDistance;   // 0x40
    float m_fMaxDistance;   // 0x44
    float m_fMaxDistanceSqr;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetMagnitude(float);
    void SetAttenuation(float);
    void SetMaxDistance(float);
};   // 0x50
