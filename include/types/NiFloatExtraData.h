// NiFloatExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiFloatExtraData : public NiExtraData
{
public:
    virtual ~NiFloatExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();

    float m_fValue;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiFloatExtraData *, NiCloningProcess &);
    void SetValue(const float);
    float GetValue() const;
};   // 0x20
