// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <string.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiPointer.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "hkPlanarPrelude.h"
#include "types/BGSSaveLoadFile.h"
#include "types/Sky.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/BGSPrimitive.h"
#include "types/INTERIOR_DATA.h"
#include "types/NavMeshArray.h"
#include "types/TESFullName.h"
#include "types/TESObjectLAND.h"

// @f4 0x140cec500  game/savegame/BGSSaveLoadManager.cpp:830
namespace ns_BGSSaveLoadThread_ExecuteTask {
// BGSSaveLoadThread::ExecuteTask  src: PDB 1.10.155 0x140cec500



class BGSSaveLoadManager {
public:
    void CloseSaveFile(BGSSaveLoadFile* file, bool unk);
    void BuildSaveGameList(uint64_t unk);
    void DeleteSaveFile(const char* name, int unk, bool unk2);

    uint8_t unk00[0xd8];
    uint64_t DisplayPlayerID;
    uint8_t unkE0[0x50];
    BGSSaveLoadFile* currentFile;
};

extern BGSSaveLoadManager* pSaveLoadManager;

class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility& QInstance();

    virtual void Unk00();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName();
    virtual void SaveData();
    virtual void LoadData();
    virtual void DeleteData();
    virtual void AutoSaveData();
    virtual void AutoLoadData();
    virtual void QuickSaveData();
    virtual void QuickLoadData();
    virtual void SaveUserData();
    virtual void LoadUserData();
    virtual void CallPlatformSpecificUI();
    virtual void Execute();
};

struct Task {
    Task() : op(0), file(0), callback(0) {}

    uint32_t op;
    BGSSaveLoadFile* file;
    void (*callback)(bool);
    BSFixedString name;
};

struct TaskQueue {
    virtual void Unk00();
    virtual void Push();
    virtual void TryPush();
    virtual void Pop();
    virtual bool GetTask(Task* task);
};

struct BGSSaveLoadThread {
    uint8_t unk00[0x51];
    bool busy;
    uint8_t unk52[0x2e];
    TaskQueue queue;
    void ExecuteTask();
};

void BGSSaveLoadThread::ExecuteTask()
{
    busy = true;

    Task request;

    while (queue.GetTask(&request)) {
        uint32_t op = request.op;
        bool closed = false;
        bool deleteFile = false;

        if (op & 1) {
            if (request.file != pSaveLoadManager->currentFile) {
                pSaveLoadManager->CloseSaveFile(request.file, true);
            }
            closed = true;
            deleteFile = closed;
        } else if (op & 2) {
            if (request.file != pSaveLoadManager->currentFile) {
                pSaveLoadManager->CloseSaveFile(request.file, true);
            }
            closed = true;
            deleteFile = closed;
        } else if (op & 4) {
            pSaveLoadManager->BuildSaveGameList(pSaveLoadManager->DisplayPlayerID);
            closed = true;
        } else if (op & 8) {
            BSSaveDataSystemUtility::QInstance().Execute();
        }

        if (closed) {
            if (request.name.QLength() != 0) {
                pSaveLoadManager->DeleteSaveFile(request.name.QString(), -1, deleteFile);
            }
        }

        if (request.callback) {
            request.callback(closed);
        }
    }

    busy = false;
}
}   // namespace ns_BGSSaveLoadThread_ExecuteTask

// @f4 0x140cec960  game/savegame/BGSSaveLoadManager.cpp:870
namespace ns_BGSSaveLoadManager_Create {
// src: PC_PDB_2019 0x140cec960


enum MEM_CONTEXT {
    MEM_CONTEXT_SAVELOAD = 0x58
};

// Thread-local active memory allocation context (.tls + 0x9c0).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT eNewContext) {
        m_eOldContext = etMemContextS;
        etMemContextS = eNewContext;
    }

    ~AutoMemContext() {
        etMemContextS = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

class BSSaveDataSystemUtility {
public:
    enum RESULT {};

    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual uint32_t vslot05(const char* apName, uint64_t a2, uint64_t a3);

    static BSSaveDataSystemUtility& QInstance();

    // Unmodeled base/utility members up to callback pointers at +0x268..+0x278.
    uint64_t m_sysUtilState[0x260 / 8];
    void (*pSysUtilDeleteCompleteCallback)(RESULT);
    uint64_t (*pSysUtilSaveIdCallback)(const char*);
    void (*pSysUtilLoadNameCallback)(uint64_t, BSFixedString&);
};

class BGSSaveLoadFile;
class BGSSaveLoadFileEntry;
class NiTexture;

template <class T>
struct BGSSaveArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Layout matches PC_PDB_2019 (offsets 8..296, total size 0x980 / 2432 bytes).
class BGSSaveLoadManager {
public:
    BGSSaveLoadManager();
    static void Create();

protected:
    static void SysUtilDeleteCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult);

public:
    void* vtbl; // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
    BGSSaveArray<BGSSaveLoadFileEntry*> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    uint64_t SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    uint64_t uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    uint64_t PlayerIDNameMap[6];
    uint64_t EditorIdLocationMap[6];
    uint64_t CurrentPlayerID;
    uint64_t DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    uint64_t AutosaveFileNames[6];
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void* pSysUtilSaveCompleteCallback;
    void* pSysUtilLoadCompleteCallback;
    uint64_t SaveDataCreateImage[3];
    uint64_t SaveDataBackgroundImage[3];
    uint64_t SaveDataIconEncodedImage[3];
    NiTexture* spScreenshot;
    uint64_t SaveLoadTasksThread[(2432 - 416) / 8];
};

extern BGSSaveLoadManager* pSaveLoadManager;
// 0-arg vslot +0x98 thunk (/OPT:ICF-folded with ValidateUserAsync at 0x14292c1c0).
extern bool BSSaveDataSystemUtility_GetCanSave(BSSaveDataSystemUtility*);
extern uint64_t TranslateFileIDToPlayerID_char(const char*);
extern void TranslatePlayerIDToPlayerNameSuffix(uint64_t, BSFixedString&);

void BGSSaveLoadManager::Create() {
    AutoMemContext memCtx(MEM_CONTEXT_SAVELOAD);

    void* pMem = MemoryManager::Instance().Allocate(sizeof(BGSSaveLoadManager), 0, false);
    if (pMem) {
        pSaveLoadManager = new (pMem) BGSSaveLoadManager();
    } else {
        pSaveLoadManager = 0;
    }

    pSaveLoadManager->bHasSaveData =
        (BSSaveDataSystemUtility_GetCanSave(&BSSaveDataSystemUtility::QInstance()) &&
         BSSaveDataSystemUtility::QInstance().vslot05("-SAVE-", 0, 0) != 0) ? true : false;

    BSSaveDataSystemUtility::QInstance().pSysUtilDeleteCompleteCallback =
        &BGSSaveLoadManager::SysUtilDeleteCompleteCallback;
    BSSaveDataSystemUtility::QInstance().pSysUtilSaveIdCallback = &TranslateFileIDToPlayerID_char;
    BSSaveDataSystemUtility::QInstance().pSysUtilLoadNameCallback = &TranslatePlayerIDToPlayerNameSuffix;
}
}   // namespace ns_BGSSaveLoadManager_Create

// @f4 0x140ceeb90  game/savegame/BGSSaveLoadManager.cpp:3011
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSSaveLoadManager_BuildSaveGameList {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
typedef unsigned __int64 PlayerIDType;
typedef void *HANDLE;
struct _FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  _FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);
extern __declspec(thread) unsigned etMemContextS;
extern char BSUtilities_pPersonalPath[];
extern const char *sLocalSavePath_uValue_str;
extern const char str_empty_4[], str_empty_36[];
extern unsigned SurvivalSaveFlag, ModdedSaveFlag, iAutoSaveCount_uValue_str;

struct MemoryContextScope {
  unsigned saved;
  MemoryContextScope(unsigned value) : saved(etMemContextS) { etMemContextS = value; }
  ~MemoryContextScope() { etMemContextS = saved; }
};
struct SaveString {
  char *text;
  unsigned lengths;
  SaveString() : text(0), lengths(0) {}
};
class SavefileMetadata {
public:
  char FileNameA[260];
  _FILETIME CreationTimestamp;
  unsigned __int64 PlayerLevel;
  unsigned FilenameVersion, SaveGameNumber;
  PlayerIDType PlayerID;
  SaveString PlayerName, PlayerLocID, PlayTime;
  bool IsValid, HasSaveNumber, NeedsSync, Modded;
  bool Survival;
  SavefileMetadata()
      : PlayerLevel(0), FilenameVersion(0), SaveGameNumber(0), PlayerID(0), IsValid(false),
        HasSaveNumber(false), NeedsSync(false), Modded(false), Survival(false) {
    memset(FileNameA, 0, sizeof(FileNameA));
  }
  ~SavefileMetadata();
  void FillDataFromFileName(const char *);
  __forceinline PlayerIDType GetPlayerID() const {
    if (PlayerID)
      return PlayerID;
    PlayerIDType id = 0;
    if (FileNameA[0]) {
      const char *part = strpbrk(FileNameA, str_empty_36);
      if (part)
        id = ParsePlayerID(++part);
    }
    return id;
  }

