#pragma once
// The members of hknpDefaultCompressedMeshShapeCinfo by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpDefaultCompressedMeshShapeCinfo
{
    char pad00[0x8];
    float m_convexRadius;   // 0x08
    char m_mergeCoplanarTriangles_m_bool;   // 0x0c
    char pad0d[0x3];
    float m_mergeCoplanarTrianglesTolerance;   // 0x10
    char m_flagInteriorTriangles_m_bool;   // 0x14
    char pad15[0x3];
    float m_triangleDegeneracyTolerance;   // 0x18
    float m_maxConvexShapeError;   // 0x1c
    char m_preserveVertexOrder_m_bool;   // 0x20
    char m_optimizeForSpeed_m_bool;   // 0x21
    char pad22[0x6];
    void *m_triangleIndexToShapeKeyMap;   // 0x28
    void *m_triangleIndexToVertexOrderMap;   // 0x30
    void *m_geometry;   // 0x38
    void *m_convexShapes;   // 0x40
    int m_numConvexShapes;   // 0x48
    char pad4c[0x4];
};
}
