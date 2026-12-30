// BSSimpleScaleController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSSimpleScaleController : public NiTimeController
{
public:
    virtual ~BSSimpleScaleController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);

    float fStartScale;   // 0x48
    float fEndScale;   // 0x4c
    float fEndTime;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetEndScale(float);
    void SetEndTime(float);
};   // 0x58
