// NiFloatInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiKeyBasedInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiFloatData;
class NiFloatKey;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~NiFloatInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiFloatInterpolator *, NiCloningProcess &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, float &);
    void SetPoseValue(float);
    NiFloatKey *GetKeys(unsigned int &, int &, unsigned char &) const;
    void SetKeys(NiFloatKey *, unsigned int, int);
    virtual NiInterpolator *GetSequenceInterpolator(float, float);

    float m_fFloatValue;   // 0x18
    NiPointer<NiFloatData> m_spFloatData;   // 0x20
    unsigned int m_uiLastIdx;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void SetFloatData(NiFloatData *);
    void ReplaceKeys(NiFloatKey *, unsigned int, int);
};   // 0x30
