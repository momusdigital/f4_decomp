// BSBehaviorGraphExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"

class BSFixedString;
class NiObject;
class NiRTTI;

class NiCloningProcess;
class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    virtual ~BSBehaviorGraphExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
    static const BSFixedString &QTag();
    const bool QControlsBaseSkel() const;

    BSFixedString GraphPath;   // 0x18
    bool bCtrlBaseSkel;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSBehaviorGraphExtraData *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x28
