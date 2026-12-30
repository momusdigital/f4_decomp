// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <io.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <Windows.h>
#include <stdarg.h>
#include "havok_base.h"
#include "NiObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/Bucket.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/Counts.h"
#include "shared/EntryManager.h"
#include "shared/FixedStr.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/Part.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "NiPointer.h"
#include "shared/NoOpFunctor.h"
#include "Setting.h"
#include "BSTEventSink.h"
#include "shared/RefPtr.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "fields/BGSSaveLoadManager.h"
#include "fields/TESObjectREFR.h"
#include "types/ScrapHeap.h"
#include "types/bhkCharProxyController.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/bhkNPCollisionObject.h"
#include "types/bhkNPCollisionObjectUnlinked.h"
#include "types/bhkCharacterController.h"
#include "types/hknpCharacterProxyListener.h"
#include "types/BSSaveDataSystemUtility.h"
#include "types/BGSSaveLoadFile.h"
#include "types/BGSLocation.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "types/MovementAvoidBoxResultSignal.h"
#include "types/VATS.h"

// @f4 0x140cec3b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadManager_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadManager_lambda_3917b636_operator_call

// @f4 0x140cec400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_4b841932_operator_call

// @f4 0x140cec450  game/savegame/BGSSaveLoadManager.cpp:210
void BGSSaveLoadThread_ExecuteTask(char*);
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadThread_ThreadProc(char* self, char* arg1)
{
    uint8_t value1 = *((self + 0x50));
    if (value1 != 0) {
        char* m2;
        m2 = self;
        uint32_t m3;
        m3 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg1));
        for (;;) {
            char* value4 = *reinterpret_cast<char**>((self + 0x58));
            uint32_t value5 = m3 | 0xffffffff;
            reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value4, value5, 0);
            BGSSaveLoadThread_ExecuteTask(self);
            uint8_t value8 = *((self + 0x50));
            if (value8 == 0) {
                break;
            }
            continue;
        }
    }
    return 0;
}

// @f4 0x140cec490  game/savegame/BGSSaveLoadManager.cpp:811
namespace ns_BGSSaveLoadThread_RequestTask {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Waiter
{
    virtual void Unknown00();
    virtual bool Poll(void* arg);       // 0x08
};

struct BGSSaveLoadThread
{
    char pad00[0x58];
    void* event;                        // 0x58
    char pad60[0x20];
    Waiter waiter;            // 0x80

    void BGSSaveLoadThread_RequestTask(void* arg);
};

void BGSSaveLoadThread::BGSSaveLoadThread_RequestTask(void* aRequest)
{
    while (!waiter.Poll(aRequest))
    {
    }
    SetEvent(event);
}
}   // namespace ns_BGSSaveLoadThread_RequestTask

// @f4 0x140ceca80  game/savegame/BGSSaveLoadManager.cpp:884
namespace ns_BGSSaveLoadManager_Destroy {
struct BGSSaveLoadManager{virtual ~BGSSaveLoadManager();};extern BGSSaveLoadManager* pSaveLoadManager;void BGSSaveLoadManager_Destroy(){delete pSaveLoadManager;pSaveLoadManager=0;}
}   // namespace ns_BGSSaveLoadManager_Destroy

// @f4 0x140cecab0  game/savegame/BGSSaveLoadManager.cpp:956
namespace ns_BGSSaveLoadManager_GetSaveDirectoryPath {
class BGSSaveLoadManager;
extern char BSUtilities_pPersonalPath[];
extern char* sLocalSavePath_uValue_str;
extern void* imp_CreateDirectoryA;
extern void* imp_strcat_s;
extern void* imp_strcpy_s;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadManager_GetSaveDirectoryPath(BGSSaveLoadManager* self, void* apDirectoryPath)
{
    reinterpret_cast<void (*)(void*, uint32_t, char*)>(imp_strcpy_s)(apDirectoryPath, 0x104, BSUtilities_pPersonalPath);
    char* value2 = sLocalSavePath_uValue_str;
    reinterpret_cast<void (*)(void*, uint32_t, char*)>(imp_strcat_s)(apDirectoryPath, 0x104, value2);
    reinterpret_cast<void (*)(void*, uint32_t)>(imp_CreateDirectoryA)(apDirectoryPath, 0);
}
}   // namespace ns_BGSSaveLoadManager_GetSaveDirectoryPath

// @f4 0x140cecb00  game/savegame/BGSSaveLoadManager.cpp:944
void BGSSaveLoadManager_GetFullFileName(void* object, const char* source, char* buffer)
{
    strcpy_s(buffer, 0x104, source);
    size_t length = strlen(buffer);
    if (length < 4 || _stricmp(buffer + length - 4, ".fos") != 0)
        strcat_s(buffer, 0x104, ".fos");
}

// @f4 0x140cecb70  game/savegame/BGSSaveLoadManager.cpp:977
namespace ns_BGSSaveLoadManager_GetFullPath {
extern "C" {
__declspec(dllimport) errno_t strcpy_s(char* dst, size_t count, const char* src);
__declspec(dllimport) errno_t strcat_s(char* dst, size_t count, const char* src);
__declspec(dllimport) int _stricmp(const char* lhs, const char* rhs);
__declspec(dllimport) int CreateDirectoryA(const char* path, void* security);
}

extern char BSUtilities_pPersonalPath[];
extern char* sLocalSavePath_uValue_str;

class BGSSaveLoadManager {
public:
    void GetFullPath(char const* apFileName, char* apFullPath, bool abWrite);
};

// Builds the complete save-file path from a file name and the saves directory.
// src: PC_PDB_2019 0x140cecb70
void BGSSaveLoadManager::GetFullPath(char const* apFileName, char* apFullPath, bool abWrite)
{
    char pfileName[260];
    char psavesDirectory[260];

    strcpy_s(pfileName, sizeof(pfileName), apFileName);
    size_t nameLength = strlen(pfileName);
    if (nameLength < 4 || _stricmp(pfileName + nameLength - 4, ".fos") != 0)
        strcat_s(pfileName, sizeof(pfileName), ".fos");

    strcpy_s(psavesDirectory, sizeof(psavesDirectory), BSUtilities_pPersonalPath);
    strcat_s(psavesDirectory, sizeof(psavesDirectory), sLocalSavePath_uValue_str);
    CreateDirectoryA(psavesDirectory, nullptr);

    strcpy_s(apFullPath, sizeof(psavesDirectory), psavesDirectory);
    strcat_s(apFullPath, sizeof(psavesDirectory), pfileName);
    if (abWrite)
        strcat_s(apFullPath, sizeof(psavesDirectory), ".tmp");
}
}   // namespace ns_BGSSaveLoadManager_GetFullPath

// @f4 0x140cecc80  game/savegame/BGSSaveLoadManager.cpp:1003
namespace ns_BGSSaveLoadManager_OpenSaveFile {
extern "C" __declspec(dllimport) int _access(const char*,int);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char*);
struct BGSSaveLoadFile{void BGSSaveLoadFile_SetSaveFileName(const char*);void BGSSaveLoadFile_Open();};
BGSSaveLoadFile* BGSSaveLoadFile_CreateFileA(const char*,bool,unsigned);
struct BGSSaveLoadManager{void BGSSaveLoadManager_GetFullPath(const char*,char*,bool);BGSSaveLoadFile* BGSSaveLoadManager_OpenSaveFile(const char*,bool,int,int);};
BGSSaveLoadFile* BGSSaveLoadManager::BGSSaveLoadManager_OpenSaveFile(const char* apFileName,bool abWrite,int aeBufferType,int aiDeviceID){char pfullFileName[260];BGSSaveLoadManager_GetFullPath(apFileName,pfullFileName,abWrite);unsigned bufferSize;if(aeBufferType==0)bufferSize=0x10000;else if(aeBufferType==1)bufferSize=0x200000;else bufferSize=0x10000;if(abWrite){if(_access(pfullFileName,0)!=-1)DeleteFileA(pfullFileName);}BGSSaveLoadFile* file=BGSSaveLoadFile_CreateFileA(pfullFileName,abWrite,bufferSize);if(file){file->BGSSaveLoadFile_SetSaveFileName(apFileName);file->BGSSaveLoadFile_Open();}return file;}
}   // namespace ns_BGSSaveLoadManager_OpenSaveFile

// @f4 0x140cecd40  game/savegame/BGSSaveLoadManager.cpp:1057
#pragma push_macro("FILE_ATTRIBUTE_READONLY")
#pragma push_macro("MAX_PATH")
namespace ns_BGSSaveLoadManager_CloseSaveFile {
// Save-file backup rotation: before a save is written, the existing file and its
// older ".bak", ".bak.bak", ... copies are shifted one step down the chain.

#define MAX_PATH 260
#define FILE_ATTRIBUTE_READONLY 0x00000001

extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesA(const char* fileName);
extern "C" __declspec(dllimport) int __stdcall SetFileAttributesA(const char* fileName, unsigned long attributes);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* fileName);

struct MemoryManager;
struct SaveLoadManager;

extern MemoryManager MemoryManager_Instance_cbuffer;  // the game heap
extern int MemoryManager_Instance_uiinitFence;            // heap init state (2 = ready)
extern int iSaveGameBackupCount_uValue_str;            // number of backup copies to keep

void BGSSaveLoadFile_dtor(char* fileName);
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
void MemoryManager_Deallocate(MemoryManager* heap, void* block, bool aligned);
void BGSSaveLoadManager_GetFullPath(SaveLoadManager* manager, const char* fileName, char* fullPath, bool forSave);

void BGSSaveLoadManager_CloseSaveFile(SaveLoadManager* manager, char* apFile, bool abWrite)
{
    char pfileName[MAX_PATH];
    strcpy_s(pfileName, MAX_PATH, apFile);

    if (apFile) {
        BGSSaveLoadFile_dtor(apFile);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apFile, false);
    }

    if (abWrite) {
        char pfullFileName[MAX_PATH];
        BGSSaveLoadManager_GetFullPath(manager, pfileName, pfullFileName, abWrite);

        // the path without its 4-character extension
        char ptempFullFileName[MAX_PATH];
        strcpy_s(ptempFullFileName, MAX_PATH, pfullFileName);
        ptempFullFileName[strlen(ptempFullFileName) - 4] = '\0';

        for (int level = iSaveGameBackupCount_uValue_str - 1; level >= 0; --level) {
            char pbackupFile[MAX_PATH];
            strcpy_s(pbackupFile, MAX_PATH, ptempFullFileName);
            for (int i = 0; i < level; ++i) {
                strcat_s(pbackupFile, MAX_PATH, ".bak");
            }

            char pbackupFile2[MAX_PATH];
            strcpy_s(pbackupFile2, MAX_PATH, pbackupFile);
            strcat_s(pbackupFile2, MAX_PATH, ".bak");

            if (_access(pbackupFile, 0) != -1) {
                if (_access(pbackupFile2, 0) != -1) {
                    SetFileAttributesA(pbackupFile2, GetFileAttributesA(pbackupFile2) & ~FILE_ATTRIBUTE_READONLY);
                    DeleteFileA(pbackupFile2);
                }
                rename(pbackupFile, pbackupFile2);
            }
        }

        rename(pfullFileName, ptempFullFileName);
        strcpy_s(pfullFileName, MAX_PATH, ptempFullFileName);
    }
}
}   // namespace ns_BGSSaveLoadManager_CloseSaveFile
#pragma pop_macro("FILE_ATTRIBUTE_READONLY")
#pragma pop_macro("MAX_PATH")

// @f4 0x140cecf50  game/savegame/BGSSaveLoadManager.cpp:1117
namespace ns_BGSSaveLoadManager_DeleteSaveFile {
extern "C" {
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int _stricmp(const char*, const char*);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int DeleteFileA(const char*);
}

extern const char str_SAVE[];   // "-SAVE-"
extern const char str_fos[];   // ".fos"
extern char BSUtilities_pPersonalPath[];         // personal path
extern const char* sLocalSavePath_uValue_str;    // local save path
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void MemoryManager_Deallocate(void*, void*, bool);

BSSaveDataSystemUtility* BSSaveDataSystemUtility_QInstance(void);

struct BGSSaveLoadManager
{
    char pad00[0x60];
    char* pMostRecentSaveGame;       // 0x60
    char pad68[0xc0];
    bool bHasSaveData;               // 0x128

    void DeleteSaveFile(const char*, int, bool);
};

void BGSSaveLoadManager::DeleteSaveFile(const char* apFileName, int aiDeviceID, bool abSkipRemainingSavesCheck) // src: PC_PDB_2019 0x140cecf50
{
    char Destination[272];
    char PathName[272];
    char pfullFileName[272];

    strcpy_s(Destination, 0x104, apFileName);
    size_t nameLength = strlen(Destination);
    if (nameLength < 4 || _stricmp(Destination + nameLength - 4, str_fos) != 0)
        strcat_s(Destination, 0x104, str_fos);

    strcpy_s(PathName, 0x104, BSUtilities_pPersonalPath);
    strcat_s(PathName, 0x104, sLocalSavePath_uValue_str);
    CreateDirectoryA(PathName, nullptr);

    strcpy_s(pfullFileName, 0x104, PathName);
    strcat_s(pfullFileName, 0x104, Destination);
    DeleteFileA(pfullFileName);

    char* mostRecentSaveGame = pMostRecentSaveGame;
    if (mostRecentSaveGame != nullptr && *mostRecentSaveGame != 0)
    {
        if (strcmp(apFileName, mostRecentSaveGame) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, mostRecentSaveGame, false);
            pMostRecentSaveGame = nullptr;
        }
    }

    if (!abSkipRemainingSavesCheck)
    {
        BSSaveDataSystemUtility* utility = BSSaveDataSystemUtility_QInstance();
        bHasSaveData = utility->GetSaveDataEntries(str_SAVE, nullptr, 0) != 0;
    }
}
}   // namespace ns_BGSSaveLoadManager_DeleteSaveFile

// @f4 0x140ced100  game/savegame/BGSSaveLoadManager.cpp:1899
namespace ns_BGSSaveLoadManager_CheckAvailableDiskSpace {
class BGSSaveLoadManager;
extern "C" void* BSSaveDataSystemUtility_QInstance();

typedef void (*VFn_vtable_entry)(void* self);

struct VTable {
    uint8_t unk00[0x90];
    VFn_vtable_entry func_0x90;
};

extern "C" void BGSSaveLoadManager_CheckAvailableDiskSpace(BGSSaveLoadManager* self)
{
    void* ptr = BSSaveDataSystemUtility_QInstance();
    VTable* vt = *(VTable**)ptr;
    vt->func_0x90(ptr);
}
}   // namespace ns_BGSSaveLoadManager_CheckAvailableDiskSpace

// @f4 0x140ced120  game/savegame/BGSSaveLoadManager.cpp:1154
namespace ns_BGSSaveLoadManager_GetSaveFileSize {
struct BGSSaveLoadManager;
struct Localm128;
struct Type;

struct BGSSaveLoadManager
{
	char pad00[0x3c];
	unsigned char u3c;
    unsigned int GetSaveFileSize(unsigned __int64 auiArg1);
};

struct Localm128
{
	char pad00[0x110];
	unsigned int u110;
	char pad114[0xc];
};

struct Member320_Type
{
	char data[0x10];
};

struct Type
{
	char pad00[0x320];
	Member320_Type k320;
	unsigned int u330;
};

extern Type* pSaveLoadGame;
void BGSSaveLoadFile_ctor(void*, unsigned __int64, unsigned char, unsigned int);
void BGSSaveLoadFile_SetSaveFileName(void*, unsigned __int64);
void BGSSaveLoadManager_SaveGameHeader(BGSSaveLoadManager*, void*);
void BGSSaveLoadGame_SaveGame(Type*, void*, unsigned int);
void BGSSaveLoadHistory_Rewind(void*, unsigned int);
void BGSSaveLoadFile_dtor(void*);

unsigned int BGSSaveLoadManager::GetSaveFileSize(unsigned __int64 apFileName)
{
	Localm128 tempFile;
	u3c = 1;
	BGSSaveLoadFile_ctor(&tempFile, apFileName, 1, 0);
	BGSSaveLoadFile_SetSaveFileName(&tempFile, apFileName);
	unsigned int u3302 = pSaveLoadGame->u330;
	BGSSaveLoadManager_SaveGameHeader(this, &tempFile);
	BGSSaveLoadGame_SaveGame(pSaveLoadGame, &tempFile, 0);
	u3c = 0;
	BGSSaveLoadHistory_Rewind(&pSaveLoadGame->k320, u3302);
	unsigned int u1102 = tempFile.u110;
	BGSSaveLoadFile_dtor(&tempFile);
	return u1102;
}
}   // namespace ns_BGSSaveLoadManager_GetSaveFileSize

// @f4 0x140ced400  game/savegame/BGSSaveLoadManager.cpp:1289
namespace ns_BGSSaveLoadManager_SaveGameOnMemory {
// BGSSaveLoadManager_SaveGameOnMemory: BGSSaveLoadManager::SaveGameOnMemory  // src: PC_PDB_2019 0x140ced400

extern const char str_Autosave[];   // "Autosave"
extern const char str_Exitsave[];   // "Exitsave"
extern const char str_Quicksave[];   // "Quicksave"
extern unsigned __int64 pSaveLoadGame;  // pSaveLoadGame
extern unsigned __int64 pPlayer_2;  // pPlayer.m_pObject

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

void BGSSaveLoadGame_CleanupExpiredData(unsigned __int64);                     // BGSSaveLoadGame::CleanupExpiredData
void BGSSaveLoadGame_SaveGame(unsigned __int64, __int64, bool);      // BGSSaveLoadGame::SaveGame
void BGSSaveLoadHistory_Rewind(unsigned __int64, unsigned int);       // BGSSaveLoadHistory::Rewind
void BGSSaveLoadManager_GetFullPath(__int64, const char*, char*, bool);    // BGSSaveLoadManager::GetFullPath
void BGSSaveLoadManager_GenerateSaveFileName(__int64, char*, bool, int);            // BGSSaveLoadManager::GenerateSaveFileName
void BGSSaveLoadManager_SetMostRecentSaveGame(__int64, const char*, int);            // BGSSaveLoadManager::SetMostRecentSaveGame
void BGSSaveLoadManager_StartSaveGame(__int64);                              // BGSSaveLoadManager::StartSaveGame
void BGSSaveLoadManager_EndSaveGame(__int64);                              // BGSSaveLoadManager::EndSaveGame
void BGSSaveLoadManager_SaveGameHeader(__int64, __int64);                     // BGSSaveLoadManager::SaveGameHeader
void* BGSSaveLoadManager_AddSaveGame(__int64, void*, int);                 // BGSSaveLoadManager::AddSaveGame
void SavefileMetadata_dtor(void*);                                // SavefileMetadata::~SavefileMetadata
void SavefileMetadata_FillDataFromFileName(void*, const char*);                   // SavefileMetadata::FillDataFromFileName
void BGSSaveLoadStatsMap_OutputSaveLoadStats(const char*, unsigned int);            // BGSSaveLoadStatsMap::OutputSaveLoadStats
void Actor_FadeIn(unsigned __int64);                     // Actor::FadeIn
void memset_2(__int64, int, int);                    // memset_0


struct BGSSaveLoadManager
{
    char pad00[0x20];                        // 0x00
    bool bIsSaveListBuilt;                   // 0x20
    char pad21[3];                           // 0x21
    unsigned int iSaveGameCount;             // 0x24
    unsigned int iCurrentSaveGameNumber;     // 0x28
    char pad2c[4];                           // 0x2c
    unsigned __int64 SaveGameListBuildID;    // 0x30
    unsigned int uiCurrentAutoSaveNumber;    // 0x38
    bool bSimulatedMode;                     // 0x3c
    bool bAutosaveDisabledForDiskspace;      // 0x3d
    char pad3e[2];                           // 0x3e
    unsigned int uiQueuedTasks;              // 0x40
    unsigned int SaveOperationDelayCounter;  // 0x44
    void* pQueuedEntryToLoad;                // 0x48
    unsigned __int64 uiLastSaveTime;         // 0x50
    bool bSavingAllowed;                     // 0x58
    char pad59[7];                           // 0x59
    char* pMostRecentSaveGame;               // 0x60
    int iMostRecentSaveGameDeviceID;         // 0x68
    char pad6c[0xc4];                        // 0x6c
    BGSSaveLoadFile* pSaveLoadFile;          // 0x130
};

struct SavefileMetadataString  // BSStringT<char,-1,DynamicMemoryManagementPol>
{
    char* pString;             // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xa
};

struct SavefileMetadata
{
    char FileNameA[260];                 // 0x000
    struct
    {
        unsigned int dwLowDateTime;      // 0x104  (_FILETIME)
        unsigned int dwHighDateTime;     // 0x108
    } CreationTimestamp;
    unsigned int pad_10c;               // 0x10c
    unsigned __int64 PlayerLevel;        // 0x110
    unsigned int FilenameVersion;        // 0x118
    unsigned int SaveGameNumber;         // 0x11c
    unsigned __int64 PlayerID;           // 0x120
    SavefileMetadataString PlayerName;   // 0x128
    SavefileMetadataString PlayerLocID;  // 0x138
    SavefileMetadataString PlayTime;     // 0x148
    bool IsValid;                        // 0x158
    bool HasSaveNumber;                  // 0x159
    bool NeedsSync;                      // 0x15a
    bool Modded;                         // 0x15b
    bool Survival;                       // 0x15c
};

extern "C" bool BGSSaveLoadManager_SaveGameOnMemory(BGSSaveLoadManager* apThis, BGSSaveLoadFile* apFile,
                              int aiDeviceID, unsigned int auiOutputStats, bool abCompress)
{
    BGSSaveLoadFile* file = apFile;
    bool isAutoSave = apFile != nullptr && _strnicmp(apFile->pSaveFileName, str_Autosave, 8) == 0;
    bool isQuickSave = apFile != nullptr && _strnicmp(apFile->pSaveFileName, str_Quicksave, 9) == 0;
    bool isExitSave = apFile != nullptr && _strnicmp(apFile->pSaveFileName, str_Exitsave, 8) == 0;
    bool clearDiskspaceFlag = isAutoSave || (apThis->uiQueuedTasks & 2) != 0;

    Actor_FadeIn(pPlayer_2);

    char pgeneratedFileName[272];
    if (apFile == nullptr)
    {
        BGSSaveLoadManager_GenerateSaveFileName((__int64)apThis, pgeneratedFileName, false, 0);
        file = (BGSSaveLoadFile*)pgeneratedFileName;
    }

    char pfileNameCopy[272];
    strcpy_s(pfileNameCopy, 0x104, file->pSaveFileName);

    unsigned int notesSize = *(unsigned int*)(pSaveLoadGame + 0x330);
    BGSSaveLoadManager_StartSaveGame((__int64)apThis);
    BGSSaveLoadGame_CleanupExpiredData(pSaveLoadGame);

    if (apFile == nullptr)
    {
        BGSSaveLoadManager_EndSaveGame((__int64)apThis);
        return false;
    }

    if (clearDiskspaceFlag)
        apThis->bAutosaveDisabledForDiskspace = false;
    BGSSaveLoadManager_SaveGameHeader((__int64)apThis, (__int64)apFile);
    BGSSaveLoadGame_SaveGame(pSaveLoadGame, (__int64)apFile, abCompress);
    BGSSaveLoadManager_EndSaveGame((__int64)apThis);

    if (auiOutputStats != 0)
    {
        char pfullFileName[272];
        BGSSaveLoadManager_GetFullPath((__int64)apThis, file->pSaveFileName, pfullFileName, false);
        BGSSaveLoadStatsMap_OutputSaveLoadStats(pfullFileName, auiOutputStats);
    }

    BGSSaveLoadHistory_Rewind(pSaveLoadGame + 0x320, notesSize);

    if (apFile != apThis->pSaveLoadFile && apThis->bIsSaveListBuilt)
    {
        SavefileMetadata nameParser;
        nameParser.PlayerLevel = 0;
        nameParser.FilenameVersion = 0;
        nameParser.SaveGameNumber = 0;
        nameParser.PlayerID = 0;
        nameParser.PlayerName.pString = nullptr;
        nameParser.PlayerName.sLen = 0;
        nameParser.PlayerName.sMaxLen = 0;
        nameParser.PlayerLocID.pString = nullptr;
        nameParser.PlayerLocID.sLen = 0;
        nameParser.PlayerLocID.sMaxLen = 0;
        nameParser.PlayTime.pString = nullptr;
        nameParser.PlayTime.sLen = 0;
        nameParser.PlayTime.sMaxLen = 0;
        nameParser.IsValid = false;
        nameParser.HasSaveNumber = false;
        nameParser.NeedsSync = false;
        nameParser.Modded = false;
        nameParser.Survival = false;
        memset_2((__int64)nameParser.FileNameA, 0, 0x104);
        SavefileMetadata_FillDataFromFileName(&nameParser, pfileNameCopy);
        BGSSaveLoadManager_AddSaveGame((__int64)apThis, &nameParser, aiDeviceID);
        SavefileMetadata_dtor(&nameParser);
    }

    if (!isQuickSave && !isAutoSave && !isExitSave)
        ++apThis->iCurrentSaveGameNumber;

    BGSSaveLoadManager_SetMostRecentSaveGame((__int64)apThis, pfileNameCopy, aiDeviceID);
    apThis->uiLastSaveTime = GetTickCount64();
    return true;
}
}   // namespace ns_BGSSaveLoadManager_SaveGameOnMemory

// @f4 0x140ced6a0  game/savegame/BGSSaveLoadManager.cpp:1401
namespace ns_BGSSaveLoadManager_SaveGameOnDisk {
struct Item;

// src: reasoned name
struct BGSSaveLoadManager {
    char unknown000[0x130];
    Item* current;

    bool BGSSaveLoadManager_SaveGameOnDisk(Item* item);
};

void BGSSaveLoadManager_CloseSaveFile(BGSSaveLoadManager* owner, Item* item, bool notify);

// Switches to the item unless it is already current.
bool BGSSaveLoadManager::BGSSaveLoadManager_SaveGameOnDisk(Item* apfile)
{
    if (apfile != current)
        BGSSaveLoadManager_CloseSaveFile(this, apfile, true);
    return true;
}
}   // namespace ns_BGSSaveLoadManager_SaveGameOnDisk

// @f4 0x140ced6d0  game/savegame/BGSSaveLoadManager.cpp:1585
namespace ns_BGSSaveLoadManager_LoadGame {
class BGSSaveLoadManager;
void LoadGameJob_Run(void* first, void* second, void* third, void* fourth, bool fifth, bool sixth);

// Forwards all six arguments unchanged to the shared routine.
void BGSSaveLoadManager_LoadGame(BGSSaveLoadManager* first, void* apFileName, void* aiDeviceID, void* auiOutputStats, bool aCheckForMods, bool abIgnoreMissingContent)
{
    LoadGameJob_Run(first, apFileName, aiDeviceID, auiOutputStats, aCheckForMods, abIgnoreMissingContent);
}
}   // namespace ns_BGSSaveLoadManager_LoadGame

