#pragma once
// The members of BSPathingSolution by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSPathingSolution
{
    unsigned int uiRefCount;   // 0x00
    char pad04[0x7c];
    unsigned int VirtualPathingNodes_iSize;   // 0x80
    char pad84[0x4];
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;   // 0x8c
    void *CurrentPathingNodes_pBuffer;   // 0x90
    unsigned int CurrentPathingNodes_iAllocSize;   // 0x98
    char pad9c[0x4];
    unsigned int CurrentPathingNodes_iSize;   // 0xa0
    char pada4[0x4];
    float fGoalRadius;   // 0xa8
    bool bIncompletePath;   // 0xac
    bool bRequestGoalUnused;   // 0xad
    char padae[0x2];
};
}
