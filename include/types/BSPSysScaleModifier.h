// BSPSysScaleModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiPSysModifier.h"

class BSTableCurve;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSPSysScaleModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysScaleModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);

    NiPointer<BSTableCurve> spTableCurve;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysScaleModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x38
