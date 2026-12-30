// NiPSysModifierActiveCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierBoolCtlr.h"

class NiRTTI;
class NiStream;

class NiObject;
class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr
{
public:
    virtual ~NiPSysModifierActiveCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    virtual void GetTargetBoolValue(bool &);
    virtual void SetTargetBoolValue(bool);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x60
