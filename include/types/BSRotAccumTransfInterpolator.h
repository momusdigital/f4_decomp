// BSRotAccumTransfInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiQuaternion.h"
#include "types/NiTransformInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    virtual ~BSRotAccumTransfInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSRotAccumTransfInterpolator *, NiCloningProcess &);
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);

    NiQuaternion PrevKeyRot;   // 0x48
};   // 0x58
