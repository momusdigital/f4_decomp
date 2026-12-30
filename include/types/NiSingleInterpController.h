// NiSingleInterpController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiInterpController.h"

class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class NiSingleInterpController : public NiInterpController
{
public:
    virtual ~NiSingleInterpController();
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiSingleInterpController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual const char *GetInterpolatorID(unsigned short);
    virtual void SetInterpolator(NiInterpolator *, unsigned short);
    virtual void ResetTimeExtrema();
    virtual void ProcessClone(NiCloningProcess &);
    virtual bool TargetIsRequiredType() const;

    NiPointer<NiInterpolator> m_spInterpolator;   // 0x48
};   // 0x50
