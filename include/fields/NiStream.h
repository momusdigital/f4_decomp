#pragma once
// The members of NiStream by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiStream
{
    char pad00[0x8];
    unsigned int m_BSStreamHeader_uiVersion;   // 0x08
    char pad0c[0x1ec];
    unsigned int m_kGroups_iSize;   // 0x1f8
    char pad1fc[0x4];
    unsigned int m_uiNifFileVersion;   // 0x200
    unsigned int m_uiNifFileUserDefinedVersion;   // 0x204
    char pad208[0x104];
    bool m_bSaveLittleEndian;   // 0x30c
    bool m_bSourceIsLittleEndian;   // 0x30d
    char pad30e[0x2];
    void *m_pkSearchPath;   // 0x310
    char pad318[0x8];
    void *m_kObjects_m_pBase;   // 0x320
    unsigned int m_kObjects_m_uiMaxSize;   // 0x328
    unsigned int m_kObjects_m_uiSize;   // 0x32c
    unsigned int m_kObjects_m_uiESize;   // 0x330
    unsigned int m_kObjects_m_uiGrowBy;   // 0x334
    char pad338[0x8];
    void *m_kObjectSizes_m_pBase;   // 0x340
    unsigned int m_kObjectSizes_m_uiMaxSize;   // 0x348
    unsigned int m_kObjectSizes_m_uiSize;   // 0x34c
    unsigned int m_kObjectSizes_m_uiESize;   // 0x350
    unsigned int m_kObjectSizes_m_uiGrowBy;   // 0x354
    char pad358[0x8];
    void *m_kTopObjects_m_pBase;   // 0x360
    unsigned int m_kTopObjects_m_uiMaxSize;   // 0x368
    unsigned int m_kTopObjects_m_uiSize;   // 0x36c
    unsigned int m_kTopObjects_m_uiESize;   // 0x370
    unsigned int m_kTopObjects_m_uiGrowBy;   // 0x374
    char pad378[0x8];
    void *m_kFixedStrings_m_pBase;   // 0x380
    unsigned int m_kFixedStrings_m_uiMaxSize;   // 0x388
    unsigned int m_kFixedStrings_m_uiSize;   // 0x38c
    unsigned int m_kFixedStrings_m_uiESize;   // 0x390
    unsigned int m_kFixedStrings_m_uiGrowBy;   // 0x394
    void *m_pkIstr;   // 0x398
    void *m_pkOstr;   // 0x3a0
    unsigned int m_uiLinkIndex;   // 0x3a8
    unsigned int m_uiLinkBlockIndex;   // 0x3ac
    char pad3b0[0x8];
    unsigned int m_kRegisterMap_m_uiHashSize;   // 0x3b8
    char pad3bc[0x4];
    void *m_kRegisterMap_m_ppkHashTable;   // 0x3c0
    unsigned int m_kRegisterMap_m_kAllocator_m_uiCount;   // 0x3c8
    char pad3cc[0x4];
    unsigned short m_usNiAVObjectFlags;   // 0x3d0
    unsigned short m_usNiTimeControllerFlags;   // 0x3d2
    unsigned short m_usNiPropertyFlags;   // 0x3d4
    unsigned short StreamFlags;   // 0x3d6
    unsigned int m_uiLoad;   // 0x3d8
    unsigned int m_uiLink;   // 0x3dc
    unsigned int m_uiPostLink;   // 0x3e0
    char pad3e4[0x104];
    unsigned int m_uiLastError;   // 0x4e8
    char pad4ec[0x20c];
};
}
