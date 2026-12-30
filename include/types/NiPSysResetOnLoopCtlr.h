// NiPSysResetOnLoopCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiPSysResetOnLoopCtlr : public NiTimeController
{
public:
    virtual ~NiPSysResetOnLoopCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);

    float m_fLastScaledTime;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x50
