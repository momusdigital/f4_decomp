// NiTransformController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiSingleInterpController.h"

class NiInterpolator;
class NiObjectNET;
class NiRTTI;
class NiUpdateData;

class NiTransformController : public NiSingleInterpController
{
public:
    virtual ~NiTransformController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void Update(NiUpdateData &);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
};   // 0x50
