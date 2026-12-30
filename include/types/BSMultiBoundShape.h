// BSMultiBoundShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BSMultiBound;
class BSOcclusionShape;
class NiBound;
class NiCloningProcess;
class NiCullingProcess;
class NiFrustumPlanes;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class BSMultiBoundShape : public NiObject
{
public:
    // src: PC_PDB_2019
    enum BSMBIntersectResult
    {
        BS_INTERSECT_NONE,
        BS_INTERSECT_PARTIAL,
        BS_INTERSECT_CONTAINSTARGET,
    };

    // src: PC_PDB_2019
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED,
        BS_CULL_VISIBLE,
        BS_CULL_CULLED,
        BS_CULL_OCCLUDED,
    };

    virtual ~BSMultiBoundShape();
    virtual int QType() const;
    virtual float QMultiBoundRadius() const;
    virtual int CheckBound(const NiBound &) const;
    virtual int CheckBound(const BSMultiBound &) const;
    virtual bool WithinFrustum(const NiFrustumPlanes &) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &) const;
    virtual void GetNiBound(NiBound &) const;
    virtual bool GetPointWithin(const NiPoint3 &) const;
    virtual void SetCenter(const NiPoint3 &);
    virtual bool MoveToWorld(const NiTransform &);
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual NiObject *CreateClone(NiCloningProcess &);
    bool VisibleAgainstActiveOccluders(const NiPoint3 &, NiCullingProcess &, BSOcclusionShape *);

    int kCullResult;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMultiBoundShape *, NiCloningProcess &);
};   // 0x18
