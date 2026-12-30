// NiPSysRadialFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysFieldModifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiPSysRadialFieldModifier : public NiPSysFieldModifier
{
public:
    virtual ~NiPSysRadialFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void UpdateNoAttenuationNoDirNoDist(float, NiPSysData *, NiPoint3 *);

    float m_fRadialType;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetRadialType(float);
};   // 0x58
