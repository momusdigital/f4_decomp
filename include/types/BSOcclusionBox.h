// BSOcclusionBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3A.h"
#include "types/BSOcclusionShape.h"
#include "types/NiFrustumPlanes.h"

class BSMultiBoundShape;
class NiCamera;
class NiFrustumPlanes;
class NiPoint3;
class NiRTTI;

class BSOcclusionBox : public BSOcclusionShape
{
public:
    virtual ~BSOcclusionBox();
    virtual const NiRTTI *GetRTTI() const;
    void SetHalfExtents(const NiPoint3 &);
    void UpdateVertices();
    bool UpdateFrustumPlanes(const NiCamera &);
    bool WithinFrustum(const NiCamera &, const NiFrustumPlanes &);
    bool UpdateForViewPlanes(const NiPoint3 &);

    NiPoint3A kHalfExtents;   // 0x60
    NiFrustumPlanes kCachedPlanes[2];   // 0x70
    NiPoint3A kCachedVertices[8];   // 0x150
    BSMultiBoundShape *pMBShape;   // 0x1d0
    bool bDisabledPlanes[12];   // 0x1d8
    int iSecondaryFacePlanes[6];   // 0x1e4
    unsigned int uiHullIndex[8];   // 0x1fc
    unsigned int uiHullLength;   // 0x21c
};   // 0x220
