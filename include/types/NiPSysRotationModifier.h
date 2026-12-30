// NiPSysRotationModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysRotationModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysRotationModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);

    float m_fInitialRotSpeed;   // 0x30
    float m_fInitialRotSpeedVar;   // 0x34
    float m_fInitialRotAngle;   // 0x38
    float m_fInitialRotAngleVar;   // 0x3c
    NiPoint3 m_kInitialAxis;   // 0x40
    bool m_bRandomInitialAxis;   // 0x4c
    bool m_bRandomRotSpeedSign;   // 0x4d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysRotationModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
    void SetInitialRotSpeed(float);
    void SetInitialRotSpeedVar(float);
    void SetInitialRotAngle(float);
    void SetInitialRotAngleVar(float);
};   // 0x50
