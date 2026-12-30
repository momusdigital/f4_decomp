// NiBlendTransformInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBlendInterpolator.h"

class NiColorA;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiCloningProcess;
class NiObject;
class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    virtual ~NiBlendTransformInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    bool StoreSingleValue(float, NiObjectNET *, NiQuatTransform &);
    bool BlendValues(float, NiObjectNET *, NiQuatTransform &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void CreateCloneInPlace(NiBlendTransformInterpolator *, NiCloningProcess &);
};   // 0x48
