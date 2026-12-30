// NiStringsExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiStringsExtraData : public NiExtraData
{
public:
    virtual ~NiStringsExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void SetArray(const unsigned int, const char **);

    unsigned int m_uiSize;   // 0x18
    char **m_ppcValue;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiStringsExtraData *, NiCloningProcess &);
    static NiObject *CreateObject();
    bool SetValue(const unsigned int, char *);
};   // 0x28
