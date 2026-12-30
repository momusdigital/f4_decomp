#pragma once
// The members of BSScaleformManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSScaleformManager
{
    char pad00[0x10];
    void *pLoader;   // 0x10
    void *pRenderer;   // 0x18
    void *spTextManager_pObject;   // 0x20
    void *spImageLoader_pObject;   // 0x28
    void *ValidNameChars_pString;   // 0x30
    unsigned short ValidNameChars_sLen;   // 0x38
    unsigned short ValidNameChars_sMaxLen;   // 0x3a
    char pad3c[0x4];
};
}
