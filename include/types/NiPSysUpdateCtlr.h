// NiPSysUpdateCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class NiPSysUpdateCtlr : public NiTimeController
{
public:
    virtual ~NiPSysUpdateCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void Update(NiUpdateData &);
};   // 0x48
