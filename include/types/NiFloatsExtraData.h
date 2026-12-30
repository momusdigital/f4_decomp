// NiFloatsExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiFloatsExtraData : public NiExtraData
{
public:
    virtual ~NiFloatsExtraData();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiFloatsExtraData *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    void SetArray(const unsigned int, const float *);

    unsigned int m_uiSize;   // 0x18
    float *m_pfValue;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    bool SetValue(const unsigned int, float);
    float GetValue(const unsigned int) const;
};   // 0x28
