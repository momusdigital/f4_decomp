// NiPSysEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysEmitter : public NiPSysModifier
{
public:
    virtual ~NiPSysEmitter();
    virtual void EmitParticles(float, unsigned int, const float *);
    virtual void ComputeInitialPositionAndVelocity(NiPoint3 &, NiPoint3 &);
    virtual float QEmitRateMultiplier();
    virtual float QRadiusMultiplier();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysEmitter *, NiCloningProcess &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    float GetLifeSpan() const;

    float fEmissionRemainder;   // 0x30
    float m_fSpeed;   // 0x34
    float m_fSpeedVar;   // 0x38
    float m_fDeclination;   // 0x3c
    float m_fDeclinationVar;   // 0x40
    float m_fPlanarAngle;   // 0x44
    float m_fPlanarAngleVar;   // 0x48
    NiColorA m_kInitialColor;   // 0x4c
    float m_fInitialRadius;   // 0x5c
    float m_fRadiusVar;   // 0x60
    float m_fLifeSpan;   // 0x64
    float m_fLifeSpanVar;   // 0x68
    float m_fScale;   // 0x6c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetSpeed() const;
    void SetSpeed(float);
    void SetDeclination(float);
    void SetDeclinationVar(float);
    void SetPlanarAngle(float);
    void SetPlanarAngleVar(float);
    void SetInitialRadius(float);
    void SetLifeSpan(float);
    float GetScale() const;
    void SetScale(float);
};   // 0x70
