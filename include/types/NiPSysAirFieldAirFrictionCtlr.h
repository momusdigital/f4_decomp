// NiPSysAirFieldAirFrictionCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiRTTI;

class NiObject;
class NiPSysAirFieldAirFrictionCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysAirFieldAirFrictionCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetTargetFloatValue(float &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x60
