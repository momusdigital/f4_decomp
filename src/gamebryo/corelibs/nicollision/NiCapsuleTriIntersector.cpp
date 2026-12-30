// Functions of gamebryo/corelibs/nicollision/NiCapsuleTriIntersector in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"
#include "NiTransform.h"
#include "types/NiSegment.h"
#include "types/NiCapsule.h"
#include "types/NiCapsuleBV.h"
#include "types/NiIntersector.h"
#include "types/NiTrigon.h"

// @f4 0x141bfef60  gamebryo/corelibs/nicollision/NiCapsuleTriIntersector.cpp:28
namespace ns_NiCapsuleTriIntersector_ctor {

extern NiPoint3 NiPoint3_ZERO;

class NiTrigon
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
    NiTrigon() : m_kOrigin(NiPoint3_ZERO), m_kEdge0(NiPoint3_ZERO), m_kEdge1(NiPoint3_ZERO) {}
};




class NiIntersector
{
public:
    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    virtual ~NiIntersector();
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    int m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

class NiCapsuleTriIntersector : public NiIntersector
{
public:
    NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2,
        float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    float m_fParameter0;
    float m_fParameter1;
};

// src: PC_PDB_2019 0x141bfef60
NiCapsuleTriIntersector::NiCapsuleTriIntersector(const NiCapsuleBV& kCapsule, const NiPoint3& kP0, const NiPoint3& kP1,
    const NiPoint3& kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations), m_kCapsule(kCapsule)
{
    m_kTri.m_kOrigin = kP0;
    m_kTri.m_kEdge0 = kP1;
    m_kTri.m_kEdge0 -= kP0;
    m_kTri.m_kEdge1 = kP2;
    m_kTri.m_kEdge1 -= kP0;
    m_fInvRadiusSqr = 1.0f / (kCapsule.m_kCapsule.m_fRadius * kCapsule.m_kCapsule.m_fRadius);
    m_fParameter0 = 3.402823466e+38f;
    m_fParameter1 = 3.402823466e+38f;
}
}   // namespace ns_NiCapsuleTriIntersector_ctor

// @f4 0x141bff120  gamebryo/corelibs/nicollision/NiCapsuleTriIntersector.cpp:43
namespace ns_NiCapsuleTriIntersector_Pseudodistance {
// src: PC_PDB_2019 0x141bff120 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiStream;

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        NiPoint3 scaled(pt);
        scaled *= fScalar;
        return scaled;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: PDB 1.10.155 (members)
class NiCapsule
{
public:
    NiSegment m_kSegment;
    float m_fRadius;
};

// src: PDB 1.10.155 (members, GetNormal)
class NiTrigon
{
public:
    NiPoint3 GetNormal() const;

    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: PDB 1.10.155 (the Compute overload used here and its parameters)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri, float& fSegParm, float& fTriParm0,
                         float& fTriParm1);
};


// src: PDB 1.10.155 (base, members, GetSegment)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    const NiSegment& GetSegment() const { return m_kCapsule.m_kSegment; }

private:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};


// src: PDB 1.10.155 (base, members, Pseudodistance and its parameters)
class NiCapsuleTriIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    mutable float m_fParameter0;
    mutable float m_fParameter1;
};

// The capsule and the triangle moved on by fTime at kV0 and kV1: the squared distance from the capsule's segment to
// the triangle, in units of the squared radius, less one (below zero when they overlap). The closest point's
// triangle parameters are kept.
float NiCapsuleTriIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV0;
    NiTrigon kMTri = m_kTri;
    kMTri.m_kOrigin += fTime * kV1;

    float fSegParameter;
    return NiSqrDistance::Compute(kMSegment, kMTri, fSegParameter, m_fParameter0, m_fParameter1) * m_fInvRadiusSqr -
           1.0f;
}
}   // namespace ns_NiCapsuleTriIntersector_Pseudodistance

// @f4 0x141bff290  gamebryo/corelibs/nicollision/NiCapsuleTriIntersector.cpp:65
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiCapsuleTriIntersector_ComputeContactInformation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiIntersector.h)
// src: PC_PDB_2019 (NiIntersector)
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


// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleTriIntersector.h)
// src: PC_PDB_2019 (NiCapsuleTriIntersector)
class NiCapsuleTriIntersector : public NiIntersector
{
private:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

    const NiCapsuleBV& m_kCapsule;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    mutable float m_fParameter0, m_fParameter1;
};

// src: PC_PDB_2019 0x141bff290
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiCapsuleTriIntersector.cpp:51)
void NiCapsuleTriIntersector::ComputeContactInformation(const NiPoint3&, const NiPoint3& kV1)
{
    NiPoint3 kScaledEdge1 = m_kTri.m_kEdge1;
    kScaledEdge1 *= m_fParameter1;
    m_kContactPoint = m_kTri.m_kEdge0;
    m_kContactPoint *= m_fParameter0;
    m_kContactPoint += kScaledEdge1;
    m_kContactPoint += m_kTri.m_kOrigin;

    m_kContactNormal = m_kTri.GetNormal();
    m_kContactNormal *= -1.0f;

    if (m_eIntersectionType == IT_CONTACT)
        m_kContactPoint += m_fContactTime * kV1;
}
}   // namespace ns_NiCapsuleTriIntersector_ComputeContactInformation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bff400
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCapsuleTriIntersector;

void NiIntersector_dtor(NiCapsuleTriIntersector* object);  // NiCapsuleTriIntersector's destructor

// src: RTTI (slot 0 of NiCapsuleTriIntersector's vtable, .?AVNiCapsuleTriIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCapsuleTriIntersector* object, unsigned int flags)
{
    NiIntersector_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