  // The player field has eight hexadecimal digits and optional survival and modded flags.
  static __forceinline PlayerIDType ParsePlayerID(const char *digits) {
    PlayerIDType id = 0;
    if (digits && *digits) {
      char *end = 0;
      id = _strtoui64(digits, &end, 16);
      if (end - digits != 8)
        id = 0;
      else if (end) {
        if (*end == 'S') {
          id |= PlayerIDType(SurvivalSaveFlag) << 32;
          ++end;
        }
        if (*end == 'M')
          id |= PlayerIDType(ModdedSaveFlag) << 32;
      }
    }
    return id;
  }

  unsigned GetSaveNumber() const {
    if (HasSaveNumber)
      return SaveGameNumber;
    unsigned result = 1;
    if (!_strnicmp(FileNameA, "Autosave", 8))
      result = atoi(FileNameA + 8);
    else if (!_strnicmp(FileNameA, "Save", 4))
      result = atoi(FileNameA + 4);
    return result;
  }
};

class BGSSaveLoadFileEntry {
public:
  char *pFileName;
  char *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
  int iVersion;
  unsigned uiSaveGameNumber;
};
class BGSSaveLoadManager;
struct SaveFilter {
  PlayerIDType &id;
  BGSSaveLoadManager *manager;
  bool &collect;
};
// The filter receives its captured state first and the parsed metadata second.
extern void BGSSaveLoadManager_lambda_5e6a89b4_operator_call(const SaveFilter *, const SavefileMetadata &);
// The three predicates pass the entry's filename to prefix checks for
// Autosave, Quicksave and Exitsave, in that order.
extern bool BGSSaveLoadFileEntry_IsAutosave(BGSSaveLoadFileEntry *);
extern bool BGSSaveLoadFileEntry_IsQuicksave(BGSSaveLoadFileEntry *);
extern bool BGSSaveLoadFileEntry_IsExitsave(BGSSaveLoadFileEntry *);
extern void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry *);
typedef BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> SaveGameArray;
// ClearArray takes the list by reference and a flag to release its storage.
extern void ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(SaveGameArray &, bool);
extern void BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(const unsigned &, const BSFixedString &);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);

template <typename Key> struct SaveEntry {
  Key key;
  BSFixedString value;
  SaveEntry *next;
  SaveEntry(const Key &k, const BSFixedString &v, SaveEntry *n) : key(k), value(v), next(n) {}
};
template <typename Key> struct SaveMap {
  struct HashPolicy {
  } policy;
  struct Kernel {
    typedef SaveEntry<Key> Entry;
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    void Insert(const Key &, const BSFixedString &);
  } kernel;
  unsigned size() const { return kernel.capacity - kernel.freeCount; }
};
typedef SaveMap<unsigned>::Kernel SaveKernel;
typedef SaveKernel::Entry AutosaveEntry;
// The kernel is the receiver. Both allocation and insertion also receive the table.
extern AutosaveEntry *BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(SaveKernel *, AutosaveEntry *);
extern void BSTScatterTableBase_Rehash_uint_BSFixedString(SaveKernel *);

// ConstructEntry receives the destination, link and both source references.
// @f4-second-body 0x140cf9430
void BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(AutosaveEntry *dest, AutosaveEntry *next, const unsigned &key,
                   const BSFixedString &value) {
  new (dest) AutosaveEntry(key, value, next);
}

// SetAtIfNotPresent passes the kernel first and the storage pointer second.
// @f4-second-body 0x140cf6410
int BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(SaveKernel *self, AutosaveEntry *apTable, unsigned auiHashValue,
                  const unsigned &aKey, const BSFixedString &aValue,
                  NoOpPreviousValueFunctor &arPreviousValueHandler) {
  int result = 0;
  if (apTable) {
    AutosaveEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) AutosaveEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = 1;
    } else {
      AutosaveEntry *current = slot;
      do {
        if (current->key == aKey) {
          result = -1;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        AutosaveEntry *available = BSTScatterTableKernel_GetNewEntry_uint_BSFixedString(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32_GenerateCRC_2(hash, slot->key, 0);
          AutosaveEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(available, slot->next, aKey, aValue);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(AutosaveEntry), slot, sizeof(AutosaveEntry));
            head->next = available;
            BSTScatterTableKernel_ConstructEntry_uint_BSFixedString(slot, self->sentinel, aKey, aValue);
          }
          result = 1;
        }
      }
    }
  }
  return result;
}

template <> __forceinline void SaveKernel::Insert(const unsigned &key, const BSFixedString &value) {
  NoOpPreviousValueFunctor previous;
  unsigned crc;
  BSCRC32_GenerateCRC_2(crc, key, 0);
  const unsigned hash = crc;
  while (!BSTScatterTableKernel_SetAtIfNotPresent_BGSSaveLoadManager(this, entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_uint_BSFixedString(this);
}

namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  SaveGameArray SaveGameListA;
  bool bIsSaveListBuilt;
  unsigned iSaveGameCount, iCurrentSaveGameNumber;
  PlayerIDType SaveGameListBuildID;
  unsigned uiCurrentAutoSaveNumber;
  bool bSimulatedMode, bAutosaveDisabledForDiskspace;
  unsigned uiQueuedTasks;
  unsigned SaveOperationDelayCounter;
  BGSSaveLoadFileEntry *pQueuedEntryToLoad;
  unsigned __int64 uiLastSaveTime;
  bool bSavingAllowed;
  char *pMostRecentSaveGame;
  int iMostRecentSaveGameDeviceID;
  SaveMap<PlayerIDType> PlayerIDNameMap;
  SaveMap<BSFixedString> EditorIdLocationMap;
  PlayerIDType CurrentPlayerID, DisplayPlayerID;
  BSFixedString SavefileNameToDelete;
  SaveMap<unsigned> AutosaveFileNames;
  BSFixedString QuicksaveFileName, ExitsaveFileName;
  void ConvertSaveGames();
  void BuildSaveGameList(PlayerIDType aPlayerID);
};

typedef BGSSaveLoadFileEntry *File;
typedef File *Cursor;
struct ReverseIterator {
  Cursor current;
  ReverseIterator(Cursor slot) : current(slot) {}
  bool operator!=(const ReverseIterator &other) const { return current != other.current; }
  File operator*() const { return *current; }
  ReverseIterator &operator++() {
    --current;
    return *this;
  }
};
struct SaveFiles {
  const SaveGameArray &files;
  ReverseIterator begin() const {
    Cursor data = static_cast<Cursor>(files.data);
    return !files.size ? 0 : data + (files.size - 1);
  }
  ReverseIterator end() const {
    Cursor data = static_cast<Cursor>(files.data);
    return !files.size ? 0 : data - 1;
  }
};

// src: PC_PDB_2019 0x140ceeb90
void BGSSaveLoadManager::BuildSaveGameList(PlayerIDType aPlayerID) {
  MemoryContextScope context(0x58);
  ConvertSaveGames();
  if (bIsSaveListBuilt) {
    ClearArray_BGSSaveLoadFileEntry_BSTArrayHeapAllocator(SaveGameListA, true);
    bIsSaveListBuilt = false;
    iSaveGameCount = 0;
  }
  iCurrentSaveGameNumber = 1;
  uiCurrentAutoSaveNumber = 0;
  SaveGameListBuildID = aPlayerID;
  bool bcollectplayerIDs = !PlayerIDNameMap.size() && !aPlayerID;
  SaveFilter AddSaveGameFiltered = {aPlayerID, this, bcollectplayerIDs};
  char searchPath[260];
  WIN32_FIND_DATAA data;
  strcpy_s(searchPath, BSUtilities_pPersonalPath);
  strcat_s(searchPath, sLocalSavePath_uValue_str);
  CreateDirectoryA(searchPath, 0);
  strcat_s(searchPath, str_empty_4);
  strcat_s(searchPath, ".fos");
  HANDLE files = FindFirstFileA(searchPath, &data);
  if (files != reinterpret_cast<HANDLE>(-1)) {
    do {
      if (data.nFileSizeLow) {
        SavefileMetadata saveParser;
        saveParser.FillDataFromFileName(data.cFileName);
        BGSSaveLoadManager_lambda_5e6a89b4_operator_call(&AddSaveGameFiltered, saveParser);
      }
    } while (FindNextFileA(files, &data));
    FindClose(files);
  }

  bool allAutosaves = false;
  SaveMap<unsigned>::Kernel &kernel = AutosaveFileNames.kernel;
  {
    SaveMap<unsigned>::Kernel::Entry *p = kernel.entries;
    if (p) {
      for (unsigned left = kernel.capacity; left; ++p) {
        --left;
        if (p->next) {
          BSTScatterTableKernel_NoOpFunctor_uint_BSFixedString(p->key, p->value);
          p->next = 0;
          p->value.~BSFixedString();
        }
      }
    } else {
      kernel.capacity = 0;
    }
    kernel.freeCount = kernel.capacity;
    kernel.lastFree = kernel.capacity;
  }
  QuicksaveFileName = BSFixedString();
  ExitsaveFileName = BSFixedString();

  SaveFiles saves = {SaveGameListA};
  for (ReverseIterator it = saves.begin(); it != saves.end(); ++it) {
    BGSSaveLoadFileEntry *entry = *it;
    bool autosave = BGSSaveLoadFileEntry_IsAutosave(entry);
    bool quicksave = BGSSaveLoadFileEntry_IsQuicksave(entry);
    bool exitsave = BGSSaveLoadFileEntry_IsExitsave(entry);
    const char *name = entry->pFileName;
    SavefileMetadata saveParser;
    saveParser.FillDataFromFileName(name);
    if (saveParser.GetPlayerID() == aPlayerID) {
      if (autosave) {
        unsigned saveNumber = saveParser.GetSaveNumber();
        if (!uiCurrentAutoSaveNumber)
          uiCurrentAutoSaveNumber = saveNumber;
        if (!allAutosaves) {
          kernel.Insert(saveNumber, BSFixedString(name));
          allAutosaves = kernel.capacity - kernel.freeCount == iAutoSaveCount_uValue_str;
        }
      } else if (quicksave && !QuicksaveFileName.QLength()) {
        QuicksaveFileName = BSFixedString(name);
      } else if (exitsave && !ExitsaveFileName.QLength()) {
        ExitsaveFileName = BSFixedString(name);
      }
      if (iCurrentSaveGameNumber <= 1 && !quicksave && !autosave && !exitsave) {
        if (entry->uiSaveGameNumber == ~0u)
          BGSSaveLoadFileEntry_LoadData(entry);
        iCurrentSaveGameNumber = entry->uiSaveGameNumber + 1;
      }
    }
    if (iCurrentSaveGameNumber > 1 && uiCurrentAutoSaveNumber && allAutosaves &&
        QuicksaveFileName.QLength() && ExitsaveFileName.QLength())
      break;
  }

  uiCurrentAutoSaveNumber = uiCurrentAutoSaveNumber % iAutoSaveCount_uValue_str + 1;
  bIsSaveListBuilt = true;
  uiQueuedTasks &= ~0x1000;
}
}   // namespace ns_BGSSaveLoadManager_BuildSaveGameList
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140cefc30  game/savegame/BGSSaveLoadManager.cpp:3671
namespace ns_BGSSaveLoadManager_IsSaveFileNameModded {
struct SavefileMetadata
{
    char szFileName[260];                 // fixed path buffer (strcpy_s 0x104)
    uint32_t uiUnknown104;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint32_t uiUnknown118;
    uint32_t uiUnknown11C;
    uint64_t uiUnknown120;
    void* pUnknown128;
    uint32_t uiUnknown130;
    uint32_t uiUnknown134;
    void* pUnknown138;
    uint32_t uiUnknown140;
    uint32_t uiUnknown144;
    void* pUnknown148;
    uint32_t uiUnknown150;
    uint32_t uiUnknown154;
    bool bUnknown158;
    bool bUnknown159;
    bool bUnknown15A;
    bool bModded;                         // guess: set from the file name
    bool bUnknown15C;

