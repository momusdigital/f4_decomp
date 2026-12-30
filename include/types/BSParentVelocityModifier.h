// BSParentVelocityModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"

class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiCloningProcess;
class BSParentVelocityModifier : public NiPSysModifier
{
public:
    virtual ~BSParentVelocityModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    virtual void HandleReset();

    float fLastTimeDelta;   // 0x30
    float fTimeLast;   // 0x34
    float fDamping;   // 0x38
    NiPoint3 pntLast;   // 0x3c
    NiPoint3 velLast;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSParentVelocityModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
    void SetPercentage(float);
};   // 0x58
