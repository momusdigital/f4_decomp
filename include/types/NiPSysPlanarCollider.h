// NiPSysPlanarCollider: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "types/NiPSysCollider.h"
#include "types/NiPlane.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysCollider;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiPSysPlanarCollider : public NiPSysCollider
{
public:
    virtual ~NiPSysPlanarCollider();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual NiPSysCollider *Resolve(float, float &, NiPSysData *, unsigned short, const NiPoint3 &);
    virtual void Update(float, NiPSysData *, unsigned short, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void SetResolveConstants();

    NiAVObject *m_pkColliderObj;   // 0x40
    float m_fWidth;   // 0x48
    float m_fHeight;   // 0x4c
    NiPoint3 m_kXAxis;   // 0x50
    NiPoint3 m_kYAxis;   // 0x5c
    float m_fHalfSqScaledWidth;   // 0x68
    float m_fHalfSqScaledHeight;   // 0x6c
    NiPlane m_kPlane;   // 0x70
    NiPoint3 m_kPosition;   // 0x80
    NiMatrix3 m_kRotation;   // 0x90
    NiTransform m_kLastColliderTransform;   // 0xc0
    NiTransform m_kLastPSysTransform;   // 0x100
};   // 0x140