    SavefileMetadata()
        : uiUnknown110(0), uiUnknown118(0), uiUnknown11C(0), uiUnknown120(0), pUnknown128(0), uiUnknown130(0),
          pUnknown138(0), uiUnknown140(0), pUnknown148(0), uiUnknown150(0), bUnknown158(false),
          bUnknown159(false), bUnknown15A(false), bModded(false), bUnknown15C(false)
    {
        memset(szFileName, 0, sizeof(szFileName));
    }
    ~SavefileMetadata();
    void FillDataFromFileName(const char* apFileName);
};

class BGSSaveLoadManager
{
public:
    static bool IsSaveFileNameModded(char const* apSaveFileName);
};

// src: PC_PDB_2019 0x140cefc30
bool BGSSaveLoadManager::IsSaveFileNameModded(char const* apSaveFileName)
{
    if (apSaveFileName)
    {
        SavefileMetadata nameParser;
        nameParser.FillDataFromFileName(apSaveFileName);
        return nameParser.bModded;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadManager_IsSaveFileNameModded

// @f4 0x140cf0800  game/savegame/BGSSaveLoadManager.cpp:4214
namespace ns_BGSSaveLoadManager_ExecuteSystemUtilityLoad {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSaveDataSystemUtilityFile;
class BSSystemUtility;

extern void MemoryManager_CleanCompactingStore(MemoryManager* apManager, bool abFull);
extern void BSSystemUtility_Update(BSSystemUtility* apUtility);

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
        RESULT_OK = 0
    };

    class SaveDataEntry
    {
    public:
        struct FileTime
        {
            uint32_t dwLowDateTime;
            uint32_t dwHighDateTime;
        };

        SaveDataEntry()
            : bValid(false)
            , uiMetadata(0)
            , usDeviceID(0)
            , usFlags(0)
        {
            cFileName[0] = '\0';
            memset(&stFileTime, 0, sizeof(stFileTime));
        }

        char cFileName[0x104];       // +0x000
        FileTime stFileTime;         // +0x104
        bool bValid;                 // +0x10C
        char cDetail[0x10B];         // +0x10D
        uint64_t uiMetadata;         // +0x218
        uint16_t usDeviceID;         // +0x220
        uint16_t usFlags;            // +0x222
    };

    static BSSaveDataSystemUtility& QInstance();
    bool GetMostRecentlyAccessedSaveDataEntry(SaveDataEntry& arEntry);

    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void FindSaveData(const char* apPattern, SaveDataEntry& arEntry, uint32_t auiFlags);
    virtual void FormatSaveDataName();
    virtual void SaveData();
    virtual void LoadSaveFile(BSSaveDataSystemUtilityFile* apFile);
    virtual void DeleteData();
    virtual void AutoSaveData();
    virtual void LoadAutoSaveFile(BSSaveDataSystemUtilityFile* apFile);

    uint8_t aBaseData[0x250];        // +0x008
    RESULT eLastResult;              // +0x258
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void SetLostFocus(bool abLostFocus);

    BSSaveDataSystemUtility& GetSaveDataSystemUtility()
    {
        return BSSaveDataSystemUtility::QInstance();
    }
};

class BSSaveDataSystemUtilityFile
{
public:
    typedef void (*CompleteCallbackFn)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);

    uint8_t aHeaderData[0x1B0];           // +0x000
    char cFileName[0x100];                // +0x1B0
    bool bAutoLoad;                       // +0x2B0
    uint8_t aBodyData[0x7DF];             // +0x2B1
    CompleteCallbackFn pCompleteCallback; // +0xA90
};

class BGSSaveLoadFile
{
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSSaveLoadFile(const char* apFileName, bool abWrite, uint32_t auiFlags);
    void SetSaveFileName(const char* apFileName);

    uint8_t aFileState[0x108];                 // +0x000
    BSSaveDataSystemUtilityFile* pSysUtilFile; // +0x108
    uint64_t uiTailState;                      // +0x110
};

class BGSSaveLoadManager
{
public:
    bool ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock);

protected:
    static void SysUtilLoadCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t aManagerData[0x130];     // +0x000
    BGSSaveLoadFile* pSaveLoadFile;  // +0x130
    bool bReturnedFromSysUtil;       // +0x138
    bool bSysUtilLoadDataComplete;   // +0x139
};

// src: PC_PDB_2019 0x140cf0800
bool BGSSaveLoadManager::ExecuteSystemUtilityLoad(bool abAutoLoad, bool abMostRecentlyAccessed, bool abBlock)
{
    if (bSysUtilLoadDataComplete == true)
        return false;

    if (!abAutoLoad)
        BSSystemUtility::QInstance().SetLostFocus(true);

    BGSSaveLoadFile* pFile = new BGSSaveLoadFile("SaveData", false, 0);
    pFile->SetSaveFileName("SaveData");
    pSaveLoadFile = pFile;

    BSSaveDataSystemUtilityFile* pSysFile = pFile->pSysUtilFile;
    bool bResult = true;
    pSysFile->pCompleteCallback = &BGSSaveLoadManager::SysUtilLoadCompleteCallback;
    bReturnedFromSysUtil = false;

    if (abAutoLoad == true)
    {
        BSSaveDataSystemUtility::SaveDataEntry entry;
        if (abMostRecentlyAccessed)
        {
            if (!BSSystemUtility::QInstance().GetSaveDataSystemUtility().GetMostRecentlyAccessedSaveDataEntry(entry))
                BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }
        else
        {
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().FindSaveData("-SAVE-", entry, 0);
        }

        if (strlen(entry.cFileName) != 0)
        {
            strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), entry.cFileName);
            pSysFile->bAutoLoad = true;
            BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadAutoSaveFile(pFile->pSysUtilFile);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        strcpy_s(pSysFile->cFileName, sizeof(pSysFile->cFileName), "-SAVE-");
        BSSystemUtility::QInstance().GetSaveDataSystemUtility().LoadSaveFile(pFile->pSysUtilFile);
    }

    if (bResult)
    {
        if (abBlock)
        {
            while (!bReturnedFromSysUtil)
            {
                BSSystemUtility_Update(&BSSystemUtility::QInstance());
                Sleep(30);
            }
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
        else if (bReturnedFromSysUtil)
        {
            bResult = (BSSystemUtility::QInstance().GetSaveDataSystemUtility().eLastResult == BSSaveDataSystemUtility::RESULT_OK);
        }
    }

    MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
    return bResult;
}
}   // namespace ns_BGSSaveLoadManager_ExecuteSystemUtilityLoad

