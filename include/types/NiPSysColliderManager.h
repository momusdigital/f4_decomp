// NiPSysColliderManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysCollider;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiPSysColliderManager : public NiPSysModifier
{
public:
    virtual ~NiPSysColliderManager();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);

    NiPointer<NiPSysCollider> m_spColliders;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysColliderManager *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x38
