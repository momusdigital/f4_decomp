// hkInertiaTensorComputer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
struct hkGeometry;
struct hkMassProperties;
class hkMatrix3f;
struct hkResult;
class hkRotationf;
class hkSimdFloat32;
struct hkStridedVertices;
class hkVector4f;

class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float, float, hkMassProperties &);
    static hkResult computeBoxVolumeMassProperties(const hkVector4f &, float, hkMassProperties &);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f &, float, hkVector4f &, float &);
    static hkResult computeCapsuleVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeSphereSurfaceMassProperties(float, float, float, hkMassProperties &);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeTriangleSurfaceMassProperties(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeCylinderVolumeMassProperties(const hkVector4f &, const hkVector4f &, float, float, hkMassProperties &);
    static hkResult computeApproximateConvexHullMassProperties(const hkStridedVertices &, float, hkMassProperties &);
    static hkResult computeVertexCloudMassProperties(const float *, int, int, float, hkMassProperties &);
    static hkResult computeGeometrySurfaceMassProperties(const hkGeometry *, float, hkBool, float, hkMassProperties &);
    static void computeGeometryVolumeMassProperties(const hkGeometry *, float, hkMassProperties &);
    static hkResult computeGeometryVolumeMassPropertiesChecked(const hkGeometry *, float, hkMassProperties &);
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f &, hkRotationf &);
    static void shiftInertiaToCom(const hkVector4f &, const hkSimdFloat32 &, hkMatrix3f &);
    static void shiftInertiaFromCom(const hkVector4f &, const hkSimdFloat32 &, hkMatrix3f &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkResult computeConvexHullMassProperties(const hkStridedVertices &, float, hkMassProperties &);
    static hkResult computeVertexHullVolumeMassProperties(const float *, int, int, float, hkMassProperties &);
};   // 0x1
