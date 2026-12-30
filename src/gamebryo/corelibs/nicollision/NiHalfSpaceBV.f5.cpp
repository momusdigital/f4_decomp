// Functions of gamebryo/corelibs/nicollision/NiHalfSpaceBV in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiSegment.h"
#include "types/NiStream.h"
#include "types/NiSphere.h"
#include "types/NiCapsule.h"

// @f4 0x141bef770  gamebryo/corelibs/nicollision/NiHalfSpaceBV.cpp:475
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
// src: PC_PDB_2019 NiHalfSpaceBV, NiCapsuleBV, NiSphereBV
// src: Gamebryo 3.2 NiHalfSpaceBV.cpp:426, Gamebryo 2.6 NiPlane.inl:62, NiCapsuleBV.inl, NiSphereBV.h, NiSphereBV.inl
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_ZERO;
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    const NiPoint3& GetNormal() const { return m_kNormal; }
    float Distance(const NiPoint3& kPoint) const { return m_kNormal * kPoint - m_fConstant; }
};



// src: PC_PDB_2019, Gamebryo 2.6 NiBoundingVolume.h:72
class NiBoundingVolume {
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume() {}
};

class NiHalfSpaceBV : public NiBoundingVolume {
public:
    NiPlane m_kPlane;
    NiPoint3 m_kCenter;
    const NiPlane& GetPlane() const { return m_kPlane; }

    static bool HalfSpaceSphereFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0,
        NiPoint3& kNormal1);

    static bool HalfSpaceCapsuleFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0,
        NiPoint3& kNormal1);
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
    const NiCapsule& GetCapsule() const { return m_kCapsule; }
    const NiSegment& GetSegment() const { return m_kCapsule.m_kSegment; }
    float GetRadius() const { return m_kCapsule.m_fRadius; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
};


class NiSphereBV : public NiBoundingVolume {
public:
    NiSphereBV(float fRadius = 1.0f, const NiPoint3& kCenter = NiPoint3_ZERO);
    void SetRadius(float fRadius) { m_kSphere.m_fRadius = fRadius; }
    void SetCenter(const NiPoint3& kCenter) { m_kSphere.m_kCenter = kCenter; }
    NiSphere m_kSphere;
};

// src: PC_PDB_2019 0x141bef770
bool NiHalfSpaceBV::HalfSpaceCapsuleFindIntersect(float fTime,
    const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime,
    NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0,
    NiPoint3& kNormal1)
{
    const NiHalfSpaceBV& kHalfABV = (const NiHalfSpaceBV&) kABV0;
    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&) kABV1;
    const NiPlane& kPlane = kHalfABV.GetPlane();
    const NiCapsule& kCapsule = kCapABV.GetCapsule();

    float fSignedDistance0 = kPlane.Distance(kCapsule.m_kSegment.m_kOrigin);
    NiPoint3 kEnd = kCapsule.m_kSegment.m_kOrigin;
    kEnd += kCapsule.m_kSegment.m_kDirection;
    float fSignedDistance1 = kPlane.Distance(kEnd);

    if (((fSignedDistance0 < 0.0f) && (fSignedDistance1 > 0.0f))
        || ((fSignedDistance0 > 0.0f) && (fSignedDistance1 < 0.0f)))
    {
        fIntrTime = 0.0f;

        kIntrPt = kCapsule.m_kSegment.m_kDirection;
        kIntrPt *= fSignedDistance0 / (fSignedDistance0 - fSignedDistance1);
        kIntrPt += kCapsule.m_kSegment.m_kOrigin;

        if (bCalcNormals)
        {
            kNormal1 = kPlane.GetNormal();
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }

        return true;
    }

    if (fSignedDistance0 >= -kCapsule.m_fRadius)
    {
        fIntrTime = 0.0f;

        NiSphereBV kSphABV;
        kSphABV.SetRadius(kCapABV.GetRadius());

        if (fSignedDistance1 >= -kCapsule.m_fRadius)
        {
            kSphABV.SetCenter(kCapABV.GetCenter());

            return HalfSpaceSphereFindIntersect(fTime, kABV0, kV0, kSphABV,
                kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
        }

        kSphABV.SetCenter(kCapABV.GetSegment().m_kOrigin);

        return HalfSpaceSphereFindIntersect(fTime, kABV0, kV0, kSphABV,
            kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
    }

    if (fSignedDistance1 >= -kCapsule.m_fRadius)
    {
        fIntrTime = 0.0f;

        NiSphereBV kSphABV;
        kSphABV.SetRadius(kCapABV.GetRadius());

        NiPoint3 kCenter = kCapABV.GetSegment().m_kOrigin;
        kCenter += kCapABV.GetSegment().m_kDirection;
        kSphABV.SetCenter(kCenter);

        return HalfSpaceSphereFindIntersect(fTime, kABV0, kV0, kSphABV,
            kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
    }

    NiPoint3 kDeltaV = kV1;
    kDeltaV -= kV0;
    float fNdV = kPlane.GetNormal().Dot(kDeltaV);

    if (fNdV <= 0.0f)
        return false;

    // Q14: Share the scaled velocity temporary across the contact branches. The listing scales it before writing the plane normal (lines 579-583, 591-595 and 603-610).
    NiPoint3 kOffset;
    float fRHS = -(kCapsule.m_fRadius + fTime * fNdV);
    if (fSignedDistance0 >= fRHS || fSignedDistance1 >= fRHS)
    {
        if (fSignedDistance0 > fSignedDistance1 + 1e-06f)
        {
            fIntrTime = -(kCapsule.m_fRadius + fSignedDistance0) / fNdV;
            kOffset = kV1;
            kOffset *= fIntrTime;
            kIntrPt = kPlane.GetNormal();
            kIntrPt *= kCapsule.m_fRadius;
            kIntrPt += kOffset;
            kIntrPt += kCapsule.m_kSegment.m_kOrigin;
        }
        else if (fSignedDistance1 > fSignedDistance0 + 1e-06f)
        {
            fIntrTime = -(kCapsule.m_fRadius + fSignedDistance1) / fNdV;
            kOffset = kV1;
            kOffset *= fIntrTime;
            kIntrPt = kPlane.GetNormal();
            kIntrPt *= kCapsule.m_fRadius;
            kIntrPt += kOffset;
            kIntrPt += kCapsule.m_kSegment.m_kOrigin;
        }
        else
        {
            fIntrTime = -(kCapsule.m_fRadius + fSignedDistance1) / fNdV;
            kOffset = kV1;
            kOffset *= fIntrTime;
            kIntrPt = kPlane.GetNormal();
            kIntrPt *= kCapsule.m_fRadius;
            kIntrPt += kOffset;
            kOffset = kCapsule.m_kSegment.m_kDirection;
            kOffset *= 0.5f;
            kIntrPt += kOffset;
            kIntrPt += kCapsule.m_kSegment.m_kOrigin;
        }

        if (bCalcNormals)
        {
            kNormal1 = kPlane.GetNormal();
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }
        return true;
    }
    else
    {
        return false;
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