// @f4 0x140cf0ba0  game/savegame/BGSSaveLoadManager.cpp:4403
namespace ns_BGSSaveLoadManager_CopySaveGames {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
int BSprintf(const char* apFormat, ...);

namespace SettingHandlerMap
{
void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick;

class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum AccessMode
    {
        AM_READ = 0
    };
    enum OpenMode
    {
        OM_EXISTING = 0
    };

    BSSystemFile(const char* apPath, AccessMode aeAccess, OpenMode aeOpen, bool abSynchronous, unsigned __int64 auiBufferSize,
                 bool abNoBuffering);
    ~BSSystemFile();

    bool IsValid() const { return (uiState & 0x3fffffff) == 0; }
    ErrorCode GetSize(unsigned __int64& aruiSize)
    {
        ErrorCode eError = DoGetSize(aruiSize);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead)
    {
        ErrorCode eError = DoRead(apBuffer, auiSize, aruiRead);
        uiState = (uiState & 0x80000000) | eError;
        return eError;
    }

private:
    ErrorCode DoGetSize(unsigned __int64& aruiSize) const;
    ErrorCode DoRead(void* apBuffer, unsigned __int64 auiSize, unsigned __int64& aruiRead) const;

public:
    unsigned int uiState;
    unsigned int unk04;
    void* hFile;
};

struct _WIN32_FIND_DATAA
{
    unsigned int dwFileAttributes;
    unsigned int unk04[10];
    char cFileName[260];
    char cAlternateFileName[14];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath);
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& abComplete);

    uint8_t unk000[0x110];
    _WIN32_FIND_DATAA kFindData;
    uint8_t unk250[0x10];
};

struct BSSaveDataSystemUtilityImage
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiSize;
    void* pData;

    BSSaveDataSystemUtilityImage& operator=(const BSSaveDataSystemUtilityImage& arOther)
    {
        uiWidth = arOther.uiWidth;
        uiHeight = arOther.uiHeight;
        uiSize = arOther.uiSize;
        pData = arOther.pData;
        return *this;
    }
};

class BSSaveDataSystemUtility
{
public:
    enum RESULT
    {
    };

    static BSSaveDataSystemUtility& QInstance();
    virtual void Unk00();
    virtual void Initialize();
    virtual void Destroy();
    virtual void FillPlayerIDNameMap();
    virtual void CreateUtilFile();
    virtual void GetSaveDataEntries();
    virtual void GetMostRecentSaveDataEntry();
    virtual void FormatSaveDataName();
    virtual void Unk08();
    virtual void LoadData();
    virtual void DeleteData();
    virtual void SaveData(class BSSaveDataSystemUtilityFile* apFile);

    uint64_t pSaveDataEventCallback;
    char eState;
};

class BSSaveDataSystemUtilityFile
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void Unk07();
    virtual void GetFileSize();
    virtual void Open();
    virtual void OpenByFilePointer();
    virtual void GetSize();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void GetLine();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Exist();
    virtual void SetSize();
    virtual void* GetBuffer();

    uint8_t unk008[0x1a8];
    char cTitle[0x101];
    char cSubTitle[0x80];
    char cDetail[0x400];
    uint8_t unk731[0x11f];
    BSSaveDataSystemUtilityImage kIconImage;
    uint8_t unk868[0x200];
    BSSaveDataSystemUtilityImage kBackgroundImage;
    uint8_t unk880[0x8];
    void (*pCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile*&);
};

class BSMsgDialogSystemUtility
{
public:
    static BSMsgDialogSystemUtility& QInstance();
    virtual void Unk00();
    virtual void RunDialog();
    virtual void ShowMessage(const char* apMessage, unsigned int auiMilliseconds);
};

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    BSMsgDialogSystemUtility& GetMsgDialog() { return BSMsgDialogSystemUtility::QInstance(); }
    BSSaveDataSystemUtility& GetSaveData() { return BSSaveDataSystemUtility::QInstance(); }
};

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apName, bool abWrite, unsigned int auiSize);

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    uint8_t unk000[0x108];
    BSSaveDataSystemUtilityFile* pFile;
    uint64_t unk110;
};

class BGSSaveLoadFileEntry
{
public:
    BGSSaveLoadFileEntry(const char* apFileName, int aiDeviceID);
    ~BGSSaveLoadFileEntry();

    const char* GetPlayerName();
    unsigned int GetPlayerLevel();
    const char* GetPlayTime();
    const char* GetLocation()
    {
        if (!pLocation)
            LoadData();
        return pLocation;
    }
    const char* GetPlayerRaceName()
    {
        LoadData();
        return pRaceName;
    }

protected:
    void LoadData();

public:
    char* pFileName;
    char* pPlayerName;
    char* pRaceName;
    char* pLocation;
    uint8_t unk20[0x44];
    bool bLoaded;
    uint8_t unk65[0xb];
};

class BGSSaveLoadHeader
{
public:
    static void LoadHeaderData(BGSSaveLoadFile* apFile, BGSSaveLoadFileEntry& arEntry);
};

extern const char* sLevelAbbrev_uValue_str;
extern const char* sDefaultPlayerName_uValue_str;
extern const char* sPlayTime_uValue_str;
extern const char str_s_s_u_s_s_s[];
extern const char str_empty_19[];

class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();

    void CopySaveGames(bool bFromMemoryStick);

protected:
    static void SysUtilSaveCompleteCallback(BSSaveDataSystemUtility::RESULT aeResult, BSSaveDataSystemUtilityFile*& arpFile);

public:
    uint8_t unk008[0x128];
    BGSSaveLoadFile* pSaveLoadFile;
    uint8_t unk138[0x18];
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
};

// src: PC_PDB_2019 0x140cf0ba0
void BGSSaveLoadManager::CopySaveGames(bool bFromMemoryStick)
{
    bool bOldCopySetting = bCopySaveGameToHostOrMemStick.uValue.b;
    bCopySaveGameToHostOrMemStick.uValue.b = false;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);

    char cpath[0x104];
    strcat_s(cpath, 0x104, "Saves");
    strcat_s(cpath, 0x104, "/");
    BSSystemDir systemDir(cpath);
    bool bisComplete = false;
    BSSystemFile::ErrorCode eError = systemDir.NextEntry(bisComplete);
    while (!bisComplete && eError == BSSystemFile::EC_NONE)
    {
        if (systemDir.kFindData.dwFileAttributes & 0x2a0)
        {
            const char* pName = systemDir.kFindData.cFileName;
            if (!_strnicmp(pName + strlen(pName) - 4, ".fos", 4))
            {
                char cfileName[0x104];
                FormatTextBuffer(cfileName, 0x104, "%s%s", cpath, systemDir.kFindData.cFileName);
                BSSystemFile systemFile(cfileName, BSSystemFile::AM_READ, BSSystemFile::OM_EXISTING, false, 0, false);
                if (systemFile.IsValid())
                {
                    unsigned __int64 uifileSize = 0;
                    systemFile.GetSize(uifileSize);
                    BGSSaveLoadFile* pSaveLoadFile = new BGSSaveLoadFile("SaveData", false, (unsigned int)uifileSize);
                    BSSaveDataSystemUtilityFile* pFile = pSaveLoadFile->pFile;
                    unsigned __int64 uibytesRead = 0;
                    systemFile.Read(pFile->GetBuffer(), uifileSize, uibytesRead);
                    if (systemFile.IsValid())
                    {
                        char cmessage[0x104];
                        FormatTextBuffer(cmessage, 0x104, "Copying the save game file to the target...\n\n");
                        strcat_s(cmessage, 0x104, cfileName);
                        BSSystemUtility::QInstance().GetMsgDialog().ShowMessage(cmessage, 1000);

                        BGSSaveLoadFileEntry entry(cfileName, 0);
                        BGSSaveLoadHeader::LoadHeaderData(pSaveLoadFile, entry);
                        entry.bLoaded = true;
                        strcpy_s(pFile->cTitle, 0x100, "-SAVE-PLAYER-");
                        strcpy_s(pFile->cSubTitle, 0x80,
                                 (entry.GetLocation() && strlen(entry.GetLocation())) ? entry.GetLocation() : "Location");
                        const char* pPlayTime = entry.GetPlayTime() ? entry.GetPlayTime() : sPlayTime_uValue_str;
                        const char* pRaceName = entry.GetPlayerRaceName() ? entry.GetPlayerRaceName() : str_empty_19;
                        const char* pPlayerName = entry.GetPlayerName() ? entry.GetPlayerName() : sDefaultPlayerName_uValue_str;
                        char cstring[0x100];
                        const char* pLevelText = sLevelAbbrev_uValue_str;
                        FormatTextBuffer(cstring, 0x100, str_s_s_u_s_s_s, pPlayerName, pLevelText, entry.GetPlayerLevel(),
                                         pRaceName, sPlayTime_uValue_str, pPlayTime);
                        strcpy_s(pFile->cDetail, 0x400, cstring);
                        pFile->kIconImage = SaveDataIconEncodedImage;
                        pFile->kBackgroundImage = SaveDataBackgroundImage;
                        pFile->pCompleteCallback = SysUtilSaveCompleteCallback;
                        this->pSaveLoadFile = pSaveLoadFile;
                        BSSystemUtility::QInstance().GetSaveData().SaveData(pFile);
                        while (BSSystemUtility::QInstance().GetSaveData().eState == 1)
                            Sleep(10);
                    }
                    else
                    {
                        BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to read the save game file buffer %s.\n",
                                 cfileName);
                    }
                }
                else
                {
                    BSprintf("BGSSaveLoadManager::CopySaveGamesFromHost failed to open the save game file %s.\n", cfileName);
                }
            }
        }
        eError = systemDir.NextEntry(bisComplete);
    }

    bCopySaveGameToHostOrMemStick.uValue.b = bOldCopySetting;
    SettingHandlerMap::SettingUpdated(bCopySaveGameToHostOrMemStick);
}
}   // namespace ns_BGSSaveLoadManager_CopySaveGames

