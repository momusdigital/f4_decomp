// hkGeometryProcessing: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkAabb;
struct hkGeometry;
class hkSimdFloat32;
class hkVector4f;

class hkBool;
struct hkGeometryProcessing
{
public:
    static void crossOffset(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static hkSimdFloat32 triangleArea2(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static bool intersectPlanes(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &, float *);
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkSimdFloat32 &);
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f *);
    static bool checkPointInsideTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    static void normalizeAspectRatio(hkAabb &);
    static void octahedronToNormal(const hkVector4f &, hkVector4f &);
    static void normalToOctahedron(const hkVector4f &, hkVector4f &);
    static hkSimdFloat32 computeTriangleQuality(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkVector4f computeMedian(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkVector4f computeMedian(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkVector4f computeMedian(const hkVector4f &, const hkVector4f &);
    static float computeSurfaceArea(const hkGeometry &);
    static void computeCurvature(hkGeometry &, hkSimdFloat32 &);
    static void fixTJunctions(hkGeometry &, float);
    static void subdivideGeometry(hkGeometry &);
    static void laplacianSmoothing(hkGeometry &, int, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkSimdFloat32 nearestDistanceBetweenLines(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &);
    static hkVector4f sampleAabb(const hkAabb &, const hkVector4f &);
    static void weldVertices(hkGeometry &);
    static hkBool isGeometryClosed(const hkGeometry &);
};   // 0x1
