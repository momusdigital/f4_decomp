// NiStringExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"

class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiStringExtraData : public NiExtraData
{
public:
    virtual ~NiStringExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    const BSFixedString &GetValue() const;

    BSFixedString m_kString;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiStringExtraData *, NiCloningProcess &);
};   // 0x20