// @f4 0x140cf1130  game/savegame/BGSSaveLoadManager.cpp:4551
namespace ns_BGSSaveLoadManager_BufferSceneScreenShot {
extern __declspec(thread) int etMemContextS;     // memory context (TLS)
extern __declspec(thread) void* BSGraphics_pCurContext;   // TLS pointer tested before the screenshot

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};


class NiTexture : public NiRefObject {};

namespace BSGraphics { enum Usage { USAGE_DEFAULT = 0 }; }
namespace ScreenShot { void BufferScreenShot(NiPointer<NiTexture>& rspTexture, unsigned int uiWidthDiv, unsigned int uiHeightDiv, BSGraphics::Usage eUsage); }

struct SkyOwner { char pad[0x98]; Sky* pSky; };
extern SkyOwner* tes_2;
extern float Main_fFrameAnimTime;

class BGSSaveLoadManager
{
public:
	void BufferSceneScreenShot();
	char pad[0x198];
	NiPointer<NiTexture> spScreenshot;   // 198
};

// src: PC_PDB_2019 0x140cf1130
void BGSSaveLoadManager::BufferSceneScreenShot()
{
	AutoMemContext kMemContext(0x59);
	tes_2->pSky->Update(Main_fFrameAnimTime);
	NiPointer<NiTexture> ptextureScreenshot;
	if (BSGraphics_pCurContext)
		ScreenShot::BufferScreenShot(ptextureScreenshot, 1, 3, (BSGraphics::Usage)3);
	spScreenshot = ptextureScreenshot;
}
}   // namespace ns_BGSSaveLoadManager_BufferSceneScreenShot

// @f4 0x140cf1c80  game/savegame/BGSSaveLoadManager.cpp:2979
namespace ns_BGSSaveLoadManager_ProcessEvent {
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);

class BSFixedString {
public:
  const char *pData;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  unsigned QLength() const;
  bool operator==(const BSFixedString &o) const { return pData == o.pData; }
  bool operator!=(const BSFixedString &o) const { return pData != o.pData; }
};

enum BSEventNotifyControl { kContinue = 0, kStopSending = 1 };
namespace SPECIALMenuEvent {
struct NameChangedEvent {
  const char *name;
  bool bChanged;
};
}

struct PlayerEntry {
  unsigned __int64 key;
  BSFixedString value;
  PlayerEntry *next;
};
struct PlayerMap {
  void *mapBase;
  unsigned traits, capacity, freeCount, lastFree;
  PlayerEntry *sentinel;
  void *allocator;
  PlayerEntry *entries;
  __forceinline bool find(const unsigned __int64 &key, PlayerEntry *&found) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    found = 0;
    if (entries) {
      PlayerEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(const unsigned __int64 &key, BSFixedString &out) const {
    PlayerEntry *entry;
    bool found = find(key, entry);
    if (found)
      out = entry->value;
    return found;
  }
};

extern const char *sDefaultPlayerName_uValue_str;

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  char pad08[0x70 - 8];
  PlayerMap PlayerIDNameMap;
  char pad_after[0xd0 - 0x70 - sizeof(PlayerMap)];
  unsigned __int64 CurrentPlayerID;
  void CreateNewPlayerID();
  virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                            BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
};

// src: PC_PDB_2019 0x140cf1c80
BSEventNotifyControl BGSSaveLoadManager::ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                                      BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *) {
  if (arEvent.bChanged) {
    BSFixedString currentname;
    if (!CurrentPlayerID ||
        (PlayerIDNameMap.get(CurrentPlayerID, currentname) && currentname.QLength() &&
         currentname != BSFixedString(arEvent.name) && currentname != BSFixedString(sDefaultPlayerName_uValue_str)))
      CreateNewPlayerID();
  }
  return kContinue;
}
}   // namespace ns_BGSSaveLoadManager_ProcessEvent

// @f4 0x140cf2e10  game/savegame/BGSSaveLoadManager.cpp:3324
namespace ns_BGSSaveLoadManager_AddSaveGame {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~MemoryContextScope() { etMemContextS = previous; }
};

struct SavefileMetadata {
    char FileNameA[260];
};

class BGSSaveLoadFileEntry {
public:
    char *pFileName, *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
    int iVersion;
    unsigned uiSaveGameNumber, iPlayerLevel;
    float fLevelProgress, fLevelThreshold;
    unsigned iScreenshotWidth, iScreenshotHeight, iScreenshotOffset;
    uint64_t FileTime, SaveTime;
    int iDeviceID;
    bool bLoaded, bCorrupt, NeedsSync;

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    BGSSaveLoadFileEntry(const char*, int);
    void CalculateFileTime();
};

extern int SaveFileSort(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

class SaveGameArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSSaveLoadFileEntry** Entries() const {
        return static_cast<BGSSaveLoadFileEntry**>(data);
    }
    __forceinline void InsertSorted(BGSSaveLoadFileEntry* entry) {
        int first = 0, last = size;
        unsigned index = static_cast<unsigned>(-1);
        if (last == 0) {
            index = 0;
        } else {
            --last;
            while (first <= last && index == -1) {
                int mid = first + ((last - first) >> 1);
                int order = SaveFileSort(entry, Entries()[static_cast<unsigned>(mid)]);
                if (order > 0)
                    first = mid + 1;
                else if (order < 0)
                    last = mid - 1;
                else
                    index = mid;
            }
            if (index == -1)
                index = first;
        }
        if (index != -1) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            if (InsertUninitialized(functor, data, capacity, index, sizeof(entry))) {
                new (Entries() + static_cast<unsigned>(index)) BGSSaveLoadFileEntry*(entry);
            }
        }
    }
};

class BGSSaveLoadManager {
    void* eventSink;
    SaveGameArray SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned iSaveGameCount;
protected:
    BGSSaveLoadFileEntry* AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID);
};

// src: PC_PDB_2019 0x140cf2e10
BGSSaveLoadFileEntry* BGSSaveLoadManager::AddSaveGame(const SavefileMetadata& arSaveMetaData, int aiDeviceID) {
    BGSSaveLoadFileEntry* entry = 0;
    MemoryContextScope scope(0x58);
    char pfileName[260];
    strcpy_s(pfileName, sizeof(pfileName), arSaveMetaData.FileNameA);
    const size_t length = strlen(pfileName);
    if (length > 4) {
        const char* extension = pfileName + length - 4;
        if (_stricmp(extension, ".fos") == 0) {
            pfileName[length - 4] = '\0';
            entry = new BGSSaveLoadFileEntry(pfileName, aiDeviceID);
            entry->CalculateFileTime();
            SaveGameListA.InsertSorted(entry);
            ++iSaveGameCount;
        }
    }
    return entry;
}
}   // namespace ns_BGSSaveLoadManager_AddSaveGame

