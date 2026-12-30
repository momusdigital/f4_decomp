// hkGeometryUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkAabb;
struct hkGeometry;
struct hkResult;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;

class hkGeometryUtils
{
public:
    static void createSphere(const hkVector4f &, float, int, hkGeometry *, int);
    static void createBox(const hkVector4f &, const hkVector4f &, hkGeometry *, int);
    static void weldVertices(hkGeometry &, float);
    static void quantize(hkGeometry &, int);
    static void createCapsuleGeometry(const hkVector4f &, const hkVector4f &, float, int, int, const hkTransformf &, hkGeometry &);
    static void createTaperedCapsuleGeometry(const hkVector4f &, const hkVector4f &, float, float, int, int, const hkTransformf &, hkGeometry &);
    static void createCylinderGeometry(const hkVector4f &, const hkVector4f &, float, int, int, hkGeometry &);
    static void createPlaneGeometry(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkGeometry &);
    static void appendGeometry(const hkGeometry &, hkGeometry &);
    static hkResult getGeometryInsideAabb(const hkGeometry &, hkGeometry &, const hkAabb &, int);
    static void computeVolume(const hkGeometry &, hkSimdFloat32 &);
};   // 0x1
