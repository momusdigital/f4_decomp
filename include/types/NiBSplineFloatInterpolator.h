// NiBSplineFloatInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBSplineInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiBSplineFloatInterpolator : public NiBSplineInterpolator
{
public:
    virtual ~NiBSplineFloatInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBSplineFloatInterpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, float &);

    float m_fFloatValue;   // 0x30
    unsigned int m_kFloatCPHandle;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseValue(float);
};   // 0x38
