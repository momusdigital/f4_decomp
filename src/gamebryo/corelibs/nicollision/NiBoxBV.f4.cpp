// Functions of gamebryo/corelibs/nicollision/NiBoxBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiBoundingVolume.h"
#include "types/NiSphereBV.h"
#include "types/NiCapsuleBV.h"

// @f4 0x141be5410  gamebryo/corelibs/nicollision/NiBoxBV.cpp:710
namespace ns_NiBoxBV_BoxSphereFindIntersect {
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

class NiBoxBV : public NiBoundingVolume {
public:
    static bool BoxSphereFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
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

class NiBoxSphereIntersector : public NiIntersector {
public:
    NiBoxSphereIntersector(const NiBoxBV& box, const NiSphereBV& sphere, float time, float timeStep,
        float distanceThreshold, int maxIterations);

protected:
    float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const override;
    void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1) override;

private:
    const NiBoxBV& box;
    const NiSphereBV& sphere;
    float inverseRadiusSquared;
    NiPoint3 closestPoint;
};

static_assert(sizeof(NiIntersector) == 0x40, "NiIntersector layout");
static_assert(sizeof(NiBoxSphereIntersector) == 0x60, "NiBoxSphereIntersector layout");

// src: PC_PDB_2019 0x141be5410
bool NiBoxBV::BoxSphereFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiBoundingVolume& kBV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1) {
    NiBoxSphereIntersector kIntersector(static_cast<const NiBoxBV&>(kBV0), static_cast<const NiSphereBV&>(kBV1),
        fTime, 0.001f, 0.0001f, 32);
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
}   // namespace ns_NiBoxBV_BoxSphereFindIntersect

// @f4 0x141be8980  gamebryo/corelibs/nicollision/NiBoxBV.cpp:1581
namespace ns_NiBoxBV_BoxCapsuleFindIntersect {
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

class NiBoxBV : public NiBoundingVolume {
public:
    static bool BoxCapsuleFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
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

class NiBoxCapsuleIntersector : public NiIntersector {
public:
    NiBoxCapsuleIntersector(const NiBoxBV& box, const NiCapsuleBV& capsule, float time, float timeStep,
        float distanceThreshold, int maxIterations);

private:
    float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const override;
    void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1) override;
    const NiBoxBV& box;
    const NiCapsuleBV& capsule;
    float inverseRadiusSquared;
    NiPoint3 closestPoint;
};

static_assert(sizeof(NiIntersector) == 0x40, "NiIntersector layout");
static_assert(sizeof(NiBoxCapsuleIntersector) == 0x60, "NiBoxCapsuleIntersector layout");

// src: PC_PDB_2019 0x141be8980
bool NiBoxBV::BoxCapsuleFindIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kV0,
    const NiBoundingVolume& kBV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1) {
    NiBoxCapsuleIntersector kIntersector(static_cast<const NiBoxBV&>(kBV0), static_cast<const NiCapsuleBV&>(kBV1),
        fTime, 0.001f, 0.0001f, 32);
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
}   // namespace ns_NiBoxBV_BoxCapsuleFindIntersect
