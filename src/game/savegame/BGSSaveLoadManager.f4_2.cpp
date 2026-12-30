// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "shared/TESDataHandler.h"
#include "BSFixedString.h"
#include "types/MessageMenuManager.h"
#include "types/BGSSaveLoadGame.h"
#include "types/ScrapHeap.h"
#include "types/Main.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x140ced6f0  game/savegame/BGSSaveLoadManager.cpp:1603
namespace ns_BGSSaveLoadManager_DoLoadGame {
static const unsigned MAX_PATH = 260;
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);

extern __declspec(thread) uint32_t etMemContextS;

class MemoryManager;
class BGSSaveLoadFile;
class BGSSaveLoadManager;
class PlayerCharacter;
class IMessageBoxCallback;
struct SavefileMetadata;
struct BSString;
class BSScrapArrayAllocator;

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);

extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(void *self, bool, bool);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(void *self);
extern const char *BGSSaveLoadFile_GetFileName(BGSSaveLoadFile *self);
extern void SavefileMetadata_FillDataFromFileName(SavefileMetadata *self, const char *apSaveName);
extern void SavefileMetadata_dtor(SavefileMetadata *self);
extern bool TESDataHandler_CheckModsLoaded(TESDataHandler *self, bool abEverModded);
extern void MessageMenuManager_CreateYesNoMessage(MessageMenuManager *self, const char *apHeaderText, const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext, bool abReverse, bool aEnsureUnique);
extern BGSSaveLoadFile *BGSSaveLoadFile_CreateFileA(const char *apFileName, bool abWrite, unsigned aiBufferSize);
extern void BGSSaveLoadFile_SetSaveFileName(BGSSaveLoadFile *self, const char *apFileName);
extern bool BGSSaveLoadFile_Open(BGSSaveLoadFile *self);
extern void BGSSaveLoadFile_dtor(BGSSaveLoadFile *self);
extern bool BGSSaveLoadManager_LoadGameHeader(BGSSaveLoadManager *self, BGSSaveLoadFile *apFile, bool aPushLevelInformationToLoadingMenu);
extern bool BGSSaveLoadGame_LoadGame(BGSSaveLoadGame *self, BGSSaveLoadFile *apFile, bool abIgnoreMissingContent,
                          void *arMissingFilesA);
extern unsigned __int64 TranslateFileIDToPlayerID_char(const char *apFileID);
extern void BGSSaveLoadManager_SetCurrentPlayerID(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void BGSSaveLoadManager_EndLoadGame(BGSSaveLoadManager *self);
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, const char *apString, unsigned __int64 auiMaxLen);
extern BSString &BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString *self, const char *apString);
extern const char *BSFixedString_QString(const BSFixedString *self);
extern const char *BSGameDataSystemUtility_GetDLCTitleForDLCMasterFile(const char *apMasterFileName);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BGSSaveLoadManager_GetFullPath(BGSSaveLoadManager *self, const char *apFileName, char *apFullPath, bool abWrite);
extern void BGSSaveLoadStatsMap_OutputSaveLoadStats(const char *apSaveFileName, unsigned auiOutputStats);
extern int PlayerCharacter_GetDifficultyLevel(const PlayerCharacter *self);
extern BSFixedString &BSFixedString_operator_shl(BSFixedString *self, const char *apString);
extern void BGSSaveLoadManager_DeleteSaveFile(BGSSaveLoadManager *self, const char *apFileName, int aiDeviceID,
                          bool abSkipRemainingSavesCheck);