// @f4 0x140cedf20  game/savegame/BGSSaveLoadManager.cpp:1784
namespace ns_BGSSaveLoadManager_Quicksave {
struct BGSSaveLoadManager;
struct Object2;

struct BGSSaveLoadManager
{
    uint8_t pad0[0xe0];
    unsigned char me0;
    uint8_t pade1[0x37];
    unsigned char m118;
    void Quicksave();
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct StackObj158
{
    int m0;
    unsigned char m4;
};

extern Object2* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
void* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(void*, void*);
unsigned char BGSSaveLoadManager_SaveGame(void*, void*, int, int, unsigned char);
unsigned char BGSSaveLoadManager_IsSavingAllowed(void*);
void* BGSSaveLoadManager_GenerateSaveFileName(void*, void*, int, int);
void* BSTEventSource_SaveLoadMessageTypeEvent_Notify(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_operator_assign(void*, void*);
void* BSFixedString_operator_assign_2(void*, void*);

void BGSSaveLoadManager::Quicksave()
{
    unsigned char pquicksaveFileName[272];
    StackObj158 tmp2;
    unsigned char result = BGSSaveLoadManager_IsSavingAllowed(this);
    if (result != 0)
    {
        BGSSaveLoadManager_GenerateSaveFileName(this, pquicksaveFileName, 0, 2);
        BSFixedString_operator_assign(&me0, &m118);
        unsigned char result4 = BGSSaveLoadManager_SaveGame(this, pquicksaveFileName, -1, 0, 0);
        if (result4 != 0)
        {
            void* result5 = BSFixedString_ctor_char(&tmp2, pquicksaveFileName);
            BSFixedString_operator_assign_2(&m118, result5);
            BSFixedString_dtor(&tmp2);
        }
        return;
    }
    tmp2.m0 = 7;
    tmp2.m4 = 1;
    if (BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent == 0)
    {
        void* result8 = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->m10);
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = result8;
    }
    void* HOLE_e3 = (uint8_t*)BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent + 0x10;
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(HOLE_e3, &tmp2);
}
}   // namespace ns_BGSSaveLoadManager_Quicksave

// @f4 0x140cee250  game/savegame/BGSSaveLoadManager.cpp:1843
namespace ns_BGSSaveLoadManager_Autosave {
class BGSSaveLoadManager;
void BGSSaveLoadManager_Autosave(uint8_t *self);
class BGSSaveLoadManager {
public:
    enum SAVEFILE_CATEGORY {};
public:
    bool SaveGame(char const *, int, unsigned int, bool);
    bool IsSavingAllowed() const;
    void GenerateSaveFileName(char *, bool, BGSSaveLoadManager::SAVEFILE_CATEGORY);
};

extern char bDisableAutoSave_uValue_str;
extern uint32_t iAutoSaveCount_uValue_str;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern int64_t BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent;
int64_t BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(uint8_t *, uint8_t *);

bool BSTScatterTableBase_GetAtImpl_uint_BSFixedString(uint8_t *, uint32_t *, uint8_t *);
void BSTEventSource_SaveLoadMessageTypeEvent_Notify(uint8_t *, uint8_t *);
bool BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(uint8_t *, uint32_t *, uint8_t *);
uint8_t Main_SendUptimeEvent(char *);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

struct Event_BGSSaveLoadManager_Autosave {
    uint32_t type;
    bool flag;
};

void BGSSaveLoadManager_Autosave(uint8_t *self)
{
    bool v1;
    uint8_t *v2;
    char pautosaveFileName [272];

    Main_SendUptimeEvent("SHUTDOWN CLEAN");
    if (bDisableAutoSave_uValue_str == '\0') {
        v1 = ((BGSSaveLoadManager *)(self))->IsSavingAllowed();
        if (v1) {
            ((BGSSaveLoadManager *)(self))->GenerateSaveFileName(pautosaveFileName, false, (BGSSaveLoadManager::SAVEFILE_CATEGORY)(1));
            BSTScatterTableBase_GetAtImpl_uint_BSFixedString((uint8_t *)(self + 0xf0),(uint32_t *)(self + 0x38),(uint8_t *)(self + 0xe0));
            v1 = ((BGSSaveLoadManager *)(self))->SaveGame((char const *)(pautosaveFileName), -1, 0, false);
            if (v1) {
                uint64_t name;
                v2 = (uint8_t *)BSFixedString_ctor_char((uint8_t *)&name,pautosaveFileName);
                BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator((uint8_t *)(self + 0xf0),(uint32_t *)(self + 0x38),v2);
                BSFixedString_dtor((uint8_t *)&name);
                ((fields::BGSSaveLoadManager *)self)->uiCurrentAutoSaveNumber = ((fields::BGSSaveLoadManager *)self)->uiCurrentAutoSaveNumber % iAutoSaveCount_uValue_str + 1;
            }
            return;
        }
    }
    {
        Event_BGSSaveLoadManager_Autosave event;
        event.type = 8;
        event.flag = true;
        if (BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent == 0) {
            BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor ((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, (uint8_t *)(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10));
        }
        BSTEventSource_SaveLoadMessageTypeEvent_Notify((uint8_t *)(BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent + 0x10), (uint8_t *)&event);
    }
    return;
}
}   // namespace ns_BGSSaveLoadManager_Autosave

// @f4 0x140cee3a0  game/savegame/BGSSaveLoadManager.cpp:1889
namespace ns_BGSSaveLoadManager_ForceSave {
class BGSSaveLoadManager;
extern "C" void BGSSaveLoadManager_SaveGame(void* a, int b, int c, int d, bool e);

void BGSSaveLoadManager_ForceSave(BGSSaveLoadManager* a) {
    BGSSaveLoadManager_SaveGame(a, 0, -1, 0, true);
}
}   // namespace ns_BGSSaveLoadManager_ForceSave

// @f4 0x140cee3d0  game/savegame/BGSSaveLoadManager.cpp:2534
namespace ns_BGSSaveLoadManager_IsSavingAllowed {
namespace {
struct ExtraDataList;
struct BGSSynchronizedAnimationManager;
struct UI;
struct UIMessageQueue;

struct TESObjectCELL
{
    uint8_t pad00[0x10];
    uint32_t iFormFlags; // src: PDB 1.10.155
};

struct ActorState
{
    void* vftable;
    uint32_t nMoveMode : 14;         // src: PDB 1.10.155
    uint32_t nFlyState : 3;          // src: PDB 1.10.155
    uint32_t nLifeState : 4;         // src: PDB 1.10.155
    uint32_t nKnockState : 4;        // src: PDB 1.10.155
    uint32_t nMeleeAttackState : 3;  // src: PDB 1.10.155
    uint32_t bTalkingToPlayer : 1;   // src: PDB 1.10.155
    uint32_t bForceRun : 1;          // src: PDB 1.10.155
    uint32_t bForceSneak : 1;        // src: PDB 1.10.155
    uint32_t bHeadTracking : 1;      // src: PDB 1.10.155
    uint32_t bReanimating : 1;       // src: PDB 1.10.155
    uint32_t nWeaponState : 3;       // src: PDB 1.10.155
    uint32_t bWantBlocking : 1;      // src: PDB 1.10.155
    uint32_t bFlightBlocked : 1;     // src: PDB 1.10.155
    uint32_t nRecoil : 2;            // src: PDB 1.10.155
    uint32_t bAllowFlying : 1;       // src: PDB 1.10.155
    uint32_t bStaggered : 1;         // src: PDB 1.10.155
    uint32_t bInWrongProcessLevel : 1; // src: PDB 1.10.155
    uint32_t nStance : 3;            // src: PDB 1.10.155
    uint32_t nGunState : 4;          // src: PDB 1.10.155
    uint32_t nInteractingState : 2;  // src: PDB 1.10.155
    uint32_t bHeadTrackRotation : 1; // src: PDB 1.10.155
    uint32_t bInSyncAnim : 1;        // src: PDB 1.10.155
};

template <class T>
struct BSTSmartPointer
{
    T* pPtr;
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

struct PlayerCharacter
{
    uint8_t pad00[0xb8];
    TESObjectCELL* pParentCell; // src: PDB 1.10.155
    uint8_t padC0[0x40];
    BSTSmartPointer<ExtraDataList> spExtraList; // src: PDB 1.10.155
    uint8_t pad108[0x20];
    ActorState actorState;      // src: PDB 1.10.155
    uint8_t pad138[0x304];
    uint32_t uiFlags;           // src: PDB 1.10.155
    uint8_t pad440[0x8b2];
    uint8_t byCharGenFlag;      // src: PDB 1.10.155

    uint32_t GetLifeState() const { return actorState.nLifeState; }
};

template <class T>
struct NiPointer
{
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct VATS
{
    uint8_t pad00[0x40];
    uint32_t eMode; // src: PDB 1.10.155
};

struct PipboyManager
{
    uint8_t pad00[0x1a8];
    uint32_t eLoweringReason; // src: PDB 1.10.155
    uint8_t pad1AC[0x1a];
    bool bPipboyOpening;      // src: PDB 1.10.155
    bool bPipboyClosing;      // src: PDB 1.10.155
};

struct BGSSaveLoadThread
{
    uint8_t pad00[0x51];
    bool IsBusy; // src: PDB 1.10.155
};

class BGSSaveLoadManager
{
public:
    uint8_t pad00[0x58];
    bool bSavingAllowed; // src: PDB 1.10.155
    uint8_t pad59[0x1a7];
    BGSSaveLoadThread SaveLoadTasksThread; // src: PDB 1.10.155

    bool IsSavingAllowed() const; // src: PC_PDB_2019 0x140cee3d0
};
}

namespace {
extern NiPointer<PlayerCharacter> pPlayer_2;
extern uint32_t hPlayer_2;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

bool PlayerCharacter_CheckInBorderRegion(PlayerCharacter* player, bool* outInBorderRegion);
bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(BGSSynchronizedAnimationManager* mgr, const uint32_t* refHandle);
bool PlayerCharacter_QIsBusyActivatingTeleportDoor(PlayerCharacter* player);
bool PlayerCharacter_GetUnderAIControl(PlayerCharacter* player);
bool TESObjectREFR_QHasExtra(PlayerCharacter* ref, uint8_t extraType);
uint8_t ExtraDataList_GetPowerArmorState(ExtraDataList* extraList);
bool UI_GetSavingAllowed(UI* ui);
const BSFixedString* InterfaceStrings_QMessageBoxMenu();
bool UIMessageQueue_HasMessage(UIMessageQueue* queue, const BSFixedString* msgName, uint32_t msgType);
}

bool BGSSaveLoadManager_IsSavingAllowed(const BGSSaveLoadManager* self) // src: PC_PDB_2019 0x140cee3d0
{
    if (pPlayer_2.m_pObject == NULL)
        return false;
    if (!PlayerCharacter_CheckInBorderRegion(pPlayer_2, NULL))
        return false;
    if (!self->bSavingAllowed)
        return false;
    switch (pPlayer_2->GetLifeState())
    {
    case 1:
    case 2:
        return false;
    }
    if ((pPlayer_2->byCharGenFlag & 1) != 0)
        return false;
    if (BSTSingletonSDMBase_pinstanceS_VATS->eMode != 0)
        return false;
    if ((uint8_t)(pPlayer_2->uiFlags >> 3) & 1)
        return false;

    uint32_t ahRef = hPlayer_2;
    if (BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, &ahRef) != 0
        || BSTSingletonSDMBase_pinstanceS_PipboyManager->bPipboyOpening
        || BSTSingletonSDMBase_pinstanceS_PipboyManager->bPipboyClosing
        || BSTSingletonSDMBase_pinstanceS_PipboyManager->eLoweringReason != 0
        || PlayerCharacter_QIsBusyActivatingTeleportDoor(pPlayer_2)
        || PlayerCharacter_GetUnderAIControl(pPlayer_2)
        || ((pPlayer_2->actorState.nInteractingState - 1) & 0xFFFFFFFD) == 0
        || (TESObjectREFR_QHasExtra(pPlayer_2, 0xBB)
            && ExtraDataList_GetPowerArmorState(pPlayer_2->spExtraList) != 2))
    {
        return false;
    }

    TESObjectCELL* pParentCell = pPlayer_2->pParentCell;
    if (pParentCell == NULL
        || ((uint8_t)(pParentCell->iFormFlags >> 4) & 1)
        || !UI_GetSavingAllowed(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        || self->SaveLoadTasksThread.IsBusy)
    {
        return false;
    }

    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString* msg = InterfaceStrings_QMessageBoxMenu();
    return !UIMessageQueue_HasMessage(queue, msg, UIMT_SHOW);
}
}   // namespace ns_BGSSaveLoadManager_IsSavingAllowed

// @f4 0x140cee580  game/savegame/BGSSaveLoadManager.cpp:2581
// Always true (a trivial override).
bool BGSSaveLoadManager_CanSave()
{
    return true;
}

// @f4 0x140cee590  game/savegame/BGSSaveLoadManager.cpp:2594
namespace ns_BGSSaveLoadManager_IsLoadingAllowed {
extern "C" bool BSInputEnableManager_UserEventEnabled(void* self, int size);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyManager;

struct BGSSaveLoadManager {
    uint8_t unk00[0x44];
    uint32_t SaveOperationDelayCounter;
};

extern "C" bool BGSSaveLoadManager_IsLoadingAllowed(const BGSSaveLoadManager* self)
{
    bool result = true;
    if (!BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 8)) {
        return false;
    }
    uint8_t* p = static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_PipboyManager);
    if (p[0x1c6] != 0 || p[0x1c7] != 0 || *reinterpret_cast<uint32_t*>(p + 0x1a8) != 0) {
        return false;
    }
    if (self->SaveOperationDelayCounter != 0) {
        result = false;
    }
    return result;
}
}   // namespace ns_BGSSaveLoadManager_IsLoadingAllowed

// @f4 0x140cee610  game/savegame/BGSSaveLoadManager.cpp:1883
namespace ns_BGSSaveLoadManager_IsAutosaveTimerUp {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

extern const float fAutosaveEveryXMins_uValue_str;
extern const float real_476a6000;

struct BGSSaveLoadManager
{
    bool BGSSaveLoadManager_IsAutosaveTimerUp() const; // expired

    uint8_t  unk00[0x50];
    uint64_t uiLastSaveTime; // 0x50
};

bool BGSSaveLoadManager::BGSSaveLoadManager_IsAutosaveTimerUp() const
{
    return (float)(GetTickCount64() - uiLastSaveTime) > real_476a6000 * fAutosaveEveryXMins_uValue_str;
}
}   // namespace ns_BGSSaveLoadManager_IsAutosaveTimerUp

// @f4 0x140ceea50  game/savegame/BGSSaveLoadManager.cpp:2836
// mov eax, dword ptr [rip -> BGSSaveLoadHeader_CURRENT_MAJOR_VERSION]. // src: reasoned name

extern "C" { extern int BGSSaveLoadHeader_CURRENT_MAJOR_VERSION; }

int BGSSaveLoadManager_GetMajorVersion(void)
{
    return BGSSaveLoadHeader_CURRENT_MAJOR_VERSION;
}

// @f4 0x140ceea60  game/savegame/BGSSaveLoadManager.cpp:2841
extern uint8_t BGSSaveLoadHeader_CURRENT_MINOR_VERSION;

int BGSSaveLoadManager_GetMinorVersion() { return BGSSaveLoadHeader_CURRENT_MINOR_VERSION; }

// @f4 0x140ceea70  game/savegame/BGSSaveLoadManager.cpp:2846
namespace ns_BGSSaveLoadManager_GetVersionInfo {
// src: PC_PDB_2019 0x140ceea70
// Builds a username + local date/time string and writes the version info line into the output buffer.

struct SYSTEMTIME {
	unsigned short wYear;
	unsigned short wMonth;
	unsigned short wDayOfWeek;
	unsigned short wDay;
	unsigned short wHour;
	unsigned short wMinute;
	unsigned short wSecond;
	unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall GetUserNameA(char* lpBuffer, unsigned long* pcbBuffer);
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME* lpSystemTime);

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern int BGSSaveLoadHeader_CURRENT_MAJOR_VERSION_global;
extern unsigned char BGSSaveLoadHeader_CURRENT_MINOR_VERSION_global;
extern const char str_1_10_163_0[];

// Q5: private type the shared headers lack.
class BGSSaveLoadManager {
public:
	void GetVersionInfo(char* apVersionInfo, unsigned int aiSize);
};

void BGSSaveLoadManager::GetVersionInfo(char* apVersionInfo, unsigned int aiSize)
{
	char puserName[0x104];
	char pdateString[0x104];
	SYSTEMTIME localTime;
	unsigned long ilength;

	puserName[0] = 0;
	memset(puserName + 1, 0, 0x103);
	pdateString[0] = 0;
	memset(pdateString + 1, 0, 0x103);

	ilength = 0x104;
	GetUserNameA(puserName, &ilength);
	GetLocalTime(&localTime);

	FormatTextBuffer(
		pdateString,
		0x104,
		"%u/%u/%02u %02u:%02u:%02u",
		localTime.wMonth,
		localTime.wDay,
		localTime.wYear,
		localTime.wHour,
		localTime.wMinute,
		localTime.wSecond);

	FormatTextBuffer(
		apVersionInfo,
		aiSize,
		"%s - %s, EXE Version: %s, Save Version %i.%u",
		puserName,
		pdateString,
		str_1_10_163_0,
		BGSSaveLoadHeader_CURRENT_MAJOR_VERSION_global,
		BGSSaveLoadHeader_CURRENT_MINOR_VERSION_global);
}
}   // namespace ns_BGSSaveLoadManager_GetVersionInfo

// @f4 0x140cef260  game/savegame/BGSSaveLoadManager.cpp:3217
namespace ns_BGSSaveLoadManager_CalculateSaveGameNumbers {
uint64_t BGSSaveLoadManager_BuildSaveGameList();
uint64_t ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(uint64_t, uint8_t);

uint64_t BGSSaveLoadManager_CalculateSaveGameNumbers(uint64_t self)
{
    BGSSaveLoadManager_BuildSaveGameList();
    const uint64_t callResult2 = ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(self + 0x8, 1);
    *reinterpret_cast<uint8_t*>(self + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x24) = 0;
    return callResult2;
}
}   // namespace ns_BGSSaveLoadManager_CalculateSaveGameNumbers

// @f4 0x140cef290  game/savegame/BGSSaveLoadManager.cpp:3222
namespace ns_BGSSaveLoadManager_HasSaveGames {
// The Win32 string and file APIs used here.  src: reasoned name
extern "C" {
__declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t count, const char* source);
__declspec(dllimport) int __cdecl strcat_s(char* dest, size_t count, const char* source);
__declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* security);
__declspec(dllimport) void* __stdcall FindFirstFileA(const char* pattern, void* findData);
__declspec(dllimport) int __stdcall FindClose(void* handle);
}

// The base folder the save path is built from.  src: reasoned name
extern "C" char BSUtilities_pPersonalPath[];

// The save-folder name ("Saves\\").  src: reasoned name
extern "C" char* sLocalSavePath_uValue_str;

// The file wildcard ("*").  src: reasoned name
extern "C" char str_empty_4[];

// The Win32 find data record.  src: reasoned name
struct FindData {
    char bytes[0x140];
};

// Creates the save folder if needed and reports whether it holds a save file.
// src: reasoned name
bool HasSaveFile()
{
    char searchPath[0x104];
    strcpy_s(searchPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(searchPath, 0x104, sLocalSavePath_uValue_str);
    CreateDirectoryA(searchPath, NULL);
    strcat_s(searchPath, 0x104, str_empty_4);
    strcat_s(searchPath, 0x104, ".fos");

    FindData data;
    void* handle = FindFirstFileA(searchPath, &data);
    FindClose(handle);
    return handle != (void*)-1;
}
}   // namespace ns_BGSSaveLoadManager_HasSaveGames

// @f4 0x140cef340  game/savegame/BGSSaveLoadManager.cpp:3247
namespace ns_BGSSaveLoadManager_DeleteSaveGameList {
uint64_t ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(uint64_t, uint8_t);

uint64_t BGSSaveLoadManager_DeleteSaveGameList(uint64_t self)
{
    const uint64_t callResult1 = ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator((self + 8), 1);
    *reinterpret_cast<uint8_t*>(self + 0x20) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x24) = 0;
    return callResult1;
}
}   // namespace ns_BGSSaveLoadManager_DeleteSaveGameList

// @f4 0x140cef370  game/savegame/BGSSaveLoadManager.cpp:3256
namespace ns_BGSSaveLoadManager_RemoveSaveGame {
struct BGSSaveLoadFileEntry {  // src: PDB 1.10.155
    char* pFileName;
};

extern "C" {
extern const char str_empty_36[];  // "-_"
void memset_2(void*, int, unsigned __int64);
void SavefileMetadata_FillDataFromFileName(void*, const char*);
void SavefileMetadata_dtor(void*);
unsigned __int64 TranslateFileIDToPlayerID_char(const char*);
void RemoveFirstEqual_BGSSaveLoadFileEntry(void*, BGSSaveLoadFileEntry**);
void BGSSaveLoadManager_BuildSaveGameList(void*, unsigned __int64);
void BGSSaveLoadManager_RemovePlayerID(void*, unsigned __int64);
}

// SavefileMetadata  // src: PDB 1.10.155
struct __declspec(align(4)) SavefileMetadata {
    char FileNameA[260];
    unsigned int CreationTimestampLow;
    unsigned int CreationTimestampHigh;
    unsigned __int64 PlayerLevel;
    unsigned int FilenameVersion;
    unsigned int SaveGameNumber;
    unsigned __int64 PlayerID;
    char* PlayerNameString;
    unsigned short PlayerNameLength;
    unsigned short PlayerNameCapacity;
    unsigned char PlayerNamePadding[4];
    char* PlayerLocIdString;
    unsigned short PlayerLocIdLength;
    unsigned short PlayerLocIdCapacity;
    unsigned char PlayerLocIdPadding[4];
    char* PlayTimeString;
    unsigned short PlayTimeLength;
    unsigned short PlayTimeCapacity;
    unsigned char PlayTimePadding[4];
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    ~SavefileMetadata() { SavefileMetadata_dtor(this); }
};

struct __declspec(align(8)) SaveGameList {  // src: PDB 1.10.155
    BGSSaveLoadFileEntry** pEntries;
    unsigned int uiAllocSize;
    unsigned int pad0c;
    unsigned int iSize;
    unsigned int pad14;
};

struct BGSSaveLoadManager {  // src: PDB 1.10.155
    void* vftable;
    SaveGameList SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    unsigned int pad2c;
    unsigned __int64 SaveGameListBuildID;

    void RemoveSaveGame(BGSSaveLoadFileEntry* apFileEntry);  // src: PDB 1.10.155
};

void BGSSaveLoadManager::RemoveSaveGame(BGSSaveLoadFileEntry* apFileEntry) {  // src: PDB 1.10.155
    if (!this->bIsSaveListBuilt)
        return;

    SavefileMetadata nameParser;
    BGSSaveLoadFileEntry* entry = apFileEntry;

    nameParser.PlayerLevel = 0;
    nameParser.FilenameVersion = 0;
    nameParser.SaveGameNumber = 0;
    nameParser.PlayerID = 0;
    nameParser.PlayerNameString = nullptr;
    nameParser.PlayerNameLength = 0;
    nameParser.PlayerNameCapacity = 0;
    nameParser.PlayerLocIdString = nullptr;
    nameParser.PlayerLocIdLength = 0;
    nameParser.PlayerLocIdCapacity = 0;
    nameParser.PlayTimeString = nullptr;
    nameParser.PlayTimeLength = 0;
    nameParser.PlayTimeCapacity = 0;
    nameParser.IsValid = false;
    nameParser.HasSaveNumber = false;
    nameParser.NeedsSync = false;
    nameParser.Modded = false;
    nameParser.Survival = false;
    memset_2(&nameParser, 0, 0x104);

    SavefileMetadata_FillDataFromFileName(&nameParser, entry->pFileName);
    unsigned __int64 playerID = nameParser.PlayerID;
    if (playerID == 0)
    {
        playerID = 0;
        if (nameParser.FileNameA[0] != 0)
        {
            const char* separator = strpbrk(nameParser.FileNameA, str_empty_36);
            if (separator != nullptr)
                playerID = TranslateFileIDToPlayerID_char(separator + 1);
        }
    }

    RemoveFirstEqual_BGSSaveLoadFileEntry(&this->SaveGameListA, &apFileEntry);

    bool needRebuild = !this->bIsSaveListBuilt;
    unsigned int count = this->SaveGameListA.iSize;
    unsigned __int64 buildID = this->SaveGameListBuildID;
    this->iSaveGameCount = count;
    if (needRebuild || buildID != playerID)
        BGSSaveLoadManager_BuildSaveGameList(this, playerID);
    if (this->SaveGameListA.iSize == 0)
        BGSSaveLoadManager_RemovePlayerID(this, playerID);
    if (playerID != buildID)
        BGSSaveLoadManager_BuildSaveGameList(this, buildID);
}
}   // namespace ns_BGSSaveLoadManager_RemoveSaveGame

// @f4 0x140cef4a0  game/savegame/BGSSaveLoadManager.cpp:3275
namespace ns_BGSSaveLoadManager_UpdatePlayerIDUsed {
// BGSSaveLoadManager  // src: PDB 1.10.155
struct BGSSaveLoadManager
{
    char Reserved0[0x18];          // vtable pointer and SaveGameListA up to iSize
    uint32_t iSize;                // SaveGameListA.iSize  // src: PDB 1.10.155
    char Reserved1C[4];
    bool bIsSaveListBuilt;         // src: PDB 1.10.155
    char Reserved21[0xF];
    uint64_t SaveGameListBuildID;  // src: PDB 1.10.155
    bool UpdatePlayerIDUsed(uint64_t aPlayerID);
};

// BGSSaveLoadManager::BuildSaveGameList  // src: PDB 1.10.155
extern void BGSSaveLoadManager_BuildSaveGameList(BGSSaveLoadManager* aThis, uint64_t aPlayerID);

// BGSSaveLoadManager::RemovePlayerID  // src: PDB 1.10.155
extern void BGSSaveLoadManager_RemovePlayerID(BGSSaveLoadManager* aThis, uint64_t aPlayerID);

// BGSSaveLoadManager::UpdatePlayerIDUsed  // src: PDB 1.10.155
bool BGSSaveLoadManager::UpdatePlayerIDUsed(uint64_t aPlayerID)
{
    uint64_t buildID = SaveGameListBuildID;
    bool result = false;
    if (!bIsSaveListBuilt || buildID != aPlayerID)
        BGSSaveLoadManager_BuildSaveGameList(this, aPlayerID);
    if (iSize == 0)
    {
        BGSSaveLoadManager_RemovePlayerID(this, aPlayerID);
        result = true;
    }
    if (aPlayerID != buildID)
        BGSSaveLoadManager_BuildSaveGameList(this, buildID);
    return result;
}
}   // namespace ns_BGSSaveLoadManager_UpdatePlayerIDUsed

// @f4 0x140cefa90  game/savegame/BGSSaveLoadManager.cpp:3615
extern char str_empty_38[];

