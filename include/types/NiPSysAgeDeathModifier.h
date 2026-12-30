// NiPSysAgeDeathModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiColorA;
class NiPSysData;
class NiPSysSpawnModifier;
class NiPoint3;
class NiRTTI;

class NiCloningProcess;
class NiObject;
class NiPSysAgeDeathModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysAgeDeathModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);

    bool m_bSpawnOnDeath;   // 0x30
    NiPSysSpawnModifier *m_pkSpawnModifier;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysAgeDeathModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x40
