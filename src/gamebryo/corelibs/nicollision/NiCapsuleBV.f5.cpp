// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiSegment.h"
#include "types/NiTrigon.h"
#include "types/NiCapsule.h"

// @f4 0x141bed850  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:380
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// 0x141bed850: NiCapsuleBV::CapsuleTriFindIntersect (1,775 B)
// Shared headers: kit f4_common.h, NiPoint3.h (opt-in special members, ops, math, copy)
// src: PC_PDB_2019 0x141bed850 (class layouts, signature, line map nicapsulebv.cpp:380-531)
// src: Gamebryo 3.2 source (NiCapsuleBV.cpp:342, NiCapsuleBV.h, NiCapsuleBV.inl, NiBoundingVolume.h,
//      NiSegment.h, NiTrigon.h, NiCapsule.h, NiIntersector.h, NiCapsuleTriIntersector.h, NiSqrDistance.h)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS




// src: PC_PDB_2019 0x141bed850 (NiCapsuleBV, 64 B)
// src: Gamebryo 3.2 source (NiCapsuleBV.h, NiCapsuleBV.inl)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetExtent() const { return m_fExtent; }
    float GetRadius() const { return m_kCapsule.m_fRadius; }
    const NiSegment& GetSegment() const { return m_kCapsule.m_kSegment; }

    static bool CapsuleTriFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);

    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PC_PDB_2019 0x141bed850 (NiIntersector, 64 B)
// src: Gamebryo 3.2 source (NiIntersector.h)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID,
        IT_EMPTY,
        IT_CONTACT,
        IT_OVERLAP
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3& kV0, const NiPoint3& kV1);
    virtual void Find(const NiPoint3& kV0, const NiPoint3& kV1);

    IntersectionType GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3& GetContactPoint() const;
    const NiPoint3& GetContactNormal() const;

protected:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const = 0;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1) = 0;

    float m_fMaxTime;
    float m_fDerivativeTimeStep, m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint, m_kContactNormal;
};

// src: PC_PDB_2019 0x141bed850 (NiCapsuleTriIntersector, 120 B)
// src: Gamebryo 3.2 source (NiCapsuleTriIntersector.h)
class NiCapsuleTriIntersector : public NiIntersector
{
public:
    NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0, const NiPoint3& kP1,
        const NiPoint3& kP2, float fMaxTime, float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);

private:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    mutable float m_fParameter0, m_fParameter1;
};

// src: PC_PDB_2019 0x141bed850 (NiSqrDistance, 1 B)
// src: Gamebryo 3.2 source (NiSqrDistance.h)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri, float& fSegP, float& fTriP0, float& fTriP1);
};

// src: Gamebryo 3.2 source (NiCapsuleBV.cpp, _CapsuleTriangleData)
class _CapsuleTriangleData
{
public:
    NiSegment m_kSegment;
    NiPoint3 m_kVelocity;
    NiTrigon m_kTri;
    float m_fRSqr;
    float m_fS0;
    float m_fT0;
    float m_fT1;
};

