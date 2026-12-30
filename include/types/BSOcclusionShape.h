// BSOcclusionShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiPoint3A.h"

class NiFrustumPlanes;
class NiMatrix3;
class NiPlane;
class NiPoint3;
class NiRTTI;

class BSOcclusionShape : public NiObject
{
public:
    virtual ~BSOcclusionShape();
    virtual bool GetIsPlane();
    virtual bool GetIsBox();
    virtual const NiRTTI *GetRTTI() const;
    void SetCenter(const NiPoint3 &);
    void SetRotation(const NiMatrix3 &);
    void SetCullResult(int);
    static bool TestLineSegment(NiPoint3 &, NiPoint3 &, const NiPlane &, const NiPlane &, const NiPlane &);
    static bool TestLineSegmentAllPlanes(NiPoint3 &, NiPoint3 &, const NiPlane &, const NiFrustumPlanes &);
    static bool TestQuadVisible(const NiFrustumPlanes &, NiPoint3 *, bool *);

    NiPoint3A kCenter;   // 0x10
    NiMatrix3 kRotation;   // 0x20
    int kCullResult;   // 0x50
    bool bDirtyVertices;   // 0x54
};   // 0x60
