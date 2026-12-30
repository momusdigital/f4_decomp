// NiIntegerExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiRTTI;

class NiCloningProcess;
class NiObject;
class NiIntegerExtraData : public NiExtraData
{
public:
    virtual ~NiIntegerExtraData();
    virtual const NiRTTI *GetRTTI() const;
    int GetValue() const;

    int m_iValue;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiIntegerExtraData *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x20
