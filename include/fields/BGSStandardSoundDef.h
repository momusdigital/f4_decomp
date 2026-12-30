#pragma once
// The members of BGSStandardSoundDef by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSStandardSoundDef
{
    char pad00[0x8];
    void *pCategory;   // 0x08
    unsigned int uiAlternateID;   // 0x10
    char pad14[0x4];
    void *FileA_pBuffer;   // 0x18
    unsigned int FileA_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int FileA_iSize;   // 0x28
    char pad2c[0xc];
    char Playback_Data_cFrequencyShift;   // 0x38
    unsigned char Playback_Data_cFrequencyVariance;   // 0x39
    unsigned char Playback_Data_ucPriority;   // 0x3a
    unsigned char Playback_Data_ucdBStaticAttenuationVariance;   // 0x3b
    unsigned short Playback_Data_usmBStaticAttenuation;   // 0x3c
    char pad3e[0x2];
    void *pConditions;   // 0x40
    void *pOutputModel;   // 0x48
    unsigned int uiFlags;   // 0x50
    unsigned int uiLastResolvedTo;   // 0x54
};
}
