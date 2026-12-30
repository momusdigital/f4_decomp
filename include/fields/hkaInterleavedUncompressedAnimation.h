#pragma once
// The members of hkaInterleavedUncompressedAnimation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaInterleavedUncompressedAnimation
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    int m_type_m_storage;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    void *m_extractedMotion_m_pntr;   // 0x20
    void *m_annotationTracks_m_data;   // 0x28
    int m_annotationTracks_m_size;   // 0x30
    int m_annotationTracks_m_capacityAndFlags;   // 0x34
    void *m_transforms_m_data;   // 0x38
    int m_transforms_m_size;   // 0x40
    int m_transforms_m_capacityAndFlags;   // 0x44
    void *m_floats_m_data;   // 0x48
    int m_floats_m_size;   // 0x50
    int m_floats_m_capacityAndFlags;   // 0x54
};
}
