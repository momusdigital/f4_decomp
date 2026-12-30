// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eca080  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:1155
class hkaSplineCompressedAnimation {
    static void Linspace(int m, hkArray<float>& ub, float a, float b);
};
// src: PC_PDB_2019 0x141eca080
void hkaSplineCompressedAnimation::Linspace(int m, hkArray<float>& ub, float a, float b) {
ub[0] = a;
    ub[m] = b;
    for (int i = 1; i < m; ++i) ub[i] = a + float(i) * (1.0f / float(m)) * (b - a);
}


