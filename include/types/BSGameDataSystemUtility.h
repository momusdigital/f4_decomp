// BSGameDataSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSGameDataSystemUtility
{
public:
    virtual ~BSGameDataSystemUtility();
    virtual void DoMessage(const char *, int, int);
    virtual void FindAndRegisterDLC(bool);
    virtual void EnumerateDLCPackages(bool);
    virtual void UnregisterDLC(unsigned int);
    virtual void DoInitialize();
    virtual void DoDestroy();
    virtual void DoCheckSpace(int);
    virtual void DoDataInit(int);
    static BSGameDataSystemUtility &QInstance();
    void Destroy();
    static unsigned int GetCCFileCount();
    static bool IsCCFile(const char *);
    static const char *GetCCFile(unsigned int);
    static bool IsDLCMasterFile(const char *);
    static bool IsDLCMasterOrCCFile(const char *);
    static const char *GetDLCMasterFile(unsigned int);

    bool bBootCheck;   // 0x8
    bool bIsActive;   // 0x9
    bool bNewGameData;   // 0xa
    int eGameDataStatus_;   // 0xc
    char cGameDataDir[1055];   // 0x10
    unsigned int _TotalModSpaceKB;   // 0x430
    unsigned int uiErrNeedSizeKB;   // 0x434
    const char **pcCacheDrivePartitionPrefixesA;   // 0x438
    unsigned int uiNumCacheDrivePartitions;   // 0x440
    unsigned int uiAppType;   // 0x444
    unsigned int uiAttributes;   // 0x448
    char cModsStagingDirectory[260];   // 0x44c
    char cTempDownloadDirectory[260];   // 0x550
    BSTArray<BSFixedString,BSTArrayHeapAllocator> PatchFiles;   // 0x658
    bool bPatchBoot;   // 0x670
    bool DLCNewlyInstalled;   // 0x671
    unsigned int UnreservedDLCLocationsIndex;   // 0x674
    void *DLCLocations[7];   // BSResource::LooseFileLocation *, 0x678
    BSTArray<BSFixedString,BSTArrayHeapAllocator> DLCArchives;   // 0x6b0
    BSTArray<BSFixedString,BSTArrayHeapAllocator> DLCMasterFilesAndPlugins;   // 0x6c8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Initialize();
    void CheckSpace(int);
    void DataInit(int);
    static bool ShouldRegisterArchive(const char *);
    static const char *GetDLCTitleForDLCMasterFile(const char *);
};   // 0x6e0
