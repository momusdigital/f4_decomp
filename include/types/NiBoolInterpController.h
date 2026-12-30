// NiBoolInterpController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiSingleInterpController.h"

class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual ~NiBoolInterpController();
    virtual void GetTargetBoolValue(bool &);
    virtual const NiRTTI *GetRTTI() const;
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
};   // 0x50
