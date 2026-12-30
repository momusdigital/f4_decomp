#pragma once
// The members of ActionOutput by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ActionOutput
{
    void *AnimEvent_pData;   // 0x00
    void *TargetAnimEvent_pData;   // 0x08
    int iResult;   // 0x10
    char pad14[0x4];
    void *pSequence;   // 0x18
    void *pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;   // 0x28
    char pad2c[0x4];
};
}
