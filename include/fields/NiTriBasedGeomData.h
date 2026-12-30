#pragma once
// The members of NiTriBasedGeomData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiTriBasedGeomData
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short m_usVertices;   // 0x10
    unsigned short m_usID;   // 0x12
    unsigned short m_usDirtyFlags;   // 0x14
    unsigned short m_usDataFlags;   // 0x16
    char pad18[0x8];
    float m_kBound_m_kCenter_x;   // 0x20
    float m_kBound_m_kCenter_y;   // 0x24
    float m_kBound_m_kCenter_z;   // 0x28
    int m_kBound_m_iRadiusAsInt;   // 0x2c
    void *VertexA_Ptr;   // 0x30
    void *NormalA_Ptr;   // 0x38
    void *ColorA_Ptr;   // 0x40
    void *TextureA_Ptr;   // 0x48
    unsigned int VBLock_uiWriterThread;   // 0x50
    unsigned int VBLock_uiLock;   // 0x54
    unsigned int m_uiMaterialCRC;   // 0x58
    char pad5c[0x4];
    void *m_spAdditionalGeomData_m_pObject;   // 0x60
    unsigned char m_ucKeepFlags;   // 0x68
    unsigned char m_ucCompressFlags;   // 0x69
    bool m_bSaveVertexData;   // 0x6a
    bool m_bIgnoreKeepFlags;   // 0x6b
    char pad6c[0x4];
    unsigned short m_usTriangles;   // 0x70
    char pad72[0xe];
};
}
