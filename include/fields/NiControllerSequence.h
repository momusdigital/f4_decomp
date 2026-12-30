#pragma once
// The members of NiControllerSequence by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiControllerSequence
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_kName_pData;   // 0x10
    unsigned int m_uiArraySize;   // 0x18
    unsigned int m_uiArrayGrowBy;   // 0x1c
    void *m_pkInterpArray;   // 0x20
    void *m_pkIDTagArray;   // 0x28
    float m_fSeqWeight;   // 0x30
    char pad34[0x4];
    void *m_spTextKeys_m_pObject;   // 0x38
    int m_eCycleType;   // 0x40
    float m_fFrequency;   // 0x44
    float m_fBeginKeyTime;   // 0x48
    float m_fEndKeyTime;   // 0x4c
    float m_fLastTime;   // 0x50
    float m_fWeightedLastTime;   // 0x54
    float m_fLastScaledTime;   // 0x58
    char pad5c[0x4];
    void *m_pkOwner;   // 0x60
    int m_eState;   // 0x68
    float m_fOffset;   // 0x6c
    float m_fStartTime;   // 0x70
    float m_fEndTime;   // 0x74
    float m_fDestFrame;   // 0x78
    char pad7c[0x4];
    void *m_pkPartnerSequence;   // 0x80
    void *m_kAccumRootName_pData;   // 0x88
    void *m_pkAccumRoot;   // 0x90
    void *m_spDeprecatedStringPalette_m_pObject;   // 0x98
    short ssCurAnimNIdx;   // 0xa0
    char pada2[0x6];
    void *spAnimNotesA;   // 0xa8
    unsigned short usNumNotes;   // 0xb0
    bool bRemovableObjects;   // 0xb2
    char padb3[0x5];
};
}
