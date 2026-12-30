// BSPSysArrayEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/NiPSysVolumeEmitter.h"

class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;

class NiPoint3;
class BSPSysArrayEmitter : public NiPSysVolumeEmitter
{
public:
    // src: PC_PDB_2019
    enum PARTICLEARRAYTYPE
    {
        PAT_VERTICES,
        PAT_SPECIFICOBJS,
        PAT_NODES,
    };

    virtual ~BSPSysArrayEmitter();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSPSysArrayEmitter *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void ProcessClone(NiCloningProcess &);
    void SetupArray();
    NiNode *Add(NiAVObject *);

    int eType;   // 0x78
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearAll();
    void SetObjectPointers(NiAVObject *);
    void GetAPoint(NiPoint3 &, NiPoint3 &);
    void GetPointFromObject(NiAVObject *, NiPoint3 &, NiPoint3 &);
};   // 0x98
