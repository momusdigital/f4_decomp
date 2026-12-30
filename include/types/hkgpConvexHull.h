// hkgpConvexHull: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkAabb;
class hkBool;
struct hkGeometry;
struct hkResult;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hkgpConvexHullImpl;

class hkMatrix3f;
class hkgpConvexHull : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES,
    };

    virtual ~hkgpConvexHull();
    hkgpConvexHull *clone() const;
    hkBool decimateVertices(int, hkBool, hkBool);
    float collapseEdges(const float, int);
    float mergePlanes(const float);
    hkBool expandByPlanarMargin(const float);
    void buildIndices(float, hkBool);
    hkResult buildMassProperties();
    hkBool hasMassProperties() const;
    hkBool hasValidMassProperties() const;
    hkBool isVertexUsed(const hkVector4f &) const;
    hkBool isPointInside(const hkVector4f &, hkBool, float) const;
    hkBool clipLine(const hkVector4f &, const hkVector4f &, float &, float &, float) const;
    hkSimdFloat32 maximumDistanceToPlanes(const hkVector4f &, int *) const;
    int getDimensions() const;
    hkAabb getBoundingBox(int, float, float) const;
    void getOrientedRectangle(const hkVector4f &, hkVector4f &, hkTransformf &) const;
    const hkVector4f &getProjectionPlane() const;
    int getNumPlanes() const;
    const hkVector4f &getPlane(int) const;
    int getNumVertices() const;
    void *getFirstVertex() const;
    int getIndex(void *) const;
    void *getNext(void *) const;
    hkVector4f getPosition(void *) const;
    const hkVector4f &getSourcePosition(void *) const;
    int getNumTriangles() const;
    void *getFirstTriangle() const;
    int getPlaneIndex(void *) const;
    hkVector4f getPlaneEquation(void *) const;
    void *getVertex(void *, int) const;
    hkSimdFloat32 getWidth(const hkVector4f &) const;
    hkSimdFloat32 getMinWidth() const;
    hkSimdFloat32 getMaxWidth() const;
    void getWidthBounds(hkSimdFloat32 &, hkSimdFloat32 &) const;
    hkSimdFloat32 getMinimumDistanceFromPlane(const hkVector4f &) const;
    hkSimdFloat32 getMaximumDistanceFromPlane(const hkVector4f &) const;
    void getSupportingVertex(const hkVector4f &, hkVector4f &) const;
    void getNearestVertex(int, const hkVector4f &, hkVector4f &) const;
    void getFarthestVertex(int, const hkVector4f &, hkVector4f &) const;
    const hkVector4f &getCentroid() const;
    hkSimdFloat32 getSphericity() const;
    hkSimdFloat32 getVolume() const;
    hkSimdFloat32 getSurfaceArea() const;
    void getLocalInertia(hkTransformf &, hkVector4f &) const;
    const hkVector4f &getCenterOfMass() const;
    hkVector4f getMajorPlane() const;
    void getMajorPlanes(hkVector4f *) const;
    hkVector4f getBestProjectionPlane() const;
    void computeLocalTransform(hkTransformf &) const;
    hkBool rayCast(const hkVector4f &, const hkVector4f &, float &, int *) const;
    int classify(const hkVector4f &, float, float *) const;
    int splitByPlane(const hkVector4f &, hkgpConvexHull **, hkgpConvexHull **, float) const;
    void generateGeometry(int, hkGeometry &, int, bool) const;

    hkgpConvexHullImpl *m_data;   // 0x10
    void *m_userData;   // 0x18
    void *m_userObject;   // hkgpConvexHull::IUserObject *, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void reset();
    void deleteUserObject();
    void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
    void *getNeighbour(void *, int) const;
    hkSimdFloat32 getEdgeLengths() const;
    const hkMatrix3f &getWorldInertia() const;
};   // 0x28
