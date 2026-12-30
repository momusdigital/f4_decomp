// NiPSysFieldAttenuationCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiRTTI;
class NiStream;

class NiObject;
class NiPSysFieldAttenuationCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysFieldAttenuationCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool RegisterStreamables(NiStream &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x60
