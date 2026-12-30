#pragma once
// The members of hkgpMesh by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkgpMesh
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_vertices_m_allocator_m_firstPool;   // 0x10
    void *m_vertices_m_used;   // 0x18
    int m_vertices_m_numUsed;   // 0x20
    unsigned int m_vertices_m_uid;   // 0x24
    void *m_triangles_m_allocator_m_firstPool;   // 0x28
    void *m_triangles_m_used;   // 0x30
    int m_triangles_m_numUsed;   // 0x38
    unsigned int m_triangles_m_uid;   // 0x3c
    void *m_iconvexoverlap;   // 0x40
    void *m_trianglesTree;   // 0x48
    void *m_randSamples_m_data;   // 0x50
    int m_randSamples_m_size;   // 0x58
    int m_randSamples_m_capacityAndFlags;   // 0x5c
    void *m_planes_m_data;   // 0x60
    int m_planes_m_size;   // 0x68
    int m_planes_m_capacityAndFlags;   // 0x6c
    void *m_planeRoots_m_data;   // 0x70
    int m_planeRoots_m_size;   // 0x78
    int m_planeRoots_m_capacityAndFlags;   // 0x7c
    void *m_convexHull;   // 0x80
    bool m_hasErrors;   // 0x88
    bool m_hasPerVertexNormals;   // 0x89
    char pad8a[0x2];
    float m_epsMinEdgeSqLength;   // 0x8c
    float m_epsMinTwiceTriangleArea;   // 0x90
    char pad94[0x4];
};
}
