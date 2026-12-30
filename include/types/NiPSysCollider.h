// NiPSysCollider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class NiCloningProcess;
class NiColorA;
class NiPSysColliderManager;
class NiPSysData;
class NiPSysSpawnModifier;
class NiPoint3;
class NiRTTI;

class NiPSysCollider : public NiObject
{
public:
    virtual ~NiPSysCollider();
    virtual NiPSysCollider *Resolve(float, float &, NiPSysData *, unsigned short, const NiPoint3 &);
    virtual void Update(float, NiPSysData *, unsigned short, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void SetResolveConstants();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysCollider *, NiCloningProcess &);
    virtual void ProcessClone(NiCloningProcess &);

    float m_fBounce;   // 0x10
    bool m_bSpawnOnCollide;   // 0x14
    bool m_bDieOnCollide;   // 0x15
    NiPSysSpawnModifier *m_pkSpawnModifier;   // 0x18
    NiPoint3 m_kCollisionPoint;   // 0x20
    float m_fCollisionTime;   // 0x2c
    NiPSysColliderManager *m_pkManager;   // 0x30
    NiPointer<NiPSysCollider> m_spNext;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetNext(NiPSysCollider *);
    void SetManager(NiPSysColliderManager *);
};   // 0x40