// @f4 0x140cf4570  game/savegame/BGSSaveLoadManager.cpp:3035
namespace ns_BGSSaveLoadManager_lambda_5e6a89b4_operator_call {
typedef unsigned long long u64;
extern "C" __declspec(dllimport) char *strpbrk(const char *, const char *);
extern "C" __declspec(dllimport) int strcpy_s(char *, unsigned __int64, const char *);
extern "C" __declspec(dllimport) int strcat_s(char *, unsigned __int64, const char *);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" unsigned __int64 strlen(const char *);

class BSFixedString {
public:
  const char *data;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  unsigned QLength() const;
  const char *QString() const;
  BSFixedString &operator=(const char *);
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, u64 auiData, unsigned aInitialValue);
}
extern u64 TranslateFileIDToPlayerID_char(const char *apFileID);
extern void TranslatePlayerIDToPlayerNameSuffix(u64 aPlayerID, BSFixedString &arNameSuffix);
extern bool BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor(void *self, void *apTable, unsigned hash, const u64 &key,
                          const BSFixedString &value, void *prev);
extern void BSTScatterTableBase_Rehash_uint64_BSFixedString(void *self);
extern const char *sDefaultPlayerName_uValue_str;
extern char str_empty_36[];

struct SavefileMetadata {
  char fileID[0x120];
  u64 playerID;
};
struct Entry {
  u64 key;
  BSFixedString value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(u64 key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
};
// Q14: the length goes through this inline wrapper (it orders the two strlen counters as the game does).
static __forceinline unsigned __int64 Length(const char *s) { return strlen(s); }
static __forceinline u64 FileIDFromName(const char *name) {
  u64 id = 0;
  if (name[0]) {
    const char *p = strpbrk(name, str_empty_36);
    if (p)
      id = TranslateFileIDToPlayerID_char(p + 1);
  }
  return id;
}
class BGSSaveLoadFileEntry {
public:
  const char *GetPlayerName();
};
struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
class BGSSaveLoadManager {
public:
  char pad[0x78];
  Kernel names;
protected:
  BGSSaveLoadFileEntry *AddSaveGame(const SavefileMetadata &, int);
  friend struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
};
struct NoOp {};

struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a {
  const u64 *target;
  BGSSaveLoadManager *mgr;
  const char *saveFileName;
  void operator()(const SavefileMetadata &meta) const;
};

// src: PC_PDB_2019 0x140cf4570
void lambda_5e6a89b4fd22cafb97abff21b4cdf78a::operator()(
    const SavefileMetadata &meta) const {
  u64 fileID = meta.playerID;
  if (!fileID)
    fileID = FileIDFromName(meta.fileID);
  const u64 key = fileID;
  if (*target && fileID != *target)
    return;
  BGSSaveLoadFileEntry *entry = mgr->AddSaveGame(meta, -1);
  if (*saveFileName && entry && fileID) {
    if (mgr->names.Find(fileID))
      return;
    BSFixedString playername(entry->GetPlayerName());
    bool differs = playername.QLength() && !(playername == BSFixedString(sDefaultPlayerName_uValue_str));
    if (differs) {
      BSFixedString suffix;
      TranslatePlayerIDToPlayerNameSuffix(fileID, suffix);
      if (suffix.QLength()) {
        char ptemp[260] = "\0";
        strcpy_s(ptemp, 260, playername.QString());
        // Q14: the terminator is written with a one-byte memset, which keeps its own zero register.
        if (Length(suffix.QString()) + playername.QLength() > 25)
          memset(&ptemp[25 - Length(suffix.QString())], 0, 1);
        strcat_s(ptemp, 260, suffix.QString());
        playername = ptemp;
      }
      Kernel &table = mgr->names;
      unsigned hash;
      BSCRC32::GenerateCRC(hash, fileID, 0);
      const unsigned hashValue = hash;
      NoOp noop;
      while (!BSTScatterTableKernel_SetAt_uint64_BSFixedString_NoOpPreviousValueFunctor(&table, table.entries, hashValue, key, playername, &noop))
        BSTScatterTableBase_Rehash_uint64_BSFixedString(&table);
    }
  }
}
}   // namespace ns_BGSSaveLoadManager_lambda_5e6a89b4_operator_call

// @f4 0x140cf5880  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_50a8b7ee {
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    TESFileArray* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(data)[aIndex]; }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};







class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class BGSInventoryList;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Slots 1 to 131 are not needed here; they only keep the vtable offsets right.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* apObject3D);  // +420
    virtual void InitHavok();                  // +428

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
};

class TESBoundObject : public TESForm
{
};

class LOADED_REF_DATA
{
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint8_t cFlags;  // +20, guess name; only bit 0 is tested here
};




namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct lambda_50a8b7ee28d5089266454c6919cbed2f
{
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& aFunc);

    BSSpinLock GrassCreateLock;                 // +30
    BSSpinLock GrassTaskLock;                   // +38
    unsigned short sCellFlags;                  // +40
    unsigned short sCellGameFlags;              // +42
    unsigned char cCellState;                   // +44
    bool bAutoWaterLoaded;                      // +45
    bool bCellDetached;                         // +46
    ExtraDataList* spExtraList;                          // +48
    INTERIOR_DATA* pCellData;                            // +50
    TESObjectLAND* pCellLand;                            // +58
    float fWaterHeight;                         // +60
    NavMeshArray* pNavMeshes;                           // +68
    BSTArray<TESObjectREFR*> ReferencesA;       // +70
    void* spAutoWater;                          // +88
    uint64_t uiUnknown90;                         // +90, WaterSet (meaning unknown)
    uint64_t uiUnknown98;                         // +98, WaterSet (meaning unknown)
    uint64_t uiUnknownA0;                         // +A0, WaterSet (meaning unknown)
    uint64_t uiUnknownA8;                         // +A8, WaterSet (meaning unknown)
    uint64_t uiUnknownB0;                         // +B0, WaterSet (meaning unknown)
    uint64_t uiUnknownB8;                         // +B8, WaterSet (meaning unknown)
    BSSpinLock kSpinLock;                       // +C0
};

