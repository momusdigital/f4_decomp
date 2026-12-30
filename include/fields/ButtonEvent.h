#pragma once
// The members of ButtonEvent by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ButtonEvent
{
    char pad00[0x8];
    int eDevice;   // 0x08
    int _DeviceID;   // 0x0c
    int eEventType;   // 0x10
    char pad14[0x4];
    void *pNext;   // 0x18
    unsigned int uiTimeCode;   // 0x20
    int eHandled;   // 0x24
    void *strUserEvent_pData;   // 0x28
    int iIDCode;   // 0x30
    bool bDisabled;   // 0x34
    char pad35[0x3];
    float fValue;   // 0x38
    float fHeldDownSecs;   // 0x3c
};
}