extern BSFixedString *BSFixedString_ctor(BSFixedString *self);
extern void BSFixedString_dtor(BSFixedString *self);
extern BSFixedString &BSFixedString_operator_assign_2(BSFixedString *self, BSFixedString *aRhs);
extern bool BGSSaveLoadManager_UpdatePlayerIDUsed(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void BGSSaveLoadManager_BuildSaveGameList(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void BGSSaveLoadManager_SetMostRecentSaveGame(BGSSaveLoadManager *self, const char *apSaveFileName, int aiDeviceID);

extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern BGSSaveLoadGame *pSaveLoadGame;
extern PlayerCharacter *pPlayer_2;
extern char pLoadGameMissingContentFileName[260];
extern int iLoadGameMissingContentDeviceID;
extern unsigned uiLoadGameMissingContentOutputStats;
extern unsigned LoadGameMissingContentType;
extern bool bDisplayMissingContentDialogue_uValue_str;
extern char BSUtilities_pPersonalPath[];
extern const char *sLocalSavePath_uValue_str;
extern const char *sSaveGameContentIsMissing_uValue_str;
extern const char str_empty[];
extern const char str_empty_12[];
extern const char str_empty_37[];
extern const char str_empty_36[];
extern const void *LoadGameMissingContentCallBack_vftable[];

class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};

struct MemoryContextScope {
  explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = saved; }
  uint32_t saved;
};

struct ScopedInventoryChangeMessageContext {
  ScopedInventoryChangeMessageContext(bool a, bool b) { PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(this, a, b); }
  ~ScopedInventoryChangeMessageContext() { PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(this); }
  bool value;
};


struct BSString {
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  explicit BSString(const char *text) : pString(0), usLen(0), usMaxLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0); }
  BSString &operator+=(const char *text) { return BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(this, text); }
};

struct BSStringInit {
  char *pString;
  unsigned lengths;
  BSStringInit() : pString(0), lengths(0) {}
};

struct SavefileMetadata {
  char fileID[MAX_PATH];
  unsigned CreationTimestamp_dwLowDateTime;
  unsigned CreationTimestamp_dwHighDateTime;
  unsigned __int64 PlayerLevel;
  unsigned __int64 unk118;
  unsigned __int64 playerID;
  BSStringInit playerName;
  BSStringInit locationName;
  BSStringInit playTime;
  union Flags {
    Flags() : all(0) {}
    unsigned all;
    bool flag[4];
  } unk158;
  bool Survival;
  SavefileMetadata() : PlayerLevel(0), unk118(0), playerID(0), Survival(false) {
    memset(fileID, 0, sizeof(fileID));
  }
  ~SavefileMetadata() { SavefileMetadata_dtor(this); }
  bool IsModded() const { return unk158.flag[3]; }
  unsigned __int64 GetPlayerID() const {
    unsigned __int64 id = playerID;
    if (!id) {
      id = 0;
      if (fileID[0]) {
        const char *p = strpbrk(fileID, str_empty_36);
        if (p)
          id = TranslateFileIDToPlayerID_char(p + 1);
      }
    }
    return id;
  }
};

class BSScrapArrayAllocator {
public:
  ScrapHeap* allocator;
  BSFixedString *data;
  unsigned capacity;
};

struct BSScrapStringArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  BSScrapStringArray() {
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
  }
  ~BSScrapStringArray() {
    BSFixedString *p = allocator.data;
    if (p) {
      unsigned n = base.size;
      if (n) {
        size_t count = n;
        do {
          BSFixedString_dtor(p);
          ++p;
        } while (--count);
      }
      BSScrapArrayAllocator_Deallocate(&allocator);
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
  unsigned size() const { return base.size; }
  struct iterator {
    BSFixedString *item;
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
  };
  iterator begin() {
    BSFixedString *p = allocator.data;
    if (!base.size)
      p = 0;
    iterator it;
    it.item = p;
    return it;
  }
  iterator end() {
    BSFixedString *p = 0;
    if (base.size)
      p = allocator.data + base.size;
    iterator it;
    it.item = p;
    return it;
  }
};

struct LoadGameMissingContentCallBack {
  const void *const *vtable;
  unsigned refCount;
  LoadGameMissingContentCallBack() : refCount(0) { vtable = LoadGameMissingContentCallBack_vftable; }
  static void *operator new(size_t size) { return MemoryManager_Allocate(MemoryManager::GetSingleton(), size, 0, false); }
};

class BGSSaveLoadFile {
public:
  char fileName[MAX_PATH];
  static void operator delete(void *p) { MemoryManager_Deallocate(MemoryManager::GetSingleton(), p, false); }
  ~BGSSaveLoadFile() { BGSSaveLoadFile_dtor(this); }
};

struct BGSSaveLoadFileEntry {
  const char *fileName;
};

class BGSSaveLoadManager {
public:
  virtual ~BGSSaveLoadManager();
  struct SaveGameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return !(size > 0); }
    unsigned length() const { return size; }
    BGSSaveLoadFileEntry **dataPtr() const { return static_cast<BGSSaveLoadFileEntry **>(data); }
    BGSSaveLoadFileEntry *&operator[](unsigned i) const { return dataPtr()[i]; }
    BGSSaveLoadFileEntry *lookup(unsigned i) const {
      if (empty())
        return 0;
      return (*this)[i];
    }
  } SaveGameListA;
  char pad20[0xd8 - 0x20];
  unsigned __int64 DisplayPlayerID;
  BSFixedString SavefileNameToDelete;
  char pade8[0x130 - 0xe8];
  BGSSaveLoadFile *pSaveLoadFile;

  bool DoLoadGame(const char *apFileName, int aiDeviceID, unsigned auiOutputStats, bool aCheckForMods,
                  bool abIgnoreMissingContent);
};

