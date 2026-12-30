// NiPSysGravityModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"

class NiAVObject;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiPSysGravityModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysGravityModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LinkObject(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);

    NiAVObject *m_pkGravityObj;   // 0x30
    NiPoint3 m_kGravityAxis;   // 0x38
    float m_fDecay;   // 0x44
    float m_fStrength;   // 0x48
    int m_eType;   // 0x4c
    float m_fTurbulence;   // 0x50
    float m_fScale;   // 0x54
    bool m_bWorldAligned;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysGravityModifier *, NiCloningProcess &);
    NiAVObject *GetGravityObj() const;
    float GetStrength() const;
    void SetStrength(float);
    bool GetWorldAligned();
};   // 0x60
