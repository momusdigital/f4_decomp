// BSPSysInheritVelocityModifier: class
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

class BSPSysInheritVelocityModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysInheritVelocityModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    void SetEmitter(NiAVObject *);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void ProcessClone(NiCloningProcess &);

    NiAVObject *pEmitter;   // 0x30
    NiPoint3 PreviousPosition;   // 0x38
    NiPoint3 CurrentVelocity;   // 0x44
    float fPreviousUpdateTime;   // 0x50
    float fChanceToInherit;   // 0x54
    float fVelocityMultiplier;   // 0x58
    float fVelocityVariation;   // 0x5c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysInheritVelocityModifier *, NiCloningProcess &);
};   // 0x60
