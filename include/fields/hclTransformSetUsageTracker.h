#pragma once
// The members of hclTransformSetUsageTracker by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hclTransformSetUsageTracker
{
    void *m_clothData;   // 0x00
    void *m_transformSetTransformUsage_m_data;   // 0x08
    int m_transformSetTransformUsage_m_size;   // 0x10
    int m_transformSetTransformUsage_m_capacityAndFlags;   // 0x14
};
}
