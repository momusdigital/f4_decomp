#pragma once
// The members of BSPackedCombinedSharedGeomDataExtra by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSPackedCombinedSharedGeomDataExtra
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_kName_pData;   // 0x10
    char pad18[0xc];
    unsigned int DataMap_uiSize;   // 0x24
    unsigned int DataMap_uiFree;   // 0x28
    unsigned int DataMap_uiLastFree;   // 0x2c
    void *DataMap_pTerminator;   // 0x30
    char pad38[0x8];
    void *DataMap_pTable;   // 0x40
    char pad48[0xc];
    unsigned int SrcDataMap_uiSize;   // 0x54
    unsigned int SrcDataMap_uiFree;   // 0x58
    unsigned int SrcDataMap_uiLastFree;   // 0x5c
    void *SrcDataMap_pTerminator;   // 0x60
    char pad68[0x8];
    void *SrcDataMap_pTable;   // 0x70
    void *ShapeDataA_pBuffer;   // 0x78
    unsigned int ShapeDataA_iAllocSize;   // 0x80
    char pad84[0x4];
    unsigned int ShapeDataA_iSize;   // 0x88
    char pad8c[0x4];
    unsigned __int64 uiVertexDesc;   // 0x90
    unsigned int uiTotalVerts;   // 0x98
    unsigned int uiTotalPrims;   // 0x9c
    char pada0[0x8];
    bool bOwnShapeData;   // 0xa8
    char pada9[0x7];
    void *pGeomDataIDA;   // 0xb0
};
}
