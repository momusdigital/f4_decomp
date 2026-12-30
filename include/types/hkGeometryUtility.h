// hkGeometryUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
struct hkGeometry;
class hkMatrix3f;
class hkSphere;
struct hkStridedVertices;
class hkTransformf;
class hkVector4f;

class hkGeometryUtility
{
public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &);
    static hkBool getAxesFromCovariance(hkMatrix3f &, hkVector4f &, hkVector4f &, hkVector4f &);
    static void calcObb(const hkStridedVertices &, hkVector4f &, hkTransformf &, int);
    static hkSphere createMinBoundingSphere(const hkStridedVertices &, const float);
    static hkSphere createMinBoundingSphere(const hkStridedVertices &);
};   // 0x1
