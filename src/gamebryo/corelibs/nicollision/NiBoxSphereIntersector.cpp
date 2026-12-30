// Functions of gamebryo/corelibs/nicollision/NiBoxSphereIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include "NiTransform.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiStream.h"
#include "types/NiBox.h"
#include "types/NiSphere.h"
#include "types/NiBoxBV.h"
#include "types/NiIntersector.h"

// @f4 0x141bfbfa0  gamebryo/corelibs/nicollision/NiBoxSphereIntersector.cpp:28
namespace ns_NiBoxSphereIntersector_ctor {
// src: PC_PDB_2019 0x141bfbfa0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)





// src: PDB 1.10.155 (base, member, GetRadius)
class NiSphereBV : public NiBoundingVolume
{
public:
    float GetRadius() const { return m_kSphere.m_fRadius; }

private:
    NiSphere m_kSphere;
};

// src: PDB 1.10.155 (constructor and its parameters, members, virtual slots 0 to 4 and their names)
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

    NiIntersector(float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);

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

// src: PDB 1.10.155 (base, members, the constructor and its parameters, Pseudodistance, ComputeContactInformation)
class NiBoxSphereIntersector : public NiIntersector
{
public:
    NiBoxSphereIntersector(const NiBoxBV& kBox, const NiSphereBV& kSphere, float fMaxTime, float fDerivativeTimeStep,
                           float fPseudodistanceThreshold, int iMaxIterations);

    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiSphereBV& m_kSphere;
    float m_fInvRadiusSqr;
    mutable float m_afParameter[3];
};

// An intersector of the box and the sphere: the sphere's inverse squared radius kept for the pseudodistance, and no
// closest point found yet.
NiBoxSphereIntersector::NiBoxSphereIntersector(const NiBoxBV& kBox, const NiSphereBV& kSphere, float fMaxTime,
                                               float fDerivativeTimeStep, float fPseudodistanceThreshold,
                                               int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations),
      m_kBox(kBox),
      m_kSphere(kSphere)
{
    m_fInvRadiusSqr = 1.0f / (kSphere.GetRadius() * kSphere.GetRadius());

    for (int i = 0; i < 3; i++)
    {
        m_afParameter[i] = FLT_MAX;
    }
}
}   // namespace ns_NiBoxSphereIntersector_ctor

// @f4 0x141bfc030  gamebryo/corelibs/nicollision/NiBoxSphereIntersector.cpp:37
namespace ns_NiBoxSphereIntersector_Pseudodistance {
// src: PC_PDB_2019 0x141bfc030 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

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

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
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
class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};


// src: PDB 1.10.155 (base, member, GetBox)
class NiBoxBV : public NiBoundingVolume
{
public:
    const NiBox& GetBox() const { return m_kBox; }

private:
    NiBox m_kBox;
};

// src: PDB 1.10.155 (base, member, GetCenter)
class NiSphereBV : public NiBoundingVolume
{
public:
    const NiPoint3& GetCenter() const { return m_kSphere.m_kCenter; }

private:
    NiSphere m_kSphere;
};

// src: PDB 1.10.155 (Compute and its parameters)
class NiSqrDistance
{
public:
    static float Compute(const NiPoint3& kPoint, const NiBox& kBox, float& fBoxParam0, float& fBoxParam1,
                         float& fBoxParam2);
};


// src: PDB 1.10.155 (base, members, Pseudodistance and its parameters)
class NiBoxSphereIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiBoxBV& m_kBox;
    const NiSphereBV& m_kSphere;
    float m_fInvRadiusSqr;
    mutable float m_afParameter[3];
};

// The box and the sphere moved on by fTime at kV0 and kV1: the squared distance from the sphere's centre to the box,
// in units of the squared radius, less one (below zero when they overlap). The closest point's box parameters are
// kept.
float NiBoxSphereIntersector::Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const
{
    NiBox kMBox = m_kBox.GetBox();
    kMBox.m_kCenter += fTime * kV0;
    NiPoint3 kMCenter = kV1;
    kMCenter *= fTime;
    kMCenter += m_kSphere.GetCenter();

    return NiSqrDistance::Compute(kMCenter, kMBox, m_afParameter[0], m_afParameter[1], m_afParameter[2]) *
               m_fInvRadiusSqr -
           1.0f;
}
}   // namespace ns_NiBoxSphereIntersector_Pseudodistance

// @f4 0x141bfc960
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiBoxSphereIntersector;

void NiIntersector_dtor(NiBoxSphereIntersector* object);  // NiBoxSphereIntersector's destructor

// src: RTTI (slot 0 of NiBoxSphereIntersector's vtable, .?AVNiBoxSphereIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBoxSphereIntersector* object, unsigned int flags)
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
