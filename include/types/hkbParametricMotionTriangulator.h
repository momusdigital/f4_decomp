// hkbParametricMotionTriangulator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkGeometry;
class hkSimdFloat32;
class hkVector4f;

class hkbParametricMotionTriangulator
{
public:
    static int findTriangleIndex(const hkVector4f &, const hkSimdFloat32 *, const hkGeometry &, hkVector4f &);
    static int findNearestTriangleIndex(const hkVector4f &, const hkGeometry &, hkVector4f *);
    static void calcBlendWeights(const hkVector4f **, const hkSimdFloat32 *, const hkVector4f &, hkVector4f &);
    static float projectVertexToLine(const hkVector4f &, const hkVector4f &, const hkVector4f &);
};   // 0x1
