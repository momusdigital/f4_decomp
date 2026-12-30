// NiColorInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/NiKeyBasedInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiColorData;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~NiColorInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiColorInterpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    void SetColorData(NiColorData *);
    virtual void Collapse();
    virtual NiInterpolator *GetSequenceInterpolator(float, float);

    NiColorA m_kColorValue;   // 0x18
    NiPointer<NiColorData> m_spColorData;   // 0x28
    unsigned int m_uiLastIdx;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseValue(NiColorA);
};   // 0x38
