// NiPoint3Interpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/NiKeyBasedInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiPosData;
class NiPosKey;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~NiPoint3Interpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiPoint3Interpolator *, NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    void SetPoint3Data(NiPosData *);
    void SetPoseValue(NiPoint3);
    NiPosKey *GetKeys(unsigned int &, int &, unsigned char &) const;
    void SetKeys(NiPosKey *, unsigned int, int);
    virtual bool GetChannelPosed(unsigned short) const;
    virtual void Collapse();
    virtual NiInterpolator *GetSequenceInterpolator(float, float);

    NiPoint3 m_kPoint3Value;   // 0x18
    NiPointer<NiPosData> m_spPoint3Data;   // 0x28
    unsigned int m_uiLastIdx;   // 0x30
};   // 0x38
