// NiPSysTurbulenceFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysFieldModifier.h"

class NiColorA;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiObject;
class NiPSysTurbulenceFieldModifier : public NiPSysFieldModifier
{
public:
    virtual ~NiPSysTurbulenceFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void UpateNoAttenuationNoDistance(float, NiPSysData *);
    void UpateNoAttenuation(float, NiPSysData *, const NiPoint3 *);

    float m_fFrequency;   // 0x50
    float m_fFrequencyUpdateTime;   // 0x54
    float m_fLastUpdateTime;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysTurbulenceFieldModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
    void SetFrequency(float);
};   // 0x60
