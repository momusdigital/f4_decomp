#pragma once
// The members of hclCopyVerticesOperator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hclCopyVerticesOperator
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_name_m_stringAndFlag;   // 0x10
    unsigned int m_type_m_storage;   // 0x18
    char pad1c[0x4];
    unsigned int m_inputBufferIdx;   // 0x20
    unsigned int m_outputBufferIdx;   // 0x24
    unsigned int m_numberOfVertices;   // 0x28
    unsigned int m_startVertexIn;   // 0x2c
    unsigned int m_startVertexOut;   // 0x30
    char m_copyNormals_m_bool;   // 0x34
    char pad35[0x3];
};
}
