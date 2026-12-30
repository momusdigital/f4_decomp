// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14082ca70  bsmain/bsspring.h:30
extern "C" float expf(float);

struct NiPoint2 {
    float x, y;
    NiPoint2 operator+(const NiPoint2& rhs) const {
        NiPoint2 p = *this;
        p.x += rhs.x;
        p.y += rhs.y;
        return p;
    }
    NiPoint2 operator-(const NiPoint2& rhs) const {
        NiPoint2 p = *this;
        p.x -= rhs.x;
        p.y -= rhs.y;
        return p;
    }
    NiPoint2 operator*(float scale) const {
        NiPoint2 p = *this;
        p.x *= scale;
        p.y *= scale;
        return p;
    }
};
struct DampedSpring2D {
    NiPoint2 position, velocity;
    float stiffness;
    void Update(float elapsed, const NiPoint2& target);
};

// src: reasoned from the critically damped spring solution
void DampedSpring2D::Update(float afTimeDeltaSec, const NiPoint2& arTarget) {
    const float omega = sqrtf(stiffness);
    const NiPoint2 delta = position - arTarget;
    const float decay = expf(-(omega * afTimeDeltaSec));
    NiPoint2 offset = (delta + (velocity + delta * omega) * afTimeDeltaSec) * decay;
    velocity = (velocity - (velocity * omega + delta * stiffness) * afTimeDeltaSec) * decay;
    position = arTarget + offset;
}