void BGSSaveLoadManager_ScrubFileName(void* unused, char* text)
{
    size_t length = strlen(text);
    uint32_t index = 0;
    if (length != 0)
    {
        do
        {
            uint32_t pos = index;
            char current = text[pos];
            if (current < 0)
            {
                text[pos] = ' ';
            }
            else if (strchr(str_empty_38, current) != 0)
            {
                text[pos] = (text[pos] == '"') ? (char)(0x27) : ' ';
            }
            ++index;
        } while ((size_t)index < length);
    }
}

// @f4 0x140cefb30  game/savegame/BGSSaveLoadManager.cpp:3639
namespace ns_BGSSaveLoadManager_IsSaveFileNameGenerated {
extern char str_Save[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char BGSSaveLoadManager_IsSaveFileNameGenerated(unsigned __int64 apSaveFileName)
{
	if (apSaveFileName)
	{
	unsigned int strnicmp = (unsigned int)_strnicmp((const char*)apSaveFileName, str_Save, 4);
	if (!(unsigned int)strnicmp)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameGenerated

// @f4 0x140cefb70  game/savegame/BGSSaveLoadManager.cpp:3647
namespace ns_BGSSaveLoadManager_IsSaveFileNameAutosave {
extern char str_Autosave[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char BGSSaveLoadManager_IsSaveFileNameAutosave(unsigned __int64 apSaveFileName)
{
	if (apSaveFileName)
	{
	unsigned int strnicmp = (unsigned int)_strnicmp((const char*)apSaveFileName, str_Autosave, 8);
	if (!(unsigned int)strnicmp)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameAutosave

// @f4 0x140cefbb0  game/savegame/BGSSaveLoadManager.cpp:3655
namespace ns_BGSSaveLoadManager_IsSaveFileNameExitsave {
extern char str_Exitsave[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char BGSSaveLoadManager_IsSaveFileNameExitsave(unsigned __int64 apSaveFileName)
{
	if (apSaveFileName)
	{
	unsigned int strnicmp = (unsigned int)_strnicmp((const char*)apSaveFileName, str_Exitsave, 8);
	if (!(unsigned int)strnicmp)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameExitsave

// @f4 0x140cefbf0  game/savegame/BGSSaveLoadManager.cpp:3663
namespace ns_BGSSaveLoadManager_IsSaveFileNameQuicksave {
extern char str_Quicksave[];
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char*, const char*, size_t);

unsigned char BGSSaveLoadManager_IsSaveFileNameQuicksave(unsigned __int64 apSaveFileName)
{
	if (apSaveFileName)
	{
	unsigned int strnicmp = (unsigned int)_strnicmp((const char*)apSaveFileName, str_Quicksave, 9);
	if (!(unsigned int)strnicmp)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameQuicksave

// @f4 0x140cefcc0  game/savegame/BGSSaveLoadManager.cpp:3698
namespace ns_BGSSaveLoadManager_IsSaveFileNameCustom {
class BGSSaveLoadManager;
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);

extern "C" const char str_Save[];
extern "C" const char str_Autosave[];
extern "C" const char str_Quicksave[];
extern "C" const char str_Exitsave[];

extern "C" bool BGSSaveLoadManager_IsSaveFileNameCustom(const BGSSaveLoadManager* self, const char* apSaveFileName)
{
    if (apSaveFileName != nullptr) {
        if (_strnicmp(apSaveFileName, str_Save, 4) != 0) {
            if (_strnicmp(apSaveFileName, str_Autosave, 8) != 0) {
                if (_strnicmp(apSaveFileName, str_Quicksave, 9) != 0) {
                    if (_strnicmp(apSaveFileName, str_Exitsave, 8) != 0) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameCustom

// @f4 0x140cefd50  game/savegame/BGSSaveLoadManager.cpp:3705
namespace ns_BGSSaveLoadManager_GetPlayerLocationName {
char* TESObjectREFR_GetMapNameForLocation(char*);
char* BGSLocalizedString_QString(char*);
extern char* pPlayer_2;
extern void* imp_strcpy_s;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadManager_GetPlayerLocationName(char* self, char* apLocationName)
{
    char* value1 = pPlayer_2;
    char* result2 = TESObjectREFR_GetMapNameForLocation(value1);
    char* result3 = BGSLocalizedString_QString(result2);
    reinterpret_cast<void (*)(char*, uint32_t, char*)>(imp_strcpy_s)(apLocationName, 0x104, result3);
}
}   // namespace ns_BGSSaveLoadManager_GetPlayerLocationName

// @f4 0x140cefd90  game/savegame/BGSSaveLoadManager.cpp:3720
namespace ns_BGSSaveLoadManager_GetPlayTimeString {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

extern const char* sMenuDispalyDayAbbreviation_uValue_str;
extern const char* sMenuDispalyHourAbbreviation_uValue_str;
extern const char* sMenuDispalyMinuteAbbreviation_uValue_str;
extern const char* sMenuDispalyDays_uValue_str;
extern const char* sMenuDispalyHours_uValue_str;
extern const char* sMenuDispalyMinutes_uValue_str;

struct PlayTimeHolder
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00;
    uint64_t lastTick;      // C08
    uint64_t playTimeMs;    // C10
    uint64_t unkC18, unkC20, unkC28, unkC30, unkC38, unkC40, unkC48, unkC50;
    uint64_t unkC58, unkC60, unkC68, unkC70, unkC78, unkC80, unkC88, unkC90;
    uint64_t unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8, unkCD0;
    uint64_t unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10;
    uint64_t unkD18, unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50;
    uint64_t unkD58, unkD60, unkD68, unkD70, unkD78, unkD80, unkD88, unkD90;
    uint64_t unkD98, unkDA0, unkDA8, unkDB0, unkDB8, unkDC0, unkDC8, unkDD0;
    uint64_t unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint16_t unkE00;
    uint8_t flagsE02;


    bool IsTimerPaused() const { return (flagsE02 & 0x20) != 0; }

    void ResetTick()
    {
        if (!IsTimerPaused())
            lastTick = GetTickCount64();
    }

    void UpdatePlayTime()
    {
        if (!IsTimerPaused())
        {
            playTimeMs += GetTickCount64() - lastTick;
            ResetTick();
        }
    }
};

extern PlayTimeHolder* pPlayer_2;

struct PlayTimeFormatter
{
    void FormatPlayTime(char* buffer);
};

// Writes the accumulated play time as days, hours and minutes.
void PlayTimeFormatter::FormatPlayTime(char* apPlayTimeString)  // src: reasoned name, formats the accumulated play time
{
    PlayTimeHolder* holder = pPlayer_2;
    holder->UpdatePlayTime();

    uint64_t ms = holder->playTimeMs;
    uint64_t days = ms / 86400000;
    ms %= 86400000;
    uint64_t hours = ms / 3600000;
    ms %= 3600000;
    uint64_t minutes = ms / 60000;

    FormatTextBuffer(apPlayTimeString, 260, "%u%s.%u%s.%u%s.%u%s.%u%s.%u%s",
        (unsigned int)days, sMenuDispalyDayAbbreviation_uValue_str,
        (unsigned int)hours, sMenuDispalyHourAbbreviation_uValue_str,
        (unsigned int)minutes, sMenuDispalyMinuteAbbreviation_uValue_str,
        (unsigned int)days, sMenuDispalyDays_uValue_str,
        (unsigned int)hours, sMenuDispalyHours_uValue_str,
        (unsigned int)minutes, sMenuDispalyMinutes_uValue_str);
}
}   // namespace ns_BGSSaveLoadManager_GetPlayTimeString

// @f4 0x140cefed0  game/savegame/BGSSaveLoadManager.cpp:3740
namespace ns_BGSSaveLoadManager_GetPlayTimeStringNice {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

struct GameTimer
{
    char pad00[0xc08];
    unsigned __int64 uiLastTick;        // 0xc08
    unsigned __int64 uiPlayTimeMS;      // 0xc10
    char padc18[0xe02 - 0xc18];
    uint8_t ucFlags;                    // 0xe02
};

extern GameTimer* pPlayer_2;

class BGSSaveLoadManager
{
public:
    void GetPlayTimeStringNice(char* apPlayTimeString);
};

// src: PC_PDB_2019 0x140cefed0
void BGSSaveLoadManager::GetPlayTimeStringNice(char* apPlayTimeString)
{
    GameTimer* timer = pPlayer_2;
    if (!(timer->ucFlags & 0x20))
    {
        timer->uiPlayTimeMS += GetTickCount64() - timer->uiLastTick;
        if (!(timer->ucFlags & 0x20))
            timer->uiLastTick = GetTickCount64();
    }
    unsigned __int64 ms = timer->uiPlayTimeMS;
    unsigned __int64 days = ms / 86400000;
    ms -= days * 86400000;
    unsigned __int64 hours = ms / 3600000;
    ms -= hours * 3600000;
    unsigned __int64 minutes = ms / 60000;
    BSsprintf(apPlayTimeString, 0x104, "%02u%02u%02u", (unsigned int)days, (unsigned int)hours, (unsigned int)minutes);
}
}   // namespace ns_BGSSaveLoadManager_GetPlayTimeStringNice

// @f4 0x140ceffc0  game/savegame/BGSSaveLoadManager.cpp:3757
namespace ns_BGSSaveLoadManager_GetCreationTimeStringNice {
class BGSSaveLoadManager;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct _FILETIME { uint32_t lo; uint32_t hi; };
struct SYSTEMTIME_ {
    uint16_t wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const _FILETIME*, SYSTEMTIME_*);

void BGSSaveLoadHeader_GetFileCreationDate(_FILETIME* out);

void BGSSaveLoadManager_GetCreationTimeStringNice(BGSSaveLoadManager* unused, char* apPlayTimeString)
{
    _FILETIME UTCFileTime;
    SYSTEMTIME_ sytemTime;
    BGSSaveLoadHeader_GetFileCreationDate(&UTCFileTime);
    FileTimeToSystemTime(&UTCFileTime, &sytemTime);
    FormatTextBuffer(apPlayTimeString, 0x104, "%u%02u%02u%02u%02u%02u", sytemTime.wYear, sytemTime.wMonth, sytemTime.wDay, sytemTime.wHour, sytemTime.wMinute, sytemTime.wSecond);
}
}   // namespace ns_BGSSaveLoadManager_GetCreationTimeStringNice

// @f4 0x140cf0050  game/savegame/BGSSaveLoadManager.cpp:2872
namespace ns_BGSSaveLoadManager_HasMostRecentSaveGame {
struct BGSSaveLoadManager
{
    bool BGSSaveLoadManager_HasMostRecentSaveGame() const;

    uint8_t unk00[0x60];
    void* pMostRecentSaveGame; // 0x60
};

// Whether the field is set.
bool BGSSaveLoadManager::BGSSaveLoadManager_HasMostRecentSaveGame() const
{
    return pMostRecentSaveGame ? true : false;
}
}   // namespace ns_BGSSaveLoadManager_HasMostRecentSaveGame

// @f4 0x140cf0060  game/savegame/BGSSaveLoadManager.cpp:2885
#pragma push_macro("LocalMemoryManager")
namespace ns_BGSSaveLoadManager_SetMostRecentSaveGame {
// addr: 0x140cf0060
// src: reasoned from PC_PDB_2019 0x140cf0060 (BGSSaveLoadManager::SetMostRecentSaveGame)

#define LocalMemoryManager MemoryManager

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class LocalMemoryManager {
public:
    static LocalMemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<LocalMemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

struct BGSSaveLoadFileEntry;

class BGSSaveLoadManager {
public:
    void* pEventSinkVTable;              // 0x00
    void* SaveGameListA[3];              // 0x08
    bool bIsSaveListBuilt;               // 0x20
    unsigned int iSaveGameCount;         // 0x24
    unsigned int iCurrentSaveGameNumber; // 0x28
    unsigned int uiReserved;             // 0x2c
    unsigned __int64 SaveGameListBuildID;// 0x30
    unsigned int uiCurrentAutoSaveNumber;// 0x38
    bool bSimulatedMode;                 // 0x3c
    bool bAutosaveDisabledForDiskspace;  // 0x3d
    unsigned int uiQueuedTasks;          // 0x40
    unsigned int SaveOperationDelayCounter; // 0x44
    BGSSaveLoadFileEntry* pQueuedEntryToLoad; // 0x48
    unsigned __int64 uiLastSaveTime;     // 0x50
    bool bSavingAllowed;                 // 0x58
    char* pMostRecentSaveGame;           // 0x60
    int iMostRecentSaveGameDeviceID;     // 0x68

    // SetMostRecentSaveGame
    void BGSSaveLoadManager_SetMostRecentSaveGame(const char* apSaveFileName, int aiDeviceID);
};

void BGSSaveLoadManager::BGSSaveLoadManager_SetMostRecentSaveGame(const char* apSaveFileName, int aiDeviceID)
{
    ScopedMemoryContext memoryContext(0x58);
    if (apSaveFileName)
    {
        char* pOldName = pMostRecentSaveGame;
        if (pOldName == apSaveFileName)
            return;
        LocalMemoryManager::GetSingleton().Deallocate(pOldName, false);
        size_t uiLength = strlen(apSaveFileName) + 1;
        pMostRecentSaveGame = (char*)LocalMemoryManager::GetSingleton().Allocate(uiLength, 0, false);
        strcpy_s(pMostRecentSaveGame, uiLength, apSaveFileName);
        iMostRecentSaveGameDeviceID = aiDeviceID;
    }
}
}   // namespace ns_BGSSaveLoadManager_SetMostRecentSaveGame
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140cf0170  game/savegame/BGSSaveLoadManager.cpp:2903
namespace ns_BGSSaveLoadManager_LoadMostRecentSaveGame {
bool LoadGameJob_Run(char*, char*, uint32_t, uint32_t, uint8_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BGSSaveLoadManager_LoadMostRecentSaveGame(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x60));
    if (value1 == 0) {
        return false;
    }
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x68));
    bool result3 = LoadGameJob_Run(self, value1, value2, 0, 0x1, 0x0);
    return result3;
}
}   // namespace ns_BGSSaveLoadManager_LoadMostRecentSaveGame

// @f4 0x140cf01b0  game/savegame/BGSSaveLoadManager.cpp:4016
namespace ns_BGSSaveLoadManager_ExecuteSystemUtilitySave {
struct BGSSaveLoadManager;
struct SaveStream;
struct SaveFile;
struct Details;
struct SaveJob;
struct Allocator;
struct Platform;
extern Allocator MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(Allocator*,unsigned*);
extern void* MemoryManager_Allocate(Allocator*,size_t,unsigned,bool);
extern void MemoryManager_Deallocate(Allocator*,void*,bool),MemoryManager_CleanCompactingStore(Allocator*,bool);
inline Allocator* Heap() {
    if (MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}
struct FileOps {
    void* base[8]; size_t (*Length)(SaveFile*);
    void* accessors[9]; void (*Seek)(SaveFile*,size_t);
};
struct ImageInfo { unsigned width,height,format; void* pixels; };
struct SaveFile {
    FileOps* ops; char header[0x1a8];
    char filename[256]; bool replace;
    char title[128],description[1024];
    char player[0x11f]; ImageInfo primary;
    char thumbnail[0x200]; ImageInfo secondary;
    size_t state;
    void (*callback)();
};
struct SaveJob { char archive[0x108]; SaveFile* file; };
struct Details {
    char fields[0x18]; const char* location;
    char gameData[0x44]; bool resolved;
    const char* Location();
};
extern void BGSSaveLoadFileEntry_LoadData(Details*);
inline const char* Details::Location() {if(!location) BGSSaveLoadFileEntry_LoadData(this); return location;}
struct SaveRequest { unsigned kind; SaveJob* job; size_t flags; void* name; };
struct SaveQueue { virtual ~SaveQueue(); virtual bool Push(SaveRequest*); };
struct BGSSaveLoadManager {
    char header[0x28]; int pending;
    char counters[0xc]; unsigned autoSlot;
    char gameInfo[0x94]; uint64_t player;
    char headerData[0x58]; SaveJob* active; bool done;
    char flags[0x2f]; ImageInfo secondary,primary;
    char background[0xc0]; void* event;
    char scheduling[0x20]; SaveQueue queue;
    bool ExecuteSystemUtilitySave(int type,bool background);
};
struct BSSaveDataSystemUtility {
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize(); virtual void Destroy(); virtual void FillPlayerIDNameMap(); virtual void CreateUtilFile(); virtual void GetSaveDataEntries(); virtual void GetMostRecentSaveDataEntry(); virtual void FormatSaveDataName();
    virtual void Save(SaveFile*);
    char backing[0x248]; unsigned busy,failed;
};
extern Platform* BSSystemUtility_QInstance();
extern BSSaveDataSystemUtility* BSSaveDataSystemUtility_QInstance();
inline BSSaveDataSystemUtility* Service() { BSSystemUtility_QInstance(); return BSSaveDataSystemUtility_QInstance(); }
extern void BSSystemUtility_SetLostFocus(Platform*,bool);
extern void BGSSaveLoadManager_GenerateSaveFileName(BGSSaveLoadManager*,char*,unsigned,int),BGSSaveLoadManager_StartSaveGame(BGSSaveLoadManager*),BGSSaveLoadManager_EndSaveGame(BGSSaveLoadManager*);
extern void* pSaveLoadGame;
extern void BGSSaveLoadGame_CleanupExpiredData(void*);
extern SaveJob* BGSSaveLoadFile_ctor(void*,const char*,bool,unsigned);
extern void BGSSaveLoadFile_SetSaveFileName(SaveJob*,const char*),BGSSaveLoadFile_dtor(SaveJob*);
extern unsigned char BGSSaveLoadManager_SaveGameOnMemory(BGSSaveLoadManager*,SaveJob*,int,bool,bool);
extern void BGSSaveLoadFileEntry_ctor(Details*,const char*,unsigned),BGSSaveLoadHeader_LoadHeaderData(SaveJob*,Details*),BGSSaveLoadFileEntry_dtor(Details*);
extern const char *BGSSaveLoadFileEntry_GetPlayTime(Details*),*BGSSaveLoadFileEntry_GetPlayerName(Details*);
extern unsigned BGSSaveLoadFileEntry_GetPlayerLevel(Details*);
extern const char str_08X[]; // "%08X"
extern const char str_SAVE_PLAYER[]; // "-SAVE-PLAYER-"
extern const char str_SAVE_EXIT[]; // "-SAVE-EXIT"
extern const char str_s_s_9[]; // "%s-%s"
extern const char str_SAVE_QUICK[]; // "-SAVE-QUICK"
extern const char str_SAVE_AUTO[]; // "-SAVE-AUTO"
extern const char str_s_u_s[]; // "%s%u-%s"
extern const char str_s_s_10[]; // "%s  %s"
extern const char str_Location[]; // "Location"
extern const char str_empty[],str_S[],str_M_2[],str_s_s_u_s_s[],str_BGSSaveLoadManager_ExecuteSystemUtilityS[];
extern unsigned SurvivalSaveFlag,ModdedSaveFlag;
extern const char *sExitsaveAbbrev_uValue_str,*sQuicksaveAbbrev_uValue_str,*sAutosaveAbbrev_uValue_str,*sPlayTime_uValue_str,*sDefaultPlayerName_uValue_str,*sLevelAbbrev_uValue_str;
extern bool TES_bLoadingMenuOpen;
extern void BGSSaveLoadManager_SysUtilSaveCompleteCallback(),BSprintf(const char*);
extern int FormatTextBuffer(char*,size_t,const char*,...);
extern void BSFixedString_ctor(void*),BSFixedString_dtor(void*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

// src: save prefixes for player, auto, quick and exit saves.
bool BGSSaveLoadManager::ExecuteSystemUtilitySave(int aSaveCategory,bool abForcedSave) {
    if(Service()->busy) return false;
    if(aSaveCategory==1) abForcedSave=true;
    else if(!abForcedSave) BSSystemUtility_SetLostFocus(BSSystemUtility_QInstance(),true);
    char cdisplayName[260];
    BGSSaveLoadManager_GenerateSaveFileName(this,cdisplayName,0,aSaveCategory);
    BGSSaveLoadManager_StartSaveGame(this);
    BGSSaveLoadGame_CleanupExpiredData(pSaveLoadGame);
    void* memory=MemoryManager_Allocate(Heap(),0x118,0,false);
    SaveJob* job=memory?BGSSaveLoadFile_ctor(memory,cdisplayName,true,0x2800):0;
    BGSSaveLoadFile_SetSaveFileName(job,cdisplayName);
    SaveFile* file=job->file;
    active=job;
    done=false;
    bool success=false;
    if(BGSSaveLoadManager_SaveGameOnMemory(this,job,-1,false,true)==1) {
        file->ops->Seek(file,file->ops->Length(file));
        Details entry;
        BGSSaveLoadFileEntry_ctor(&entry,str_empty,0);
        BGSSaveLoadHeader_LoadHeaderData(job,&entry);
        entry.resolved=true;
        char pplayerID[16];
        FormatTextBuffer(pplayerID,sizeof(pplayerID),str_08X,this->player);
        if((this->player>>32)&SurvivalSaveFlag) strcat_s(pplayerID,sizeof(pplayerID),str_S);
        if((this->player>>32)&ModdedSaveFlag) strcat_s(pplayerID,sizeof(pplayerID),str_M_2);
        switch(aSaveCategory) {
        case 1:
            FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_u_s,str_SAVE_AUTO,autoSlot,pplayerID);
            strcpy_s(file->filename,sizeof(file->filename),cdisplayName);
            file->replace=true;
            break;
        case 2:
            FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_s_9,str_SAVE_QUICK,pplayerID);
            strcpy_s(file->filename,sizeof(file->filename),cdisplayName);
            file->replace=true;
            break;
        case 3:
            FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_s_9,str_SAVE_EXIT,pplayerID);
            strcpy_s(file->filename,sizeof(file->filename),cdisplayName);
            file->replace=true;
            break;
        default: strcpy_s(file->filename,sizeof(file->filename),str_SAVE_PLAYER); break;
        }

        const char* location=entry.Location();
        size_t length=location?strlen(entry.Location()):0;
        if(length) {
            switch(aSaveCategory) {
            case 1:
                FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_s_10,sAutosaveAbbrev_uValue_str,entry.Location());
                strcpy_s(file->title,sizeof(file->title),cdisplayName);
                break;
            case 2:
                FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_s_10,sQuicksaveAbbrev_uValue_str,entry.Location());
                strcpy_s(file->title,sizeof(file->title),cdisplayName);
                break;
            case 3:
                FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_s_10,sExitsaveAbbrev_uValue_str,entry.Location());
                strcpy_s(file->title,sizeof(file->title),cdisplayName);
                break;
            default: strcpy_s(file->title,sizeof(file->title),entry.Location()); break;
            }
        } else strcpy_s(file->title,sizeof(file->title),str_Location);
        const char* time=BGSSaveLoadFileEntry_GetPlayTime(&entry)?BGSSaveLoadFileEntry_GetPlayTime(&entry):sPlayTime_uValue_str;
        const char* player=BGSSaveLoadFileEntry_GetPlayerName(&entry)?BGSSaveLoadFileEntry_GetPlayerName(&entry):sDefaultPlayerName_uValue_str;
        const char* label=sLevelAbbrev_uValue_str;
        unsigned level=BGSSaveLoadFileEntry_GetPlayerLevel(&entry);
        FormatTextBuffer(cdisplayName,sizeof(cdisplayName),str_s_s_u_s_s,player,label,level,sPlayTime_uValue_str,time);
        strcpy_s(file->description,sizeof(file->description),cdisplayName);
        file->primary.width=primary.width;
        file->primary.height=primary.height;
        file->primary.format=primary.format;
        file->primary.pixels=primary.pixels;
        file->secondary.width=secondary.width;
        file->secondary.height=secondary.height;
        file->secondary.format=secondary.format;
        file->secondary.pixels=secondary.pixels;
        file->callback=BGSSaveLoadManager_SysUtilSaveCompleteCallback;
        if(abForcedSave==1) {
            SaveRequest request;
            request.kind=0; request.job=0; request.flags=0;
            BSFixedString_ctor(&request.name);
            request.kind=2; request.job=active;
            while(!queue.Push(&request)) {}
            SetEvent(event);
            if(TES_bLoadingMenuOpen || aSaveCategory==3) while(Service()->busy) Sleep(100);
            BSFixedString_dtor(&request.name);
        } else {
            Service()->Save(file);
            if(Service()->failed) --pending;
        }
        success=true;
        BGSSaveLoadFileEntry_dtor(&entry);
    } else {
        BSprintf(str_BGSSaveLoadManager_ExecuteSystemUtilityS);
        active=0;
        BGSSaveLoadFile_dtor(job);
        MemoryManager_Deallocate(Heap(),job,false);
    }
    MemoryManager_CleanCompactingStore(Heap(),false);
    BGSSaveLoadManager_EndSaveGame(this);
    return success;
}
}   // namespace ns_BGSSaveLoadManager_ExecuteSystemUtilitySave

// @f4 0x140cf0ab0  game/savegame/BGSSaveLoadManager.cpp:4316
namespace ns_BGSSaveLoadManager_ExecuteLoadGameFromSystemUtilityData {
class MemoryManager {
public:
    void MemoryManager_CleanCompactingStore(bool flag);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern const char str_BGSSaveLoadManager_SysUtilLoadCompleteCa[];
void BSprintf(const char* message);

class BGSSaveLoadFile;
struct BGSSaveLoadManager {
    bool BGSSaveLoadManager_ExecuteLoadGameFromSystemUtilityData(bool flag);
    void Main_DoBeforeNewOrLoad();
    bool LoadGameJob_Run(void* file, int32_t slot, void* extra, bool notify, bool flag);
    void BGSSaveLoadManager_CleanUpSaveLoadFile();

    uint8_t unk000[0x130];
    BGSSaveLoadFile* pSaveLoadFile;
    uint8_t bReturnedFromSysUtil;
    uint8_t bSysUtilLoadDataComplete;
};

// Finishes a pending save.
bool BGSSaveLoadManager::BGSSaveLoadManager_ExecuteLoadGameFromSystemUtilityData(bool abIgnoreMissingContent) {
    if (bSysUtilLoadDataComplete == 1) {
    bSysUtilLoadDataComplete = 0;
    Main_DoBeforeNewOrLoad();
    bool saved = LoadGameJob_Run(pSaveLoadFile, -1, 0, true, abIgnoreMissingContent);
    if (!saved) {
        BSprintf(str_BGSSaveLoadManager_SysUtilLoadCompleteCa);
    }
    BGSSaveLoadManager_CleanUpSaveLoadFile();
    GetMemoryManager()->MemoryManager_CleanCompactingStore(false);
    return saved;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadManager_ExecuteLoadGameFromSystemUtilityData

// @f4 0x140cf0b60  game/savegame/BGSSaveLoadManager.cpp:4390
namespace ns_BGSSaveLoadManager_ExecuteSystemUtilityDelete {
struct Obj
{
    void** m_pVt;
};

typedef void (*VFunc)(Obj* self, int arg);

struct BGSSaveLoadManager
{
    uint8_t  m_auGap00[0x7c];
    uint32_t PlayerIDNameMap_uiSize;   // 0x7c
    uint32_t PlayerIDNameMap_uiFree;   // 0x80
    bool ExecuteSystemUtilityDelete();
};

extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSSystemUtility_SetLostFocus(void* p, bool b);
extern "C" Obj* BSSaveDataSystemUtility_QInstance();

bool BGSSaveLoadManager::ExecuteSystemUtilityDelete()
{
    int n = PlayerIDNameMap_uiSize - PlayerIDNameMap_uiFree;
    if (n)
    {
        BSSystemUtility_SetLostFocus(BSSystemUtility_QInstance(), 1);
        Obj* b = BSSaveDataSystemUtility_QInstance();
        ((VFunc)b->m_pVt[0xa])(b, 0);
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_ExecuteSystemUtilityDelete

// @f4 0x140cf1220  game/savegame/BGSSaveLoadManager.cpp:3780
namespace ns_BGSSaveLoadManager_QueueSaveLoadTask {
extern "C" int LoadingMenu_uiLoadGameLevel;
extern "C" float LoadingMenu_fLoadGameLevelProgress;
extern "C" float LoadingMenu_fLoadGameLevelThreshold;
extern "C" void* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern "C" char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent[16];
extern "C" const char str_empty[];

extern "C" void* BSSaveDataSystemUtility_QInstance();
extern "C" bool BSSaveDataSystemUtility_GetCanSave(void* self);
extern "C" void BGSSaveLoadFileEntry_ctor(void* self, const char* name, int flags);
extern "C" void BGSSaveLoadHeader_LoadHeaderData(void* file, void* entry);
extern "C" void BGSSaveLoadFileEntry_LoadData(void* entry);
extern "C" int BGSSaveLoadFileEntry_GetPlayerLevel(void* entry);
extern "C" void BGSSaveLoadFileEntry_dtor(void* entry);
extern "C" bool BGSSaveLoadManager_IsSavingAllowed(void* self);
extern "C" bool BGSSaveLoadManager_IsLoadingAllowed(void* self);
extern "C" void* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(void* self, void* p);
extern "C" void BSTEventSource_SaveLoadMessageTypeEvent_Notify(void* self, void* msg);

struct FileEntry
{
    char pad0[0x3c];
    float f1;
    float f2;
    char pad1[0x20];
    unsigned char flag;
};

struct Manager
{
    char pad0[0x40];
    unsigned int flags;
    unsigned int state;
    char pad1[0xe8];
    void* file;
    void QueueTask(unsigned int task);
};

struct EventMsg
{
    int type;
    unsigned char flag;
};

// src: PC_PDB_2019 0x140cf1220
void Manager::QueueTask(unsigned int aeQueuedTask)
{
    Manager* self = this;
    EventMsg msg;
    if (aeQueuedTask == 0x80)
    {
        if (self->file)
        {
            void* util = BSSaveDataSystemUtility_QInstance();
            if (BSSaveDataSystemUtility_GetCanSave(util))
            {
                FileEntry entry;
                BGSSaveLoadFileEntry_ctor(&entry, str_empty, 0);
                BGSSaveLoadHeader_LoadHeaderData(self->file, &entry);
                entry.flag = 1;
                BGSSaveLoadFileEntry_LoadData(&entry);
                float f2 = entry.f2;
                float f1 = entry.f1;
                LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(&entry);
                LoadingMenu_fLoadGameLevelProgress = f1;
                LoadingMenu_fLoadGameLevelThreshold = f2;
                self->flags &= 0xfffffffe;
                self->state = 0;
                BGSSaveLoadFileEntry_dtor(&entry);
            }
        }
    }
    else if (aeQueuedTask == 1)
    {
        if (BGSSaveLoadManager_IsSavingAllowed(self))
            self->state = 3;
    }
    else if (aeQueuedTask == 0x10)
    {
        if (BGSSaveLoadManager_IsLoadingAllowed(self))
        {
            msg.type = 2;
            msg.flag = 1;
            void* src = BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
            if (!src)
            {
                src = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
                BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = src;
            }
            BSTEventSource_SaveLoadMessageTypeEvent_Notify((char*)src + 0x10, &msg);
        }
    }
    self->flags |= aeQueuedTask;
}
}   // namespace ns_BGSSaveLoadManager_QueueSaveLoadTask

// @f4 0x140cf1390  game/savegame/BGSSaveLoadManager.cpp:3817
namespace ns_BGSSaveLoadManager_QueueBuildSaveGameList {
struct Queue {
    virtual void v0();
    virtual bool Push(void* msg);
};

struct Message {
    uint32_t type;
    uint64_t a;
    uint64_t b;
    BSFixedString str;
};

struct BGSSaveLoadManager {
    uint8_t pad0[0x40];
    uint32_t uiQueuedTasks;
    uint8_t pad1[0x258 - 0x44];
    void* SaveLoadTasksThread_HaveTask;
    uint8_t pad2[0x280 - 0x260];
    Queue SaveLoadTasksThread_AsyncSaveLoadOperationQueue;
    void QueueBuildSaveGameList(void* arg);
};

extern int (__stdcall *imp_SetEvent)(void* h);

void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

void BGSSaveLoadManager::QueueBuildSaveGameList(void* apTaskFinishedCB)
{
    uiQueuedTasks |= 0x1000;
    Message request;
    request.type = 0;
    request.a = 0;
    request.b = 0;
    BSFixedString_ctor(&request.str);
    request.a = 0;
    request.type = 4;
    request.b = (uint64_t)apTaskFinishedCB;
    while (!SaveLoadTasksThread_AsyncSaveLoadOperationQueue.Push(&request))
    {
    }
    imp_SetEvent(SaveLoadTasksThread_HaveTask);
    BSFixedString_dtor(&request.str);
}
}   // namespace ns_BGSSaveLoadManager_QueueBuildSaveGameList

// @f4 0x140cf1430  game/savegame/BGSSaveLoadManager.cpp:3829
namespace ns_BGSSaveLoadManager_QueueCheckAvailableDiskSpace {
struct Queue {
    virtual void v0();
    virtual bool Push(void* msg);
};

struct Message {
    uint32_t type;
    uint64_t a;
    uint64_t b;
    BSFixedString str;
};

struct BGSSaveLoadManager {
    uint8_t pad0[0x40];
    uint32_t uiQueuedTasks;
    uint8_t pad1[0x258 - 0x44];
    void* SaveLoadTasksThread_HaveTask;
    uint8_t pad2[0x280 - 0x260];
    Queue SaveLoadTasksThread_AsyncSaveLoadOperationQueue;
    void QueueCheckAvailableDiskSpace();
};

extern "C" __declspec(dllimport) unsigned long __stdcall SetEvent(void* h);

void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

void BGSSaveLoadManager::QueueCheckAvailableDiskSpace()
{
    Message request;
    request.type = 0;
    request.a = 0;
    request.b = 0;
    BSFixedString_ctor(&request.str);
    request.a = 0;
    request.type = 8;
    request.b = 0;
    while (!SaveLoadTasksThread_AsyncSaveLoadOperationQueue.Push(&request))
    {
    }
    SetEvent(SaveLoadTasksThread_HaveTask);
    BSFixedString_dtor(&request.str);
}
}   // namespace ns_BGSSaveLoadManager_QueueCheckAvailableDiskSpace

// @f4 0x140cf18c0  game/savegame/BGSSaveLoadManager.cpp:2919
namespace ns_BGSSaveLoadManager_FillPlayerIDNameMap {
uint32_t BGSSaveLoadManager_BuildSaveGameList(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadManager_FillPlayerIDNameMap(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x7C));
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x80));
    if (value1 == value2) {
        return BGSSaveLoadManager_BuildSaveGameList(self, 0);
    }
    return value1;
}
}   // namespace ns_BGSSaveLoadManager_FillPlayerIDNameMap

// @f4 0x140cf18e0  game/savegame/BGSSaveLoadManager.cpp:2935
namespace ns_BGSSaveLoadManager_ClearPlayerIDNameMap {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedSlot {
    uint64_t unk00;
    BSFixedString name;
    void* value;
};

void BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString(NamedSlot* slot, BSFixedString* name);

struct BGSSaveLoadManager {
    uint8_t unk00[0x7c];
    uint32_t PlayerIDNameMap_uiSize;
    uint32_t PlayerIDNameMap_uiFree;
    uint32_t PlayerIDNameMap_uiLastFree;
    uint8_t unk88[0x10];
    NamedSlot* PlayerIDNameMap_pTable;

    void BGSSaveLoadManager_ClearPlayerIDNameMap();
};

// Releases every filled slot, then resets the two cursors to the slot count.
void BGSSaveLoadManager::BGSSaveLoadManager_ClearPlayerIDNameMap() {
    NamedSlot* slot = PlayerIDNameMap_pTable;
    if (slot) {
        uint32_t remaining = PlayerIDNameMap_uiSize;
        if (remaining) {
            do {
                --remaining;
                if (slot->value) {
                    BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString(slot, &slot->name);
                    slot->value = 0;
                    slot->name.~BSFixedString();
                }
                ++slot;
            } while (remaining);
        }
    } else {
        PlayerIDNameMap_uiSize = 0;
    }
    PlayerIDNameMap_uiFree = PlayerIDNameMap_uiSize;
    PlayerIDNameMap_uiLastFree = PlayerIDNameMap_uiSize;
}
}   // namespace ns_BGSSaveLoadManager_ClearPlayerIDNameMap

// @f4 0x140cf1980  game/savegame/BGSSaveLoadManager.cpp:4780
namespace ns_BGSSaveLoadManager_SetCurrentPlayerID {
class BGSSaveLoadManager;
extern "C" void* BSSaveDataSystemUtility_QInstance(void* self);

extern "C" void BGSSaveLoadManager_SetCurrentPlayerID(BGSSaveLoadManager* self, void* aPlayerID)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<void**>(p + 0xD0) != aPlayerID) {
        *reinterpret_cast<void**>(p + 0xD0) = aPlayerID;
        if (*reinterpret_cast<void**>(p + 0x30) != aPlayerID) {
            *reinterpret_cast<uint32_t*>(p + 0x28) = 0;
            *reinterpret_cast<uint32_t*>(p + 0x38) = 0;
        }
    }
    if (aPlayerID != *reinterpret_cast<void**>(p + 0xD8)) {
        *reinterpret_cast<void**>(p + 0xD8) = aPlayerID;
        void* result = BSSaveDataSystemUtility_QInstance(self);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x18) = aPlayerID;
    }
}
}   // namespace ns_BGSSaveLoadManager_SetCurrentPlayerID

// @f4 0x140cf19d0  game/savegame/BGSSaveLoadManager.cpp:4757
namespace ns_BGSSaveLoadManager_UpdateCurrentPlayerID {
struct InputManager;
struct ProcessLists;
struct ControlState;
extern InputManager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ProcessLists* pPlayer_2;
extern uint32_t ModdedSaveFlag;
extern uint32_t SurvivalSaveFlag;

bool TESDataHandler_CheckModsLoaded(InputManager* manager, bool flag);
int32_t PlayerCharacter_GetDifficultyLevel(ProcessLists* lists);
ControlState* BSSaveDataSystemUtility_QInstance();

struct ControlState {
    uint8_t unk00[0x18];
    uint64_t mask;
};

struct ControlMap {
    void BGSSaveLoadManager_UpdateCurrentPlayerID(bool notify);
    void BGSSaveLoadManager_BuildSaveGameList(uint64_t mask);

    uint8_t unk00[0x28];
    uint32_t pressed;
    uint32_t unk2c;
    uint64_t lastMask;
    uint32_t held;
    uint8_t unk3c[0x94];
    uint64_t mask;
    uint64_t sentMask;
};

// Refreshes the gamepad and combat bits of the control mask.
void ControlMap::BGSSaveLoadManager_UpdateCurrentPlayerID(bool abRebuildList) {
    uint64_t current = mask;
    if (!current) {
        return;
    }
    if (TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_TESDataHandler, true)) {
        current |= static_cast<uint64_t>(ModdedSaveFlag) << 32;
    } else {
        current &= ~(static_cast<uint64_t>(ModdedSaveFlag) << 32);
    }
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6) {
        current |= static_cast<uint64_t>(SurvivalSaveFlag) << 32;
    } else {
        current &= ~(static_cast<uint64_t>(SurvivalSaveFlag) << 32);
    }
    if (current != mask) {
        mask = current;
        if (lastMask != current) {
            pressed = 0;
            held = 0;
        }
        if (current != sentMask) {
            sentMask = current;
            BSSaveDataSystemUtility_QInstance()->mask = current;
        }
        if (abRebuildList) {
            BGSSaveLoadManager_BuildSaveGameList(current);
        }
    }
}
}   // namespace ns_BGSSaveLoadManager_UpdateCurrentPlayerID

// @f4 0x140cf1ab0  game/savegame/BGSSaveLoadManager.cpp:2943
namespace ns_BGSSaveLoadManager_GetDisplayPlayerName {
struct Member {
    uint64_t value;
};
struct BGSSaveLoadManager {
    uint8_t pad00[0x78];
    Member member;   // 78
    void GetDisplayPlayerName(void* item);
};
void BSTScatterTableBase_GetAtImpl_uint64_BSFixedString(Member* member, void* const* item);

void BGSSaveLoadManager::GetDisplayPlayerName(void* aPlayerID)
{
    if (aPlayerID != NULL)
    {
        BSTScatterTableBase_GetAtImpl_uint64_BSFixedString(&member, &aPlayerID);
    }
}
}   // namespace ns_BGSSaveLoadManager_GetDisplayPlayerName

// @f4 0x140cf1ae0  game/savegame/BGSSaveLoadManager.cpp:2952
namespace ns_BGSSaveLoadManager_ChangeDisplayPlayerID {
char* BSSaveDataSystemUtility_QInstance();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadManager_ChangeDisplayPlayerID(char* self, char* aNewID)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xD8));
    if (aNewID != value1) {
        *reinterpret_cast<char**>((self + 0xD8)) = aNewID;
        char* result2 = BSSaveDataSystemUtility_QInstance();
        *reinterpret_cast<char**>((result2 + 0x18)) = aNewID;
    }
}
}   // namespace ns_BGSSaveLoadManager_ChangeDisplayPlayerID

// @f4 0x140cf1b10  game/savegame/BGSSaveLoadManager.cpp:2994
namespace ns_BGSSaveLoadManager_CreateNewPlayerID {
extern "C" uint32_t BSRandom_UnsignedInt();
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);
extern "C" void* BSSaveDataSystemUtility_QInstance();

struct SaveFileEntry
{
    uint64_t key;
    uint8_t gap1[0x8];
    uint64_t next;
};

struct SaveFileEntryTable
{
    SaveFileEntry* find(uint64_t key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        SaveFileEntry* result = 0;
        if (entries) {
            uint32_t capacity = *(uint32_t*)((uint8_t*)this + 0xc);
            uint32_t mask = capacity - 1;
            SaveFileEntry* e = &entries[mask & hash];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = (SaveFileEntry*)e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    uint8_t pad70[0x88u - 0x70u];
    void* sentinel;
    uint8_t pad90[0x98u - 0x90u];
    SaveFileEntry* entries;
};

struct BGSSaveLoadManager
{
    void BGSSaveLoadManager_UpdateCurrentPlayerID(char flag);

    uint8_t pad0[0x28u];
    int32_t iCurrentSaveGameNumber;
    uint8_t pad2c[0x30u - 0x2cu];
    uint64_t SaveGameListBuildID;
    uint32_t uiCurrentAutoSaveNumber;
    uint8_t pad3c[0x70u - 0x3cu];
    SaveFileEntryTable PlayerIDNameMap;
    uint8_t padA0[0xd0u - 0xa0u];
    uint64_t CurrentPlayerID;
    uint64_t DisplayPlayerID;
    void CreateNewPlayerID();
};

void BGSSaveLoadManager::CreateNewPlayerID()
{
    uint64_t id = BSRandom_UnsignedInt();
    while (PlayerIDNameMap.find(id))
        id = BSRandom_UnsignedInt();

    if (CurrentPlayerID != id) {
        CurrentPlayerID = id;
        if (SaveGameListBuildID != id) {
            iCurrentSaveGameNumber = 0;
            uiCurrentAutoSaveNumber = 0;
        }
    }

    if (id != DisplayPlayerID) {
        DisplayPlayerID = id;
        *(uint64_t*)((uint8_t*)BSSaveDataSystemUtility_QInstance() + 0x18) = id;
    }

    BGSSaveLoadManager_UpdateCurrentPlayerID(false);
    DisplayPlayerID = 0;
}
}   // namespace ns_BGSSaveLoadManager_CreateNewPlayerID

// @f4 0x140cf1be0  game/savegame/BGSSaveLoadManager.cpp:2964
namespace ns_BGSSaveLoadManager_RemovePlayerID {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed) throw();
}


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    Entry* pEntries;
};

// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Size>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Hands the removed entry's value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        mapped_type* pValue;
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor) throw();

    // Removes the key and hands back its value; false when it is not there.
    bool GetAndRemove(const key_type& akKey, mapped_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        AlwaysMatchExtractValueFunctor kFunctor = { &arValue };
        return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
    }

    unsigned int uiPad00[3];
    unsigned int uiCapacity;      // 0x0c
    unsigned int uiFree;          // 0x10
    unsigned int uiGood;          // 0x14
    const entry_type* pSentinel;  // 0x18
    typename Traits::allocator_type kAllocator;   // 0x20
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSFixedString>: the table kernel at 0x8)
class PlayerIDNameMap
{
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned __int64>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> >
        Kernel;

    bool GetAndRemove(const unsigned __int64& akKey, BSFixedString& arValue) { return kKernel.GetAndRemove(akKey, arValue); }

    void* pUnknown00;
    Kernel kKernel;   // 0x08
};

// src: PC_PDB_2019 (BSSaveDataSystemUtility)
class BSSaveDataSystemUtility
{
public:
    static BSSaveDataSystemUtility& QInstance() throw();

    char cData00[0x18];
    unsigned __int64 uiPlayerID;   // 0x18 (name assumed)
};

// src: PC_PDB_2019 (BGSSaveLoadManager, 0x980 bytes; the fields used here)
class BGSSaveLoadManager
{
public:
    void RemovePlayerID(unsigned __int64 aID);

    char cData00[0x20];
    bool bIsSaveListBuilt;                  // 0x20
    char cData21[0x70 - 0x21];
    PlayerIDNameMap PlayerIDNameMap;        // 0x70
    char EditorIdLocationMap[0x30];         // 0xa0: BSTHashMap<BSFixedString, BSFixedString>
    unsigned __int64 CurrentPlayerID;       // 0xd0
    unsigned __int64 DisplayPlayerID;       // 0xd8
};

// Forgets a player ID (and its name); when it is the one on display, nothing is shown any more and the save list is rebuilt.
// src: PC_PDB_2019 0x140cf1be0
void BGSSaveLoadManager::RemovePlayerID(unsigned __int64 aID)
{
    BSFixedString unused;
    const unsigned __int64 uiID = aID;
    PlayerIDNameMap.GetAndRemove(aID, unused);
    if (uiID == DisplayPlayerID)
    {
        if (DisplayPlayerID)
        {
            DisplayPlayerID = 0;
            BSSaveDataSystemUtility::QInstance().uiPlayerID = 0;
        }
        bIsSaveListBuilt = false;
    }
}
}   // namespace ns_BGSSaveLoadManager_RemovePlayerID

// @f4 0x140cf1de0  game/savegame/BGSSaveLoadManager.cpp:4570
namespace ns_BGSSaveLoadManager_CleanUpSaveLoadFile {
struct SceneCache;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern void BGSSaveLoadFile_dtor(SceneCache* cache);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BGSSaveLoadManager {
    void BGSSaveLoadManager_CleanUpSaveLoadFile();

    unsigned char ownerState[0x130];
    SceneCache* pSaveLoadFile;
};

void BGSSaveLoadManager::BGSSaveLoadManager_CleanUpSaveLoadFile()
{
    SceneCache* oldCache = pSaveLoadFile;
    if (oldCache) {
        BGSSaveLoadFile_dtor(oldCache);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldCache, false);
        pSaveLoadFile = 0;
    }
}
}   // namespace ns_BGSSaveLoadManager_CleanUpSaveLoadFile

// @f4 0x140cf1e50  game/savegame/BGSSaveLoadManager.cpp:1906
namespace ns_BGSSaveLoadManager_StartSaveGame {
typedef uint64_t _func_5014(...);

extern __declspec(thread) void* CombatObjectSaveLoadManager_pInstance;

extern volatile uint64_t BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase;
extern uint64_t BSPathManager_QInstance_instance;
extern int BSPathManager_QInstance_local_static_guard;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern uint64_t BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern uint64_t BSTSingletonSDMBase_pinstanceS_GameVM;
extern void * BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent;
extern uint8_t * __restrict BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern uint64_t BSTSingletonSDMBase_pinstanceS_UIBlurManager;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_CombatObjectSharedSaveLoadManager;
extern uint64_t cBuffer_8_BGSSaveLoadManager;
extern uint64_t tes_2;
extern uint64_t TaskQueueInterface_pInstance;
extern uint64_t pIOManager_2;
extern unsigned char atexit_BSPathManager_QInstance_instance_address[];
extern uint64_t cBuffer_20;
extern int cBuffer_28_BGSSaveLoadManager;
extern uint64_t cBuffer_32_BGSSaveLoadManager;
extern uint64_t cBuffer_48_BGSSaveLoadManager;

extern "C" {
void BGSDynamicPersistenceManager_DemoteQueuedActors(void*);
uint64_t GridCellArray_PerformQueuedCellAttachDetach(int64_t a1,char a2);
void* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void*, void*);
void BSTEventSource_ClearQuickContainerEvent_Notify(void*, unsigned char*);
uint64_t TaskQueueInterface_ForceFlushQueues(int64_t *a1);
void UIBlurManager_StartSaveGame(int64_t a1);
int GameVM_FreezeAndWait(int64_t a1);
void GameVM_StartSaveLoad(int64_t a1);
uint64_t BSInputEnableManager_StartSaveLoad(int64_t a1);
void IOManager_Pause(int64_t a1);
void* BSPathManager_ctor(uint64_t);
void BSPathManager_Pause(uint64_t *a1);
}

void BGSSaveLoadManager_StartSaveGame(uint64_t self)
{
  GridCellArray_PerformQueuedCellAttachDetach(*(uint64_t *)(tes_2 + 0x18),1);
  if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
    BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
    BSPathManager_ctor((uint64_t)(&BSPathManager_QInstance_instance));
    atexit((void (__cdecl *)(void))((_func_5014 *)&atexit_BSPathManager_QInstance_instance_address));
  }
  BSPathManager_Pause(&BSPathManager_QInstance_instance);
  IOManager_Pause(pIOManager_2);
  GameVM_FreezeAndWait(BSTSingletonSDMBase_pinstanceS_GameVM);
  UIBlurManager_StartSaveGame(BSTSingletonSDMBase_pinstanceS_UIBlurManager);
  BGSDynamicPersistenceManager_DemoteQueuedActors((void *)(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager));
  if (BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager == (uint8_t *)0x0) {
    cBuffer_20 = 0;
    cBuffer_32_BGSSaveLoadManager = (uint64_t)(&BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase);
    cBuffer_28_BGSSaveLoadManager = 0;
    cBuffer_48_BGSSaveLoadManager = 0;
    CombatObjectSaveLoadManager_pInstance = (void*)&cBuffer_8_BGSSaveLoadManager;
    BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = (uint8_t *)(&BSTSingletonSDMOpStaticBuffer_cBuffer_CombatObjectSharedSaveLoadManager);
  }
  TaskQueueInterface_ForceFlushQueues((int64_t *)(TaskQueueInterface_pInstance));
  GameVM_StartSaveLoad(BSTSingletonSDMBase_pinstanceS_GameVM);
  BSInputEnableManager_StartSaveLoad(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
  unsigned char eventArg;
  memset(&eventArg, 0, 1);
  if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent == (void *)0x0) {
    BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent,(void *)(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10));
  }
  BSTEventSource_ClearQuickContainerEvent_Notify((void *)((int64_t)BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent + 0x10), &eventArg);
  return;
}
}   // namespace ns_BGSSaveLoadManager_StartSaveGame

