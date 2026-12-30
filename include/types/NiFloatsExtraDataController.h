// NiFloatsExtraDataController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/NiExtraDataController.h"

class NiObject;
class NiRTTI;

class NiCloningProcess;
class NiFloatsExtraDataController : public NiExtraDataController
{
public:
    virtual ~NiFloatsExtraDataController();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual const char *GetCtlrID();

    int m_iFloatsExtraDataIndex;   // 0x60
    BSFixedString m_kCtlrID;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiFloatsExtraDataController *, NiCloningProcess &);
};   // 0x70
