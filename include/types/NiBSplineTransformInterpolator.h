// NiBSplineTransformInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBSplineInterpolator.h"
#include "types/NiQuatTransform.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiQuatTransform;
class NiRTTI;
class NiStream;

class NiQuaternion;
class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
    virtual ~NiBSplineTransformInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBSplineTransformInterpolator *, NiCloningProcess &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    void SetPoseTranslate(NiPoint3);
    void SetPoseValue(NiQuatTransform);
    virtual unsigned int GetDimension(unsigned short) const;
    virtual unsigned int GetDegree(unsigned short) const;
    virtual unsigned int GetControlHandle(unsigned short) const;
    virtual void SetControlHandle(unsigned int, unsigned short);

    NiQuatTransform m_kTransformValue;   // 0x30
    unsigned int m_kTransCPHandle;   // 0x50
    unsigned int m_kRotCPHandle;   // 0x54
    unsigned int m_kScaleCPHandle;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPoseRotate(NiQuaternion);
    void SetPoseScale(float);
};   // 0x60
