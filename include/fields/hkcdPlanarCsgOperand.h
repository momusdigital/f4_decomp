#pragma once
// The members of hkcdPlanarCsgOperand by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkcdPlanarCsgOperand
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_geometry_m_pntr;   // 0x10
    void *m_danglingGeometry_m_pntr;   // 0x18
    void *m_solid_m_pntr;   // 0x20
    void *m_geomSources_m_data;   // 0x28
    int m_geomSources_m_size;   // 0x30
    int m_geomSources_m_capacityAndFlags;   // 0x34
    void *m_regions_m_pntr;   // 0x38
};
}
