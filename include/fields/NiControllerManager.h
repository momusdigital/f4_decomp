#pragma once
// The members of NiControllerManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiControllerManager
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short m_uFlags_Flags;   // 0x10
    char pad12[0x2];
    float m_fFrequency;   // 0x14
    float m_fPhase;   // 0x18
    float m_fLoKeyTime;   // 0x1c
    float m_fHiKeyTime;   // 0x20
    float m_fStartTime;   // 0x24
    float m_fLastTime;   // 0x28
    float m_fWeightedLastTime;   // 0x2c
    float m_fScaledTime;   // 0x30
    char pad34[0x4];
    void *m_pkTarget;   // 0x38
    void *m_spNext_m_pObject;   // 0x40
    char pad48[0x8];
    void *m_kSequenceArray_m_pBase;   // 0x50
    unsigned short m_kSequenceArray_m_usMaxSize;   // 0x58
    unsigned short m_kSequenceArray_m_usSize;   // 0x5a
    unsigned short m_kSequenceArray_m_usESize;   // 0x5c
    unsigned short m_kSequenceArray_m_usGrowBy;   // 0x5e
    void *m_kActiveSequences_m_pBase;   // 0x60
    unsigned int m_kActiveSequences_m_uiAlloced;   // 0x68
    unsigned int m_kActiveSequences_m_uiUsed;   // 0x6c
    char pad70[0xc];
    unsigned int m_kStringMap_uiSize;   // 0x7c
    unsigned int m_kStringMap_uiFree;   // 0x80
    unsigned int m_kStringMap_uiLastFree;   // 0x84
    void *m_kStringMap_pTerminator;   // 0x88
    char pad90[0x8];
    void *m_kStringMap_pTable;   // 0x98
    void *pListener;   // 0xa0
    bool m_bCumulative;   // 0xa8
    char pada9[0x7];
    void *m_kTempBlendSeqs_m_pBase;   // 0xb0
    unsigned int m_kTempBlendSeqs_m_uiAlloced;   // 0xb8
    unsigned int m_kTempBlendSeqs_m_uiUsed;   // 0xbc
    void *m_spObjectPalette_m_pObject;   // 0xc0
};
}