// The retail build has nothing to wait for once the file is closed.
static inline bool IsSaveFileBusy(const char *) { return false; }
static inline bool IsModdedSave(const char *apFileName) {
  SavefileMetadata metadata;
  SavefileMetadata_FillDataFromFileName(&metadata, apFileName);
  return metadata.IsModded();
}

// src: PC_PDB_2019 0x140ced6f0
bool BGSSaveLoadManager::DoLoadGame(const char *apFileName, int aiDeviceID, unsigned auiOutputStats,
                                    bool aCheckForMods, bool abIgnoreMissingContent) {
  MemoryContextScope memoryContext(0x58);
  ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  char pfileNameCopy[MAX_PATH];
  if (pSaveLoadFile)
    strcpy_s(pfileNameCopy, BGSSaveLoadFile_GetFileName(pSaveLoadFile));
  else if (apFileName)
    strcpy_s(pfileNameCopy, apFileName);

  BGSSaveLoadFile *pfile = 0;
  if (aCheckForMods && !IsModdedSave(pfileNameCopy) && TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_TESDataHandler, false)) {
    strcpy_s(pLoadGameMissingContentFileName, apFileName);
    iLoadGameMissingContentDeviceID = aiDeviceID;
    uiLoadGameMissingContentOutputStats = auiOutputStats;
    LoadGameMissingContentType = 0x8000;
    MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$LoadVanillaSaveWithMods",
                  reinterpret_cast<IMessageBoxCallback *>(new LoadGameMissingContentCallBack), WARN_SAVELOAD, false, false);
  } else {
    pfile = pSaveLoadFile;
    if (!pfile) {
      char pfileName[MAX_PATH];
      strcpy_s(pfileName, apFileName);
      size_t length = strlen(pfileName);
      if (length < 4 || _stricmp(pfileName + length - 4, ".fos") != 0)
        strcat_s(pfileName, ".fos");
      char psavesDirectory[MAX_PATH];
      strcpy_s(psavesDirectory, BSUtilities_pPersonalPath);
      strcat_s(psavesDirectory, sLocalSavePath_uValue_str);
      CreateDirectoryA(psavesDirectory, 0);
      char pfullPath[MAX_PATH];
      strcpy_s(pfullPath, psavesDirectory);
      strcat_s(pfullPath, pfileName);
      pfile = BGSSaveLoadFile_CreateFileA(pfullPath, false, 0x200000);
      if (pfile) {
        BGSSaveLoadFile_SetSaveFileName(pfile, apFileName);
        BGSSaveLoadFile_Open(pfile);
      }
    }
  }

  bool result = false;
  if (pfile) {
    bool ignoreMissingContent = abIgnoreMissingContent;
    if (!bDisplayMissingContentDialogue_uValue_str)
      ignoreMissingContent = true;
    if (BGSSaveLoadFile_Open(pfile)) {
      if (BGSSaveLoadManager_LoadGameHeader(this, pfile, true)) {
        BSScrapStringArray missingfilesA;
        result = BGSSaveLoadGame_LoadGame(pSaveLoadGame, pfile, ignoreMissingContent, &missingfilesA);
        if (result) {
          SavefileMetadata nameParser;
          SavefileMetadata_FillDataFromFileName(&nameParser, pfile->fileName);
          BGSSaveLoadManager_SetCurrentPlayerID(this, nameParser.GetPlayerID());
          BGSSaveLoadManager_EndLoadGame(this);
        } else {
          strcpy_s(pLoadGameMissingContentFileName, apFileName);
          iLoadGameMissingContentDeviceID = aiDeviceID;
          uiLoadGameMissingContentOutputStats = auiOutputStats;
          LoadGameMissingContentType = 0x100;
          BSString msgText(sSaveGameContentIsMissing_uValue_str);
          if (missingfilesA.size() != 0) {
            msgText += str_empty_12;
            int remaining = 10;
            BSScrapStringArray::iterator it = missingfilesA.begin();
            BSScrapStringArray::iterator end = missingfilesA.end();
            for (; it != end; ++it) {
              msgText += str_empty_12;
              const char *title = BSGameDataSystemUtility_GetDLCTitleForDLCMasterFile(BSFixedString_QString(it.item));
              if (!title)
                title = BSFixedString_QString(it.item);
              msgText += title;
              if (--remaining == 0) {
                msgText += str_empty_37;
                break;
              }
            }
          }
          LoadGameMissingContentCallBack *pcallback = new LoadGameMissingContentCallBack;
          char *ptext = msgText.pString;
          MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, ptext ? ptext : str_empty,
                        reinterpret_cast<IMessageBoxCallback *>(pcallback), WARN_SAVELOAD, false, false);
          if (ptext)
            MemoryManager_Deallocate(MemoryManager::GetSingleton(), ptext, false);
        }
      } else {
        result = false;
      }
    }
    if (pfile != pSaveLoadFile) {
      char pfileName[MAX_PATH];
      strcpy_s(pfileName, pfile->fileName);
      delete pfile;
      while (IsSaveFileBusy(pfileName)) {
      }
    }
  }

  if (result) {
    if (auiOutputStats) {
      char pfullPath[MAX_PATH];
      BGSSaveLoadManager_GetFullPath(this, apFileName, pfullPath, false);
      BGSSaveLoadStatsMap_OutputSaveLoadStats(pfullPath, auiOutputStats);
    }
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6 && _strnicmp(pfileNameCopy, "Exitsave", 8) == 0) {
      char pdeletefile[MAX_PATH];
      strcpy_s(pdeletefile, pfileNameCopy);
      BSFixedString_operator_shl(&SavefileNameToDelete, pdeletefile);
      BGSSaveLoadManager_DeleteSaveFile(this, BSFixedString_QString(&SavefileNameToDelete), -1, false);
      {
        BSFixedString empty;
        BSFixedString_operator_assign_2(&SavefileNameToDelete, BSFixedString_ctor(&empty));
        BSFixedString_dtor(&empty);
      }
      if (!BGSSaveLoadManager_UpdatePlayerIDUsed(this, DisplayPlayerID)) {
        BGSSaveLoadManager_BuildSaveGameList(this, DisplayPlayerID);
        BGSSaveLoadFileEntry *entry = SaveGameListA.lookup(SaveGameListA.length() - 1);
        if (entry)
          BGSSaveLoadManager_SetMostRecentSaveGame(this, entry->fileName, aiDeviceID);
      }
    } else {
      BGSSaveLoadManager_SetMostRecentSaveGame(this, pfileNameCopy, aiDeviceID);
    }
  }
  return result;
}
}   // namespace ns_BGSSaveLoadManager_DoLoadGame

