// NiPSysVortexFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysFieldModifier.h"

class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiCloningProcess;
class NiPSysVortexFieldModifier : public NiPSysFieldModifier
{
public:
    virtual ~NiPSysVortexFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    NiPoint3 VortexDirection(NiPoint3 &, NiPoint3 &, NiPoint3 &);
    void UpdateNoAttenuation(float, NiPSysData *, const NiPoint3 *);
    void UpdateNoAttenuationNoDist(float, NiPSysData *, const NiPoint3 *);

    NiPoint3 m_kDirection;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysVortexFieldModifier *, NiCloningProcess &);
};   // 0x60
