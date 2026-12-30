// NiBoolInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiKeyBasedInterpolator.h"

class NiBoolData;
class NiBoolKey;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~NiBoolInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBoolInterpolator *, NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    NiBoolKey *GetKeys(unsigned int &, int &, unsigned char &) const;
    virtual bool GetChannelPosed(unsigned short) const;
    virtual void Collapse();
    virtual NiInterpolator *GetSequenceInterpolator(float, float);

    unsigned char m_bBoolValue;   // 0x18
    NiPointer<NiBoolData> m_spBoolData;   // 0x20
    unsigned int m_uiLastIdx;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetBoolData(NiBoolData *);
    void SetPoseValue(bool);
    void ReplaceKeys(NiBoolKey *, int, unsigned int);
};   // 0x30
