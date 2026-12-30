// NiPSysEmitterCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiPSysModifierCtlr.h"

class NiBoolInterpolator;
class NiCloningProcess;
class NiFloatInterpolator;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    virtual ~NiPSysEmitterCtlr();
    virtual void SetTargetData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiPSysEmitterCtlr *, NiCloningProcess &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual void Stop();
    virtual void Update(NiUpdateData &);
    NiFloatInterpolator *GetBirthRateInterpolator() const;
    NiBoolInterpolator *GetEmitterActiveInterpolator() const;
    virtual void ResetTimeExtrema();
    virtual const char *GetInterpolatorID(unsigned short);
    virtual void ProcessClone(NiCloningProcess &);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
    virtual bool TargetIsRequiredType() const;
    void EmitParticles(float, float, float, float, float, float);

    NiPointer<NiInterpolator> m_spEmitterActiveInterpolator;   // 0x60
    NiInterpolator *m_pkLastBirthRateInterpolator;   // 0x68
    float m_fLastScaledTime;   // 0x70
    float fFracParticle;   // 0x74
    bool m_bLastActive;   // 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned short QLimitParticles();
};   // 0x80
