// NiQuaternionInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiQuaternion.h"
#include "types/NiKeyBasedInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiRotData;

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~NiQuaternionInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiQuaternionInterpolator *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    void SetQuaternionData(NiRotData *);
    virtual void Collapse();
    virtual NiInterpolator *GetSequenceInterpolator(float, float);

    NiQuaternion m_kQuaternionValue;   // 0x18
    NiPointer<NiRotData> m_spQuaternionData;   // 0x28
    unsigned int m_uiLastIdx;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseValue(NiQuaternion);
};   // 0x38
