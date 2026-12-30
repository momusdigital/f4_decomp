// NiBlendAccumTransformInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiBlendInterpolator.h"
#include "types/NiQuatTransform.h"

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

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    virtual ~NiBlendAccumTransformInterpolator();
    virtual bool GetValue(NiQuatTransform &) const;
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiBlendAccumTransformInterpolator *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual unsigned char AddInterpInfo(NiInterpolator *, float, char, float);
    virtual void RemoveInterpInfo(unsigned char);
    void ClearAccumulatedTransform();
    bool StoreSingleValue(float, NiObjectNET *, NiQuatTransform &);
    bool BlendValues(float, NiObjectNET *, NiQuatTransform &);
    virtual bool ReallocateArrays();
    void CalculateSingleValue(float, NiObjectNET *);
    void CalculateValue(unsigned char, float, NiObjectNET *);

    NiQuatTransform m_kAccumulatedTransformValue;   // 0x48
    void *m_pkAccumArray;   // NiBlendAccumTransformInterpolator::AccumArrayItem *, 0x68
    bool m_bReset;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetAccumulatedTransform(const NiQuatTransform &);
};   // 0x78