// @f4 0x140cee030  game/savegame/BGSSaveLoadManager.cpp:1813
namespace ns_BGSSaveLoadManager_Quickload {
class MemoryManager
{
public:
	void Deallocate(void* apMemory, bool abAligned);
	static MemoryManager& GetSingleton();

protected:
	static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* begin() { return !size ? 0 : static_cast<T*>(this->data); }
	T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }
	T* rbegin() { return !size ? 0 : static_cast<T*>(this->data) + (size - 1); }
	T* rend() { return !size ? 0 : static_cast<T*>(this->data) - 1; }

	void clear()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

class BGSSaveLoadFileEntry
{
public:
	~BGSSaveLoadFileEntry();
	bool IsQuicksave();

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	char* pFileName;
};

namespace BSJobs
{
	class JobList
	{
	public:
		void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
		void Submit(JobList* apParent, bool abWait);
		bool TryWait();
		void BSJobs_JobList_Reset();
		void Reset() { BSJobs_JobList_Reset(); }
	};
}

extern BSJobs::JobList LoadGameJob_JList;

class BGSSaveLoadManager;

namespace LoadGameJob
{
	void JobFn(void* apData);

	struct Data
	{
		Data(BGSSaveLoadManager* apManager, const char* apFileName) : pManager(apManager), pFileName(apFileName), iDeviceID(-1), uiFlags(0), bUnk38(false), bUnk39(true), bLoaded(false) {}

