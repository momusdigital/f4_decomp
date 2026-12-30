#pragma once
// The members of TESIdleForm by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESIdleForm
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    void *Conditions_pHead;   // 0x20
    unsigned char data_cLoopMin;   // 0x28
    unsigned char data_cLoopMax;   // 0x29
    unsigned char data_cFlags;   // 0x2a
    char pad2b[0x1];
    unsigned short data_sReplayDelay;   // 0x2c
    char pad2e[0x2];
    void *pChildIdles;   // 0x30
    void *pParentIdle;   // 0x38
    void *pPrevIdle;   // 0x40
    void *BehaviorGraphName_pData;   // 0x48
    void *AnimEventName_pData;   // 0x50
    void *AnimFileName_pData;   // 0x58
    void *cFormEditorID_pString;   // 0x60
    unsigned short cFormEditorID_sLen;   // 0x68
    unsigned short cFormEditorID_sMaxLen;   // 0x6a
    char pad6c[0x4];
};
}
