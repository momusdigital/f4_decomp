#pragma once
// The members of hkaSplineCompressedAnimation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaSplineCompressedAnimation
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
    int m_numFrames;   // 0x38
    int m_numBlocks;   // 0x3c
    int m_maxFramesPerBlock;   // 0x40
    int m_maskAndQuantizationSize;   // 0x44
    float m_blockDuration;   // 0x48
    float m_blockInverseDuration;   // 0x4c
    float m_frameDuration;   // 0x50
    char pad54[0x4];
    void *m_blockOffsets_m_data;   // 0x58
    int m_blockOffsets_m_size;   // 0x60
    int m_blockOffsets_m_capacityAndFlags;   // 0x64
    void *m_floatBlockOffsets_m_data;   // 0x68
    int m_floatBlockOffsets_m_size;   // 0x70
    int m_floatBlockOffsets_m_capacityAndFlags;   // 0x74
    void *m_transformOffsets_m_data;   // 0x78
    int m_transformOffsets_m_size;   // 0x80
    int m_transformOffsets_m_capacityAndFlags;   // 0x84
    void *m_floatOffsets_m_data;   // 0x88
    int m_floatOffsets_m_size;   // 0x90
    int m_floatOffsets_m_capacityAndFlags;   // 0x94
    void *m_data_m_data;   // 0x98
    int m_data_m_size;   // 0xa0
    int m_data_m_capacityAndFlags;   // 0xa4
    int m_endian;   // 0xa8
    char padac[0x4];
};
}
