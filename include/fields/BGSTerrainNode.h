#pragma once
// The members of BGSTerrainNode by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSTerrainNode
{
    void *pManager;   // 0x00
    void *ChunkHandle_pEntry;   // 0x08
    void *BlockHandle_pEntry;   // 0x10
    void *TreeHandle_pEntry;   // 0x18
    void *MapChunkHandle_pEntry;   // 0x20
    void *MapBlockHandle_pEntry;   // 0x28
    void *pChildren;   // 0x30
    void *pParent;   // 0x38
    unsigned int uiNodeState;   // 0x40
    unsigned int uiNodeNumber;   // 0x44
    short sBaseCellX;   // 0x48
    short sBaseCellY;   // 0x4a
    float fFade;   // 0x4c
};
}
