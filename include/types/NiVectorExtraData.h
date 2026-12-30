// NiVectorExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class NiVectorExtraData : public NiExtraData
{
public:
    virtual ~NiVectorExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();

    float m_afVector[4];   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiVectorExtraData *, NiCloningProcess &);
};   // 0x28
