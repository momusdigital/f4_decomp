#pragma once
// The members of BSClothExtraData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSClothExtraData
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_kName_pData;   // 0x10
    void *ClothDataA_pBuffer;   // 0x18
    unsigned int ClothDataA_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int ClothDataA_iSize;   // 0x28
    char pad2c[0x10];
    unsigned int SkeletonSet_uiSize;   // 0x3c
    unsigned int SkeletonSet_uiFree;   // 0x40
    unsigned int SkeletonSet_uiLastFree;   // 0x44
    void *SkeletonSet_pTerminator;   // 0x48
    char pad50[0x8];
    void *SkeletonSet_pTable;   // 0x58
    void *ClothInstanceA_pBuffer;   // 0x60
    unsigned int ClothInstanceA_iAllocSize;   // 0x68
    char pad6c[0x4];
    unsigned int ClothInstanceA_iSize;   // 0x70
    char pad74[0x4];
    void *spClothWorld_m_pntr;   // 0x78
};
}
