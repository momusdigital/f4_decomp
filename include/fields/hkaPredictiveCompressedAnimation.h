#pragma once
// The members of hkaPredictiveCompressedAnimation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaPredictiveCompressedAnimation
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
    void *m_compressedData_m_data;   // 0x38
    int m_compressedData_m_size;   // 0x40
    int m_compressedData_m_capacityAndFlags;   // 0x44
    void *m_intData_m_data;   // 0x48
    int m_intData_m_size;   // 0x50
    int m_intData_m_capacityAndFlags;   // 0x54
    char pad58[0x28];
    void *m_floatData_m_data;   // 0x80
    int m_floatData_m_size;   // 0x88
    int m_floatData_m_capacityAndFlags;   // 0x8c
    char pad90[0xc];
    int m_numBones;   // 0x9c
    int m_numFloatSlots;   // 0xa0
    int m_numFrames;   // 0xa4
    int m_firstFloatBlockScaleAndOffsetIndex;   // 0xa8
    char padac[0x4];
    void *m_skeleton;   // 0xb0
    int m_maxCompressedBytesPerFrame;   // 0xb8
    char padbc[0x4];
};
}
