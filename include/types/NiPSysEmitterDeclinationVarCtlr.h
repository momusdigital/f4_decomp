// NiPSysEmitterDeclinationVarCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class NiPSysEmitterDeclinationVarCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysEmitterDeclinationVarCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
    virtual void GetTargetFloatValue(float &);
    virtual void SetTargetFloatValue(float);
};   // 0x60
