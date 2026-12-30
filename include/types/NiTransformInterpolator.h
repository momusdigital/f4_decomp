// NiTransformInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiKeyBasedInterpolator.h"
#include "types/NiQuatTransform.h"

class NiAnimationKey;
class NiCloningProcess;
class NiColorA;
class NiFloatKey;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiPosKey;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiRotKey;
class NiStream;
class NiTransformData;

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual ~NiTransformInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiTransformInterpolator *, NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    NiTransformData *GetTransformData() const;
    void SetTransformData(NiTransformData *);
    unsigned int GetNumPosKeys() const;
    NiPosKey *GetPosData(unsigned int &, int &, unsigned char &) const;
    NiRotKey *GetRotData(unsigned int &, int &, unsigned char &) const;
    unsigned int GetNumScaleKeys() const;
    NiFloatKey *GetScaleData(unsigned int &, int &, unsigned char &) const;
    void SetPoseValue(NiQuatTransform);
    virtual unsigned int GetKeyCount(unsigned short) const;
    virtual int GetKeyType(unsigned short) const;
    virtual int GetKeyContent(unsigned short) const;
    virtual NiAnimationKey *GetKeyArray(unsigned short) const;
    virtual unsigned char GetKeyStride(unsigned short) const;
    virtual bool GetChannelPosed(unsigned short) const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float, float);
    virtual NiInterpolator *GetSequenceInterpolator(float, float);

    NiQuatTransform m_kTransformValue;   // 0x18
    NiPointer<NiTransformData> m_spData;   // 0x38
    unsigned short m_usLastTransIdx;   // 0x40
    unsigned short m_usLastRotIdx;   // 0x42
    unsigned short m_usLastScaleIdx;   // 0x44
    bool bPose;   // 0x46

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseTranslate(NiPoint3);
    void SetPoseRotate(NiQuaternion);
    void SetPoseScale(float);
};   // 0x48
