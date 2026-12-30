// NiInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiAVObjectPalette;
class NiBoolInterpolator;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiInterpolator : public NiObject
{
public:
    virtual ~NiInterpolator();
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    virtual bool IsBoolValueSupported() const;
    virtual bool IsFloatValueSupported() const;
    virtual bool IsQuaternionValueSupported() const;
    virtual bool IsPoint3ValueSupported() const;
    virtual bool IsColorAValueSupported() const;
    virtual bool IsTransformValueSupported() const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float, float);
    virtual NiInterpolator *GetSequenceInterpolator(float, float);
    virtual bool ResolveDependencies(NiAVObjectPalette *);
    virtual bool SetUpDependencies();
    virtual bool AlwaysUpdate() const;
    virtual NiBoolInterpolator *IsNiBoolInterpolator();
    virtual void GetActiveTimeRangeImpl(float &, float &) const;
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiInterpolator *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    void GetActiveTimeRange(float &, float &, bool) const;
    bool TimeHasChanged(float);

    float m_fLastTime;   // 0x10
};   // 0x18