// @f4 0x140cf1fa0  game/savegame/BGSSaveLoadManager.cpp:1950
namespace ns_BGSSaveLoadManager_EndSaveGame {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object* BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern __declspec(thread) void* CombatObjectSaveLoadManager_pInstance;
extern int BSPathManager_QInstance_local_static_guard;
extern unsigned char BSPathManager_QInstance_instance[];
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_UIBlurManager;
extern void* pIOManager_2;
void* BSTScatterTableBase_dtor_uint64_CombatObjectBase(void*, void*);
void* UIBlurManager_EndSaveGame(void*);
void* GameVM_EndSaveLoad(void*);
void* BSInputEnableManager_EndSaveLoad(void*);
void* IOManager_Resume(void*);
void* BSPathManager_ctor(void*);
void* BSPathManager_Resume(void*);
void* atexit_atonexit(void (*)());
void atexit_BSPathManager_QInstance_instance();

void BGSSaveLoadManager_EndSaveGame()
{
    IOManager_Resume(pIOManager_2);
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
        BSPathManager_ctor(BSPathManager_QInstance_instance);
        atexit_atonexit(atexit_BSPathManager_QInstance_instance);
    }
    BSPathManager_Resume(BSPathManager_QInstance_instance);
    UIBlurManager_EndSaveGame(BSTSingletonSDMBase_pinstanceS_UIBlurManager);
    GameVM_EndSaveLoad(BSTSingletonSDMBase_pinstanceS_GameVM);
    BSInputEnableManager_EndSaveLoad(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
    if (BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager != 0)
    {
        CombatObjectSaveLoadManager_pInstance = 0;
        BSTScatterTableBase_dtor_uint64_CombatObjectBase(&BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager->m10, BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager);
        BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
    }
}
}   // namespace ns_BGSSaveLoadManager_EndSaveGame

