#pragma once
// The members of AddCellGrassTask by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct AddCellGrassTask
{
    char pad00[0x8];
    unsigned __int64 iKey;   // 0x08
    void *pLeft;   // 0x10
    void *pRight;   // 0x18
    void *ppRoot;   // 0x20
    unsigned __int64 uiParentAndBlack;   // 0x28
    int iRefCount;   // 0x30
    int eState;   // 0x34
    bool bPausable;   // 0x38
    char pad39[0x7];
    int eContext;   // 0x40
    char pad44[0x4];
    void *spParent_m_pObject;   // 0x48
    void *pChildren;   // 0x50
    unsigned int uiState;   // 0x58
    char pad5c[0x4];
    void *rCell;   // 0x60
    int x;   // 0x68
    int y;   // 0x6c
    bool bCancel;   // 0x70
    char pad71[0x7];
};
}
