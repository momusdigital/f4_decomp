#pragma once
// The members of NiBlendAccumTransformInterpolator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiBlendAccumTransformInterpolator
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float m_fLastTime;   // 0x10
    char pad14[0x4];
    unsigned char m_uFlags_Flags;   // 0x18
    unsigned char m_ucArraySize;   // 0x19
    unsigned char m_ucInterpCount;   // 0x1a
    unsigned char m_ucSingleIdx;   // 0x1b
    char m_cHighPriority;   // 0x1c
    char m_cNextHighPriority;   // 0x1d
    char pad1e[0x2];
    void *m_pkInterpArray;   // 0x20
    void *m_pkSingleInterpolator;   // 0x28
    float m_fWeightThreshold;   // 0x30
    float m_fSingleTime;   // 0x34
    float m_fHighSumOfWeights;   // 0x38
    float m_fNextHighSumOfWeights;   // 0x3c
    float m_fHighEaseSpinner;   // 0x40
    char pad44[0x4];
    float m_kAccumulatedTransformValue_m_kTranslate_x;   // 0x48
    float m_kAccumulatedTransformValue_m_kTranslate_y;   // 0x4c
    float m_kAccumulatedTransformValue_m_kTranslate_z;   // 0x50
    float m_kAccumulatedTransformValue_m_kRotate_m_fW;   // 0x54
    float m_kAccumulatedTransformValue_m_kRotate_m_fX;   // 0x58
    float m_kAccumulatedTransformValue_m_kRotate_m_fY;   // 0x5c
    float m_kAccumulatedTransformValue_m_kRotate_m_fZ;   // 0x60
    float m_kAccumulatedTransformValue_m_fScale;   // 0x64
    void *m_pkAccumArray;   // 0x68
    bool m_bReset;   // 0x70
    char pad71[0x7];
};
}
