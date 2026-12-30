// Functions of gamebryo/corelibs/nicollision/NiSphereTriIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiSphereBV.h"

// @f4 0x141c02740  gamebryo/corelibs/nicollision/NiSphereTriIntersector.cpp:28
namespace ns_NiSphereTriIntersector_ctor {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& kPt) const
    {
        NiPoint3 kResult;
        kResult.x = x - kPt.x;
        kResult.y = y - kPt.y;
        kResult.z = z - kPt.z;
        return kResult;
    }
};

extern NiPoint3 NiPoint3_ZERO;

class NiTrigon
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
    NiTrigon() : m_kOrigin(NiPoint3_ZERO), m_kEdge0(NiPoint3_ZERO), m_kEdge1(NiPoint3_ZERO) {}
};

class NiSphereBV : public NiBoundingVolume
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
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

class NiSphereTriIntersector : public NiIntersector
{
public:
    NiSphereTriIntersector(const NiSphereBV& kSphere, const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2,
        float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations);
    const NiSphereBV& m_kSphere;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    float m_fParameter0;
    float m_fParameter1;
};

// src: PC_PDB_2019 0x141c02740
NiSphereTriIntersector::NiSphereTriIntersector(const NiSphereBV& kSphere, const NiPoint3& kP0, const NiPoint3& kP1,
    const NiPoint3& kP2, float fMaxTime, float fDerivativeTimeStep, float fPseudodistanceThreshold, int iMaxIterations)
    : NiIntersector(fMaxTime, fDerivativeTimeStep, fPseudodistanceThreshold, iMaxIterations), m_kSphere(kSphere)
{
    m_kTri.m_kOrigin = kP0;
    m_kTri.m_kEdge0 = kP1 - kP0;
    m_kTri.m_kEdge1 = kP2 - kP0;
    m_fInvRadiusSqr = 1.0f / (kSphere.m_fRadius * kSphere.m_fRadius);
    m_fParameter0 = 3.402823466e+38f;
    m_fParameter1 = 3.402823466e+38f;
}
}   // namespace ns_NiSphereTriIntersector_ctor

// @f4 0x141c028d0  gamebryo/corelibs/nicollision/NiSphereTriIntersector.cpp:39
struct Vector3
{
    float x, y, z;
    Vector3()
    {}
    Vector3(float x0, float y0, float z0) : x(x0), y(y0), z(z0)
    {}
};
struct FloatMatrix3
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
};
struct StoredPosition
{
    void* unk00;
    Vector3 position;
};
extern float real_3f800000;
float NiSqrDistance_Compute_NiPoint3_NiTrigon(const Vector3*, const FloatMatrix3*, void*, void*);
struct CollisionGeometry
{
    unsigned char prefix[0x40];
    StoredPosition* base;
    FloatMatrix3 basis;
    float scaling;
    int param64, param68;
    float __thiscall NiSphereTriIntersector_Pseudodistance(const Vector3*, const Vector3*, float);
};
float __thiscall CollisionGeometry::NiSphereTriIntersector_Pseudodistance(const Vector3* motion, const Vector3* translation, float amount)
{
    Vector3 scaledMotion(motion->x * amount, motion->y * amount, motion->z * amount);
    const Vector3& storedPos = base->position;
    Vector3 offsetPoint(storedPos.x + scaledMotion.x, storedPos.y + scaledMotion.y, storedPos.z + scaledMotion.z);
    FloatMatrix3 adjustedBasis = basis;
    Vector3 scaledTranslation(translation->x * amount, translation->y * amount, translation->z * amount);
    adjustedBasis.m00 = adjustedBasis.m00 + scaledTranslation.x;
    adjustedBasis.m01 = scaledTranslation.y + adjustedBasis.m01;
    adjustedBasis.m02 = scaledTranslation.z + adjustedBasis.m02;
    return (float)(NiSqrDistance_Compute_NiPoint3_NiTrigon(&offsetPoint, &adjustedBasis, &param64, &param68) * scaling -
                   real_3f800000);
}

// @f4 0x141c029e0  gamebryo/corelibs/nicollision/NiSphereTriIntersector.cpp:52
namespace ns_NiSphereTriIntersector_ComputeContactInformation {
// src: PC_PDB_2019 0x141c029e0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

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

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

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

// src: PDB 1.10.155 (members, GetNormal)
class NiTrigon
{
public:
    NiPoint3 GetNormal() const;

    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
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

// src: PDB 1.10.155 (base, members, Pseudodistance, ComputeContactInformation and its parameters)
class NiSphereTriIntersector : public NiIntersector
{
public:
    virtual float Pseudodistance(const NiPoint3& kV0, const NiPoint3& kV1, float fTime) const;
    virtual void ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1);

private:
    const NiSphereBV& m_kSphere;
    NiTrigon m_kTri;
    float m_fInvRadiusSqr;
    float m_fParameter0;
    float m_fParameter1;
};

// The contact of the sphere with the triangle: the closest point found on the triangle, moved on to the contact time
// when the two touch, and the normal pointing out of the triangle's back.
void NiSphereTriIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1)
{
    m_kContactPoint = m_kTri.m_kOrigin + m_fParameter0 * m_kTri.m_kEdge0 + m_fParameter1 * m_kTri.m_kEdge1;
    m_kContactNormal = -m_kTri.GetNormal();

    if (m_eIntersectionType == IT_CONTACT)
    {
        m_kContactPoint += m_fContactTime * kV1;
    }
}
}   // namespace ns_NiSphereTriIntersector_ComputeContactInformation

// @f4 0x141c02ae0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiSphereTriIntersector;

void NiIntersector_dtor(NiSphereTriIntersector* object);  // NiSphereTriIntersector's destructor

// src: RTTI (slot 0 of NiSphereTriIntersector's vtable, .?AVNiSphereTriIntersector@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSphereTriIntersector* object, unsigned int flags)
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
