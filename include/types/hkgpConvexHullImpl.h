// hkgpConvexHullImpl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hkMatrix3f.h"
#include "types/hkSimdFloat32.h"
#include "types/hkTransformf.h"
#include "types/hkVector4f.h"

class hkMatrix3f;
struct hkResult;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkgpConvexHull;

class hkgpConvexHullImpl
{
public:
    void reset(bool);
    hkgpConvexHullImpl *clone() const;
    void mustHaveIndex() const;
    static bool makeTriangle(void *, void *, void *, void *);
    void removeTriangle(void *);
    static hkVector4f planeFromTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, bool);
    void rebuildDomainParameters(const hkVector4f *, const int);
    void computeProjectionPlane(const hkVector4f *, int, hkVector4f &);
    int build(const hkVector4f *, const int, bool, const hkgpConvexHullImpl *);
    bool flushPending();
    bool isPointInside(const hkVector4f &, bool, float) const;
    bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &, float) const;
    void buildIndices();
    void refitDomainFromSources();
    bool decimateVertices(int, bool, bool);
    hkSimdFloat32 getEdgeLengths() const;
    static void translateInertia(const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, hkMatrix3f &);
    hkResult buildMassProperties();
    hkSimdFloat32 getSpan(const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &) const;
    void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
    hkSimdFloat32 getOrientedRectangle(const hkVector4f &, hkVector4f &, hkTransformf &) const;

    __declspec(align(8)) uint8_t m_config[0x10];   // hkgpConvexHull::BuildConfig, 0x0
    hkgpConvexHull *m_hull;   // 0x10
    __declspec(align(8)) uint8_t m_mesh[0x40];   // hkgpAbstractMesh<hkgpConvexHullImpl::Edge,hkgpConvexHullImpl::Vertex,hkgpConvexHullImpl::T, 0x18
    __declspec(align(8)) uint8_t m_pendings[0x10];   // hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_planes[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_supportCache[0x10];   // hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator>, 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;   // 0x100
    hkVector4f m_origin;   // 0x110
    hkVector4f m_scale;   // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;   // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;   // 0x1c0
    hkSimdFloat32 m_surface;   // 0x1d0
    int m_dimensions;   // 0x1e0
    int m_pid;   // 0x1e4
    unsigned int m_uid;   // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;   // 0x1ee

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void mustHaveMassProperties() const;
    void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
};   // 0x1f0
