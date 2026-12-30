// NiLightDimmerController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatInterpController.h"

class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLightDimmerController : public NiFloatInterpController
{
public:
    virtual ~NiLightDimmerController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
    virtual void GetTargetFloatValue(float &);
};   // 0x50
