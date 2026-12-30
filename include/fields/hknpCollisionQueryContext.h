#pragma once
// The members of hknpCollisionQueryContext by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpCollisionQueryContext
{
    void *m_dispatcher;   // 0x00
    void *m_shapeTagCodec;   // 0x08
    void *m_queryTriangle;   // 0x10
    void *m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
    char pad24[0x4];
};
}
