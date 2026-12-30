// Functions of gamebryo/corelibs/nicollision/NiDistSegSeg in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bff550  gamebryo/corelibs/nicollision/NiDistSegSeg.cpp:24
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    float dot(const NiPoint3 &rhs) const {
        const float xProduct = x * rhs.x;
        return xProduct + y * rhs.y + z * rhs.z;
    }

    NiPoint3 cross(const NiPoint3 &rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }

    float squared() const {
        const float xSquared = x * x;
        const float ySquared = y * y;
        return xSquared + ySquared + z * z;
    }
};

struct Segment {
    NiPoint3 origin, direction;
};

float NiSqrDistance_Compute_NiSegment(const Segment &kSeg0, const Segment &kSeg1, float &fSeg0Param, float &fSeg1Param) {
    NiPoint3 offset = kSeg0.origin;
    offset.x -= kSeg1.origin.x;
    offset.y -= kSeg1.origin.y;
    offset.z -= kSeg1.origin.z;

    // Coefficients of the squared distance between points at parameters s and t.
    const float a00 = kSeg0.direction.squared();
    const float a01 = -kSeg0.direction.dot(kSeg1.direction);
    const float a11 = kSeg1.direction.squared();
    const float b0 = offset.dot(kSeg0.direction);
    const float b1 = -offset.dot(kSeg1.direction);
    const float c = offset.squared();
    const float det = fabsf(a00 * a11 - a01 * a01);

    // Nonparallel segments have a unique minimum before clamping to the endpoints.
    if (kSeg0.direction.cross(kSeg1.direction).squared() > 1e-6f) {
        fSeg0Param = a01 * b1 - a11 * b0;
        fSeg1Param = a01 * b0 - a00 * b1;
        if (fSeg0Param >= 0.0f) {
            if (fSeg0Param <= det) {
                if (fSeg1Param >= 0.0f) {
                    if (fSeg1Param <= det) {
                        const float invDet = 1.0f / det;
                        fSeg0Param *= invDet;
                        fSeg1Param *= invDet;
                        return fabsf(fSeg0Param * (a00 * fSeg0Param + a01 * fSeg1Param + 2.0f * b0) +
                                     fSeg1Param * (a01 * fSeg0Param + a11 * fSeg1Param + 2.0f * b1) + c);
                    }
                    fSeg1Param = 1.0f;
                    const float tmp = a01 + b0;
                    if (tmp >= 0.0f) {
                        fSeg0Param = 0.0f;
                        return fabsf(a11 + 2.0f * b1 + c);
                    } else if (-tmp >= a00) {
                        fSeg0Param = 1.0f;
                        return fabsf(a00 + a11 + c + 2.0f * (tmp + b1));
                    }
                    fSeg0Param = -tmp / a00;
                    return fabsf(fSeg0Param * tmp + a11 + 2.0f * b1 + c);
                } else {
                    fSeg1Param = 0.0f;
                    if (b0 >= 0.0f) {
                        fSeg0Param = 0.0f;
                        return fabsf(c);
                    } else if (-b0 >= a00) {
                        fSeg0Param = 1.0f;
                        return fabsf(a00 + 2.0f * b0 + c);
                    }
                    fSeg0Param = -b0 / a00;
                    return fabsf(b0 * fSeg0Param + c);
                }
            } else if (fSeg1Param >= 0.0f) {
                if (fSeg1Param <= det) {
                    fSeg0Param = 1.0f;
                    const float tmp = a01 + b1;
                    if (tmp >= 0.0f) {
                        fSeg1Param = 0.0f;
                        return fabsf(a00 + 2.0f * b0 + c);
                    } else if (-tmp >= a11) {
                        fSeg1Param = 1.0f;
                        return fabsf(a00 + a11 + c + 2.0f * (tmp + b0));
                    }
                    fSeg1Param = -tmp / a11;
                    return fabsf(fSeg1Param * tmp + a00 + 2.0f * b0 + c);
                } else {
                    float tmp = a01 + b0;
                    if (-tmp <= a00) {
                        fSeg1Param = 1.0f;
                        if (tmp >= 0.0f) {
                            fSeg0Param = 0.0f;
                            return fabsf(a11 + 2.0f * b1 + c);
                        }
                        fSeg0Param = -tmp / a00;
                        return fabsf(fSeg0Param * tmp + a11 + 2.0f * b1 + c);
                    } else {
                        fSeg0Param = 1.0f;
                        tmp = a01 + b1;
                        if (-tmp >= a11) {
                            fSeg1Param = 1.0f;
                            return fabsf(a00 + a11 + c + 2.0f * (tmp + b0));
                        } else if (tmp > 0.0f) {
                            fSeg1Param = 0.0f;
                            return fabsf(a00 + 2.0f * b0 + c);
                        }
                        fSeg1Param = -tmp / a11;
                        return fabsf(fSeg1Param * tmp + a00 + 2.0f * b0 + c);
                    }
                }
            } else if (-b0 < a00) {
                fSeg1Param = 0.0f;
                if (b0 >= 0.0f) {
                    fSeg0Param = 0.0f;
                    return fabsf(c);
                }
                fSeg0Param = -b0 / a00;
                return fabsf(b0 * fSeg0Param + c);
            } else {
                fSeg0Param = 1.0f;
                const float tmp = a01 + b1;
                if (tmp >= 0.0f) {
                    fSeg1Param = 0.0f;
                    return fabsf(a00 + 2.0f * b0 + c);
                } else if (-tmp >= a11) {
                    fSeg1Param = 1.0f;
                    return fabsf(a00 + a11 + c + 2.0f * (tmp + b0));
                }
                fSeg1Param = -tmp / a11;
                return fabsf(fSeg1Param * tmp + a00 + 2.0f * b0 + c);
            }
        } else if (fSeg1Param >= 0.0f) {
            if (fSeg1Param <= det) {
                fSeg0Param = 0.0f;
                if (b1 >= 0.0f) {
                    fSeg1Param = 0.0f;
                    return fabsf(c);
                } else if (-b1 >= a11) {
                    fSeg1Param = 1.0f;
                    return fabsf(a11 + 2.0f * b1 + c);
                }
                fSeg1Param = -b1 / a11;
                return fabsf(b1 * fSeg1Param + c);
            } else {
                const float tmp = a01 + b0;
                if (tmp < 0.0f) {
                    fSeg1Param = 1.0f;
                    if (-tmp >= a00) {
                        fSeg0Param = 1.0f;
                        return fabsf(a00 + a11 + c + 2.0f * (tmp + b1));
                    }
                    fSeg0Param = -tmp / a00;
                    return fabsf(fSeg0Param * tmp + a11 + 2.0f * b1 + c);
                } else {
                    fSeg0Param = 0.0f;
                    if (a11 + b1 <= 0.0f) {
                        fSeg1Param = 1.0f;
                        return fabsf(a11 + 2.0f * b1 + c);
                    } else if (b1 >= 0.0f) {
                        fSeg1Param = 0.0f;
                        return fabsf(c);
                    }
                    fSeg1Param = -b1 / a11;
                    return fabsf(b1 * fSeg1Param + c);
                }
            }
        } else if (b0 < 0.0f) {
            fSeg1Param = 0.0f;
            if (-b0 >= a00) {
                fSeg0Param = 1.0f;
                return fabsf(a00 + 2.0f * b0 + c);
            }
            fSeg0Param = -b0 / a00;
            return fabsf(b0 * fSeg0Param + c);
        } else {
            fSeg0Param = 0.0f;
            if (b1 >= 0.0f) {
                fSeg1Param = 0.0f;
                return fabsf(c);
            } else if (-b1 >= a11) {
                fSeg1Param = 1.0f;
                return fabsf(a11 + 2.0f * b1 + c);
            }
            fSeg1Param = -b1 / a11;
            return fabsf(b1 * fSeg1Param + c);
        }
    } else if (a01 > 0.0f) {
        if (b0 >= 0.0f) {
            fSeg0Param = 0.0f;
            fSeg1Param = 0.0f;
            return fabsf(c);
        } else if (-b0 <= a00) {
            fSeg0Param = -b0 / a00;
            fSeg1Param = 0.0f;
            return fabsf(b0 * fSeg0Param + c);
        }
        fSeg0Param = 1.0f;
        const float tmp = a00 + b0;
        if (-tmp >= a01) {
            fSeg1Param = 1.0f;
            return fabsf(a00 + a11 + c + 2.0f * (a01 + b0 + b1));
        }
        fSeg1Param = -tmp / a01;
        return fabsf(a00 + 2.0f * b0 + c + fSeg1Param * (a11 * fSeg1Param + 2.0f * (a01 + b1)));
    } else if (-b0 >= a00) {
        fSeg0Param = 1.0f;
        fSeg1Param = 0.0f;
        return fabsf(a00 + 2.0f * b0 + c);
    } else if (b0 <= 0.0f) {
        fSeg0Param = -b0 / a00;
        fSeg1Param = 0.0f;
        return fabsf(b0 * fSeg0Param + c);
    }
    fSeg0Param = 0.0f;
    if (b0 >= -a01) {
        fSeg1Param = 1.0f;
        return fabsf(a11 + 2.0f * b1 + c);
    }
    fSeg1Param = -b0 / a01;
    return fabsf(fSeg1Param * (a11 * fSeg1Param + 2.0f * b1) + c);
}
