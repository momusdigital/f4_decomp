#pragma once
// The members of BSRotAccumTransfInterpolator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSRotAccumTransfInterpolator
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float m_fLastTime;   // 0x10
    char pad14[0x4];
    float m_kTransformValue_m_kTranslate_x;   // 0x18
    float m_kTransformValue_m_kTranslate_y;   // 0x1c
    float m_kTransformValue_m_kTranslate_z;   // 0x20
    float m_kTransformValue_m_kRotate_m_fW;   // 0x24
    float m_kTransformValue_m_kRotate_m_fX;   // 0x28
    float m_kTransformValue_m_kRotate_m_fY;   // 0x2c
    float m_kTransformValue_m_kRotate_m_fZ;   // 0x30
    float m_kTransformValue_m_fScale;   // 0x34
    void *m_spData_m_pObject;   // 0x38
    unsigned short m_usLastTransIdx;   // 0x40
    unsigned short m_usLastRotIdx;   // 0x42
    unsigned short m_usLastScaleIdx;   // 0x44
    bool bPose;   // 0x46
    char pad47[0x1];
    float PrevKeyRot_m_fW;   // 0x48
    float PrevKeyRot_m_fX;   // 0x4c
    float PrevKeyRot_m_fY;   // 0x50
    float PrevKeyRot_m_fZ;   // 0x54
};
}