// @f4 0x140cf2060  game/savegame/BGSSaveLoadManager.cpp:1982
namespace ns_BGSSaveLoadManager_StartLoadGame {
struct BGSSaveLoadManager;
struct Object2;
struct Object3;
struct Object4;

struct BGSSaveLoadManager
{
    uint8_t pad0[0x40];
    int uiQueuedTasks; // +0x40
    void StartLoadGame();
};

struct Object2
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern Object2* BSTSingletonSDMBase_pinstanceS_VATS;
extern Object3* ImageSpaceManager_pInstance;
extern __declspec(thread) void* CombatObjectSaveLoadManager_pInstance;
extern int BSPathManager_QInstance_local_static_guard;
extern int Script_m_iButtonOwner;
extern int cBuffer_28_BGSSaveLoadManager;
extern int BSFadeNode_iFadeEnableCounter;
extern unsigned char Script_m_cButtonValue;
extern unsigned char BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase[];
extern unsigned char TaskQueueInterface_bActive;
extern unsigned char BSFadeNode_bFadeEnabled;
extern unsigned char BSFadeNode_bDrawFadingEnabled;
extern unsigned char BSPathManager_QInstance_instance[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatObjectSharedSaveLoadManager[];
extern unsigned char cBuffer_8_BGSSaveLoadManager[];
extern unsigned char Main_bGameSystemsShouldUpdate;
extern unsigned char appTimer[];
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern void* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
extern void* BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern void* cBuffer_20;
extern void* cBuffer_32_BGSSaveLoadManager;
extern void* cBuffer_48_BGSSaveLoadManager;
extern void* tes_2;
extern void* TaskQueueInterface_pInstance;

extern "C" {
void* ModelLoader_CancelAllFiles(void*);
void* TES_CancelMasterFileLoads(void*);
void* TES_ShowLoadingMenu(void*, int, int, int);
void* BGSDynamicPersistenceManager_DemoteQueuedActors(void*);
void* ScriptLocals_ClearOptimizations();
void* Script_ClearOptimizations();
void* TESTrapListener_Revert();
void* NavMeshObstacleManager_Update(void*);
void* TESWaterSystem_ResetWaterDisplacementSimulation(void*);
void* ImageSpaceEffectDepthOfField_DoStandard(void*);
void* SendHUDMessage_CloseHUD(void*);
void* PipboyDataManager_Clear(void*);
void* TaskQueueInterface_ForceFlushQueues(void*);
void* VATS_SetMode(void*, int);
void* VATS_QuitVATSPlayback(void*, unsigned char, int, int);
void* GameVM_FreezeAndWait(void*);
void* GameVM_StartSaveLoad(void*);
void* BSAudioManager_QInstance();
void* BSAudioManager_KillAll(void*, int, int);
void* BSTimer_SetGlobalTimeMultiplier(void*, float, unsigned char);
void* BSInputEnableManager_StartSaveLoad(void*);
void* UI_CloseAllMenus(void*);
void* BSPathManager_ctor(void*);
void* BSPathManager_Update(void*, int);
unsigned char BSPathManager_QIdle(void*);
void* BSPathManager_CancelCurrentPathsAndPause(void*);
void* DynamicNavmesh_RemoveNavmeshesForCreatedObjects(void*);
void* DynamicNavmesh_Update(void*);
void* DynamicNavmesh_ForceUpdate(void*);
void* MovementAvoidBoxManager_RemoveAllPendingOperations(void*, int);
}

void* atexit_atonexit(void (*)());
void atexit_BSPathManager_QInstance_instance();

void BGSSaveLoadManager::StartLoadGame()
{
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    void* result15;
    void* result16;
    void* result17;
    void* result18;
    void* result19;
    unsigned char result20;
    void* result21;
    void* result22;
    void* result23;
    void* result24;
    void* result25;
    void* result26;
    void* result27;
    void* result28;
    void* result29;
    void* result30;
    void* result31;
    void* result32;
    void* result33;
    void* result34;
    void* result35;
    BSFadeNode_bFadeEnabled = 0;
    BSFadeNode_bDrawFadingEnabled = 0;
    BSFadeNode_iFadeEnableCounter = 0;
    result = SendHUDMessage_CloseHUD(this);
    result2 = PipboyDataManager_Clear(BSTSingletonSDMBase_pinstanceS_PipboyDataManager);
    result3 = TaskQueueInterface_ForceFlushQueues(TaskQueueInterface_pInstance);
    TaskQueueInterface_bActive = 0;
    Main_bGameSystemsShouldUpdate = 1;
    result4 = GameVM_FreezeAndWait(BSTSingletonSDMBase_pinstanceS_GameVM);
    result5 = TES_CancelMasterFileLoads(tes_2);
    result6 = ModelLoader_CancelAllFiles(BSTSingletonSDMBase_pinstanceS_ModelLoader);
    Script_m_cButtonValue = 0xff;
    Script_m_iButtonOwner = 0;
    result7 = Script_ClearOptimizations();
    result8 = ScriptLocals_ClearOptimizations();
    result9 = BSAudioManager_QInstance();
    result10 = BSAudioManager_KillAll(result9, 0, 0x3e8);
    result11 = TESWaterSystem_ResetWaterDisplacementSimulation(BSTSingletonSDMBase_pinstanceS_TESWaterSystem);
    result12 = TESTrapListener_Revert();
    int flags = uiQueuedTasks;
    if ((((((signed char)flags) >= 0 && (flags & 0x40) == 0) && (flags & 4) == 0) && (flags & 0x100) == 0) && (flags & 0x8000) == 0)
    {
        result13 = UI_CloseAllMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    }
    else
    {
        result14 = TES_ShowLoadingMenu(tes_2, 0, 0, 0);
    }
    if (BSTSingletonSDMBase_pinstanceS_VATS->m40 != 0)
    {
        result15 = VATS_QuitVATSPlayback(BSTSingletonSDMBase_pinstanceS_VATS, 1, 0, 0);
        result16 = VATS_SetMode(BSTSingletonSDMBase_pinstanceS_VATS, VATS::VATS_MODE_NONE);
        result17 = BSTimer_SetGlobalTimeMultiplier(appTimer, 1.0f, 1);
    }
    do
    {
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
            result18 = BSPathManager_ctor(BSPathManager_QInstance_instance);
            result19 = atexit_atonexit(atexit_BSPathManager_QInstance_instance);
        }
        result20 = BSPathManager_QIdle(BSPathManager_QInstance_instance);
        if (result20 != 0)
        {
            goto L_1c1;
        }
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
            result21 = BSPathManager_ctor(BSPathManager_QInstance_instance);
            result22 = atexit_atonexit(atexit_BSPathManager_QInstance_instance);
        }
        result23 = BSPathManager_Update(BSPathManager_QInstance_instance, 0);
        result24 = NavMeshObstacleManager_Update(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager);
        result25 = DynamicNavmesh_Update(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
    } while (1);
    L_1c1: ;
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = BSPathManager_QInstance_local_static_guard | 1;
        result26 = BSPathManager_ctor(BSPathManager_QInstance_instance);
        result27 = atexit_atonexit(atexit_BSPathManager_QInstance_instance);
    }
    result28 = BSPathManager_CancelCurrentPathsAndPause(BSPathManager_QInstance_instance);
    result29 = DynamicNavmesh_RemoveNavmeshesForCreatedObjects(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
    result30 = DynamicNavmesh_ForceUpdate(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
    result31 = MovementAvoidBoxManager_RemoveAllPendingOperations(BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager, MovementAvoidBoxResultSignal::RESULT_FAIL);
    result32 = BGSDynamicPersistenceManager_DemoteQueuedActors(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
    if (BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager == 0)
    {
        cBuffer_32_BGSSaveLoadManager = BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase;
        cBuffer_20 = 0;
        cBuffer_28_BGSSaveLoadManager = 0;
        CombatObjectSaveLoadManager_pInstance = cBuffer_8_BGSSaveLoadManager;
        cBuffer_48_BGSSaveLoadManager = 0;
        BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = BSTSingletonSDMOpStaticBuffer_cBuffer_CombatObjectSharedSaveLoadManager;
    }
    result33 = GameVM_StartSaveLoad(BSTSingletonSDMBase_pinstanceS_GameVM);
    result34 = BSInputEnableManager_StartSaveLoad(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
    if (ImageSpaceManager_pInstance->m18->m30 != 0)
    {
        result35 = ImageSpaceEffectDepthOfField_DoStandard(ImageSpaceManager_pInstance->m18->m30);
    }
}
}   // namespace ns_BGSSaveLoadManager_StartLoadGame

// @f4 0x140cf2b00  game/savegame/BGSSaveLoadManager.cpp:2465
namespace ns_BGSSaveLoadManager_SaveGameHeader {
class BGSSaveLoadFile;
struct RefCounted {
    char pad[8];
    volatile long count;
};

struct BGSSaveLoadManager {
    char pad[0x198];
    RefCounted* spScreenshot;
    void SaveGameHeader(BGSSaveLoadFile* arg);
};

struct GlobalState {
    char pad[0x248];
    uint8_t flag;
};

struct GlobalBits {
    char pad[0x360];
    uint32_t bits;
};

extern GlobalBits* pSaveLoadGame;
extern GlobalState* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* appMain;
extern uint8_t BSGraphics_gRenderer;

extern "C" long _InterlockedIncrement(volatile long*);

extern void* InterfaceStrings_QFaderMenu(BGSSaveLoadManager*, void*);
extern bool UI_GetMenuOpen_BSFixedString(GlobalState*, void*);
extern void Interface3D_Renderer_DisableAll(bool);
extern void Interface3D_Renderer_DisableAll(bool, GlobalState*);
extern void Main_Swap(void*);
extern void BSThreadStagesManager_ResetThreadStages();
extern void BGSSaveLoadManager_BufferSceneScreenShot(BGSSaveLoadManager*);
extern void BGSSaveLoadHeader_SaveHeader(void*, RefCounted**);

void BGSSaveLoadManager::SaveGameHeader(BGSSaveLoadFile* apFile)
{
    pSaveLoadGame->bits |= 4;

    GlobalState* state = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    void* result = InterfaceStrings_QFaderMenu(this, apFile);
    if (UI_GetMenuOpen_BSFixedString(state, result)) {
        GlobalState* s = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        s->flag = (s->flag == 0);
        Interface3D_Renderer_DisableAll(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->flag == 0, s);

        BSGraphics_gRenderer = 1;
        Main_Swap(appMain);
        BSThreadStagesManager_ResetThreadStages();
        BGSSaveLoadManager_BufferSceneScreenShot(this);

        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->flag = (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->flag == 0);
        Interface3D_Renderer_DisableAll(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->flag == 0);
    }

    RefCounted* ref = spScreenshot;
    RefCounted* tmp = ref;
    if (ref) {
        _InterlockedIncrement(&ref->count);
    }
    tmp = ref;
    BGSSaveLoadHeader_SaveHeader(apFile, &tmp);
}
}   // namespace ns_BGSSaveLoadManager_SaveGameHeader

// @f4 0x140cf2c00  game/savegame/BGSSaveLoadManager.cpp:2495
namespace ns_BGSSaveLoadManager_LoadGameHeader {
extern __declspec(thread) unsigned etMemContextS;
struct SaveMemoryContext {
    unsigned previous;
    SaveMemoryContext() : previous(etMemContextS) { etMemContextS = 0x58; }
    ~SaveMemoryContext() { etMemContextS = previous; }
};
class BGSSaveLoadFileEntry {
public:
    BGSSaveLoadFileEntry(const char*, int);
    ~BGSSaveLoadFileEntry();
    char *pFileName, *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
    int iVersion;
    unsigned uiSaveGameNumber;
    int iPlayerLevel;
    float fLevelProgress, fLevelThreshold;
    unsigned iScreenshotWidth, iScreenshotHeight, iScreenshotOffset;
    unsigned FileTime[2], SaveTime[2];
    int iDeviceID;
    bool bLoaded, bCorrupt, NeedsSync;
    unsigned GetPlayerLevel();
    unsigned GetScreenShotsSize();
protected:
    void LoadData();
    friend class BGSSaveLoadManager;
};
class BGSSaveLoadHeader {
public:
    static void LoadHeaderData(BGSSaveLoadFile*, BGSSaveLoadFileEntry&);
};
extern unsigned LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress, LoadingMenu_fLoadGameLevelThreshold;
extern const int BGSSaveLoadHeader_CURRENT_MAJOR_VERSION, BGSSaveLoadHeader_LAST_COMPATIBLE_MAJOR_VERSION;
extern const char str_The_savegame_cannot_be_loaded_because_it[], str_OK[];
extern const char* sSaveGameGameVersionOutdated_uValue_str;
extern int FormatTextBuffer(char*, size_t, const char*, ...);
extern void BGSSaveLoadFile_SeekCurrent(BGSSaveLoadFile*, int);
struct BSIntrusiveRefCounted {
    unsigned uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned) = 0;
    static void* operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
namespace {
    class ObsoleteSaveCallback : public IMessageBoxCallback {
    public:
        virtual void operator()(unsigned);
    };
}
enum WARNING_TYPES { SaveLoadWarning = 6 };
class MessageMenuManager {
public:
    void Create(const char*, const char*, IMessageBoxCallback*, WARNING_TYPES,
                const char*, const char*, const char*, const char*, bool);
};
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
class BGSSaveLoadManager {
protected:
    bool LoadGameHeader(BGSSaveLoadFile*, bool) throw();
};

// src: PC_PDB_2019 0x140cf2c00
bool BGSSaveLoadManager::LoadGameHeader(BGSSaveLoadFile* apFile, bool aPushLevelInformationToLoadingMenu) throw() {
    SaveMemoryContext context;
    BGSSaveLoadFileEntry entry(apFile->pSaveFileName, 0);
    BGSSaveLoadHeader::LoadHeaderData(apFile, entry);
    entry.bLoaded = true;
    if (aPushLevelInformationToLoadingMenu) {
        entry.LoadData();
        float threshold = entry.fLevelThreshold;
        float progress = entry.fLevelProgress;
        LoadingMenu_uiLoadGameLevel = entry.GetPlayerLevel();
        LoadingMenu_fLoadGameLevelProgress = progress;
        LoadingMenu_fLoadGameLevelThreshold = threshold;
    }
    if (entry.iVersion <= BGSSaveLoadHeader_CURRENT_MAJOR_VERSION && entry.iVersion >= BGSSaveLoadHeader_LAST_COMPATIBLE_MAJOR_VERSION) {
        BGSSaveLoadFile_SeekCurrent(apFile, entry.GetScreenShotsSize());
        return true;
    }
    char pmessage[260];
    if (entry.iVersion < BGSSaveLoadHeader_CURRENT_MAJOR_VERSION)
        FormatTextBuffer(pmessage, sizeof(pmessage), str_The_savegame_cannot_be_loaded_because_it, entry.iVersion, BGSSaveLoadHeader_CURRENT_MAJOR_VERSION);
    else
        strcpy_s(pmessage, sizeof(pmessage), sSaveGameGameVersionOutdated_uValue_str);
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("Obsolete Save", pmessage, new ObsoleteSaveCallback, SaveLoadWarning,
                          str_OK, 0, 0, 0, false);
    return false;
}
}   // namespace ns_BGSSaveLoadManager_LoadGameHeader

// @f4 0x140cf3050  game/savegame/BGSSaveLoadManager.cpp:4750
namespace ns_BGSSaveLoadManager_SendSaveLoadMessageEvent {
class BGSSaveLoadManager;
extern "C" void* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent;
extern "C" void* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(void* a, void* b);
extern "C" void BSTEventSource_SaveLoadMessageTypeEvent_Notify(void* self, void* arg);

extern "C" void BGSSaveLoadManager_SendSaveLoadMessageEvent(BGSSaveLoadManager* self, uint32_t value)
{
    struct {
        uint32_t value;
        uint8_t flag;
    } arg;
    arg.value = value;
    arg.flag = 1;
    void* p = BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = p;
    }
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(static_cast<uint8_t*>(p) + 0x10, &arg);
}
}   // namespace ns_BGSSaveLoadManager_SendSaveLoadMessageEvent

// @f4 0x140cf30a0  game/savegame/BGSSaveLoadManager.cpp:4584
namespace ns_BGSSaveLoadManager_SysUtilSaveCompleteCallback {
// src: reasoned from the save and load cleanup, callback, and completion flag.
struct SaveLoadState {
    // Unidentified state preceding the completion fields.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    bool cleanupComplete;
    void (*completionCallback)(uint32_t result, const void* context);

    // Unidentified state between the callback and the buffer fields.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    uint32_t bufferCount;
    uint32_t : 32;
    uint64_t : 64;
    void* buffer;
};

// src: reasoned from the two values passed with the notification.
struct SaveLoadNotification {
    uint32_t kind;
    bool completed;
};

// src: reasoned from the embedded objects passed to initialization and dispatch.
struct SaveLoadNotificationSource {
    uint64_t : 64;
};

struct SaveLoadNotificationContext {
    uint64_t : 64;
};

struct SaveLoadNotificationRegistration {
    uint64_t : 64;
};

struct SaveLoadNotificationOwner {
    uint64_t : 64;
    uint64_t : 64;
    SaveLoadNotificationSource source;
};

struct SaveLoadContextOwner {
    uint64_t : 64;
    uint64_t : 64;
    SaveLoadNotificationContext context;
};

extern SaveLoadState* pSaveLoadManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern SaveLoadNotificationOwner* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern SaveLoadContextOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern SaveLoadNotificationRegistration BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void BGSSaveLoadManager_CleanUpSaveLoadFile(SaveLoadState* state);
void* BSSystemUtility_QInstance();
void BSSystemUtility_SetLostFocus(void* object, bool enabled);
SaveLoadNotificationOwner* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(SaveLoadNotificationRegistration* registration,
                                        SaveLoadNotificationContext* context);
void BSTEventSource_SaveLoadMessageTypeEvent_Notify(SaveLoadNotificationSource* source, const SaveLoadNotification* notification);

// src: reasoned from the buffer cleanup and completion notification.
void BGSSaveLoadManager_SysUtilSaveCompleteCallback(uint32_t aeResult, const void* apSaveDataFile)
{
    pSaveLoadManager->bufferCount = 0;
    void* buffer = pSaveLoadManager->buffer;
    if (buffer) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(buffer, false);
        pSaveLoadManager->buffer = 0;
    }

    BGSSaveLoadManager_CleanUpSaveLoadFile(pSaveLoadManager);
    BSSystemUtility_SetLostFocus(BSSystemUtility_QInstance(), false);

    if (pSaveLoadManager && pSaveLoadManager->completionCallback) {
        pSaveLoadManager->completionCallback(aeResult, apSaveDataFile);
    }

    if (pSaveLoadManager) {
        pSaveLoadManager->cleanupComplete = true;
    }

    SaveLoadNotification notification = {3, true};
    if (!BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->context);
    }
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->source, &notification);
}
}   // namespace ns_BGSSaveLoadManager_SysUtilSaveCompleteCallback

// @f4 0x140cf31d0  game/savegame/BGSSaveLoadManager.cpp:4674
namespace ns_BGSSaveLoadManager_SysUtilLoadCompleteCallback {
extern "C" void BGSSaveLoadManager_CleanUpSaveLoadFile(void* self);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSSystemUtility_SetLostFocus(void* owner, uint8_t mode);
extern "C" void* pSaveLoadManager;

struct Cls {
    uint8_t unk00[0x58];
    uint8_t unk58;
    uint8_t unk59[0xd7];
    void* unk130;
    uint8_t unk138;
    uint8_t unk139;
    uint8_t unk13a[0xe];
    void (*unk148)(int, void*);
};

struct Sub {
    uint8_t unk00[0x108];
    void* unk108;
};

struct Inner {
    uint8_t unk00[0xa80];
    uint8_t unk_a80;
};

extern "C" void BGSSaveLoadManager_SysUtilLoadCompleteCallback(int aeResult, void* apSaveDataFile)
{
    if (aeResult != BSSaveDataSystemUtility::RESULT_SUCCESS) {
        void* p = pSaveLoadManager;
        if (p != nullptr) {
            BGSSaveLoadManager_CleanUpSaveLoadFile(p);
        }
    } else {
        Cls* p = static_cast<Cls*>(pSaveLoadManager);
        if (p != nullptr) {
            p->unk139 = 1;
            Cls* q = static_cast<Cls*>(pSaveLoadManager);
            void* r = q->unk130;
            if (r != nullptr) {
                Sub* s = static_cast<Sub*>(r);
                void* t = s->unk108;
                if (t != nullptr) {
                    Inner* u = static_cast<Inner*>(t);
                    q->unk58 = u->unk_a80;
                }
            }
        }
    }
    void* owner = BSSystemUtility_QInstance();
    BSSystemUtility_SetLostFocus(owner, 0);
    Cls* p = static_cast<Cls*>(pSaveLoadManager);
    if (p != nullptr) {
        void (*cb)(int, void*) = p->unk148;
        if (cb != nullptr) {
            cb(aeResult, apSaveDataFile);
            p = static_cast<Cls*>(pSaveLoadManager);
        }
        if (p != nullptr) {
            p->unk138 = 1;
        }
    }
}
}   // namespace ns_BGSSaveLoadManager_SysUtilLoadCompleteCallback

// @f4 0x140cf3290  game/savegame/BGSSaveLoadManager.cpp:4735
namespace ns_BGSSaveLoadManager_SysUtilDeleteCompleteCallback {
char* BSSaveDataSystemUtility_QInstance();
extern char* pSaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadManager_SysUtilDeleteCompleteCallback()
{
    char* result1 = BSSaveDataSystemUtility_QInstance();
    char* value2 = *reinterpret_cast<char**>(result1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, const char*, uint32_t, uint32_t)>(result1))[5](result1, "-SAVE-", 0, 0);
    char* value4 = pSaveLoadManager;
    bool value5 = result3 != 0;
    *((value4 + 0x128)) = value5;
}
}   // namespace ns_BGSSaveLoadManager_SysUtilDeleteCompleteCallback

// @f4 0x140cf32d0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSSaveLoadManager_lambda_fe721b8e_operator_call: notify the optional object, then report success.
int BGSSaveLoadManager_lambda_fe721b8e_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140cf3300  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSaveLoadManager_lambda_fe721b8e_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140cf3350  game/savegame/BGSSaveLoadManager.cpp:252
namespace ns_TranslateFileIDToPlayerID {
extern unsigned int ModdedSaveFlag; // src: PC_PDB_2019 ModdedSaveFlag
extern unsigned int SurvivalSaveFlag; // src: PC_PDB_2019 SurvivalSaveFlag

namespace
{
// src: PC_PDB_2019 0x140cf3350
unsigned __int64 TranslateFileIDToPlayerID(const char* apFileID)
{
    unsigned __int64 playerID = 0;
    if (apFileID && *apFileID)
    {
        char* pend = nullptr;
        playerID = _strtoui64(apFileID, &pend, 16);
        if (pend - apFileID != 8)
            playerID = 0;
        else if (pend)
        {
            if (*pend == 'S')
            {
                playerID |= static_cast<unsigned __int64>(SurvivalSaveFlag) << 32;
                ++pend;
            }
            if (*pend == 'M')
                playerID |= static_cast<unsigned __int64>(ModdedSaveFlag) << 32;
        }
    }
    return playerID;
}
}
}   // namespace ns_TranslateFileIDToPlayerID

// @f4 0x140cf3520  game/savegame/BGSSaveLoadManager.cpp:743
namespace ns_GenerateMetadata {
struct OwnedObject;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern const char str_empty[];
extern const char str_empty_8[];
extern const char str_empty_12[];
extern void* pSaveLoadManager;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* pPlayer_2;

struct SaveString {
    uint8_t data[0x108];
};

struct SaveFileEntry {
    uint8_t unk00[0x18];
    char* name;
    uint8_t unk20[0x44];
    uint8_t flag;
    uint8_t unk65[0x0b];
    SaveString metadata;
    void* unk178;
    uint32_t unk180;
};

struct BGSSaveLoadFile {
    char name[0x100];
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BGSSaveLoadFileEntry_ctor(SaveFileEntry* entry, const char* name, int flags);
void BGSSaveLoadHeader_LoadHeaderData(BGSSaveLoadFile* file, SaveFileEntry* entry);
bool BGSSaveLoadManager_IsSaveFileNameCustom(void* manager, const char* name);
const char* BGSSaveLoadFileEntry_GetPlayerName(SaveFileEntry* entry);
void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(SaveString* str, const char* text);
void BGSSaveLoadFileEntry_LoadData(SaveFileEntry* entry);
const char* BGSSaveLoadFileEntry_GetPlayTime(SaveFileEntry* entry);
bool TESDataHandler_CheckModsLoaded(void* handler, bool checkAll);
int PlayerCharacter_GetDifficultyLevel(void* player);
void BGSSaveLoadFileEntry_dtor(SaveFileEntry* entry);

void GenerateMetadata(BGSSaveLoadFile* apfile)
{
    SaveFileEntry entry;
    BGSSaveLoadFileEntry_ctor(&entry, str_empty, 0);
    BGSSaveLoadHeader_LoadHeaderData(apfile, &entry);

    if (BGSSaveLoadManager_IsSaveFileNameCustom(pSaveLoadManager, apfile->name)) {
        size_t length = strlen(apfile->name);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        char* copy = (char*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, length + 1, 0, false);
        strcpy_s(copy, length + 1, apfile->name);
        char* oldName = entry.name;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)oldName, 0);
        entry.name = copy;
    }

    entry.flag = 1;
    entry.unk178 = 0;
    entry.unk180 = 0;

    const char* playerName = BGSSaveLoadFileEntry_GetPlayerName(&entry);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "name");
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_8);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, playerName);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_12);

    char* currentName = entry.name;
    if (!currentName)
        BGSSaveLoadFileEntry_LoadData(&entry);
    currentName = entry.name;

    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "location");
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_8);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, currentName);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_12);

    const char* playtime = BGSSaveLoadFileEntry_GetPlayTime(&entry);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "playtime");
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_8);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, playtime);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_12);

    if (TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_TESDataHandler, true)) {
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "modded");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_8);
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "true");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_12);
    }

    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6) {
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "survival");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_8);
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, "true");
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&entry.metadata, str_empty_12);
    }

    entry.unk178 = 0;
    BGSSaveLoadFileEntry_dtor(&entry);
}
}   // namespace ns_GenerateMetadata

// @f4 0x140cf3800  game/savegame/BGSSaveLoadManager.cpp:759
namespace ns_BGSSaveLoadManager_lambda_e339fd25_operator_call {
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void* self, void* arg);
extern "C" void* str_empty_8;
extern "C" void* str_empty_12;

struct Cls {
    void* ptr;
};

extern "C" void BGSSaveLoadManager_lambda_e339fd25_operator_call(Cls* self, void* key, void* value)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, key);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, &str_empty_8);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, value);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(self->ptr, &str_empty_12);
}
}   // namespace ns_BGSSaveLoadManager_lambda_e339fd25_operator_call

