// NiPSysAirFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysFieldModifier.h"

class NiColorA;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiCloningProcess;
class NiPSysAirFieldModifier : public NiPSysFieldModifier
{
public:
    virtual ~NiPSysAirFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetDirection(const NiPoint3 &);
    void UpdateNoAttenuationNoInheritNoSpread(float, NiPSysData *, const NiPoint3 *);
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float, NiPSysData *);

    NiPoint3 m_kLastFieldPosition;   // 0x50
    float m_fLastUpdateTime;   // 0x5c
    NiPoint3 m_kDirection;   // 0x60
    NiPoint3 m_kUnitDirection;   // 0x6c
    float m_fAirFriction;   // 0x78
    float m_fInheritVelocity;   // 0x7c
    bool m_bInheritRotation;   // 0x80
    bool m_bComponentOnly;   // 0x81
    bool m_bEnableSpread;   // 0x82
    float m_fSpread;   // 0x84

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysAirFieldModifier *, NiCloningProcess &);
    void SetAirFriction(float);
    void SetInheritVelocity(float);
    float GetSpread() const;
};   // 0x88
