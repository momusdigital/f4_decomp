// NiColorExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "shared/NiColorA.h"

class NiCloningProcess;
class NiColor;
class NiColorA;
class NiObject;
class NiRTTI;

class NiColorExtraData : public NiExtraData
{
public:
    virtual ~NiColorExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    void SetValue(const NiColor);
    void SetValue(const NiColorA);

    NiColorA m_kColorA;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiColorExtraData *, NiCloningProcess &);
};   // 0x28
