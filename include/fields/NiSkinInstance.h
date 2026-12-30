#pragma once
// The members of NiSkinInstance by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiSkinInstance
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_spSkinData_m_pObject;   // 0x10
    void *m_spSkinPartition_m_pObject;   // 0x18
    void *m_pkRootParent;   // 0x20
    void *m_ppkBones;   // 0x28
    void *m_ppkBoneWorldTransforms;   // 0x30
    unsigned int m_uiFrameID;   // 0x38
    unsigned int m_uiNumMatrices;   // 0x3c
    unsigned int m_uiNumRegisters;   // 0x40
    unsigned int m_uiAllocatedSize;   // 0x44
    void *m_pvBoneMatrices;   // 0x48
    void *m_pvPrevBoneMatrices;   // 0x50
    void *m_pvSkinToWorldWorldToSkinMatrix;   // 0x58
    char pad60[0xc];
    unsigned int visdata_SegmentDeltas_uiSize;   // 0x6c
    unsigned int visdata_SegmentDeltas_uiFree;   // 0x70
    unsigned int visdata_SegmentDeltas_uiLastFree;   // 0x74
    void *visdata_SegmentDeltas_pTerminator;   // 0x78
    char pad80[0x8];
    void *visdata_SegmentDeltas_pTable;   // 0x88
    void *visdata_BaseBoneName_pData;   // 0x90
};
}
