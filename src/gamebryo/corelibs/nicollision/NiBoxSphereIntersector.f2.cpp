// Functions of gamebryo/corelibs/nicollision/NiBoxSphereIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"

// @f4 0x141bfc1c0  gamebryo/corelibs/nicollision/NiBoxSphereIntersector.cpp:55
namespace ns_NiBoxSphereIntersector_ComputeContactInformation {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    float SquaredLength() const {
        return x * x + y * y + z * z;
    }

    void Unitize() {
        float length = sqrtf(SquaredLength());
        if (length > 1.0e-6f) {
            float inv = 1.0f / length;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};


struct NiBoxBV : NiBoundingVolume {
    NiPoint3 center;
    NiPoint3 axis[3];
    float extent[3];
};

struct NiSphereBV : NiBoundingVolume {
    NiPoint3 center;
    float radius;
};

struct NiIntersector {
    virtual ~NiIntersector();
    float maxTime;
    float timeStep;
    float inverseTimeStep;
    float tolerance;
    unsigned maxIterations;
    int intersectionType;
    float contactTime;
    NiPoint3 contactPoint;
    NiPoint3 contactNormal;
};

struct NiBoxSphereIntersector : NiIntersector {
    const NiBoxBV* box;
    const NiSphereBV* sphere;
    float inverseRadiusSquared;
    float coordinates[3];

    void ComputeContactInformation(const NiPoint3& boxVelocity, const NiPoint3& sphereVelocity);
};

void NiPoint3_Unitize(NiPoint3* normal);

// src: RTTI class and contact point and normal outputs
void NiBoxSphereIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1) {
    if (intersectionType == 2) {
        contactPoint = kV0;
        contactPoint *= contactTime;
        contactPoint += box->center;
        for (int i = 0; i < 3; ++i) {
            NiPoint3 step = box->axis[i];
            step *= coordinates[i];
            contactPoint += step;
        }
        for (int i = 0; i < 3; ++i) {
            contactPoint += box->axis[i] * coordinates[i];
        }
        contactNormal = kV1;
        contactNormal *= contactTime;
        contactNormal += sphere->center;
        contactNormal -= contactPoint;
        contactNormal.Unitize();
    } else {
        float delta = kV1.SquaredLength() - kV0.SquaredLength();
        if (delta < -1.0e-5f) {
            NiPoint3 direction = kV0;
            direction.Unitize();
            direction *= -2.0f * sphere->radius;
            direction += box->center;
            direction -= sphere->center;
            direction.Unitize();
            contactPoint = direction;
            contactPoint *= sphere->radius;
            contactPoint += sphere->center;
            contactNormal = direction * -1.0f;
        } else {
            if (delta > 1.0e-5f) {
                contactPoint = box->center;
                for (int i = 0; i < 3; ++i) {
                    NiPoint3 step = box->axis[i];
                    step *= coordinates[i];
                    contactPoint += step;
                }
                contactPoint = box->center;
                for (int i = 0; i < 3; ++i) {
                    contactPoint += box->axis[i] * coordinates[i];
                }
            } else {
                contactPoint = sphere->center;
                contactPoint += box->center;
                contactPoint *= 0.5f;
            }
            contactNormal = sphere->center;
            contactNormal -= contactPoint;
            NiPoint3_Unitize(&contactNormal);
        }
    }
}
}   // namespace ns_NiBoxSphereIntersector_ComputeContactInformation
