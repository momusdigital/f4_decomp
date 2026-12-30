#pragma once
// The members of ExtraEditorRef3DData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ExtraEditorRef3DData
{
    char pad00[0x8];
    void *pNext;   // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char cEtype;   // 0x12
    char pad13[0x5];
    void *m_spData3D_m_pObject;   // 0x18
    void *m_spDataBound_m_pObject;   // 0x20
};
}
