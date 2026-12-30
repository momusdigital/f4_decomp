// BSSaveDataSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSaveDataSystemUtilityFile;

class BSSaveDataSystemUtility
{
public:
    // src: PC_PDB_2019
    enum SAVE_DATA_EVENT
    {
        SAVE_DATA_EVENT_UNSPECIFIED_FAILURE,
        SAVE_DATA_EVENT_INSUFFICIENT_SPACE_FAILURE,
        SAVE_DATA_EVENT_POST_OP,
    };

    // src: PC_PDB_2019
    enum RESULT
    {
        RESULT_SUCCESS,
        RESULT_CANCEL,
        RESULT_FAILED,
    };

    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual BSSaveDataSystemUtilityFile *CreateUtilFile(const char *, int);
    virtual unsigned int GetSaveDataEntries(const char *, void *, unsigned int);
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName(char *);
    virtual void SaveData(BSSaveDataSystemUtilityFile *);
    virtual void LoadData(BSSaveDataSystemUtilityFile *);
    virtual void DeleteData(const char *);
    virtual void AutoSaveData(BSSaveDataSystemUtilityFile *);
    virtual void AutoLoadData(BSSaveDataSystemUtilityFile *);
    virtual void QuickSaveData(BSSaveDataSystemUtilityFile *);
    virtual void QuickLoadData(BSSaveDataSystemUtilityFile *);
    virtual void SaveUserData(BSSaveDataSystemUtilityFile *);
    virtual void LoadUserData(BSSaveDataSystemUtilityFile *);
    virtual void CallPlatformSpecificUI();
    virtual void WarnMinimumDiskSpaceNotMet();
    virtual bool DoGetCanSave() const;
    virtual bool DoValidateUser();
    virtual bool DoValidateUserAsync(void *);
    virtual unsigned __int64 DoGetFreeSpaceSize() const;
    static BSSaveDataSystemUtility &QInstance();
    bool ValidateUser();
    bool ValidateUserAsync(void *);

    void *pSaveDataEventCallback;   // function *, 0x8
    bool bIsActive;   // 0x10
    unsigned __int64 FilterID;   // 0x18
    BSSaveDataSystemUtilityFile *pSaveDataFile;   // 0x20
    __declspec(align(8)) uint8_t MostRecentEntry[0x228];   // BSSaveDataSystemUtility::SaveDataEntry, 0x28
    int eCurrentOperation;   // 0x250
    int eSaveResult;   // 0x254
    int eLoadResult;   // 0x258
    int eDeleteResult;   // 0x25c
    int eResultFailedReason;   // 0x260
    unsigned int uiInsufficientSpaceFileSize;   // 0x264
    void *pDeleteCompleteCallback;   // function *, 0x268
    void *pfnTranslateFileIDToPlayerIDFunc;   // function *, 0x270
    void *pfnTranslatePlayerIDToPlayerNameSuffixFunc;   // function *, 0x278

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetCanSave() const;
    bool QActive() const;
    unsigned __int64 GetFreeSpaceSize() const;
};   // 0x280