// src: PC_PDB_2019 0x141bed850 (nicapsulebv.cpp:380-531)
// src: Gamebryo 3.2 source (NiCapsuleBV.cpp:342, NiCapsuleBV::CapsuleTriFindIntersect)
// Note: in-place NiPoint3 compound assignments match the PDB line map and game listing.
bool NiCapsuleBV::CapsuleTriFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kV1,
    float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    const NiCapsuleBV& kCapABV = (const NiCapsuleBV&)kABV0;

    _CapsuleTriangleData kData;
    kData.m_kSegment = kCapABV.GetSegment();
    kData.m_fRSqr = kCapABV.GetRadius() * kCapABV.GetRadius();
    kData.m_kTri.m_kOrigin = kVert0;
    kData.m_kTri.m_kEdge0 = kVert1;
    kData.m_kTri.m_kEdge0 -= kVert0;
    kData.m_kTri.m_kEdge1 = kVert2;
    kData.m_kTri.m_kEdge1 -= kVert0;

    float fF0 = NiSqrDistance::Compute(kData.m_kSegment, kData.m_kTri,
        kData.m_fS0, kData.m_fT0, kData.m_fT1) - kData.m_fRSqr;
    if (fF0 <= 0.0f)
    {
        fIntrTime = 0.0f;
        NiPoint3 kTerm1 = kData.m_kTri.m_kEdge1;
        kTerm1 *= kData.m_fT1;
        kIntrPt = kData.m_kTri.m_kEdge0;
        kIntrPt *= kData.m_fT0;
        kIntrPt += kTerm1;
        kIntrPt += kData.m_kTri.m_kOrigin;

        if (bCalcNormals)
        {
            kNormal1 = kData.m_kTri.GetNormal();
            kNormal0 = kNormal1;
            kNormal0 *= -1.0f;
        }

        return true;
    }

    const float fEpsilon = 1e-05f;
    kData.m_kVelocity = kV0;
    kData.m_kVelocity -= kV1;

    // NiPoint3::SqrLength() expanded inline (not yet declared in kit NiPoint3.h).
    if ((kData.m_kVelocity.x * kData.m_kVelocity.x + kData.m_kVelocity.y * kData.m_kVelocity.y +
         kData.m_kVelocity.z * kData.m_kVelocity.z) * fTime <= fEpsilon)
        return false;

    NiPoint3 kTriNormal = kData.m_kTri.m_kEdge0.Cross(kData.m_kTri.m_kEdge1);
    kTriNormal *= -1.0f;

    float fNdotC = kTriNormal.Dot(kCapABV.GetCenter());

    float PseudoRadius = ((kCapABV.GetExtent() > kCapABV.GetRadius()) ?
        (kCapABV.GetExtent()) : (kCapABV.GetRadius()));
    float fNormRadiusSqr = (kTriNormal.x * kTriNormal.x + kTriNormal.y * kTriNormal.y +
        kTriNormal.z * kTriNormal.z) * PseudoRadius * PseudoRadius;
    float fNdotT = kTriNormal.Dot(kVert0);

    float fDistCapTri = fNdotC - fNdotT;
    if (fDistCapTri * fDistCapTri > fNormRadiusSqr)
    {
        NiPoint3 kSurfacePt;
        kTriNormal.Unitize();
        if (fNdotC > fNdotT)
        {
            if (kData.m_kVelocity.Dot(kTriNormal) >= 0.0f)
                return false;
            PseudoRadius = -PseudoRadius;
            kSurfacePt = kTriNormal;
            kSurfacePt *= PseudoRadius;
            kSurfacePt += kCapABV.GetCenter();
        }
        else
        {
            if (kData.m_kVelocity.Dot(kTriNormal) <= 0.0f)
                return false;
            kSurfacePt = kTriNormal;
            kSurfacePt *= PseudoRadius;
            kSurfacePt += kCapABV.GetCenter();
        }

        fNdotT = kTriNormal.Dot(kVert0);
        if (kTriNormal.Dot(kSurfacePt) > fNdotT + 1e-03f)
        {
            NiPoint3 kEndPt = kData.m_kVelocity;
            kEndPt *= fTime;
            kEndPt += kSurfacePt;
            if (kTriNormal.Dot(kEndPt) > fNdotT + 1e-03f)
                return false;
        }
    }

    NiCapsuleTriIntersector kIntersector((const NiCapsuleBV&)kABV0,
        kVert0, kVert1, kVert2, fTime);

    kIntersector.Find(kV0, kV1);

    fIntrTime = kIntersector.GetContactTime();

    if (kIntersector.GetIntersectionType() == NiIntersector::IT_OVERLAP ||
        kIntersector.GetIntersectionType() == NiIntersector::IT_CONTACT)
    {
        kIntrPt = kIntersector.GetContactPoint();
        if (bCalcNormals)
        {
            kNormal0 = kIntersector.GetContactNormal();
            kNormal1 = kNormal0;
            kNormal1 *= -1.0f;
        }
        return true;
    }

    return false;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
