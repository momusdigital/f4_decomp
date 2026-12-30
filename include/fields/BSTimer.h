#pragma once
// The members of BSTimer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSTimer
{
    __int64 iHighPrecisionInitTime;   // 0x00
    float fClamp;   // 0x08
    float fClampRemainder;   // 0x0c
    float fDelta;   // 0x10
    float fRealTimeDelta;   // 0x14
    unsigned __int64 uiLastTime;   // 0x18
    unsigned __int64 uiFirstTime;   // 0x20
    unsigned __int64 uiDisabledLastTime;   // 0x28
    unsigned __int64 uiDisabledFirstTime;   // 0x30
    unsigned int uiDisableCounter;   // 0x38
    bool bUseGlobalTimeMultiplierTarget;   // 0x3c
    char pad3d[0x3];
};
}
