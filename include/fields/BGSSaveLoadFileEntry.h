#pragma once
// The members of BGSSaveLoadFileEntry by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSaveLoadFileEntry
{
    void *pFileName;   // 0x00
    void *pPlayerName;   // 0x08
    void *pPlayerTitle;   // 0x10
    void *pLocation;   // 0x18
    void *pPlayTime;   // 0x20
    void *pRaceName;   // 0x28
    int iVersion;   // 0x30
    unsigned int uiSaveGameNumber;   // 0x34
    unsigned int iPlayerLevel;   // 0x38
    float fLevelProgress;   // 0x3c
    float fLevelThreshold;   // 0x40
    unsigned int iScreenshotWidth;   // 0x44
    unsigned int iScreenshotHeight;   // 0x48
    unsigned int iScreenshotOffset;   // 0x4c
    unsigned long FileTime_dwLowDateTime;   // 0x50
    unsigned long FileTime_dwHighDateTime;   // 0x54
    unsigned long SaveTime_dwLowDateTime;   // 0x58
    unsigned long SaveTime_dwHighDateTime;   // 0x5c
    int iDeviceID;   // 0x60
    bool bLoaded;   // 0x64
    bool bCorrupt;   // 0x65
    bool NeedsSync;   // 0x66
    char pad67[0x1];
};
}
