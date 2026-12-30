// NiPSysBombModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiPSysBombModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysBombModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiPSysBombModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);

    NiAVObject *m_pkBombObj;   // 0x30
    NiPoint3 m_kBombAxis;   // 0x38
    float m_fDecay;   // 0x44
    float m_fDeltaV;   // 0x48
    int m_eDecayType;   // 0x4c
    int m_eSymmType;   // 0x50
};   // 0x58
