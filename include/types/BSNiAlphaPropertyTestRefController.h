// BSNiAlphaPropertyTestRefController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatInterpController.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSNiAlphaPropertyTestRefController : public NiFloatInterpController
{
public:
    virtual ~BSNiAlphaPropertyTestRefController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
    virtual void GetTargetFloatValue(float &);
};   // 0x50
