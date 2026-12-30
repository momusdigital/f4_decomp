#pragma once
// The members of hkcdPlanarGeometry by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkcdPlanarGeometry
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_debugger_m_pntr;   // 0x10
    void *m_planes_m_pntr;   // 0x18
    void *m_polys_m_pntr;   // 0x20
    void *m_vertices_m_pntr;   // 0x28
};
}
