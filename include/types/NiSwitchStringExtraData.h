// NiSwitchStringExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiSwitchStringExtraData : public NiExtraData
{
public:
    virtual ~NiSwitchStringExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiSwitchStringExtraData *, NiCloningProcess &);
    void SetValue(const unsigned int, const char **, const int);

    unsigned int m_uiSize;   // 0x18
    char **m_ppcValue;   // 0x20
    int m_iIndex;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x30
