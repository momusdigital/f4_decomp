#pragma once
// The members of TESResponse by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESResponse
{
    void *ResponseText_StringData_pData;   // 0x00
    void *pNext;   // 0x08
    unsigned short Data_uiPercent;   // 0x10
    unsigned char Data_ucResponseID;   // 0x12
    bool Data_bUseEmotion;   // 0x13
    unsigned short FaceArchetype_KeywordIndex;   // 0x14
    char pad16[0x2];
};
}
