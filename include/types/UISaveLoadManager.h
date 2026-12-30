// UISaveLoadManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSScaleformExternalTexture.h"
#include "BSTSingletonSDM.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BGSSaveLoadFileEntry;

class UISaveLoadManager : public BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~UISaveLoadManager();
    void Shutdown();
    void ResetSaveList();
    void SetCurrentCharacter(unsigned __int64);
    unsigned __int64 GetContinueCharacter() const;
    bool ContinueLastSavedGame();
    void DeleteSave(int);
    bool ParseDateString(BGSSaveLoadFileEntry *, BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    void QueueLoadGame(BGSSaveLoadFileEntry *);

    BSScaleformExternalTexture ScreenshotTexture[1];   // 0x10
    __declspec(align(8)) uint8_t SaveLoadEntryList[0x20];   // Scaleform::GFx::Value, 0x28
    unsigned int uiCurrIndex;   // 0x48
    unsigned __int64 uiLastBatchUpdateTime;   // 0x50
    unsigned char byBatchSize;   // 0x58
    bool bLoadingSaves;   // 0x59
    bool bPlayWithoutSaving;   // 0x5a
    bool bSaveLoadEntryListInitialized;   // 0x5b

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsSaveValid(int);
    int CanSaveOnCurrentDevice();
    void SaveNewGame();
    void OverwriteSave(unsigned int);
    void LoadSavedGame(unsigned int);
};   // 0x60
