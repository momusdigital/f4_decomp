// hknpCompressedMeshShapeCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkVector4f;
struct hknpShapeInstance;

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int getNumVertices() const;
    virtual int getNumTriangles() const;
    virtual void getVertex(int, hkVector4f &) const;
    virtual void getIndices(int, int *) const;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual int getNumConvexShapes() const;
    virtual const hknpShapeInstance &getConvexShape(int) const;
    virtual unsigned short getConvexShapeTag(int) const;

    float m_convexRadius;   // 0x8
    hkBool m_mergeCoplanarTriangles;   // 0xc
    float m_mergeCoplanarTrianglesTolerance;   // 0x10
    hkBool m_flagInteriorTriangles;   // 0x14
    float m_triangleDegeneracyTolerance;   // 0x18
    float m_maxConvexShapeError;   // 0x1c
    hkBool m_preserveVertexOrder;   // 0x20
    hkBool m_optimizeForSpeed;   // 0x21
    void *m_triangleIndexToShapeKeyMap;   // hkArray<unsigned int,hkContainerHeapAllocator> *, 0x28
    void *m_triangleIndexToVertexOrderMap;   // hkArray<unsigned char,hkContainerHeapAllocator> *, 0x30
};   // 0x38
