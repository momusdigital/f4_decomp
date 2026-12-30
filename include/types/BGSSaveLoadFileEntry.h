// BGSSaveLoadFileEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/_FILETIME.h"

class BGSSaveLoadFile;
class NiTexture;
struct _FILETIME;

class BGSSaveLoadFileEntry
{
public:
    bool SaveGame();
    bool LoadGame();
    const char *GetPlayerName();
    unsigned int GetPlayerLevel();
    void GetPlayerLevelProgress(float &, float &);
    const char *GetLocation();
    const char *GetPlayTime();
    unsigned int GetScreenshotHeight(int);
    unsigned int GetScreenshotHeight();
    bool GetNeedsSync() const;
    void GetScreenshot(int, NiPointer<NiTexture> &, int);
    void GetSaveCreationFileTime(_FILETIME &);
    void CalculateFileTime();
    int QVersion() const;
    unsigned int GetScreenShotsSize();
    bool IsQuicksave();
    bool IsAutosave();
    bool IsModded();
    bool IsCorrupt();
    bool IsLoaded();
    void LoadData(BGSSaveLoadFile *);
    void LoadData();

    char *pFileName;   // 0x0
    char *pPlayerName;   // 0x8
    char *pPlayerTitle;   // 0x10
    char *pLocation;   // 0x18
    char *pPlayTime;   // 0x20
    char *pRaceName;   // 0x28
    int iVersion;   // 0x30
    unsigned int uiSaveGameNumber;   // 0x34
    unsigned int iPlayerLevel;   // 0x38
    float fLevelProgress;   // 0x3c
    float fLevelThreshold;   // 0x40
    unsigned int iScreenshotWidth;   // 0x44
    unsigned int iScreenshotHeight;   // 0x48
    unsigned int iScreenshotOffset;   // 0x4c
    _FILETIME FileTime;   // 0x50
    _FILETIME SaveTime;   // 0x58
    int iDeviceID;   // 0x60
    bool bLoaded;   // 0x64
    bool bCorrupt;   // 0x65
    bool NeedsSync;   // 0x66

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DeleteGame();
    unsigned int GetSaveGameNumber();
    const char *GetPlayerTitle();
    unsigned int GetScreenshotWidth();
    void SetPlayerName(char *);
    void SetLocation(char *);
    void SetPlayTime(char *);
    void SetRaceName(char *);
    void SetSaveTime(unsigned int, unsigned int);
    void SetSaveTime(const _FILETIME &);
    bool IsExitsave();
};   // 0x68