// src: PC_PDB_2019 0x140cf5880
template <>
BSContainer::ForEachResult TESObjectCELL::ForEachReference<lambda_50a8b7ee28d5089266454c6919cbed2f>(const lambda_50a8b7ee28d5089266454c6919cbed2f& aFunc)
{
    BSAutoLock<BSSpinLock> kLocker(kSpinLock);
    for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = ReferencesA[i];
        LOADED_REF_DATA* pLoadedData = pRef ? pRef->pLoadedData : nullptr;
        bool bLoaded = pLoadedData ? (pLoadedData->cFlags & 1) != 0 : false;
        if (bLoaded &&
            pRef->spExtraList.pPtr->GetPrimitive() &&
            pRef->data.pObjectReference && pRef->data.pObjectReference->cFormType == 0x1B)
        {
            pRef->DetachHavok(nullptr);
            pRef->InitHavok();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_50a8b7ee

// @f4 0x140cf6800  bscore/BSStringUtilities.h:33
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSStringUtilities_Split_BSScrapArrayAllocator {
// Source: disassembly of 0x140cf6800 (port of the twin 0x1412a5600 shape; Set body as in the twin's match) + PC_PDB_2019 facts: pdb_function name, params and locals (ptokContext, buff),
// pdb_class BSStringT<char,-1,DynamicMemoryManagementPol> layout; shared BSTArray.h / MemoryManager.h; map callee names.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1> (empty policy base)
template <class T, int N>
class DynamicMemoryManagementPol {
protected:
    uint64_t Allocate(uint64_t auiCount, T*& arpString);   // src: PC_PDB_2019 DynamicMemoryManagementPol::Allocate (map name, 0x140043110)
    // src: reasoned (the policy's release of a string block, the pair of PC_PDB_2019 DynamicMemoryManagementPol::Allocate)
    void Free(T* apString) { MemoryManager::Instance().Deallocate(apString, false); }
};

// @f4-second-body 0x140043110
// src: PC_PDB_2019 DynamicMemoryManagementPol::Allocate (body from the game's disassembly of 0x140043110)
template <class T, int N>
uint64_t DynamicMemoryManagementPol<T, N>::Allocate(uint64_t auiCount, T*& arpString)
{
    if (auiCount > (uint64_t)N)
        auiCount = (uint64_t)N;
    T* pString = static_cast<T*>(MemoryManager::Instance().Allocate(auiCount, 0, false));   // src: reasoned (the new block)
    arpString = pString;
    return pString ? auiCount : 0;
}

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol> (bscore/bsstring.h:459, 16 bytes)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    BSStringT(BSStringT&& arString) : sLen(arString.sLen)
    {
        unsigned short usMaxLen = arString.sMaxLen;   // src: reasoned (the taken max length); Q14: held so the source is cleared before the copy is stored, as the game's store order shows
        arString.sLen = 0;
        arString.sMaxLen = 0;
        sMaxLen = usMaxLen;
        T* pTaken = arString.pString;   // src: reasoned (the taken buffer); Q14: same store order
        arString.pString = 0;
        pString = pTaken;
    }
    ~BSStringT()
    {
        if (pString) {
            this->Free(pString);
            pString = 0;
        }
    }
    bool Set(const T* apString, uint64_t auiLength);

    T* pString;               // 0x00
    unsigned short sLen;      // 0x08
    unsigned short sMaxLen;   // 0x0a
};

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));   // src: reasoned (index of the new slot)
        new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(static_cast<T&&>(arItem));
        return uiIndex;
    }
    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStartIndex, uint32_t auiCount)
    {
        if (auiCount) {
            T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiStartIndex;   // src: reasoned (the item being destroyed)
            for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
                pItem->~T();
        }
    }
};

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>::Set (map name of 0x140044040), body from its disassembly
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Pol>
bool BSStringT<T, N, Pol>::Set(const T* apString, uint64_t auiLength)
{
    uint64_t uiLen = apString ? strlen(apString) : 0;   // src: reasoned (length of the new text)
    if (!auiLength)   // Q14: the length parameter reused as the wanted size, branch order as in the game
        auiLength = uiLen + 1;
    else
        ++auiLength;
    uint64_t uiSize = auiLength;   // src: reasoned (bytes wanted, the null included)
    T* pOldString = pString;   // src: reasoned (the buffer before a reallocation, freed after the copy)
    if (uiSize > sMaxLen) {
        uint64_t uiAllocated = this->Allocate(uiSize, pString);   // src: reasoned (bytes the policy gave back)
        sMaxLen = (unsigned short)(uiAllocated <= 0xffff ? uiAllocated : 0xffff);   // Q14: clamp written in the game's compare order
        if (sMaxLen < uiSize)
            uiSize = sMaxLen;
    }
    if (uiSize <= uiLen)
        uiLen = uiSize - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                uint64_t uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;   // src: reasoned (the size passed to the copy)
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                sLen = (unsigned short)(uiLen <= 0xffff ? uiLen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (uiSize) {
            *pString = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            this->Free(pOldString);
    }
    return uiLen != 0;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;   // src: reasoned (short name for the PDB string type)

extern "C" const char str_empty[];

namespace BSStringUtilities {
template <class String, class Allocator>
void Split(const char* apString, const char* apSplitOn, BSTArray<String, Allocator>& arSplitStrings, bool abAllowEmptyFields);

// src: PC_PDB_2019 0x140cf6800
template <>
void Split<BSString, BSScrapArrayAllocator>(const char* apString, const char* apSplitOn, BSTArray<BSString, BSScrapArrayAllocator>& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t uiLen = (uint32_t)strlen(apString) + 1;   // src: reasoned (buffer length, null included)
    MemoryManager::AutoScrapBuffer buff(uiLen, 8);
    char* pBuffer = static_cast<char*>(buff.pPtr);   // src: reasoned (the scrap copy that strtok_s cuts up)
    strcpy_s(pBuffer, uiLen, apString);
    arSplitStrings.Clear(true);

    if (abAllowEmptyFields && uiLen > 1 && apSplitOn && *apString == *apSplitOn)
        arSplitStrings.Add(BSString(str_empty));

    char* ptokContext = 0;
    for (char* pToken = strtok_s(pBuffer, apSplitOn, &ptokContext); pToken; pToken = strtok_s(0, apSplitOn, &ptokContext)) {   // src: reasoned (the current token)
        arSplitStrings.Add(BSString(pToken));
        if (abAllowEmptyFields) {
            for (; *ptokContext && strchr(apSplitOn, *ptokContext); ++ptokContext) {
                *ptokContext = 0;
                arSplitStrings.Add(BSString(ptokContext));
            }
        }
    }

    if (abAllowEmptyFields && uiLen > 1 && strchr(apSplitOn, apString[uiLen - 2]))
        arSplitStrings.Add(BSString(str_empty));
}
}
}   // namespace ns_BSStringUtilities_Split_BSScrapArrayAllocator
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cf97d0  game/savegame/BGSSaveLoadManager.cpp:356
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SavefileMetadata_FillDataFromFileName {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct _FILETIME
{
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
};

// src: PC_PDB_2019 (class layout)
template <typename CharType, int MaxLength, typename MemoryPolicy>
class BSStringT : private MemoryPolicy
{
public:
    BSStringT()
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    BSStringT(const CharType* string, uint64_t length = 0)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(string, length);
    }

    BSStringT(const BSStringT& other)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(other.QString(), 0);
    }

    ~BSStringT()
    {
        CharType* p = pString;
        if (p)
        {
            MemoryManager::Instance().Deallocate(p, false);
            pString = 0;
        }
    }

    __declspec(noalias) bool Set(const CharType* string, uint64_t length);
    BSStringT& operator+=(const CharType* string);

    const CharType* QString() const { return pString ? pString : ""; }
    uint32_t QLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }
    void SetLength(uint64_t length) { sLen = static_cast<uint16_t>(length <= 0xffff ? length : 0xffff); }
    void SetChar(uint64_t index, const CharType& value)
    {
        if (pString && index < QLength())
        {
            pString[index] = value;
            if (value == 0)
                SetLength(index);
        }
    }

    CharType* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class layout)
template <typename ElementType, typename AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    ElementType& operator[](uint32_t index)
    {
        return static_cast<ElementType*>(AllocatorType::data)[index];
    }

    uint32_t QSize() const { return BSTArrayBase::size; }

    void InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(ElementType));
    }

    void Insert(uint32_t index, const ElementType& element)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        if (BSTArrayBase::InsertUninitialized(functor, AllocatorType::data, AllocatorType::QAllocSize(), index, sizeof(ElementType)))
            new (&operator[](index)) ElementType(element);
    }

    void RemoveLast()
    {
        operator[](QSize() - 1).~ElementType();
        --BSTArrayBase::size;
    }

    ~BSTArray()
    {
        ElementType* elements = static_cast<ElementType*>(AllocatorType::data);
        if (elements)
        {
            uint32_t count = QSize();
            for (uint32_t i = 0; i < count; ++i)
            {
                elements[i].~ElementType();
            }
            AllocatorType::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
};

typedef BSTArray<BSString, BSScrapArrayAllocator> BSScrapArray;

namespace BSStringUtilities
{
    template <typename StringType, typename AllocatorType>
    void Split(const char* string, const char* delimiters, BSTArray<StringType, AllocatorType>& array, bool allowEmpty);
}

bool BGSSaveLoadManager_IsSaveFileNameExitsave(const char* saveName);
uint64_t TranslateFileIDToPlayerID_char(const char* fileID);

extern uint32_t SurvivalSaveFlag;
extern uint32_t ModdedSaveFlag;

// src: PC_PDB_2019 (class layout)
struct SavefileMetadata
{
    char FileNameA[260];
    _FILETIME CreationTimestamp;
    uint64_t PlayerLevel;
    uint32_t FilenameVersion;
    uint32_t SaveGameNumber;
    uint64_t PlayerID;
    BSString PlayerName;
    BSString PlayerLocID;
    BSString PlayTime;
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    void FillDataFromFileName(const char* apSaveName);
};

// src: PC_PDB_2019 0x140cf97d0
void SavefileMetadata::FillDataFromFileName(const char* apSaveName)
{
    strcpy_s(FileNameA, sizeof(FileNameA), apSaveName);

    BSScrapArray stringA;
    stringA.InitialReserve(16);
    BSStringUtilities::Split(apSaveName, "_", stringA, true);

    IsValid = false;
    if (stringA.QSize() != 0)
    {
        FilenameVersion = static_cast<uint32_t>(_strtoui64(stringA[stringA.QSize() - 1].QString(), NULL, 10));
        switch (FilenameVersion)
        {
        case 1:
            IsValid = stringA.QSize() >= 8;
            break;
        case 2:
            IsValid = stringA.QSize() >= 7 && stringA.QSize() <= 8;
            break;
        default:
            IsValid = false;
            break;
        }
        stringA.RemoveLast();
    }

    if (IsValid)
    {
        HasSaveNumber = true;

        const char* saveName = stringA[0].QString();
        if (_strnicmp(saveName, "Autosave", 8) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 8, NULL, 10));
        else if (saveName && _strnicmp(saveName, "Save", 4) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 4, NULL, 10));
        else if (saveName && _strnicmp(saveName, "Quicksave", 9) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 9, NULL, 10));
        else if (BGSSaveLoadManager_IsSaveFileNameExitsave(saveName))
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 8, NULL, 10));
        else
            IsValid = false;
    }

    if (IsValid)
    {
        PlayerID = TranslateFileIDToPlayerID_char(stringA[1].QString());
        if (stringA[1].QLength() > 8)
        {
            if ((PlayerID >> 32) & SurvivalSaveFlag)
                Survival = true;
            if ((PlayerID >> 32) & ModdedSaveFlag)
                Modded = true;
            BSString playername(stringA[1].QString() + ((Survival && Modded) ? 10u : 9u), 0);
            stringA.Insert(2, playername);
        }

        PlayerLevel = _strtoui64(stringA[stringA.QSize() - 1].QString(), NULL, 10);
        stringA.RemoveLast();

        if (stringA[stringA.QSize() - 1].QLength() == 14)
        {
            BSString workString(stringA[stringA.QSize() - 1].QString(), 4);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 4, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 6, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 8, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 10, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 12, 2);
            _strtoui64(workString.QString(), NULL, 10);
        }
        stringA.RemoveLast();

        PlayTime.Set(stringA[stringA.QSize() - 1].QString(), 0);
        stringA.RemoveLast();

        PlayerLocID.Set(stringA[stringA.QSize() - 1].QString(), 0);
        stringA.RemoveLast();

        switch (FilenameVersion)
        {
        case 1:
        {
            PlayerName.Set(stringA[2].QString(), 0);
            for (uint32_t i = 3; i < stringA.QSize(); ++i)
            {
                PlayerName += "_";
                PlayerName += stringA[i].QString();
            }
            break;
        }
        case 2:
        {
            PlayerName.Set(stringA[2].QString(), 0);

            const char* encodedName = stringA[2].pString;
            uint64_t decodedLength = 0;
            if (encodedName && encodedName[0] != '\0')
            {
                char encodedByteString[3];
                while (encodedName[0] != '\0' && encodedName[1] != '\0')
                {
                    for (int64_t i = 0; i < 2; ++i)
                    {
                        char encodedChar = *encodedName++;
                        if ((encodedChar >= '0' && encodedChar <= '9') || (encodedChar >= 'A' && encodedChar <= 'F'))
                            encodedByteString[i] = encodedChar;
                        else
                        {
                            IsValid = false;
                            break;
                        }
                    }
                    if (!IsValid)
                        break;

                    encodedByteString[2] = '\0';
                    PlayerName.SetChar(decodedLength, static_cast<char>(_strtoui64(encodedByteString, NULL, 16)));
                    ++decodedLength;
                }
                if (decodedLength)
                    PlayerName.SetChar(decodedLength, '\0');
            }
            break;
        }
        default:
            IsValid = false;
            break;
        }
    }
}
}   // namespace ns_SavefileMetadata_FillDataFromFileName
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cfa9c0  bscore/BSTArray.inl:745
class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct BSStringT
{
    char* pString;              // 0x00
    uint16_t sLen;              // 0x08
    uint16_t sMaxLen;           // 0x0a
    BSStringT(const BSStringT& src);
};

