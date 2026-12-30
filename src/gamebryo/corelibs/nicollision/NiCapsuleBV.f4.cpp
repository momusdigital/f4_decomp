// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiSphereBV.h"

// @f4 0x141becc40  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:45
namespace ns_NiCapsuleBV_ctor_float {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3& operator=(const NiPoint3& pt) throw() { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};
extern NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO
struct NiSegment
{
    NiSegment() throw() { m_kOrigin = NiPoint3_ZERO; m_kDirection = NiPoint3_ZERO; }
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};
struct NiCapsule
{
    NiCapsule() throw() { m_fRadius = 0.0f; }
    NiSegment m_kSegment;
    float m_fRadius;
};

class NiCapsuleBV : public NiBoundingVolume
{
public:
    NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis);
    virtual ~NiCapsuleBV();

protected:
    void CalculateCapsule();

public:
    NiPoint3 m_kCenter;         // 0x08
    NiPoint3 m_kAxis;           // 0x14
    float m_fExtent;            // 0x20
    NiCapsule m_kCapsule;       // 0x24
};

// src: PC_PDB_2019 0x141becc40
NiCapsuleBV::NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis)
{
    m_kCenter = kCenter;
    m_kAxis = kAxis;
    m_fExtent = fExtent;
    m_kCapsule.m_fRadius = fRadius;
    CalculateCapsule();
}
}   // namespace ns_NiCapsuleBV_ctor_float

// @f4 0x141bed5f0  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:324
namespace ns_NiCapsuleBV_CapsuleSphereFindIntersect {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    static bool CapsuleSphereFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
        const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
        bool findNormals, NiPoint3& normal0, NiPoint3& normal1);
};


class NiIntersector {
public:
    enum IntersectionType { kUnset, kDisjoint, kContact, kOverlap };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3& velocity0, const NiPoint3& velocity1);
    virtual void Find(const NiPoint3& velocity0, const NiPoint3& velocity1);
    IntersectionType GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3& GetContactPoint() const; // Contact point.
    const NiPoint3& GetContactNormal() const; // Contact normal.

protected:
    virtual float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const;
    virtual void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1);

private:
    float maxTime, timeStep, inverseTimeStep, distanceThreshold;
    int maxIterations;
    IntersectionType intersectionType;
    float contactTime;
    NiPoint3 contactPoint, contactNormal;
};

class NiCapsuleSphereIntersector : public NiIntersector {
public:
    NiCapsuleSphereIntersector(const NiCapsuleBV& capsule, const NiSphereBV& sphere, float time, float timeStep,
        float distanceThreshold, int maxIterations);
    void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1) override;

private:
    float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const override;
    const NiCapsuleBV& capsule;
    const NiSphereBV& sphere;
    float inverseRadiusSquared;
    float segmentParameter;
};

static_assert(sizeof(NiIntersector) == 0x40, "NiIntersector layout");
static_assert(sizeof(NiCapsuleSphereIntersector) == 0x58, "NiCapsuleSphereIntersector layout");

// src: PC_PDB_2019 0x141bed5f0
bool NiCapsuleBV::CapsuleSphereFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1) {
    NiCapsuleSphereIntersector kIntersector(static_cast<const NiCapsuleBV&>(kABV0),
        static_cast<const NiSphereBV&>(kABV1), fTime, 0.001f, 0.0001f, 32);
    kIntersector.Find(kV0, kV1);
    fIntrTime = kIntersector.GetContactTime();
    if (kIntersector.GetIntersectionType() == NiIntersector::kOverlap ||
        kIntersector.GetIntersectionType() == NiIntersector::kContact) {
        kIntrPt = kIntersector.GetContactPoint();
        if (bCalcNormals) {
            kNormal0 = kIntersector.GetContactNormal();
            kNormal1 = -kNormal0;
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiCapsuleBV_CapsuleSphereFindIntersect
