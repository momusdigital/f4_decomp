#pragma once
// The members of BSVMLoadTask by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSVMLoadTask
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
    void *pBuffer;   // 0x40
    void *pDestFile;   // 0x48
    unsigned __int64 uiBufferSize;   // 0x50
    unsigned __int64 kObjHandle;   // 0x58
};
}
