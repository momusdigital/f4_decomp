// BSPSysLODModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSPSysLODModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysLODModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();

    float fBeginLODDist;   // 0x30
    float fEndLODDist;   // 0x34
    float fEndEmitScale;   // 0x38
    float fEndSizeScale;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysLODModifier *, NiCloningProcess &);
};   // 0x40