extern const char str_empty[];
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* self, const char* str, uint64_t maxLen);

inline BSStringT::BSStringT(const BSStringT& src)
    : pString(0), sLen(0), sMaxLen(0)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, src.pString ? src.pString : str_empty, 0);
}

bool BSTArray_Insert_BSStringT(ScrapArray* array, uint32_t index, const BSStringT* value)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, functor, data, capacity, index, 0x10);
    if (ok) {
        BSStringT* slot = &((BSStringT*)array->data)[index];
        if (slot)
            new (slot) BSStringT(*value);
    }
    return ok;
}

// @f4 0x140cfc870  Havok/physics/physics/dynamics/world/hknpWorld.inl:218
namespace ns_hknpWorld_getActiveBodies {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};




class hknpBodyManager
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies();

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    hkArray<hknpBodyId, hkContainerHeapAllocator> const& getActiveBodies() const;

    unsigned char m_pad_0000[0x010];                        // +0x000
    mutable hknpBodyManager m_bodyManager;                  // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x140cfc870
hkArray<hknpBodyId, hkContainerHeapAllocator> const& hknpWorld::getActiveBodies() const
{
    WriteAccess kAccess(m_threadSafetyCheck);

    return m_bodyManager.getActiveBodies();
}
}   // namespace ns_hknpWorld_getActiveBodies

// @f4 0x142a9d040  game/savegame/BGSSaveLoadManager.cpp:160
namespace ns_init_bAllowProfileTransfer {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace ns_init_bAllowProfileTransfer

// @f4 0x142a9d0a0  game/savegame/BGSSaveLoadManager.cpp:156
namespace ns_init_bAllowScriptedAutosave {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace ns_init_bAllowScriptedAutosave

// @f4 0x142a9d100  game/savegame/BGSSaveLoadManager.cpp:157
namespace ns_init_bAllowScriptedForceSave {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace ns_init_bAllowScriptedForceSave

// @f4 0x142a9d160  game/savegame/BGSSaveLoadManager.cpp:170
namespace ns_init_bAsyncDownload {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace ns_init_bAsyncDownload

// @f4 0x142a9d1c0  game/savegame/BGSSaveLoadManager.cpp:164
namespace ns_init_bConvertNonUtilitySaves {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace ns_init_bConvertNonUtilitySaves

// @f4 0x142a9d220  game/savegame/BGSSaveLoadManager.cpp:163
namespace ns_init_bCopyLoadGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_init_bCopyLoadGameToHostOrMemStick

// @f4 0x142a9d280  game/savegame/BGSSaveLoadManager.cpp:162
namespace ns_init_bCopySaveGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_init_bCopySaveGameToHostOrMemStick

// @f4 0x142a9d2e0  game/savegame/BGSSaveLoadManager.cpp:166
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);

// @f4 0x142a9d340  game/savegame/BGSSaveLoadManager.cpp:165
namespace ns_init_bDisplayMissingContentDialogue {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace ns_init_bDisplayMissingContentDialogue

// @f4 0x142a9d3a0  game/savegame/BGSSaveLoadManager.cpp:169
namespace ns_init_bDownloadOldSaves {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace ns_init_bDownloadOldSaves

// @f4 0x142a9d5c0  game/savegame/BGSSaveLoadManager.cpp:167
namespace ns_init_iAutoSaveCount {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace ns_init_iAutoSaveCount

// @f4 0x142a9d620  game/savegame/BGSSaveLoadManager.cpp:159
namespace ns_init_iSaveGameBackupCount {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace ns_init_iSaveGameBackupCount

// @f4 0x142a9d6e0  game/savegame/BGSSaveLoadManager.cpp:168
namespace ns_init_sSaveGameGameVersionOutdated {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace ns_init_sSaveGameGameVersionOutdated

// @f4 0x142a9d740  game/savegame/BGSSaveLoadManager.cpp:158
namespace ns_init_sSaveGameSafeMarkerID {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace ns_init_sSaveGameSafeMarkerID

// @f4 0x142bd84d0
namespace ns_atexit_bAllowProfileTransfer {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace ns_atexit_bAllowProfileTransfer

// @f4 0x142bd8510
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);

// @f4 0x142bd8550
namespace ns_atexit_bAllowScriptedForceSave {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace ns_atexit_bAllowScriptedForceSave

// @f4 0x142bd8590
namespace ns_atexit_bAsyncDownload {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace ns_atexit_bAsyncDownload

// @f4 0x142bd85d0
namespace ns_atexit_bConvertNonUtilitySaves {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace ns_atexit_bConvertNonUtilitySaves

// @f4 0x142bd8610
namespace ns_atexit_bCopyLoadGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_atexit_bCopyLoadGameToHostOrMemStick

// @f4 0x142bd8650
namespace ns_atexit_bCopySaveGameToHostOrMemStick {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace ns_atexit_bCopySaveGameToHostOrMemStick

// @f4 0x142bd8690
namespace ns_atexit_bDisableAutoSave {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace ns_atexit_bDisableAutoSave

// @f4 0x142bd86d0
namespace ns_atexit_bDisplayMissingContentDialogue {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace ns_atexit_bDisplayMissingContentDialogue

// @f4 0x142bd8710
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);

// @f4 0x142bd8790
// src: PC_PDB_2019 0x142a9d460: fAutosaveEveryXMins. One definition, two functions: its dynamic initializer 0x142a9d460 and its atexit
// destructor 0x142bd8790.
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);

// @f4 0x142bd87d0
// src: PC_PDB_2019 0x142a9d510: fSaveGameFadeInDuration. One definition, two functions: its dynamic initializer 0x142a9d510 and its atexit
// destructor 0x142bd87d0.
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);

// @f4 0x142bd8810
namespace ns_atexit_iAutoSaveCount {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace ns_atexit_iAutoSaveCount

// @f4 0x142bd8850
namespace ns_atexit_iSaveGameBackupCount {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace ns_atexit_iSaveGameBackupCount

// @f4 0x142bd88b0
namespace ns_atexit_sSaveGameGameVersionOutdated {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace ns_atexit_sSaveGameGameVersionOutdated

// @f4 0x142bd88f0
namespace ns_atexit_sSaveGameSafeMarkerID {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace ns_atexit_sSaveGameSafeMarkerID