		BGSSaveLoadManager* pManager;
		const char* pFileName;
		int iDeviceID;
		unsigned int uiFlags;
		bool bUnk38;
		bool bUnk39;
		bool bLoaded;
	};
}


class SaveLoadMessageTypeEvent
{
public:
	SaveLoadMessageTypeEvent(int aiType, bool abValue) : iType(aiType), bValue(abValue) {}

	int iType;
	bool bValue;
};

template <class Event>
class BSTEventSource
{
public:
	void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
	template <class Event>
	class EventSource
	{
	public:
		EventSource(void* apList);

		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<Event> Source;
	};

	uint64_t unk00;
	uint64_t unk08;
	char EventSourceList[0x10];
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent[];

class BGSSaveLoadManager
{
public:
	virtual ~BGSSaveLoadManager();

	void BuildSaveGameList(unsigned __int64 auiPlayerID);
	bool Quickload();

	__forceinline bool LoadQuicksave()
	{
		for (BGSSaveLoadFileEntry** it = SaveGameListA.rbegin(); it != SaveGameListA.rend(); --it)
		{
			if ((*it)->IsQuicksave())
			{
				const char* fileName = (*it)->pFileName;
				if (fileName && *fileName)
				{
					LoadGameJob::Data job(this, fileName);
					LoadGameJob_JList.AddJob(LoadGameJob::JobFn, &job, 0);
					LoadGameJob_JList.Submit(0, false);
					while (!LoadGameJob_JList.TryWait())
						Main::ProcessWindowsMessages();
					LoadGameJob_JList.Reset();
					if (job.bLoaded)
						return true;
				}
				break;
			}
		}
		return false;
	}


	BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
	bool bIsSaveListBuilt;
	unsigned int iSaveGameCount;
	char pad28[0xa8];
	unsigned __int64 CurrentPlayerID;
};

// src: PC_PDB_2019 0x140cee030
bool BGSSaveLoadManager::Quickload()
{
	BuildSaveGameList(CurrentPlayerID);
	bool loaded = LoadQuicksave();
	if (!loaded)
	{
		SaveLoadMessageTypeEvent event(5, true);
		if (!BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent)
			BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceList);
		BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->Source.Notify(event);
	}
	for (BGSSaveLoadFileEntry* entry : SaveGameListA)
		delete entry;
	SaveGameListA.clear();
	bIsSaveListBuilt = false;
	iSaveGameCount = 0;
	return loaded;
}
}   // namespace ns_BGSSaveLoadManager_Quickload

// @f4 0x140cee660  game/savegame/BGSSaveLoadManager.cpp:2616
namespace ns_BGSSaveLoadManager_ConvertSaveGames {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall
FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *,
                                                                void *);