// @f4 0x140cf3860  game/savegame/BGSSaveLoadManager.cpp:801
namespace ns_nsBGSSaveLoadManager_GetPlayerIDFromFileName {
extern "C" {
extern const char str_empty_36[];
void memset_2(void*, int, unsigned __int64);
void SavefileMetadata_FillDataFromFileName(void*, const char*);
void SavefileMetadata_dtor(void*);
unsigned __int64 TranslateFileIDToPlayerID_char(const char*);
}

// SavefileMetadata  // src: PDB 1.10.155
struct __declspec(align(4)) SavefileMetadata {
    char FileNameA[260];
    unsigned int CreationTimestampLow;
    unsigned int CreationTimestampHigh;
    unsigned __int64 PlayerLevel;
    unsigned int FilenameVersion;
    unsigned int SaveGameNumber;
    unsigned __int64 PlayerID;
    char* PlayerNameString;
    unsigned short PlayerNameLength;
    unsigned short PlayerNameCapacity;
    unsigned char PlayerNamePadding[4];
    char* PlayerLocIdString;
    unsigned short PlayerLocIdLength;
    unsigned short PlayerLocIdCapacity;
    unsigned char PlayerLocIdPadding[4];
    char* PlayTimeString;
    unsigned short PlayTimeLength;
    unsigned short PlayTimeCapacity;
    unsigned char PlayTimePadding[4];
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    ~SavefileMetadata() { SavefileMetadata_dtor(this); }
};

// nsBGSSaveLoadManager::GetPlayerIDFromFileName  // src: PDB 1.10.155
unsigned __int64 nsBGSSaveLoadManager__GetPlayerIDFromFileName(const char* apFilename)
{
    SavefileMetadata nameParser;
    nameParser.PlayerLevel = 0;
    nameParser.FilenameVersion = 0;
    nameParser.SaveGameNumber = 0;
    nameParser.PlayerID = 0;
    nameParser.PlayerNameString = nullptr;
    nameParser.PlayerNameLength = 0;
    nameParser.PlayerNameCapacity = 0;
    nameParser.PlayerLocIdString = nullptr;
    nameParser.PlayerLocIdLength = 0;
    nameParser.PlayerLocIdCapacity = 0;
    nameParser.PlayTimeString = nullptr;
    nameParser.PlayTimeLength = 0;
    nameParser.PlayTimeCapacity = 0;
    nameParser.IsValid = false;
    nameParser.HasSaveNumber = false;
    nameParser.NeedsSync = false;
    nameParser.Modded = false;
    nameParser.Survival = false;
    memset_2(&nameParser, 0, 0x104);

    SavefileMetadata_FillDataFromFileName(&nameParser, apFilename);
    unsigned __int64 playerId = nameParser.PlayerID;
    if (playerId == 0)
    {
        playerId = 0;
        if (nameParser.FileNameA[0] != 0)
        {
            const char* separator = strpbrk(nameParser.FileNameA, str_empty_36);
            if (separator != nullptr)
            {
                playerId = TranslateFileIDToPlayerID_char(separator + 1);
            }
        }
    }
    return playerId;
}
}   // namespace ns_nsBGSSaveLoadManager_GetPlayerIDFromFileName

// @f4 0x140cf3920  game/savegame/BGSSaveLoadManager.cpp:1179
namespace ns_OnSaveGameToDiskCompleted {
// src: reasoned name
struct Manager {
    char unknown000[0x10];
    Part part;
};

// src: reasoned name
struct Heap {
    char unknown000[0x10];
    Part pool;
};

// src: reasoned name
struct Request {
    int kind;
    bool immediate;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern Heap* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent[];

Manager* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(char* storage, Part* pool);
void BSTEventSource_SaveLoadMessageTypeEvent_Notify(Part* part, Request* request);

// Sends a kind-3 request to the manager, creating the manager on first use.
struct Source;
void OnSaveGameToDiskCompleted(Source* source)
{
    Request request = { 3, true };
    Manager* manager = BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
    if (!manager) {
        manager = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->pool);
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = manager;
    }
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(&manager->part, &request);
}
}   // namespace ns_OnSaveGameToDiskCompleted

// @f4 0x140cf3a20  game/savegame/BGSSaveLoadManager.cpp:1530
namespace ns_LoadGameJob_JobFn {
uint8_t BGSSaveLoadManager_DoLoadGame(void* source, void* destination, uint32_t count, uint32_t mode, uint8_t primary, uint8_t secondary);

struct Object {
    void* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019;
    uint8_t unknown01a;
};

uint8_t LoadGameJob_JobFn(Object* apData)
{
    uint8_t result = BGSSaveLoadManager_DoLoadGame(apData->unknown000, apData->unknown008, apData->unknown010, apData->unknown014, apData->unknown018, apData->unknown019);
    apData->unknown01a = result;
    return result;
}
}   // namespace ns_LoadGameJob_JobFn

// @f4 0x140cf3a70  game/savegame/BGSSaveLoadManager.cpp:1558
namespace ns_LoadGameJob_Run {
extern "C" void LoadGameJob_JobFn();
extern "C" void BSJobs_JobList_AddJob(void* self, void* fn, void* args, uint32_t flags);
extern "C" void BSJobs_JobList_Submit(void* self, uint32_t a, uint32_t b);
extern "C" bool BSJobs_JobList_TryWait(void* self);
extern "C" void BSJobs_JobList_Reset(void* self);
extern "C" void Main_ProcessWindowsMessages();

extern "C" uint8_t LoadGameJob_JList[];

struct Args {
    void* p20;
    void* p28;
    uint32_t u30;
    uint32_t u34;
    uint8_t b38;
    uint8_t b39;
    uint8_t b3a;
};

extern "C" uint8_t LoadGameJob_Run(void* arManager, void* apFileName, int aDeviceID, uint32_t aOutputStats, bool aCheckForMods, bool abIgnoreMissingContent)
{
    Args data;
    data.p20 = arManager;
    data.p28 = apFileName;
    data.u30 = aDeviceID;
    data.u34 = aOutputStats;
    data.b38 = aCheckForMods;
    data.b39 = abIgnoreMissingContent;
    data.b3a = 0;
    BSJobs_JobList_AddJob(LoadGameJob_JList, LoadGameJob_JobFn, &data, 0);
    BSJobs_JobList_Submit(LoadGameJob_JList, 0, 0);
    if (!BSJobs_JobList_TryWait(LoadGameJob_JList)) {
        do {
            Main_ProcessWindowsMessages();
        } while (!BSJobs_JobList_TryWait(LoadGameJob_JList));
    }
    BSJobs_JobList_Reset(LoadGameJob_JList);
    return data.b3a;
}
}   // namespace ns_LoadGameJob_Run

// @f4 0x140cf4260  game/savegame/BGSSaveLoadManager.cpp:2233
namespace ns_BGSSaveLoadManager_lambda_79152dff_operator_call {
struct BGSLocation {
    uint8_t pad0[0x50];
    BGSLocation* pParentLoc;
};

extern "C" {
BGSLocation* TESObjectCELL_GetLocation(void* pCell);
void BSCRC32_GenerateCRC_uint64(uint32_t* pOutHash, uint64_t ullKey, uint32_t uiSeed);
void BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(void* pBase);
}

struct Entry {
    BGSLocation* key;
    Entry* next;
    __forceinline Entry(BGSLocation* k, Entry* n) : key(k), next(n) {}
};

struct Table {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    Entry* sentinel;
    uint64_t pad20;
    Entry* entries;

    static __forceinline uint32_t Hash(BGSLocation* k) {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_uint64(&uiHash, (uint64_t)k, 0);
        return uiHash;
    }

    __forceinline Entry* GetFreeEntry(Entry* pEntries) {
        Entry* pSpare = 0;
        if (freeCount) {
            uint32_t uiMask = capacity - 1;
            do {
                freeIdx = (freeIdx - 1) & uiMask;
                Entry* pCand = &pEntries[freeIdx];
                if (!pCand->next) {
                    pSpare = pCand;
                }
            } while (!pSpare);
            --freeCount;
        }
        return pSpare;
    }

    __forceinline int SetAtIfNotPresent(Entry* pEntries, uint32_t uiHash, BGSLocation* k) {
        int result = 0;
        if (pEntries) {
            Entry* pSlot = &pEntries[(capacity - 1) & uiHash];
            if (!pSlot->next) {
                new (pSlot) Entry(k, sentinel);
                --freeCount;
                result = 1;
            } else {
                Entry* pCur = pSlot;
                bool bFound = false;
                do {
                    if (pCur->key == k) {
                        bFound = true;
                        break;
                    }
                    pCur = pCur->next;
                } while (pCur != sentinel);
                if (bFound) {
                    result = -1;
                } else {
                    Entry* pSpare = GetFreeEntry(pEntries);
                    if (pSpare) {
                        uint32_t uiHomeHash = Hash(pSlot->key);
                        Entry* pHome = &pEntries[(capacity - 1) & uiHomeHash];
                        if (pSlot == pHome) {
                            new (pSpare) Entry(k, pSlot->next);
                            pSlot->next = pSpare;
                        } else {
                            Entry* pPrev = pHome;
                            while (pPrev->next != pSlot) {
                                pPrev = pPrev->next;
                            }
                            memcpy_s(pSpare, sizeof(Entry), pSlot, sizeof(Entry));
                            pPrev->next = pSpare;
                            new (pSlot) Entry(k, sentinel);
                        }
                        result = 1;
                    }
                }
            }
        }
        return result;
    }

