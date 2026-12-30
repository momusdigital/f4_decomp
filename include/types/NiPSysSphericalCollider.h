// NiPSysSphericalCollider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "types/NiPSysCollider.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysCollider;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiPSysSphericalCollider : public NiPSysCollider
{
public:
    virtual ~NiPSysSphericalCollider();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual NiPSysCollider *Resolve(float, float &, NiPSysData *, unsigned short, const NiPoint3 &);
    virtual void Update(float, NiPSysData *, unsigned short, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void SetResolveConstants();

    NiAVObject *m_pkColliderObj;   // 0x40
    float m_fRadius;   // 0x48
    float m_fScaledRadius;   // 0x4c
    float m_fRadiusSq;   // 0x50
    NiPoint3 m_kPosition;   // 0x54
    NiTransform m_kLastColliderTransform;   // 0x60
    NiTransform m_kLastPSysTransform;   // 0xa0
};   // 0xe0
