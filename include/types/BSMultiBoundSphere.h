// BSMultiBoundSphere: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSMultiBoundShape.h"

class BSMultiBound;
class NiBound;
class NiCloningProcess;
class NiFrustumPlanes;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class BSMultiBoundSphere : public BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundSphere();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual int QType() const;
    virtual void SetCenter(const NiPoint3 &);
    virtual int CheckBound(const BSMultiBound &) const;
    virtual int CheckBound(const NiBound &) const;
    virtual bool WithinFrustum(const NiFrustumPlanes &) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &) const;
    virtual void GetNiBound(NiBound &) const;
    virtual float QMultiBoundRadius() const;
    virtual bool GetPointWithin(const NiPoint3 &) const;
    virtual bool MoveToWorld(const NiTransform &);

    NiPoint3 Center;   // 0x18
    float Radius;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMultiBoundSphere *, NiCloningProcess &);
};   // 0x28
