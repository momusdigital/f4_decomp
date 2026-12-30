// BSPSysRecycleBoundModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class BSPSysRecycleBoundModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysRecycleBoundModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void ProcessClone(NiCloningProcess &);

    NiPoint3 BoundOffset;   // 0x30
    NiPoint3 BoundExtents;   // 0x3c
    NiPointer<NiAVObject> spBound;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysRecycleBoundModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x50
