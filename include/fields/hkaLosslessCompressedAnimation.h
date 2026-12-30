#pragma once
// The members of hkaLosslessCompressedAnimation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaLosslessCompressedAnimation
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
    void *m_dynamicTranslations_m_data;   // 0x38
    int m_dynamicTranslations_m_size;   // 0x40
    int m_dynamicTranslations_m_capacityAndFlags;   // 0x44
    void *m_staticTranslations_m_data;   // 0x48
    int m_staticTranslations_m_size;   // 0x50
    int m_staticTranslations_m_capacityAndFlags;   // 0x54
    void *m_translationTypeAndOffsets_m_data;   // 0x58
    int m_translationTypeAndOffsets_m_size;   // 0x60
    int m_translationTypeAndOffsets_m_capacityAndFlags;   // 0x64
    void *m_dynamicRotations_m_data;   // 0x68
    int m_dynamicRotations_m_size;   // 0x70
    int m_dynamicRotations_m_capacityAndFlags;   // 0x74
    void *m_staticRotations_m_data;   // 0x78
    int m_staticRotations_m_size;   // 0x80
    int m_staticRotations_m_capacityAndFlags;   // 0x84
    void *m_rotationTypeAndOffsets_m_data;   // 0x88
    int m_rotationTypeAndOffsets_m_size;   // 0x90
    int m_rotationTypeAndOffsets_m_capacityAndFlags;   // 0x94
    void *m_dynamicScales_m_data;   // 0x98
    int m_dynamicScales_m_size;   // 0xa0
    int m_dynamicScales_m_capacityAndFlags;   // 0xa4
    void *m_staticScales_m_data;   // 0xa8
    int m_staticScales_m_size;   // 0xb0
    int m_staticScales_m_capacityAndFlags;   // 0xb4
    void *m_scaleTypeAndOffsets_m_data;   // 0xb8
    int m_scaleTypeAndOffsets_m_size;   // 0xc0
    int m_scaleTypeAndOffsets_m_capacityAndFlags;   // 0xc4
    void *m_floats_m_data;   // 0xc8
    int m_floats_m_size;   // 0xd0
    int m_floats_m_capacityAndFlags;   // 0xd4
    int m_numFrames;   // 0xd8
    char paddc[0x4];
};
}