extern "C" __declspec(dllimport) int __stdcall
FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *);

extern char BSUtilities_pPersonalPath[];
extern const char *sLocalSavePath_uValue_str;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned NiFile_ms_iSeekSet, NiFile_ms_iSeekCur;
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager;
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};
class NiFile {
public:
  enum OpenMode { ReadOnly, WriteOnly };
};
class BSFile {
public:
  BSFile(const char *, NiFile::OpenMode, size_t, bool);
  virtual ~BSFile();
  virtual char *GetBuffer();
  virtual void SeekRelative(__int64);
  virtual size_t GetPosition() const;
  virtual void GetBufferInfo(void *);
  virtual size_t ReadData(void *, size_t);
  virtual size_t WriteData(const void *, size_t);
  virtual void Seek(__int64, int);
  virtual size_t GetFileSize() const;
  virtual bool Open(bool, bool);
  size_t position;
  char fileState[0x1a0];
  static void *operator new(size_t size) {
    return MemoryManager_Allocate(MemoryManager::GetSingleton(), size, 0, false);
  }
  size_t Read(void *buffer, size_t size) {
    size_t n = ReadData(buffer, size);
    position += n;
    return n;
  }
  size_t Write(const void *buffer, size_t size) {
    size_t n = WriteData(buffer, size);
    position += n;
    return n;
  }
};
class BGSSaveLoadManager {
public:
  void ConvertSaveGames();
};

// src: PC_PDB_2019 0x140cee660
void BGSSaveLoadManager::ConvertSaveGames() {
  WIN32_FIND_DATAA data;
  char psavesDirectory[MAX_PATH], searchPath[MAX_PATH];
  strcpy_s(psavesDirectory, BSUtilities_pPersonalPath);
  strcat_s(psavesDirectory, sLocalSavePath_uValue_str);
  CreateDirectoryA(psavesDirectory, 0);
  strcpy_s(searchPath, "XBoxSaves\\*");
  strcat_s(searchPath, ".fos");
  HANDLE files = FindFirstFileA(searchPath, &data);
  if (files != reinterpret_cast<HANDLE>(-1)) {
    do {
      if (data.nFileSizeLow) {
        char poldSavePath[MAX_PATH], pnewSavePath[MAX_PATH];
        BSsprintf_char_uint64(poldSavePath, sizeof(poldSavePath), "XBoxSaves\\%s",
                      data.cFileName);
        BSFile *input =
            new BSFile(poldSavePath, NiFile::ReadOnly, 0x200000, false);
        input->Open(false, false);
        BSsprintf_char_uint64(pnewSavePath, sizeof(pnewSavePath), "%s%s",
                      psavesDirectory, data.cFileName);
        size_t length = strlen(pnewSavePath);
        strcpy_s(pnewSavePath + length - 4, sizeof(pnewSavePath) + 4 - length,
                 ".fos");
        BSFile *output =
            new BSFile(pnewSavePath, NiFile::WriteOnly, 0x200000, false);
        output->Open(false, false);
        void *buffer =
            MemoryManager_Allocate(MemoryManager::GetSingleton(), 0xaa000, 0, false);
        size_t remaining = data.nFileSizeLow;
        input->Seek(0xd000, NiFile_ms_iSeekSet);
        remaining -= 0xd000;
        bool first = true;
        while (remaining) {
          unsigned bytes = 0xaa000;
          if (first)
            bytes -= 0x1000;
          size_t n = input->Read(buffer, bytes);
          if (n)
            output->Write(buffer, n);
          unsigned skip = first ? 0x4000 : 0x2000;
          input->Seek(skip, NiFile_ms_iSeekCur);
          remaining -= n + skip;
          first = false;
        }
        delete output;
        delete input;
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), buffer, false);
        DeleteFileA(poldSavePath);
      }
    } while (FindNextFileA(files, &data));
    FindClose(files);
  }
}
}   // namespace ns_BGSSaveLoadManager_ConvertSaveGames
