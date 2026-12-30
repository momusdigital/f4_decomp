// BSWindModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSWindModifier : public NiPSysModifier
{
public:
    virtual ~BSWindModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSWindModifier *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);

    float fStrength;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void SetStrength(float);
    float QStrength();
    static void SetWind(float, float);
};   // 0x38
