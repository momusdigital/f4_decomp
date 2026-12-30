// BSOcclusionPlane: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "types/BSOcclusionShape.h"
#include "types/NiFrustumPlanes.h"

class NiBound;
class NiFrustumPlanes;
class NiPoint2;
class NiPoint3;
class NiRTTI;

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    virtual ~BSOcclusionPlane();
    virtual const NiRTTI *GetRTTI() const;
    void SetHalfExtents(const NiPoint2 &);
    void UpdateVertices();
    void GetVertices(NiPoint3 *);
    void UpdateFrustumPlanes(const NiPoint3 &);
    const NiFrustumPlanes &GetFrustumPlanes(const NiPoint3 &);
    void GetFrustumPlanes(const NiPoint3 &, NiFrustumPlanes &);
    bool WithinFrustum(const NiFrustumPlanes &, bool, const NiPoint3 &);
    bool WithinAdjustedFrustum(const NiPoint3 &);
    bool CompletelyWithinFrustum(const NiFrustumPlanes &);
    bool WithinFrustumDistFirst(const NiFrustumPlanes &, const NiPoint3 &);
    bool TestIntersection(const NiBound &);
    bool ViewerOnCorrectSide(const NiPoint3 &);

    NiPoint2 kHalfExtents;   // 0x60
    NiFrustumPlanes kCachedPlanes;   // 0x68
    NiPoint3 kCachedVertices[4];   // 0xd8
    bool bDisabledPlanes[4];   // 0x108
    bool bTwoSided;   // 0x10c
    BSOcclusionPlane *pLinkedPlanes[4];   // 0x110
};   // 0x130
