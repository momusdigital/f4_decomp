#pragma once
// The members of BGSSceneFillerSingleton by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSceneFillerSingleton
{
    char pad00[0x8];
    void *SceneFillers_pBuffer;   // 0x08
    unsigned int SceneFillers_iAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int SceneFillers_iSize;   // 0x18
    char pad1c[0x4];
};
}
