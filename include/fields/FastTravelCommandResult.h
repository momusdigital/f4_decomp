#pragma once
// The members of FastTravelCommandResult by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct FastTravelCommandResult
{
    char pad00[0x8];
    unsigned int uiCommandId;   // 0x08
    bool bSucceeded;   // 0x0c
    bool bShouldReply;   // 0x0d
    char pad0e[0x2];
    bool bFastTravelAllowed;   // 0x10
    char pad11[0x7];
    void *FailureMessage_pString;   // 0x18
    unsigned short FailureMessage_sLen;   // 0x20
    unsigned short FailureMessage_sMaxLen;   // 0x22
    char pad24[0x4];
};
}
