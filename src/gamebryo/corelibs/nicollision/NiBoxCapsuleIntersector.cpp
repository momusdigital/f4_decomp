// Functions of gamebryo/corelibs/nicollision/NiBoxCapsuleIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiTransform.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiBoxBV.h"

// @f4 0x141bfde70  gamebryo/corelibs/nicollision/NiBoxCapsuleIntersector.cpp:28
namespace ns_NiBoxCapsuleIntersector_ctor {
// src: PC_PDB_2019 0x141bfde70


class NiCapsuleBV
{
public:
    uint8_t unk00[0x3c];
    float m_fRadius;    // +0x3c

    float GetRadius() const { return m_fRadius; }
};

class NiIntersector
{
public:
    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    virtual ~NiIntersector();

    uint8_t unk08[0x38];
};

class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    NiBoxCapsuleIntersector(const NiBoxBV& kBox, const NiCapsuleBV& kCapsule, float fMaxTime,
        float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    virtual ~NiBoxCapsuleIntersector();

    const NiBoxBV& m_kBox;          // +0x40
    const NiCapsuleBV& m_kCapsule;  // +0x48
    float m_fInvRadiusSqr;          // +0x50
    float m_afParameter[3];         // +0x54
};

NiBoxCapsuleIntersector::NiBoxCapsuleIntersector(const NiBoxBV& kBox, const NiCapsuleBV& kCapsule,
    float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations),
      m_kBox(kBox), m_kCapsule(kCapsule)
{
    float fRadius = m_kCapsule.GetRadius();
    m_fInvRadiusSqr = 1.0f / (fRadius * fRadius);
    for (int i = 0; i < 3; i++)
        m_afParameter[i] = FLT_MAX;
}
}   // namespace ns_NiBoxCapsuleIntersector_ctor

// @f4 0x141bfdf00  gamebryo/corelibs/nicollision/NiBoxCapsuleIntersector.cpp:37
namespace ns_NiBoxCapsuleIntersector_Pseudodistance {
// src: PC_PDB_2019 0x141bfdf00 (function name)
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

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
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

// src: PDB 1.10.155 (members)
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (the Compute overload used here and its parameters)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiBox& kBox, float& fSegParam, float& fBoxParam0,
                         float& fBoxParam1, float& fBoxParam2);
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

// src: PDB 1.10.155 (base, member, GetBox)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiBox& GetBox() const { return m_kBox; }

private:
    NiBox m_kBox;
};
// src: PDB 1.10.155 (members, virtual slots 0 to 4 and their names)
class NiIntersector
{
public:
    enum IntersectionType
    {
        IT_INVALID = 0,
        IT_EMPTY = 1,
        IT_CONTACT = 2,
        IT_OVERLAP = 3
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3&, const NiPoint3&);
    virtual void Find(const NiPoint3&, const NiPoint3&);
    virtual float Pseudodistance(const NiPoint3&, const NiPoint3&, float) const = 0;
    virtual void ComputeContactInformation(const NiPoint3&, const NiPoint3&) = 0;

protected:
    float m_fMaxTime;
    float m_fDerivativeTimeStep;
    float m_fInvDerivativeTimeStep;
    float m_fPseudodistanceThreshold;
    int m_iMaxIterations;
    IntersectionType m_eIntersectionType;
    float m_fContactTime;
    NiPoint3 m_kContactPoint;
    NiPoint3 m_kContactNormal;
};

// src: PDB 1.10.155 (base, members, Pseudodistance and its parameters)
class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiCapsuleBV& m_kCapsule;
    float m_fInvRadiusSqr;
    mutable float m_afParameter[3];
};

// The box and the capsule moved on by fTime at kV0 and kV1: the squared distance from the capsule's segment to the
// box, in units of the squared radius, less one (below zero when they overlap). The closest point's box parameters
// are kept.
float NiBoxCapsuleIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiBox kMBox = m_kBox.GetBox();
    kMBox.m_kCenter += fTime * kV0;
    NiSegment kMSegment = m_kCapsule.GetSegment();
    kMSegment.m_kOrigin += fTime * kV1;

    float fS;
    return NiSqrDistance::Compute(kMSegment, kMBox, fS, m_afParameter[0], m_afParameter[1], m_afParameter[2]) *
               m_fInvRadiusSqr -
           1.0f;
}
}   // namespace ns_NiBoxCapsuleIntersector_Pseudodistance

// @f4 0x141bfe2b0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiBoxCapsuleIntersector;

void NiIntersector_dtor(NiBoxCapsuleIntersector* object);  // NiBoxCapsuleIntersector's destructor

// src: RTTI (slot 0 of NiBoxCapsuleIntersector's vtable, .?AVNiBoxCapsuleIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBoxCapsuleIntersector* object, unsigned int flags)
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
