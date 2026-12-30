// NiPSysDragFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysFieldModifier.h"

class NiColorA;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiObject;
class NiPSysDragFieldModifier : public NiPSysFieldModifier
{
public:
    virtual ~NiPSysDragFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LinkObject(NiStream &);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void UpdateNoAttenuationNoDirNoDist(float, NiPSysData *);
    void UpdateNoAttenuationNoDir(float, NiPSysData *, NiPoint3 *);

    bool m_bUseDirection;   // 0x50
    NiPoint3 m_kDirection;   // 0x54

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysDragFieldModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x60
