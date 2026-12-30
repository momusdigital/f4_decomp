// Functions of gamebryo/corelibs/nicollision/NiDistPntTri in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/NiSqrDistance.h"

// @f4 0x141c02b40  gamebryo/corelibs/nicollision/NiDistPntTri.cpp:24
struct NiPoint3
{
    float x, y, z;
    float squaredLength() const { return x * x + y * y + z * z; }
    float dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

struct NiTrigon
{
    NiPoint3 origin, edge0, edge1;
};

float NiSqrDistance::Compute(const NiPoint3& kPnt, const NiTrigon& kTri, float& fTriParam0, float& fTriParam1)
{
    NiPoint3 offset(kTri.origin);
    offset.x -= kPnt.x;
    offset.y -= kPnt.y;
    offset.z -= kPnt.z;
    const float edge0Sq = kTri.edge0.squaredLength();
    const float edgeDot = kTri.edge0.dot(kTri.edge1);
    const float edge1Sq = kTri.edge1.squaredLength();
    const float offset0 = kTri.edge0.dot(offset);
    const float offset1 = kTri.edge1.dot(offset);
    const float offsetSq = offset.squaredLength();
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    fTriParam0 = edgeDot * offset1 - edge1Sq * offset0;
    fTriParam1 = edgeDot * offset0 - edge0Sq * offset1;
    if (fTriParam0 + fTriParam1 <= det) {
        if (fTriParam0 < 0.0f) {
            if (fTriParam1 < 0.0f) {
                if (offset0 < 0.0f) {
                    fTriParam1 = 0.0f;
                    if (-offset0 >= edge0Sq) {
                        fTriParam0 = 1.0f;
                        return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
                    } else {
                        fTriParam0 = -offset0 / edge0Sq;
                        return fabsf(offset0 * fTriParam0 + offsetSq);
                    }
                } else {
                    fTriParam0 = 0.0f;
                    if (offset1 >= 0.0f) {
                        fTriParam1 = 0.0f;
                        return fabsf(offsetSq);
                    } else if (-offset1 >= edge1Sq) {
                        fTriParam1 = 1.0f;
                        return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
                    } else {
                        fTriParam1 = -offset1 / edge1Sq;
                        return fabsf(offset1 * fTriParam1 + offsetSq);
                    }
                }
            } else {
                fTriParam0 = 0.0f;
                if (offset1 >= 0.0f) {
                    fTriParam1 = 0.0f;
                    return fabsf(offsetSq);
                } else if (-offset1 >= edge1Sq) {
                    fTriParam1 = 1.0f;
                    return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
                } else {
                    fTriParam1 = -offset1 / edge1Sq;
                    return fabsf(offset1 * fTriParam1 + offsetSq);
                }
            }
        } else if (fTriParam1 < 0.0f) {
            fTriParam1 = 0.0f;
            if (offset0 >= 0.0f) {
                fTriParam0 = 0.0f;
                return fabsf(offsetSq);
            } else if (-offset0 >= edge0Sq) {
                fTriParam0 = 1.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                fTriParam0 = -offset0 / edge0Sq;
                return fabsf(offset0 * fTriParam0 + offsetSq);
            }
        } else {
            const float invDet = 1.0f / det;
            fTriParam0 *= invDet;
            fTriParam1 *= invDet;
            return fabsf(fTriParam0 * (edge0Sq * fTriParam0 + edgeDot * fTriParam1 + 2.0f * offset0) + fTriParam1 * (edgeDot * fTriParam0 + edge1Sq * fTriParam1 + 2.0f * offset1) + offsetSq);
        }
    } else if (fTriParam0 < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                fTriParam0 = 1.0f;
                fTriParam1 = 0.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                fTriParam0 = num / denom;
                fTriParam1 = 1.0f - fTriParam0;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq - num * fTriParam0);
            }
        } else {
            fTriParam0 = 0.0f;
            if (end <= 0.0f) {
                fTriParam1 = 1.0f;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
            } else if (offset1 >= 0.0f) {
                fTriParam1 = 0.0f;
                return fabsf(offsetSq);
            } else {
                fTriParam1 = -offset1 / edge1Sq;
                return fabsf(fTriParam1 * offset1 + offsetSq);
            }
        }
    } else if (fTriParam1 < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                fTriParam1 = 1.0f;
                fTriParam0 = 0.0f;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
            } else {
                fTriParam1 = num / denom;
                fTriParam0 = 1.0f - fTriParam1;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq - num * fTriParam1);
            }
        } else {
            fTriParam1 = 0.0f;
            if (end <= 0.0f) {
                fTriParam0 = 1.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else if (offset0 >= 0.0f) {
                fTriParam0 = 0.0f;
                return fabsf(offsetSq);
            } else {
                fTriParam0 = -offset0 / edge0Sq;
                return fabsf(fTriParam0 * offset0 + offsetSq);
            }
        }
    } else {
        const float num = (edge1Sq + offset1) - (edgeDot + offset0);
        if (num <= 0.0f) {
            fTriParam0 = 0.0f;
            fTriParam1 = 1.0f;
            return fabsf(edge1Sq + 2.0f * offset1 + offsetSq);
        } else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom) {
                fTriParam0 = 1.0f;
                fTriParam1 = 0.0f;
                return fabsf(edge0Sq + 2.0f * offset0 + offsetSq);
            } else {
                fTriParam0 = num / denom;
                fTriParam1 = 1.0f - fTriParam0;
                return fabsf(edge1Sq + 2.0f * offset1 + offsetSq - num * fTriParam0);
            }
        }
    }
}
