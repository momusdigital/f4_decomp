#pragma once
// The members of BGSRefAlias by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSRefAlias
{
    char pad00[0x8];
    void *AliasName_pData;   // 0x08
    void *pOwningQuest;   // 0x10
    unsigned int uiAliasID;   // 0x18
    unsigned int uiFlags;   // 0x1c
    unsigned short eFillType;   // 0x20
    char pad22[0x6];
    unsigned __int64 FillData_iData1;   // 0x28
    unsigned __int64 FillData_iData2;   // 0x30
    unsigned __int64 FillData_iData3;   // 0x38
    void *pConditions;   // 0x40
};
}
