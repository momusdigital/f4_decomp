// NiBSplineCompFloatInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBSplineFloatInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    virtual ~NiBSplineCompFloatInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBSplineCompFloatInterpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, float &);

    float m_afCompScalars[2];   // 0x38
};   // 0x40
