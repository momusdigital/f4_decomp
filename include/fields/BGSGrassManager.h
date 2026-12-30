#pragma once
// The members of BGSGrassManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSGrassManager
{
    char pad00[0x1];
    bool bSavingData;   // 0x01
    char pad02[0x12];
    unsigned int GrassTypeMap_uiSize;   // 0x14
    unsigned int GrassTypeMap_uiFree;   // 0x18
    unsigned int GrassTypeMap_uiLastFree;   // 0x1c
    void *GrassTypeMap_pTerminator;   // 0x20
    char pad28[0x8];
    void *GrassTypeMap_pTable;   // 0x30
    unsigned int GrassTypeMapLock_uiLock;   // 0x38
    unsigned int AttachQueueLock_uiLock;   // 0x3c
    void *AttachQueue_pBuffer;   // 0x40
    unsigned int AttachQueue_iAllocSize;   // 0x48
    char pad4c[0x4];
    unsigned int AttachQueue_iSize;   // 0x50
    char pad54[0x4];
    float fGrassRadius;   // 0x58
    char pad5c[0x4];
    void *spGrassNode_m_pObject;   // 0x60
    int iGrassEvalRadius;   // 0x68
    int iGrassEvalSquared;   // 0x6c
    unsigned int uiEvalChunkRadius;   // 0x70
    char pad74[0x4];
    void *pInstanceData;   // 0x78
    bool bEnabled;   // 0x80
    char pad81[0x7];
};
}