    __forceinline void Insert(BGSLocation* k) {
        uint32_t uiHash = Hash(k);
        while (!SetAtIfNotPresent(entries, uiHash, k)) {
            BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(&pad08);
        }
    }
};

struct Ctx {
    Table* table;
};

// Inserts a cell's location and all parent locations into the location scatter set.
// src: PC_PDB_2019 0x140cf4260
uint32_t CollectLocations(Ctx* pCtx, void* arCell) {
    BGSLocation* pLoc = TESObjectCELL_GetLocation(arCell);
    while (pLoc) {
        pCtx->table->Insert(pLoc);
        pLoc = pLoc->pParentLoc;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSaveLoadManager_lambda_79152dff_operator_call

// @f4 0x140cf4410  game/savegame/BGSSaveLoadManager.cpp:2244
namespace ns_BGSSaveLoadManager_lambda_8b713c8c_operator_call {
void BGSLocation_HandleLocationLoad(void*, void*);

int BGSSaveLoadManager_lambda_8b713c8c_operator_call(void* apArg1, void* apLoc)
{
    BGSLocation_HandleLocationLoad(apLoc, apLoc);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSaveLoadManager_lambda_8b713c8c_operator_call

// @f4 0x140cf4430  game/savegame/BGSSaveLoadManager.cpp:2248
namespace ns_BGSSaveLoadManager_lambda_8b713c8c_helper_func_cdecl {
void BGSLocation_HandleLocationLoad();

int BGSSaveLoadManager_lambda_8b713c8c_helper_func_cdecl()
{
    BGSLocation_HandleLocationLoad();
    return BSContainer::Continue;
}
}   // namespace ns_BGSSaveLoadManager_lambda_8b713c8c_helper_func_cdecl

// @f4 0x140cf4460  game/savegame/BGSSaveLoadManager.cpp:2300
namespace ns_BGSSaveLoadManager_lambda_50a8b7ee_operator_call {
// src: PC_PDB_2019 0x140cf4460 (declaration types; members are read and written at byte offsets)

uint8_t* ExtraDataList_GetPrimitive(uint8_t*);

struct Flags
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

static inline bool TestBit(const uint8_t& v, int n) { return ((v >> n) & 1) != 0; }
static inline bool TestBitU(const uint32_t& v, int n) { return ((v >> n) & 1) != 0; }

uint32_t BGSSaveLoadManager_lambda_50a8b7ee_operator_call(uint64_t self, uint8_t* apRef)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* primitive;
    if (((uint64_t)apRef != (uint64_t)0)) {
        if ((*(uint64_t *)&((fields::TESObjectREFR *)apRef)->pLoadedData != (uint64_t)0)) {
            bool set = (((Flags*)((uint8_t*)*(uint64_t *)&((fields::TESObjectREFR *)apRef)->pLoadedData))->flags & 1) != 0;
            if (set) {
                t0 = *(uint64_t *)&((fields::TESObjectREFR *)apRef)->spExtraList_pPtr;
                primitive = ExtraDataList_GetPrimitive((uint8_t*)t0);
                if (((uint64_t)primitive != (uint64_t)0)) {
                    if ((*(uint64_t *)&((fields::TESObjectREFR *)apRef)->data_pObjectReference != (uint64_t)0)) {
                        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::TESObjectREFR *)apRef)->data_pObjectReference + 0x1a) == (uint8_t)0x1b)) {
                            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apRef) + 0x420))(apRef, 0);
                            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apRef) + 0x428))(apRef);
                        }
                    }
                }
            }
        }
        v0 = apRef;
    } else {
        v0 = 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSaveLoadManager_lambda_50a8b7ee_operator_call

// @f4 0x140cf44d0  game/savegame/BGSSaveLoadManager.cpp:2311
namespace ns_BGSSaveLoadManager_lambda_50a8b7ee_helper_func_cdecl {
// src: PC_PDB_2019 0x140cf44d0 (declaration types; members are read and written at byte offsets)

uint8_t* ExtraDataList_GetPrimitive(uint8_t*);

struct Flags
{
    uint8_t pad0[0x20];
    volatile uint8_t flags;
};

uint32_t BGSSaveLoadManager_lambda_50a8b7ee_helper_func_cdecl(uint8_t* apRef)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* primitive;
    if (((uint64_t)apRef != (uint64_t)0)) {
        if ((*(uint64_t *)&((fields::TESObjectREFR *)apRef)->pLoadedData != (uint64_t)0)) {
            bool set = (((Flags*)((uint8_t*)*(uint64_t *)&((fields::TESObjectREFR *)apRef)->pLoadedData))->flags & 1) != 0;
            if (set) {
                t0 = *(uint64_t *)&((fields::TESObjectREFR *)apRef)->spExtraList_pPtr;
                primitive = ExtraDataList_GetPrimitive((uint8_t*)t0);
                if (((uint64_t)primitive != (uint64_t)0)) {
                    if ((*(uint64_t *)&((fields::TESObjectREFR *)apRef)->data_pObjectReference != (uint64_t)0)) {
                        if ((*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::TESObjectREFR *)apRef)->data_pObjectReference + 0x1a) == (uint8_t)0x1b)) {
                            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apRef) + 0x420))(apRef, 0);
                            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(apRef) + 0x428))(apRef);
                        }
                    }
                }
            }
        }
        v0 = apRef;
    } else {
        v0 = 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSaveLoadManager_lambda_50a8b7ee_helper_func_cdecl

// @f4 0x140cf48b0  game/savegame/BGSSaveLoadManager.cpp:3312
struct TimeHolder {
    uint8_t unknown000[0x50];
    FILETIME time;
};

int SaveFileSort(TimeHolder* object, TimeHolder* other)
{
    FILETIME firstTime = object->time;
    FILETIME secondTime = other->time;
    return CompareFileTime(&firstTime, &secondTime);
}

// @f4 0x140cf4900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadManager_lambda_269d1226_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSSaveLoadManager_lambda_269d1226_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSSaveLoadManager_lambda_269d1226_operator_call

// @f4 0x140cf4980  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadManager_lambda_18ce1de4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadManager_lambda_18ce1de4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadManager_lambda_18ce1de4_operator_call

// @f4 0x140cf4a00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadManager_lambda_6c3b4e24_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadManager_lambda_6c3b4e24_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadManager_lambda_6c3b4e24_operator_call

// @f4 0x140cf4a80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadManager_lambda_c19700c3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadManager_lambda_c19700c3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadManager_lambda_c19700c3_operator_call

// @f4 0x140cf4b00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadManager_lambda_1eb61cc6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadManager_lambda_1eb61cc6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadManager_lambda_1eb61cc6_operator_call

// @f4 0x140cf4b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_e17b6006_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadManager_lambda_e17b6006_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_e17b6006_operator_call

// @f4 0x140cf4bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_e17b6006_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadManager_lambda_e17b6006_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_e17b6006_helper_func_cdecl

// @f4 0x140cf4c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_9f01363e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadManager_lambda_9f01363e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_9f01363e_operator_call

// @f4 0x140cf4c50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_9f01363e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadManager_lambda_9f01363e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_9f01363e_helper_func_cdecl

// @f4 0x140cf4cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_8a94cc13_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSSaveLoadManager_lambda_8a94cc13_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_8a94cc13_operator_call

// @f4 0x140cf4d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_8a94cc13_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadManager_lambda_8a94cc13_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_8a94cc13_helper_func_cdecl

// @f4 0x140cf4d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_8a01280b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadManager_lambda_8a01280b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_8a01280b_operator_call

// @f4 0x140cf4d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_8a01280b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadManager_lambda_8a01280b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_8a01280b_helper_func_cdecl

// @f4 0x140cf4db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_7ea7db85_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadManager_lambda_7ea7db85_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_7ea7db85_operator_call

// @f4 0x140cf4dd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadManager_lambda_7ea7db85_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadManager_lambda_7ea7db85_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadManager_lambda_7ea7db85_helper_func_cdecl

// @f4 0x140cf4ed0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSLocation_BGSSaveLoadManager: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSLocation_BGSSaveLoadManager(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140cf4ef0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSLocation_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSLocation_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSLocation_BSIntToType

// @f4 0x140cf4f10  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BGSSaveLoadFileEntry_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BGSSaveLoadFileEntry_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator

// @f4 0x140cf4fe0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString {
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSFixedString_dtor(void* str);

struct BSFixedString {
    uint64_t pData;
    __forceinline BSFixedString& operator=(const BSFixedString& o) {
        BSFixedString_operator_assign(this, &o);
        return *this;
    }
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct ScatterEntry {
    uint64_t key;
    BSFixedString value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    BSFixedString* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x140cf4fe0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString

// @f4 0x140cf5120  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSSaveLoadManager {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        Set(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140cf5120
void BSTArray<String, BSScrapArrayAllocator>::ConstructItems<const String&>(
    unsigned aiStartIndex, unsigned aiCount, const String& aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) String(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BGSSaveLoadManager

// @f4 0x140cf51a0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSSaveLoadFileEntry(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140cf51f0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct LocalBSTArray {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry(const LocalBSTArray& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry

// @f4 0x140cf5290  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry_int_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x140cf5290
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry_int_bool

// @f4 0x140cf5330  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSSaveLoadFileEntry {
// BSTArray_ForEach_BGSSaveLoadFileEntry: destroys every item an array points to with BGSSaveLoadFileEntry_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void BGSSaveLoadFileEntry_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_BGSSaveLoadFileEntry(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BGSSaveLoadFileEntry_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSSaveLoadFileEntry

// @f4 0x140cf53c0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_BGSLocation {
// addr: 0x140cf53c0
// src: reasoned from PC_PDB_2019 0x140cf53c0

struct LocalTESForm { unsigned char pad[0x20]; };
struct Entry { BGSLocation* key; void* marker; };

struct Table {
    unsigned char pad0[0xc];
    unsigned int  count;
    unsigned char pad1[0x18];
    Entry*        data;
};

static inline bool IsSlotUnused(const Entry* cur, const Entry* end)
{
    return cur < end && cur->marker == 0;
}

extern "C" void BSTSetBase_ForEach_BGSLocation(Table* self)  // src: PC_PDB_2019 0x140cf53c0
{
    Entry* last = 0;
    Entry* cur = 0;
    Entry* end = 0;
    if (self->data) {
        end = self->data + self->count;
        cur = self->data;
        while (IsSlotUnused(cur, end))
            ++cur;
    }
    if (self->data)
        last = self->data + self->count;
    while (cur != last)
    {
        cur->key->HandleLocationLoad();
        do {
            ++cur;
        } while (cur < end && cur->marker == 0);
    }
}
}   // namespace ns_BSTSetBase_ForEach_BGSLocation

// @f4 0x140cf5450  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_50a8b7ee(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_50a8b7ee(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee

// @f4 0x140cf5500  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_79152dff {
// GridCellArray_ForEachAttachedCell_lambda_79152dff: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to BGSSaveLoadManager_lambda_79152dff_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t BGSSaveLoadManager_lambda_79152dff_operator_call(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_lambda_79152dff(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->iDimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension && result == 1; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                result = BGSSaveLoadManager_lambda_79152dff_operator_call(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_79152dff

// @f4 0x140cf55b0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_18238e6a {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

class TESBoundObject;
struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t TESObjectREFR_FindRefFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->i_count;
        target->field_00 = record->pObj;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = TESObjectREFR_FindRefFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_18238e6a(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_18238e6a

// @f4 0x140cf5640  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8b713c8c {
extern "C" void BGSLocation_HandleLocationLoad(uint64_t key);
struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140cf5640
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BGSLocation_HandleLocationLoad(it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8b713c8c

// @f4 0x140cf56d0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_50a8b7ee {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

class GridCellArray;
struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_50a8b7ee(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_50a8b7ee(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_50a8b7ee(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_50a8b7ee

// @f4 0x140cf5760  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_79152dff {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda
{
    char data[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_79152dff(LocalGridCellArray* apGrid, const LoadedCellLambda& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult BGSSaveLoadManager_lambda_79152dff_operator_call(const LoadedCellLambda& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_lambda_79152dff(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_lambda_79152dff(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = BGSSaveLoadManager_lambda_79152dff_operator_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_79152dff(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = BGSSaveLoadManager_lambda_79152dff_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_79152dff

// @f4 0x140cf57f0  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_50a8b7ee {
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_50a8b7ee28d5089266454c6919cbed2f;
typedef lambda_50a8b7ee28d5089266454c6919cbed2f LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_50a8b7ee(const lambda_50a8b7ee28d5089266454c6919cbed2f& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140cf57f0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_50a8b7ee(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_50a8b7ee(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_50a8b7ee(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_50a8b7ee

// @f4 0x140cf5970  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_uint64_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_uint64_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_uint64_NoOpPreviousValueFunctor

// @f4 0x140cf59e0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager {
extern "C" void BSFixedString_operator_assign(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BGSSaveLoadManager(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSFixedString_operator_assign(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager

// @f4 0x140cf5a50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSFixedString_BGSSaveLoadManager {
void BSFixedString_operator_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSFixedString_BGSSaveLoadManager(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedString_operator_assign(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSFixedString_BGSSaveLoadManager

// @f4 0x140cf5ac0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSLocation_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSLocation_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cf5b80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator {
// A pooled string handle. It is one machine word wide, which is what places the two handles
// of an entry at +0x00 and +0x08 with the entry's payload right after them; only its
// destructor is called here. The type is not in include/ yet (Q5).
struct BSFixedString
{
    ~BSFixedString();

    const char* text; // +0x00
};

// One record of the table: two string handles and, at +0x10, the block that belongs to the
// pair rather than to the record.
struct NamedEntry
{
    BSFixedString first;  // +0x00
    BSFixedString second; // +0x08
    void* payload;        // +0x10
};

// The records, and the counts that go with them: how many there are at +0x04, and the two
// counts kept in step with it at +0x08 and +0x0c.
struct NamedEntryTable
{
    uint32_t gap00;       // +0x00
    uint32_t count;       // +0x04
    uint32_t field08;     // +0x08
    uint32_t field0c;     // +0x0c
    uint8_t gap10[0x10];  // +0x10
    NamedEntry* entries;  // +0x20
};

// Called for every record that still owns a block, before that block is dropped from the
// record.
typedef void (*NamedEntryVisitor)(NamedEntry* entry, BSFixedString* second);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* self, uint32_t* state);

// Drops every record of the table: each record still holding a block is handed to `visitor`
// first, then both of its strings are released and the block is forgotten. With `release` the
// block of records itself goes back to the memory manager and the table is emptied; either
// way the two counts behind the record count end up equal to it.
void BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator(NamedEntryTable* table, NamedEntryVisitor aFunctor, bool abFreeMemory)
{
    NamedEntry* entry = table->entries;

    if (entry != 0) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;

            if (entry->payload != 0) {
                aFunctor(entry, &entry->second);
                entry->payload = 0;
                entry->second.~BSFixedString();
                entry->first.~BSFixedString();
            }

            ++entry;
        }

        if (abFreeMemory) {
            void* block = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }

    table->field08 = table->count;
    table->field0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x140cf5c70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_CombatObjectBase {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class CombatObjectBase
{
public:
	virtual ~CombatObjectBase();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	CombatObjectBase* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_NiPointer_CombatObjectBase(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_NiPointer_CombatObjectBase(void (*aFunctor)(HashMapEntry*, RefPointer*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				CombatObjectBase* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_CombatObjectBase

// @f4 0x140cf5d40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_BSFixedString {
// The engine's fixed string; the table destructs one per cleared entry.
// src: RTTI/symbol (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// One table entry: the entry's key/name string and the value handle.
// src: reasoned name (0x18-byte element cleared here)
struct ScriptTableEntry {
    uint32_t field00;      // 0x00
    uint32_t pad04;        // 0x04
    BSFixedString name;    // 0x08
    void* value;           // 0x10
};

// The table: the live count, the two counters kept in step with it, and the
// block of 0x18-byte entries.  src: reasoned name (call site; fields +4/+8/+0xC
// and +0x20)
struct ScriptTable {
    uint32_t field00;      // 0x00
    uint32_t count;        // 0x04
    uint32_t size;         // 0x08
    uint32_t capacity;     // 0x0C
    uint8_t pad10[0x10];   // 0x10
    ScriptTableEntry* data;  // 0x20
};

// Clears every entry, calling the caller's function for each live one, and
// optionally releases the entry block.  src: reasoned name (table clear)
uint32_t ScriptTable_Clear(ScriptTable* self,
                           void (*aFunctor)(ScriptTableEntry*, BSFixedString*),
                           bool abFreeMemory)
{
    ScriptTableEntry* entry = self->data;
    if (entry) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (entry->value) {
                aFunctor(entry, &entry->name);
                entry->value = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }

        if (abFreeMemory) {
            ScriptTableEntry* block = self->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            self->count = 0;
            self->data = 0;
        }
    } else {
        self->count = 0;
    }

    self->size = self->count;
    self->capacity = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_BSFixedString

// @f4 0x140cf5e20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_EndLoadGameEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent[];
Manager* BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(void* storage, void* source);
void BSTEventSource_EndLoadGameEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_EndLoadGameEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = manager;
    }
    BSTEventSource_EndLoadGameEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_EndLoadGameEvent

// @f4 0x140cf5e70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_SaveLoadMessageTypeEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent;
Owner* BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_SaveLoadMessageTypeEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_SaveLoadMessageTypeEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent)
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_SaveLoadMessageTypeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_SaveLoadMessageTypeEvent

// @f4 0x140cf5ec0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSSaveLoadFileEntry_ArrayEqualFunctor {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSSaveLoadFileEntry_ArrayEqualFunctor(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSSaveLoadFileEntry_ArrayEqualFunctor

// @f4 0x140cf5f60  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSSaveLoadFileEntry {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSSaveLoadFileEntry(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSSaveLoadFileEntry

// @f4 0x140cf6000  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadManager {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSFixedString_operator_assign(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const FixedStr* value);

struct ScatterEntry {
    uint32_t key;
    FixedStr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const FixedStr& newValue) {
        key = newKey;
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x140cf6000
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const FixedStr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSFixedString_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadManager

// @f4 0x140cf6170  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSLocation_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLocation_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140cf62a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor {
struct BSFixedString {
    uint64_t pData;
};

extern "C" {
void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);
void BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_uint64_BSFixedString(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const BSFixedString* value);

struct ScatterEntry {
    uint64_t key;
    BSFixedString value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const BSFixedString& newValue) {
        key = newKey;
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSFixedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const BSFixedString* value);
};

// src: PC_PDB_2019 0x140cf62a0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const BSFixedString* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSFixedString_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_BSFixedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uint64_BSFixedString(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uint64_BSFixedString(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor

// @f4 0x140cf6410  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const FixedStr* value);

struct ScatterEntry {
    uint32_t key;
    FixedStr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const FixedStr& newValue) {
        key = newKey;
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x140cf6410
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const FixedStr* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(entry, sentinel, aKey, aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager

// @f4 0x140cf6570  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSFixedString_BSTScatterTableKernel {
struct Table
{
    char pad0[0x20];
    void* entries;      // 0x20
};
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
int BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(Table* table, void* entries, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_uint_BSFixedString(Table* table);
bool BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSFixedString_BSTScatterTableKernel(Table* table, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, *aKey, 0);
    uint32_t hash = hashValue;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(table, table->entries, hash, aKey, aValue, arPreviousValue);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_uint_BSFixedString(table);
        result = BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(table, table->entries, hash, aKey, aValue, arPreviousValue);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSFixedString_BSTScatterTableKernel

// @f4 0x140cf6610  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BSFixedString(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BSFixedString(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableKernel

// @f4 0x140cf66a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140cf6730  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSFixedString_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_uint64_BSFixedString(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BSFixedString_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uint64_BSFixedString(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSFixedString_BSTScatterTableKernel

// @f4 0x140cf67c0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BGSSaveLoadFileEntry {
class SortedArray;
class SortedObject;
typedef int (*EntryCompare)(const SortedObject* left, const SortedObject* right);

extern int32_t FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry(const SortedArray* entries, SortedObject* const& entry, EntryCompare compare);
extern void BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_BGSSaveLoadFileEntry(SortedArray* arArray, SortedObject* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_BGSSaveLoadFileEntry(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BGSSaveLoadFileEntry

// @f4 0x140cf6c80  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSStringT_char_1_DynamicMemoryManagementPol_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol>>: a BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSScrapArrayAllocator>.
class BSStringTChar1DynamicMemoryManagementPolScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSStringTChar1DynamicMemoryManagementPolScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSStringTChar1DynamicMemoryManagementPolScrapArray* BSStringTChar1DynamicMemoryManagementPolScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSStringT_char_1_DynamicMemoryManagementPol_ctor_uint

// @f4 0x140cf6cf0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPointer_bhkCharProxyController_ctor_BGSSaveLoadManager {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSScrapArray_NiPointer_bhkCharProxyController_ctor_BGSSaveLoadManager(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSScrapArray_NiPointer_bhkCharProxyController_ctor_BGSSaveLoadManager

// @f4 0x140cf6d20  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_MergedBoundScript_ctor_BGSSaveLoadManager {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSScrapArray_BSScript_MergedBoundScript_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSScrapArray_BSScript_MergedBoundScript_ctor_BGSSaveLoadManager

// @f4 0x140cf6d50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_ctor

// @f4 0x140cf6d70  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator_uint {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor();

    uint32_t size;
};

void BSTArrayBase_InitialReserve(ArrayBase_BSTArrayBase_ctor* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray : public BSScrapArrayAllocator
{
public:
    ScrapArray(uint32_t count);

    ArrayBase_BSTArrayBase_ctor base;   // 0x18
};

ScrapArray::ScrapArray(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_ctor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator_uint

// @f4 0x140cf6de0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_ctor_BGSSaveLoadManager {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_ctor_BGSSaveLoadManager

// @f4 0x140cf6e10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor_BGSSaveLoadManager {
extern void BSTArrayBase_ctor(void*);

// Record whose tail storage is handed to the allocator.
struct Rec {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec* BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor(Rec* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    BSTArrayBase_ctor(rec->slot18);
    return rec;
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor_BGSSaveLoadManager

// @f4 0x140cf6ed0  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSSaveLoadThread(char*);
extern char BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_ctor(char* self)
{
    *reinterpret_cast<char**>(self) = BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_vftable;
    if ((self + 0x80) != 0) {
        BSTLocklessQueue_ObjQueueBase_ctor_BGSSaveLoadThread((self + 0x80));
        *reinterpret_cast<char**>((self + 0x680)) = (self + 0x80);
        return self;
    }
    *reinterpret_cast<char**>((self + 0x680)) = 0;
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_ctor

// @f4 0x140cf7180  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_ctor {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedString_ctor_2(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_ctor(RecordHead* self, const int* aKey, void* aValue)
{
    self->value = *aKey;
    BSFixedString_ctor_2((unsigned char*)self + 8, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSFixedString_ctor

// @f4 0x140cf71b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_ctor {
void BSFixedString_ctor_2(void*,void*);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_ctor(RefCountedHolder* self, const RefCountedHolder* aKey, const RefPtr* aValue)
{
    self->unk00 = aKey->unk00;
    BSFixedString_ctor_2((void*)&self->unk08, (void*)aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_ctor

// @f4 0x140cf71e0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_uint_BSFixedString {
// src: reasoned name. Constructor of a small record holding an id, a BSFixedString name and an owner
// pointer, built from (owner, id, name); no RTTI or string names the record.

struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* rhs);   // BSFixedString copy constructor

struct BSFixedString
{
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor_2(this, &rhs); }
    const char* data;
};

struct NamedIdRecord
{
    NamedIdRecord(void* owner, const uint32_t& id, const BSFixedString& name);

    uint32_t id;
    BSFixedString name;
    void* owner;
};

NamedIdRecord::NamedIdRecord(void* owner, const uint32_t& id, const BSFixedString& name)
    : id(id), name(name), owner(owner)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_uint_BSFixedString

// @f4 0x140cf7230  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_uint64_BSFixedString {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_uint64_BSFixedString(char* self, char* apNext, char* aKey, char* aValue)
{
    char* value1 = *reinterpret_cast<char**>(aKey);
    *reinterpret_cast<char**>(self) = value1;
    BSFixedString_ctor_2((self + 0x8), aValue);
    *reinterpret_cast<char**>((self + 0x10)) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_uint64_BSFixedString

// @f4 0x140cf73f0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSSaveLoadThread {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSSaveLoadThread(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSSaveLoadThread(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSSaveLoadThread(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSSaveLoadThread

// @f4 0x140cf7410  bscore/bstlocklessqueue.h:386
namespace SaveLoad {
struct BGSSaveLoadFile;

struct FixedString {
    const char* data;
    void BSFixedString_ctor();
};

struct AsyncRequest {
    unsigned taskTypeID;
    BGSSaveLoadFile* savefile;
    void (*taskFinishedCallback)(bool);
    FixedString previousSaveToDelete;

    AsyncRequest() : taskTypeID(0), savefile(0), taskFinishedCallback(0) {
        previousSaveToDelete.BSFixedString_ctor();
    }
};

struct PointerQueue {
    AsyncRequest* data[16];
    __declspec(align(64)) volatile unsigned start;
    char startCacheSpacing[124];
    __declspec(align(64)) volatile unsigned fetched;
    char fetchedCacheSpacing[124];
    __declspec(align(64)) volatile unsigned end;
    char endCacheSpacing[124];
    __declspec(align(64)) volatile unsigned allocated;
    char allocatedCacheSpacing[124];

    PointerQueue() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(AsyncRequest* request);
};

struct RequestQueue {
    AsyncRequest data[8];
    PointerQueue queued;
    PointerQueue free;
    RequestQueue();
};
// src: queue storage constructor in the save/load thread
RequestQueue::RequestQueue() {
    for (unsigned i = 0; i < 8; ++i)
        free.BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(&data[i]);
}
}

// @f4 0x140cf7620  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x80];
    uint32_t count080;
    char unknown084[0x7c];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSSaveLoadThread();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSSaveLoadThread()
{
    memset(data, 0, sizeof(data));
    count080 = 0;
    count180 = 0;
    count100 = 0;
    count200 = 0;
    return this;
}

// @f4 0x140cf7690
namespace ns_BGSSaveLoadThread_AsyncRequest_ctor_BGSSaveLoadManager {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct AsyncRequest {
    uint32_t TaskTypeID;
    uint32_t unk04;
    uint64_t Savefile;
    uint64_t TaskFinishedCB;
    uint64_t PreviousSaveToDelete;
};

extern "C" AsyncRequest* BGSSaveLoadThread_AsyncRequest_ctor(AsyncRequest* self, const AsyncRequest* other)
{
    self->TaskTypeID = other->TaskTypeID;
    self->Savefile = other->Savefile;
    self->TaskFinishedCB = other->TaskFinishedCB;
    BSFixedString_ctor_2(&self->PreviousSaveToDelete, &other->PreviousSaveToDelete);
    return self;
}
}   // namespace ns_BGSSaveLoadThread_AsyncRequest_ctor_BGSSaveLoadManager

// @f4 0x140cf76d0  game/savegame/BGSSaveLoadManager.h:64
namespace ns_BGSSaveLoadThread_AsyncRequest_ctor_BGSSaveLoadManager_2 {
class BSFixedString_ctor_
{
public:
    BSFixedString_ctor_() throw();
    const char* data;
};

class Obj
{
public:
    Obj() throw();
    uint32_t a;                          // 0x00
    void* b;                             // 0x08
    void* c;                             // 0x10
    BSFixedString_ctor_ name;    // 0x18
};

Obj::Obj() throw()
    : a(0), b(0), c(0)
{
}
}   // namespace ns_BGSSaveLoadThread_AsyncRequest_ctor_BGSSaveLoadManager_2

// @f4 0x140cf7900  game/savegame/BGSSaveLoadManager.cpp:349
namespace ns_SavefileMetadata_ctor {
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* SavefileMetadata_ctor(char* self)
{
    *reinterpret_cast<char**>((self + 0x110)) = 0;
    *reinterpret_cast<char**>((self + 0x118)) = 0;
    *reinterpret_cast<char**>((self + 0x120)) = 0;
    *reinterpret_cast<char**>((self + 0x128)) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x130)) = 0;
    *reinterpret_cast<char**>((self + 0x138)) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x140)) = 0;
    *reinterpret_cast<char**>((self + 0x148)) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x150)) = 0;
    *reinterpret_cast<uint32_t*>((self + 0x158)) = 0;
    *((self + 0x15C)) = static_cast<uint8_t>(0);
    memset_2(self, 0, 0x104);
    return self;
}
}   // namespace ns_SavefileMetadata_ctor

// @f4 0x140cf7a20
namespace ns_BSScrapArray_BSScript_MergedBoundScript_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScript_MergedBoundScript_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_BSScript_MergedBoundScript_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSScript_MergedBoundScript_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_BSScript_MergedBoundScript_dtor

// @f4 0x140cf7a80  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_dtor {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSaveLoadFileEntryPtrArray::BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140cf7ac0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;             // 0x08
};

struct Item {
    char pad00[0x10];
    NiRefObject handle;        // 0x10
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ItemArray : BSScrapArrayAllocator {
    BSTArrayBase base;                  // 0x18

    void BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_dtor();
};

void ItemArray::BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_dtor()
{
    if (data)
    {
        Item** p = (Item**)data;
        uint32_t count = base.size;
        if (count)
        {
            for (uint64_t n = count; n; --n, ++p)
            {
                Item* item = *p;
                if (item)
                {
                    NiRefObject* handle = &item->handle;
                    if (AtomicDecrement(&handle->refCount) == 0)
                        handle->DeleteThis();
                }
            }
        }
        Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_dtor

// @f4 0x140cf7b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScript_MergedBoundScript_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSScript_MergedBoundScript_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_dtor

// @f4 0x140cf7d30  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSLocation_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSLocation_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSLocation_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSLocation_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cf7e00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_CombatObjectBase {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    CombatObjectBase* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_uint64_CombatObjectBase(Entry* apEntry, CombatObjectBase** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_uint64_CombatObjectBase(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_uint64_CombatObjectBase(pEntry, &pEntry->value);
                CombatObjectBase* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_CombatObjectBase

// @f4 0x140cf7ed0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_BSFixedString {
struct OwnedObject;

struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString(void*, void*);
void BSFixedString_dtor(void*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_uint64_BSFixedString(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedString_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_BSFixedString

// @f4 0x140cf7fc0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSFixedString_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_BSFixedString_BSFixedString_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSFixedString_dtor

// @f4 0x140cf8020  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSFixedString_BSTScatterTableDefaultKVStorage {
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableEntry_dtor_BSFixedString_BSTScatterTableDefaultKVStorage(TargetObject* self) {
    self->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)self + 0x08);
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x140cf8170  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BoundScript {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSScript_BoundScript_ClearProperties(char*);
void BSFixedString_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_BoundScript(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSScript_BoundScript_ClearProperties(value1);
            BSFixedString_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BoundScript

// @f4 0x140cf8220
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BGSSaveLoadThread {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjQueueBase_dtor_BGSSaveLoadThread(void* self)
{
    int32_t count = 7;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x118;
    do {
        p -= 0x20;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BGSSaveLoadThread

// @f4 0x140cf8270
namespace ns_BGSSaveLoadThread_dtor {
void BSThread_dtor(char*);
extern char BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_vftable[];
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadThread_dtor(char* self)
{
    *reinterpret_cast<char**>((self + 0x700)) = 0;
    *reinterpret_cast<char**>((self + 0x80)) = BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_vftable;
    char* value1 = *reinterpret_cast<char**>((self + 0x58));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSThread_dtor(self);
}
}   // namespace ns_BGSSaveLoadThread_dtor

// @f4 0x140cf82b0  bsscript/BSScriptBoundScript.h:144
namespace ns_BSScript_BoundScript_dtor {
// Runs the cleanup hook, then destroys the owned member at offset 8.
// src: reasoned name (call pattern: a hook on this followed by a destructor on this+8).
extern void BSScript_BoundScript_ClearProperties();
extern void BSFixedString_dtor(void* owned);

struct BoundScript {
    uint64_t unk00;
    uint64_t sType;
};

void BSScript_BoundScript_dtor(BoundScript* self) {
    BSScript_BoundScript_ClearProperties();
    BSFixedString_dtor(&self->sType);
}
}   // namespace ns_BSScript_BoundScript_dtor

// @f4 0x140cf8300
namespace ns_CombatObjectSharedSaveLoadManager_dtor {
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_uint64_CombatObjectBase(uint64_t);

void CombatObjectSharedSaveLoadManager_dtor(int64_t self)

{
  CombatObjectSaveLoadManager_pInstance = 0;
  BSTScatterTableBase_dtor_uint64_CombatObjectBase((uint64_t)(self + 0x10));
  BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
  return;
}
}   // namespace ns_CombatObjectSharedSaveLoadManager_dtor

// @f4 0x140cf8360
namespace ns_BSScript_MergedBoundScript_dtor {
// Releasing one reference of the two intrusive reference-counted members of a
// resource object.  The pointed-to object holds a reference count, a string at
// +8 and another sub-object whose destructor is BSScript_BoundScript_ClearProperties.

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void BSScript_BoundScript_ClearProperties(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
}

class BSFixedString {
public:
    ~BSFixedString();
};

struct BoundScript {
    volatile long refCount;
    uint32_t pad;
    BSFixedString sType;
};

struct MergedBoundScript {
    BoundScript* pkChildScript;
    BoundScript* pkParentScript;
};

extern "C" long _InterlockedDecrement(volatile long*);

void BSScript_MergedBoundScript_dtor(MergedBoundScript* self)
{
    BoundScript* p = self->pkParentScript;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        BSScript_BoundScript_ClearProperties(p);
        p->sType.~BSFixedString();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    p = self->pkChildScript;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        BSScript_BoundScript_ClearProperties(p);
        p->sType.~BSFixedString();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
}
}   // namespace ns_BSScript_MergedBoundScript_dtor

// @f4 0x140cf8470
namespace ns_SavefileMetadata_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SavefileMetadata_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x148));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((self + 0x148)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>((self + 0x138));
    if (value5 != 0) {
        int value6 = MemoryManager_Instance_uiinitFence;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
        *reinterpret_cast<char**>((self + 0x138)) = 0;
    }
    char* value9 = *reinterpret_cast<char**>((self + 0x128));
    if (value9 != 0) {
        int value10 = MemoryManager_Instance_uiinitFence;
        if (value10 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value9, false);
        *reinterpret_cast<char**>((self + 0x128)) = 0;
    }
}
}   // namespace ns_SavefileMetadata_dtor

// @f4 0x140cf8560  bsscript/BSScriptBoundScript.h:147
namespace ns_BSScript_BoundScript_operator_delete {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_BoundScript_operator_delete(void* apMem)
{
    if (apMem != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMem, 0);
    }
}
}   // namespace ns_BSScript_BoundScript_operator_delete

// @f4 0x140cf85c0
namespace ns_BGSSaveLoadThread_AsyncRequest_operator_assign {
void BSFixedString_operator_assign(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadThread_AsyncRequest_operator_assign(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(((arg1 + 0x18) - 0x10));
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = value2;
    char* value3 = *reinterpret_cast<char**>(((arg1 + 0x18) - 0x8));
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x8)) = value3;
    BSFixedString_operator_assign((arg0 + 0x18), (arg1 + 0x18));
    return arg0;
}
}   // namespace ns_BGSSaveLoadThread_AsyncRequest_operator_assign

// @f4 0x140cf87a0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BGSSaveLoadFileEntry_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadFileEntry_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_BGSSaveLoadFileEntry_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BGSSaveLoadFileEntry_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BGSSaveLoadFileEntry_operator_call

// @f4 0x140cf8800  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_8b713c8c_operator_call {
void BGSLocation_HandleLocationLoad(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_8b713c8c_operator_call(void* self, char* akKey)
{
    char* value1 = *reinterpret_cast<char**>(akKey);
    BGSLocation_HandleLocationLoad(value1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_8b713c8c_operator_call

// @f4 0x140cf8820  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint64_BSFixedString {
void BSFixedString_operator_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint64_BSFixedString(void* apArg1, void* apArg2, void* arValue)
{
    BSFixedString_operator_assign(*(void**)apArg1, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_uint64_BSFixedString

// @f4 0x140cf8840  game/savegame/BGSSaveLoadManager.cpp:1458
namespace ns_LoadGameMissingContentCallBack_operator_call {
extern void* pSaveLoadManager;
extern uint32_t LoadGameMissingContentType;
void BGSSaveLoadManager_QueueSaveLoadTask(void* manager, uint32_t value);
void RevertUIFromBadSave(void* a, uint8_t kind);

void LoadGameMissingContentCallBack_operator_call(void* a, uint8_t acButtonPressed)
{
    if (acButtonPressed == 0)
    {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, LoadGameMissingContentType);
    }
    else if (acButtonPressed == 1)
    {
        RevertUIFromBadSave(a, acButtonPressed);
    }
}
}   // namespace ns_LoadGameMissingContentCallBack_operator_call

// @f4 0x140cf8870  game/savegame/BGSSaveLoadManager.cpp:1481
namespace ns_ObsoleteSaveCallback_operator_call {
extern void RevertUIFromBadSave();

void ObsoleteSaveCallback_operator_call(const void*, bool acButtonPressed)
{
    if (!acButtonPressed)
        RevertUIFromBadSave();
}
}   // namespace ns_ObsoleteSaveCallback_operator_call

// @f4 0x140cf8880
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSSaveLoadThread {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSSaveLoadThread(void** self, uint32_t flags) {
    self[208] = nullptr;
    self[0] = BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSSaveLoadThread

// @f4 0x140cf88e0
namespace ns_BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor {
struct BGSSaveLoadThread
{
    struct AsyncRequest;
};

template <class Message>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}
    BSTMessageQueue* BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template <>
BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>*
BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTMessageQueue::~BSTMessageQueue();
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor

// @f4 0x140cf8930
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cf8980
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadManager {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadManager(Cls* self, uint32_t flags)
{
    self->unk10 = 0;
    BSFixedString_dtor(&self->unk08);
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSaveLoadManager

// @f4 0x140cf89f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_CombatObjectBase {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_uint64_CombatObjectBase(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_CombatObjectBase

// @f4 0x140cf8a60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSFixedString(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uint64_BSFixedString

// @f4 0x140cf8ad0
namespace ns_NiPointer_bhkCharProxyController_scalar_deleting_dtor {
struct Object;
struct bhkCharProxyController;
struct NiRefObject;

struct Object
{
    bhkCharProxyController* m0; // +0x0
};

struct bhkCharProxyController
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiPointer_bhkCharProxyController_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m0->m10;
        if (_InterlockedDecrement((long*)&sub->m_uiRefCount) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPointer_bhkCharProxyController_scalar_deleting_dtor

// @f4 0x140cf8b40
namespace ns_BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x18);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSaveLoadThread_AsyncRequest_scalar_deleting_dtor

// @f4 0x140cf8ba0
namespace ns_BGSSaveLoadFile_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadFile_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSaveLoadFile_scalar_deleting_dtor

// @f4 0x140cf8c00
namespace ns_BGSSaveLoadFileEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadFileEntry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadFileEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadFileEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSaveLoadFileEntry_scalar_deleting_dtor

// @f4 0x140cf8c60
namespace ns_BGSSaveLoadManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSaveLoadManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSaveLoadManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSaveLoadManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSaveLoadManager_scalar_deleting_dtor

// @f4 0x140cf8cc0
namespace ns_BGSSaveLoadThread_scalar_deleting_dtor {
struct BGSSaveLoadThread;

struct BGSSaveLoadThread
{
    uint8_t pad0[0x58];
    void* HaveTask; // +0x58
    uint8_t pad60[0x20];
    void* m80; // +0x80
    uint8_t pad88[0x678];
    void* AsyncSaveLoadOperationQueue_pLLQueue; // +0x700
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* BGSSaveLoadThread_scalar_deleting_dtor(BGSSaveLoadThread* apArg1, int apArg2)
{
    apArg1->AsyncSaveLoadOperationQueue_pLLQueue = 0;
    apArg1->m80 = BSTMessageQueue_BGSSaveLoadThread_AsyncRequest_vftable;
    CloseHandle(apArg1->HaveTask);
    BSThread_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSSaveLoadThread_scalar_deleting_dtor

// @f4 0x140cf8d40
namespace ns_BSScript_BoundScript_scalar_deleting_dtor {
struct BoundScript;

struct BoundScript
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*, int);

void* BSScript_BoundScript_scalar_deleting_dtor(BoundScript* apArg1, int apArg2)
{
    BSScript_BoundScript_ClearProperties(apArg1, apArg2);
    BSFixedString_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_BoundScript_scalar_deleting_dtor

// @f4 0x140cf8db0
namespace ns_CombatObjectSharedSaveLoadManager_scalar_deleting_dtor {
struct CombatObjectSharedSaveLoadManager;

struct CombatObjectSharedSaveLoadManager
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern __declspec(thread) void* CombatObjectSaveLoadManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
void* BSTScatterTableBase_dtor_uint64_CombatObjectBase(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatObjectSharedSaveLoadManager_scalar_deleting_dtor(CombatObjectSharedSaveLoadManager* apArg1, int apArg2)
{
    CombatObjectSaveLoadManager_pInstance = 0;
    BSTScatterTableBase_dtor_uint64_CombatObjectBase(&apArg1->m10, apArg2);
    BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatObjectSharedSaveLoadManager_scalar_deleting_dtor

// @f4 0x140cf8e40
namespace ns_LoadGameMissingContentCallBack_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* LoadGameMissingContentCallBack_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::LoadGameMissingContentCallBack_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_LoadGameMissingContentCallBack_scalar_deleting_dtor

// @f4 0x140cf8e90
namespace ns_BSScript_MergedBoundScript_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSScript_MergedBoundScript_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_MergedBoundScript_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_MergedBoundScript_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_MergedBoundScript_scalar_deleting_dtor

// @f4 0x140cf8ef0
namespace ns_ObsoleteSaveCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* ObsoleteSaveCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::ObsoleteSaveCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ObsoleteSaveCallback_scalar_deleting_dtor

// @f4 0x140cf8f40
namespace ns_PlayerIDUpdater_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerDifficultySettingChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerDifficultySettingChanged@@@@)
template <>
class BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUPlayerIDUpdater@?A0xa4cb50b8@@; in an anonymous namespace in the original)
struct PlayerIDUpdater : public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual ~PlayerIDUpdater() {}
};

// src: RTTI (slot 0 of PlayerIDUpdater's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerIDUpdater* object, unsigned int flags)
{
    object->PlayerIDUpdater::~PlayerIDUpdater();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerIDUpdater_scalar_deleting_dtor

// @f4 0x140cf8fa0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BGSSaveLoadManager {
extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct Tag {};

struct ScrapAllocator
{
    uint64_t BufferA;
    void* data;
    uint32_t capacity;
};

struct ValueEntry
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

struct ValueArray : ScrapAllocator, BSTArrayBase
{
};

struct AllocatorFunctor
{
    void** unk00;
    ScrapAllocator* allocator;
};

uint32_t BSTArray_Add_BGSSaveLoadManager(ValueArray* array, ValueEntry& amValue, Tag)
{
    void** vtable = reinterpret_cast<void**>(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    AllocatorFunctor allocator;
    allocator.allocator = array;
    allocator.unk00 = vtable;
    const uint32_t index = array->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&allocator), array->capacity, sizeof(ValueEntry));
    ValueEntry* slot = static_cast<ValueEntry*>(array->data) + index;
    if (slot != nullptr) {
        slot->unk00 = 0;
        slot->unk08 = amValue.unk08;
        slot->unk0a = amValue.unk0a;
        uint64_t saved = amValue.unk00;
        amValue.unk00 = 0;
        slot->unk00 = saved;
        amValue.unk08 = 0;
        amValue.unk0a = 0;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSSaveLoadManager

// @f4 0x140cf9020  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread {
struct LockFreeQueue {
    void* items[0x10];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xf) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xf] = apElement;
    long tail = writeTail;
    if (items[tail & 0xf]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xf]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread

// @f4 0x140cf9100  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSaveLoadManager

// @f4 0x140cf9150  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cf91a0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_uint64_BSFixedString(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140cf9230  bscore/win32/bsstring_win32.h:47
namespace ns_BSprintf {
int BSprintf(const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    return vprintf(apFormat, args);
}
}   // namespace ns_BSprintf

// @f4 0x140cf92a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Clear {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSaveLoadFileEntryPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140cf92d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_Clear {


// The first base of bhkCharProxyController; it is not identified yet.
class Unknown_Base
{
public:
    virtual ~Unknown_Base();
    uint64_t unk08;
};


// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140cf92d0
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace ns_BSTArray_NiPointer_bhkCharProxyController_BSScrapArrayAllocator_Clear

// @f4 0x140cf9350  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Clear {
extern "C" void BSScript_MergedBoundScript_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSScript_MergedBoundScript_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Clear

// @f4 0x140cf93e0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadThread {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadThread: clears the object's 0x80-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadThread();

    uint64_t       table[0x10];  // 0
    Bucket buckets[4];    // 80
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadThread()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSSaveLoadThread

// @f4 0x140cf9430  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_uint_BSFixedString {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(char* apEntry, char* apNext, char* aKey, char* aValue)
{
    if (apEntry != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(aKey);
        *reinterpret_cast<uint32_t*>(apEntry) = value1;
        BSFixedString_ctor_2((apEntry + 0x8), aValue);
        *reinterpret_cast<char**>((apEntry + 0x10)) = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_uint_BSFixedString

// @f4 0x140cf9490  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_uint64_BSFixedString {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_uint64_BSFixedString(char* apEntry, char* apNext, char* aKey, char* aValue)
{
    if (apEntry != 0) {
        char* value1 = *reinterpret_cast<char**>(aKey);
        *reinterpret_cast<char**>(apEntry) = value1;
        BSFixedString_ctor_2((apEntry + 0x8), aValue);
        *reinterpret_cast<char**>((apEntry + 0x10)) = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_uint64_BSFixedString

// @f4 0x140cf9540  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLocation_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSLocation_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cf9580  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSTScatterTableDefaultKVStorage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x140cf95c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatObjectBase {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatObjectBase(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatObjectBase

// @f4 0x140cf9600  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_BSFixedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint64_BSFixedString(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint64_BSFixedString

// @f4 0x140cf9640  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_Destroy {
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_uint64_CombatObjectBase(uint64_t);

void BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_Destroy(int64_t apPtr)

{
  CombatObjectSaveLoadManager_pInstance = 0;
  BSTScatterTableBase_dtor_uint64_CombatObjectBase((uint64_t)(apPtr + 0x10));
  BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
  return;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_Destroy

// @f4 0x140cf9690  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSFixedString_BSTScatterTableHeapAllocator {
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableKernel_DestructEntry_BSFixedString_BSTScatterTableHeapAllocator(TargetObject* apEntry) {
    apEntry->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)apEntry + 0x08);
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x140cf9710  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiPointer_bhkCharProxyController {


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140cf9710
template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::DestructItems(uint32_t, uint32_t);
}   // namespace ns_BSTArray_DestructItems_NiPointer_bhkCharProxyController

// @f4 0x140cf9760  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems {
// The same machine code as BSTArray<BSScript::Variable,BSScrapArrayAllocator>::DestructItems(uint,uint) (0x14054ea20); the declarations below are named after that copy's types.

// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void BSScript_MergedBoundScript_dtor();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSScript_MergedBoundScript_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_DestructItems

// @f4 0x140cfa1a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BGSSaveLoadManager_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BGSSaveLoadManager_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSaveLoadManager_2

// @f4 0x140cfa200  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSFixedString_BGSSaveLoadManager_2 {
// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct ScatterTable
{
    uint32_t pad;
    uint32_t capacity;       // 0x04
    uint32_t freeCount;      // 0x08
    uint32_t freeIndex;      // 0x0c
    ScatterEntry* sentinel;  // 0x10, marks the end of a chain
};

// Walks the chain for hash looking for key; returns the entry or null.
ScatterEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSFixedString_BGSSaveLoadManager_2(ScatterTable* table, ScatterEntry* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry* result = 0;
    if (apTable)
    {
        ScatterEntry* entry = &apTable[aHashValue & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSFixedString_BGSSaveLoadManager_2

// @f4 0x140cfa260  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSFixedString {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedString_operator_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_uint_BSFixedString(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedString_operator_assign(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BSFixedString

// @f4 0x140cfa300  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint64_BSFixedString {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_uint64_BSFixedString(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedString_operator_assign(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint64_BSFixedString

// @f4 0x140cfa400  game/savegame/BGSSaveLoadFile.h:79
namespace ns_BGSSaveLoadFileEntry_GetLocation {
extern "C" void BGSSaveLoadFileEntry_LoadData(void* self);

struct BGSSaveLoadFileEntry {
    uint8_t unk00[0x18];
    void* pLocation;
};

extern "C" void* BGSSaveLoadFileEntry_GetLocation(BGSSaveLoadFileEntry* self)
{
    if (self->pLocation == nullptr) {
        BGSSaveLoadFileEntry_LoadData(self);
    }
    return self->pLocation;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetLocation

// @f4 0x140cfa430  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSFixedString {
// BSTScatterTableEntry<uint, BSFixedString>: one slot of the hash table.
struct UintBSFixedStringEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSFixedString: the counts of a hash table.
struct UintBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSFixedStringEntry* GetNewEntry(UintBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSFixedStringEntry* UintBSFixedStringEntryKernel::GetNewEntry(UintBSFixedStringEntry* apTable)
{
    UintBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSFixedString

// @f4 0x140cfa490  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLocation_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSLocation_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cfa4e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSFixedString {
// BSTScatterTableEntry<unsigned___int64, BSFixedString>: one slot of the hash table.
struct UInt64BSFixedStringEntry {
    uint64_t key;
    void* value;
    UInt64BSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSFixedString: the counts of a hash table.
struct UInt64BSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSFixedStringEntry* GetNewEntry(UInt64BSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSFixedStringEntry* UInt64BSFixedStringEntryKernel::GetNewEntry(UInt64BSFixedStringEntry* apTable)
{
    UInt64BSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint64_BSFixedString

// @f4 0x140cfa560  game/savegame/BGSSaveLoadManager.cpp:671
namespace ns_SavefileMetadata_GetPlayerID {
extern const char str_empty_36[];

struct SavefileMetadata
{
    unsigned char unk00[0x120];
    char* PlayerID;
    void* GetPlayerID();
};

void* TranslateFileIDToPlayerID_char(uint64_t length);

void* SavefileMetadata::GetPlayerID()
{
    char* cached = PlayerID;
    if (cached != 0)
        return cached;

    void* result = 0;
    if (unk00[0] != 0)
    {
        char* separator = strpbrk((char*)unk00, str_empty_36);
        if (separator != 0)
            result = TranslateFileIDToPlayerID_char((uint64_t)(separator + 1));
    }
    return result;
}
}   // namespace ns_SavefileMetadata_GetPlayerID

// @f4 0x140cfa5b0  game/savegame/BGSSaveLoadFile.h:78
namespace ns_BGSSaveLoadFileEntry_GetPlayerLevelProgress {
void BGSSaveLoadFileEntry_LoadData(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_GetPlayerLevelProgress(char* self, char* afProgress, char* afThreshold)
{
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x3C));
    *reinterpret_cast<uint32_t*>(afProgress) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x40));
    *reinterpret_cast<uint32_t*>(afThreshold) = value3;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetPlayerLevelProgress

// @f4 0x140cfa5f0  game/savegame/BGSSaveLoadFile.h:76
namespace ns_BGSSaveLoadFileEntry_GetPlayerTitle {
// src: reasoned name
struct BGSSaveLoadFileEntry {
    char unknown000[0x10];
    void* pPlayerTitle;

    void* BGSSaveLoadFileEntry_GetPlayerTitle();
};

void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* object);

// Updates the object, then returns its result.
void* BGSSaveLoadFileEntry::BGSSaveLoadFileEntry_GetPlayerTitle()
{
    BGSSaveLoadFileEntry_LoadData(this);
    return pPlayerTitle;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetPlayerTitle

// @f4 0x140cfa620  game/savegame/BGSSaveLoadFile.h:74
namespace ns_BGSSaveLoadFileEntry_GetSaveGameNumber {
struct BGSSaveLoadFileEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t iVersion;
    int uiSaveGameNumber;
    int GetSaveGameNumber();
};

void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* self);

// BGSSaveLoadFileEntry_GetSaveGameNumber: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int BGSSaveLoadFileEntry::GetSaveGameNumber()
{
    if (uiSaveGameNumber == -1)
        BGSSaveLoadFileEntry_LoadData(this);
    return uiSaveGameNumber;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetSaveGameNumber

// @f4 0x140cfa650  game/savegame/BGSSaveLoadManager.cpp:645
struct SaveNameInfo
{
    char name[0x11c];
    uint32_t cachedIndex;
    uint8_t unk120[0x39];
    uint8_t hasCachedIndex;
};

int SavefileMetadata_GetSaveNumber(SaveNameInfo* info)
{
    if (info->hasCachedIndex)
        return info->cachedIndex;

    int index = 1;
    if (_strnicmp(info->name, "Autosave", 8) == 0)
        index = atoi(info->name + 8);
    else if (_strnicmp(info->name, "Save", 4) == 0)
        index = atoi(info->name + 4);

    return index;
}

// @f4 0x140cfa6e0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSLocation_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSLocation_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSLocation_Hash

// @f4 0x140cfa8b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator

// @f4 0x140cfa950  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Insert

// @f4 0x140cfaa60  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140cfaaa0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSStringT {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_BSStringT(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_BSStringT

// @f4 0x140cfaae0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_CombatObjectSharedSaveLoadManager {
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_uint64_CombatObjectBase(uint64_t);

void BSTSingletonSDM_KillSDM_CombatObjectSharedSaveLoadManager(void)

{
  int64_t value1;
  value1 = BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
  if (BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager != 0) {
    CombatObjectSaveLoadManager_pInstance = 0
    ;
    BSTScatterTableBase_dtor_uint64_CombatObjectBase((uint64_t)(value1 + 0x10));
    BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
  }
  return;
}
}   // namespace ns_BSTSingletonSDM_KillSDM_CombatObjectSharedSaveLoadManager

// @f4 0x140cfab30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CombatObjectSharedSaveLoadManager {
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern __declspec(thread) uint64_t CombatObjectSaveLoadManager_pInstance;
void BSTScatterTableBase_dtor_uint64_CombatObjectBase(uint64_t);

void BSTSingletonSDMBase_KillSDM_CombatObjectSharedSaveLoadManager(void)

{
  int64_t value1;
  value1 = BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
  if (BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager != 0) {
    CombatObjectSaveLoadManager_pInstance = 0
    ;
    BSTScatterTableBase_dtor_uint64_CombatObjectBase((uint64_t)(value1 + 0x10));
    BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
  }
  return;
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CombatObjectSharedSaveLoadManager

// @f4 0x140cfab80  game/savegame/BGSSaveLoadManager.cpp:1519
namespace ns_LoadGameJob_Data_LoadGame {
uint8_t BGSSaveLoadManager_DoLoadGame(void* source, void* destination, uint32_t count, uint32_t mode, uint8_t primary, uint8_t secondary);

struct Data {
    void* rManager;
    void* pFileName;
    uint32_t DeviceID;
    uint32_t OutputStats;
    uint8_t _CheckForMods;
    uint8_t bIgnoreMissingContent;
    uint8_t bResult;
    uint8_t LoadGame();
};

uint8_t Data::LoadGame()
{
    uint8_t result = BGSSaveLoadManager_DoLoadGame(rManager, pFileName, DeviceID, OutputStats, _CheckForMods, bIgnoreMissingContent);
    bResult = result;
    return result;
}
}   // namespace ns_LoadGameJob_Data_LoadGame

// @f4 0x140cfabc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_MoveItems {
struct BGSSaveLoadFileEntry;  // BGSSaveLoadFileEntry

// BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>
struct BGSSaveLoadFileEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSaveLoadFileEntryPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSSaveLoadFileEntry*));
}
}   // namespace ns_BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_MoveItems

// @f4 0x140cfabf0  bscore/bstlocklessqueue.h:289
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing {
    void* slots[16];
    volatile long head;
    char pad1[0x7C];
    volatile long reclaim;
    char pad2[0x7C];
    volatile long tail;
};

void* RingQueuePop(DshRing* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0xf);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0xf] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}

// @f4 0x140cfaca0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLocation_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLocation_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cfacb0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTScatterTableHeapAllocator()
{
}

// @f4 0x140cfacc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_CombatObjectBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_CombatObjectBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_CombatObjectBase

// @f4 0x140cfacd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint64_BSFixedString

// @f4 0x140cface0  bscore/bstevent.h:207
namespace ns_BSTEventSource_EndLoadGameEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_EndLoadGameEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_EndLoadGameEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_EndLoadGameEvent_Notify

// @f4 0x140cfafe0  bscore/bstevent.h:207
namespace ns_BSTEventSource_SaveLoadMessageTypeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_SaveLoadMessageTypeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SaveLoadMessageTypeEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_SaveLoadMessageTypeEvent_Notify

// @f4 0x140cfb2e0  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_Pop {
void BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPop();

void BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_Pop(void)
{
    BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPop();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_Pop

// @f4 0x140cfb2f0  game/savegame/BGSSaveLoadManager.cpp:317
namespace ns_PlayerIDUpdater_ProcessEvent {
extern unsigned char MainMenu_bLoadFromMainMenu;
extern void* pSaveLoadManager;
void BGSSaveLoadManager_UpdateCurrentPlayerID(void*, unsigned char);

int PlayerIDUpdater_ProcessEvent()
{
    if (MainMenu_bLoadFromMainMenu == 0)
    {
        BGSSaveLoadManager_UpdateCurrentPlayerID(pSaveLoadManager, 1);
    }
    return Continue;
}
}   // namespace ns_PlayerIDUpdater_ProcessEvent

// @f4 0x140cfb330  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_Push {
void BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPush();

void BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_Push(void)
{
    BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPush();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_Push

// @f4 0x140cfb340  bssystemutilities/BSSaveDataSystemUtility.h:45
namespace ns_BSSaveDataSystemUtility_QActive {
struct BSSaveDataSystemUtility {
    uint64_t unk00;
    uint64_t pSaveDataEventCallback;
    uint8_t bIsActive;
    unsigned int QActive();
};

unsigned int BSSaveDataSystemUtility::QActive() {
    return bIsActive;
}
}   // namespace ns_BSSaveDataSystemUtility_QActive

// @f4 0x140cfb350  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatObjectSharedSaveLoadManager;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_CombatObjectSharedSaveLoadManager;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CombatObjectSharedSaveLoadManager_QBuffer

// @f4 0x140cfb360  game/savegame/BGSSaveLoadManager.h:77
namespace ns_BGSSaveLoadThread_QBusy {
struct BGSSaveLoadThread {
    uint64_t unk00;
    uint64_t CriticalSection_CriticalSection_DebugInfo;
    uint64_t unk10;
    uint64_t CriticalSection_CriticalSection_OwningThread;
    uint64_t CriticalSection_CriticalSection_LockSemaphore;
    uint64_t CriticalSection_CriticalSection_SpinCount;
    uint64_t m_ThreadHandle;
    uint64_t m_ParentHandle;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t IsRunnning;
    uint8_t IsBusy;
    unsigned int QBusy();
};

unsigned int BGSSaveLoadThread::QBusy() {
    return IsBusy;
}
}   // namespace ns_BGSSaveLoadThread_QBusy

// @f4 0x140cfb370  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_uint64 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_uint64(void*);

void BSTHashMapBase_QContainsKey_uint64(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_uint64(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_uint64

// @f4 0x140cfb380  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_uint64_BSFixedString {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_uint64_BSFixedString(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_uint64_BSFixedString

// @f4 0x140cfb3f0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_uint64_BSFixedString {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_uint64_BSFixedString

// @f4 0x140cfb730  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BSFixedString {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSSaveLoadManager_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_uint_BSFixedString();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_uint_BSFixedString() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSaveLoadManager_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSFixedString

// @f4 0x140cfb840  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy

// @f4 0x140cfb950  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint64_BSFixedString {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_uint64_BSFixedString_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_uint64_BSFixedString();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_uint64_BSFixedString() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_uint64_BSFixedString_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint64_BSFixedString

// @f4 0x140cfba60  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_BoundScript_Release {
extern "C" void BSScript_BoundScript_ClearProperties();
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BoundScript {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[0x10];
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSScript_BoundScript_Release(BoundScript* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        BSScript_BoundScript_ClearProperties();
        BSFixedString_dtor(&apPtr->unk08);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_BoundScript_Release

// @f4 0x140cfbb00  bscore/BSTArray.inl:1040
void BSTArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140cfbb60  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint64_BSFixedString {
// BSTHashMapBase_RemoveAt_uint64_BSFixedString: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint64_BSFixedString(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint64_BSFixedString(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint64_BSFixedString

// @f4 0x140cfbbc0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_uint64_BSFixedString {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_uint64_BSFixedString(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_uint64_BSFixedString

// @f4 0x140cfbbf0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSFixedString {
// BSTScatterTableBase_RemoveAtImpl_uint64_BSFixedString: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint64_BSFixedString(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint64_BSFixedString(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSFixedString(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint64_BSFixedString

// @f4 0x140cfbc50  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_BSStringT {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void** data;
    uint8_t unk10[8];
    uint32_t count;
};

extern "C" void BSTArray_RemoveLast_BSStringT(Cls* self)
{
    uint32_t idx = self->count - 1;
    void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(idx) << 4));
    void* ptr = *slot;
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        *slot = nullptr;
    }
    --self->count;
}
}   // namespace ns_BSTArray_RemoveLast_BSStringT

// @f4 0x140cfbd10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadManager_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadManager_2

// @f4 0x140cfbe60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140cfc000  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSFixedString_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSFixedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_uint64_BSFixedString_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_BSFixedString(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x140cfc160  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSFixedString_BSTScatterTableDefaultKVStorage {
// src: PC_PDB_2019 0x140cfc160

extern "C" void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_uint_BSFixedString(void* self);

struct Table { uint8_t pad[0x20]; void* entries; };

bool BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSFixedString_BSTScatterTableDefaultKVStorage(Table* self, const uint32_t& aKey, const uint32_t& aValue)
{
    uint32_t crcRaw;
    BSCRC32_GenerateCRC_2(crcRaw, aKey, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(self, self->entries, crc, aKey, aValue, &functor);
    while (result == 0) {
        BSTScatterTableBase_Rehash_uint_BSFixedString(self);
        result = BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(self, self->entries, crc, aKey, aValue, &functor);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_uint_BSFixedString_BSTScatterTableDefaultKVStorage

// @f4 0x140cfc200  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSaveLoadManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BSFixedString(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSSaveLoadManager(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BSFixedString(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x140cfc290  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSLocation_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140cfc320  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSFixedString_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uint64_BSFixedString(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BSFixedString_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uint64_BSFixedString(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x140cfc5d0  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPop {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSSaveLoadThread(void* ring);
extern "C" void BSFixedString_operator_assign(void* dst, void* src);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(void* self, void* item);

struct Cls {
    uint8_t unk00[0x680];
    uint8_t* unk680;
};

struct AsyncRequest {
    uint32_t TaskTypeID;
    uint8_t unk04[4];
    void* Savefile;
    void* TaskFinishedCB;
    uint8_t unk18[8];
};

extern "C" bool BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPop(Cls* self, AsyncRequest* aMessage)
{
    void* item;
    if (self->unk680 != nullptr) {
        item = BSTLocklessQueue_PtrMultiProdCons_Next_BGSSaveLoadThread(self->unk680 + 0x100);
    } else {
        item = nullptr;
    }
    bool result = item != nullptr;
    if (result) {
        AsyncRequest* src = static_cast<AsyncRequest*>(item);
        aMessage->TaskTypeID = src->TaskTypeID;
        aMessage->Savefile = src->Savefile;
        aMessage->TaskFinishedCB = src->TaskFinishedCB;
        BSFixedString_operator_assign(&aMessage->unk18, &src->unk18);
        BSFixedString_dtor(&src->unk18);
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(self->unk680 + 0x380, item);
    }
    return result;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPop

// @f4 0x140cfc680  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPush {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSSaveLoadThread(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(void* self, void* item);

struct Cls {
    uint8_t unk00[0x680];
    uint8_t* unk680;
};

struct AsyncRequest {
    uint32_t TaskTypeID;
    uint32_t unk04;
    void* Savefile;
    void* TaskFinishedCB;
    uint8_t unk18[0x18];
};

extern "C" bool BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPush(Cls* self, AsyncRequest* aMessage)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next_BGSSaveLoadThread(self->unk680 + 0x380);
    bool dil = rax != nullptr;
    if (dil) {
        AsyncRequest* rbx;
        if (rax != nullptr) {
            rbx = static_cast<AsyncRequest*>(rax);
            rbx->TaskTypeID = aMessage->TaskTypeID;
            rbx->Savefile = aMessage->Savefile;
            rbx->TaskFinishedCB = aMessage->TaskFinishedCB;
            BSFixedString_ctor_2(&rbx->unk18, &aMessage->unk18);
        } else {
            rbx = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSSaveLoadThread(self->unk680 + 0x100, rbx);
    }
    return dil;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSSaveLoadThread_AsyncRequest_8_TryPush

// @f4 0x142a9ce60  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager

// @f4 0x142a9ce90  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9cea0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a9cef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager

// @f4 0x142a9cf00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager

// @f4 0x142a9cf10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager

// @f4 0x142a9cf20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager

// @f4 0x142a9cf30  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSaveLoadManager);
}

// @f4 0x142a9cf40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager

// @f4 0x142a9cf50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager

// @f4 0x142a9cf60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager

// @f4 0x142a9cf70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSaveLoadManager {
extern float DEG_1_BGSSaveLoadManager;
extern float real_41700000;
extern float DEG_15_BGSSaveLoadManager;

void init_DEG_15_BGSSaveLoadManager()
{
	DEG_15_BGSSaveLoadManager = real_41700000 * DEG_1_BGSSaveLoadManager;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadManager

// @f4 0x142a9cf90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSaveLoadManager {
extern float DEG_TO_RAD_BGSSaveLoadManager;
extern float DEG_1_BGSSaveLoadManager;

void init_DEG_1_BGSSaveLoadManager()
{
    DEG_1_BGSSaveLoadManager = DEG_TO_RAD_BGSSaveLoadManager;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadManager

// @f4 0x142a9cfb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadManager, 0);
}

// @f4 0x142a9cfc0  game/savegame/BGSSaveLoadManager.cpp:324
namespace ns_init_IDUpdater {
void atexit_IDUpdater();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object IDUpdater is statically initialised with the `anonymous namespace'::PlayerIDUpdater vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerIDUpdater object.
int RegisterExitDestructor_PlayerIDUpdater()
{
    return atexit_atonexit(atexit_IDUpdater);
}
}   // namespace ns_init_IDUpdater

// @f4 0x142a9d400  game/savegame/BGSSaveLoadManager.cpp:161
namespace ns_init_bOutputSaveGameScreenshot {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bOutputSaveGameScreenshot;   // INISetting "bOutputSaveGameScreenshot:SaveGame"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bOutputSaveGameScreenshot();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bOutputSaveGameScreenshot:SaveGame": registers it with the INISettingCollection.
// src: STRING "bOutputSaveGameScreenshot:SaveGame" (the key of the setting at bOutputSaveGameScreenshot)
void InitINISetting_bOutputSaveGameScreenshot_SaveGame()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bOutputSaveGameScreenshot);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bOutputSaveGameScreenshot);
}
}   // namespace ns_init_bOutputSaveGameScreenshot

// @f4 0x142a9d4d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadManager {
extern float fHk2BSScaleSC_BGSSaveLoadManager;
extern float fBS2HkScaleSC_BGSSaveLoadManager;

float init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadManager()
{
    fBS2HkScaleSC_BGSSaveLoadManager = 1.0f / fHk2BSScaleSC_BGSSaveLoadManager;
    return 1.0f / fHk2BSScaleSC_BGSSaveLoadManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadManager

// @f4 0x142a9d4f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadManager {
extern float DEG_15_BGSSaveLoadManager;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadManager()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadManager = DEG_15_BGSSaveLoadManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadManager

// @f4 0x142a9d580  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadManager {
extern float DEG_1_BGSSaveLoadManager;
extern float fSmallAngleS_BGSSaveLoadManager;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadManager()
{
    fSmallAngleS_BGSSaveLoadManager = DEG_1_BGSSaveLoadManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadManager

// @f4 0x142a9d5a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadManager {
extern float DEG_1_BGSSaveLoadManager;
extern float fSmallAngleSpeedS_BGSSaveLoadManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadManager()
{
    fSmallAngleSpeedS_BGSSaveLoadManager = DEG_1_BGSSaveLoadManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadManager

// @f4 0x142a9d680  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSSaveLoadManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSSaveLoadManager, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager

// @f4 0x142a9d6b0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadManager {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSSaveLoadManager[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadManager();

void init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadManager()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSSaveLoadManager, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadManager);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadManager

// @f4 0x142a9d7a0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSSaveLoadManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSSaveLoadManager, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager

// @f4 0x142a9d7d0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSSaveLoadManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSSaveLoadManager, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager

// @f4 0x142a9d800  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSSaveLoadManager[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSSaveLoadManager, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager

// @f4 0x142a9d830  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadManager {
extern float fBS2HkScaleSC_BGSSaveLoadManager;
extern float vBS2HkScaleSC_BGSSaveLoadManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadManager;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadManager()
{
	vBS2HkScaleSC_BGSSaveLoadManager = fBS2HkScaleSC_BGSSaveLoadManager;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadManager = fBS2HkScaleSC_BGSSaveLoadManager;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadManager = fBS2HkScaleSC_BGSSaveLoadManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadManager

// @f4 0x142a9d860  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadManager {
extern float fHk2BSScaleSC_BGSSaveLoadManager;
extern float vHk2BSScaleSC_BGSSaveLoadManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadManager;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadManager()
{
	vHk2BSScaleSC_BGSSaveLoadManager = fHk2BSScaleSC_BGSSaveLoadManager;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadManager = fHk2BSScaleSC_BGSSaveLoadManager;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadManager = fHk2BSScaleSC_BGSSaveLoadManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadManager

// @f4 0x142bd83d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadManager

// @f4 0x142bd8430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadManager

// @f4 0x142bd8440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadManager

// @f4 0x142bd8450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadManager

// @f4 0x142bd8460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BGSSaveLoadManager

// @f4 0x142bd8470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSaveLoadManager

// @f4 0x142bd8480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadManager

// @f4 0x142bd8490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BGSSaveLoadManager

// @f4 0x142bd84a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BGSSaveLoadManager

// @f4 0x142bd84b0
namespace ns_atexit_IDUpdater {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
extern void* IDUpdater;

void atexit_IDUpdater()
{
    IDUpdater = &BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
}
}   // namespace ns_atexit_IDUpdater

// @f4 0x142bd84c0
namespace ns_atexit_LoadGameJob_JList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadGameJob_JList;
void BSJobs_JobList_dtor(void *object);

void atexit_LoadGameJob_JList() { BSJobs_JobList_dtor(&LoadGameJob_JList); }
}   // namespace ns_atexit_LoadGameJob_JList

// @f4 0x142bd8750
namespace ns_atexit_bOutputSaveGameScreenshot {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "bOutputSaveGameScreenshot:SaveGame" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bOutputSaveGameScreenshot;

void SettingDestructor_bOutputSaveGameScreenshot_SaveGame()
{
    bOutputSaveGameScreenshot = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bOutputSaveGameScreenshot);

    Setting_dtor(&bOutputSaveGameScreenshot);
}
}   // namespace ns_atexit_bOutputSaveGameScreenshot

// @f4 0x142bd8890
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSSaveLoadManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager() { BSFixedString_dtor(&sBaseObjectNameC_BGSSaveLoadManager); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadManager

// @f4 0x142bd88a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSSaveLoadManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadManager() { BSFixedString_dtor(&sEmptyStateNameC_BGSSaveLoadManager); }

// @f4 0x142bd8930
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSSaveLoadManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager() { BSFixedString_dtor(&sSelfVarNameC_BGSSaveLoadManager); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadManager

// @f4 0x142bd8940
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSSaveLoadManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager() { BSFixedString_dtor(&sStateVarNameC_BGSSaveLoadManager); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadManager

// @f4 0x142bd8950
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSSaveLoadManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSSaveLoadManager); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadManager
