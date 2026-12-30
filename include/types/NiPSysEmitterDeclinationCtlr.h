// NiPSysEmitterDeclinationCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiRTTI;

class NiObject;
class NiPSysEmitterDeclinationCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysEmitterDeclinationCtlr();
    virtual const NiRTTI *GetRTTI() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x60
