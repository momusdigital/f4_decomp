#pragma once
// The members of ExtraMissingRefIDs by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ExtraMissingRefIDs
{
    char pad00[0x8];
    void *pNext;   // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char cEtype;   // 0x12
    char pad13[0x15];
    unsigned int ActivateParentA_iSize;   // 0x28
    char pad2c[0x4];
    unsigned int uiEnableParentID;   // 0x30
    unsigned int uiAttachRefID;   // 0x34
};
}
