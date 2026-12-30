// 2026-12-07 wave 1207c: MATCH under /O2 /GS- /MD /GR (no /EHsc; game frame has no EH). Fix: compare as (player != display).
// _access/_strnicmp/DeleteFileA from system headers; kit BSTEventSink/BSTArray. Remaining Q5 flags: local copies of types the kit lacks or lacks members of (BSTEventSource::Notify).
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <io.h>
#include <new>
#include <type_traits>

#include <windows.h>
#include <string.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/BSTScatterTableHeapAllocator.h"

extern unsigned BSFixedString_QLength(const BSFixedString*);
extern const char* BSFixedString_QString(const BSFixedString*);
extern BSFixedString* BSFixedString_ctor(BSFixedString*);
extern BSFixedString& BSFixedString_operator_assign_2(BSFixedString*, BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);

class BGSSaveLoadFile {
public:
    static BGSSaveLoadFile* CreateFileA(const char*, bool, unsigned);
    void SetSaveFileName(const char*);
    bool Open();
};

class BSSaveDataSystemUtility {
public:
    virtual ~BSSaveDataSystemUtility();
    void (*pSaveDataEventCallback)();
    bool bIsActive;
    uint64_t FilterID;
    static BSSaveDataSystemUtility& QInstance();
};

enum SaveLoadMessageType { SaveAttempted = 3, SavingDisallowed = 6 };

class SaveLoadMessageTypeEvent {
public:
    SaveLoadMessageType value;
    bool hasValue;
};


template<class T> class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    void Notify(const T&);
};

template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T> struct BSTSDMTraits {};
template<class T> struct BSTSingletonSDMBase : BSTSDMTraits<T>, BSTSingletonSDMOpStaticBuffer<T> {};
template<class T> struct BSTSingletonSDM : BSTSingletonSDMBase<T> {};
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent> {
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    BSTEventSource<KillSDMEvent> EventSourceSDMKiller;

    template<class T> class EventSource : public BSTSingletonSDM<EventSource<T> >,
                                          public BSTEventSink<KillSDMEvent>,
                                          public BSTEventSource<T> {
    public:
        EventSource(void*);
    };
};

typedef BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent> MessageSource;
extern MessageSource* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern std::aligned_storage<104,8>::type BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent;

template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key, class Value> struct BSTScatterTableEntry;
template<class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    unsigned uiSize, uiFree, uiLastFree;
    BSTScatterTableEntry<Key, Value>* pTerminator;
};
template<class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> > {
    BSTScatterTableEntry<Key, Value>* pTable;
};
template<class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value> {};

class BGSSaveLoadFileEntry;
class SPECIALMenuEvent { public: struct NameChangedEvent; };
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    enum SAVEFILE_CATEGORY { DefaultCategory };
    BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned iSaveGameCount, iCurrentSaveGameNumber;
    uint64_t SaveGameListBuildID;
    unsigned uiCurrentAutoSaveNumber;
    bool bSimulatedMode, bAutosaveDisabledForDiskspace;
    unsigned uiQueuedTasks, SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    uint64_t uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    BSTHashMap<uint64_t, BSFixedString> PlayerIDNameMap;
    BSTHashMap<BSFixedString, BSFixedString> EditorIdLocationMap;
    uint64_t CurrentPlayerID, DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    BSTHashMap<unsigned, BSFixedString> AutosaveFileNames;
    BSFixedString QuicksaveFileName, ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;

    bool IsSavingAllowed() const;
    void GenerateSaveFileName(char*, bool, SAVEFILE_CATEGORY);
    void GetFullPath(const char*, char*, bool);
    bool SaveGameOnMemory(BGSSaveLoadFile*, int, unsigned, bool);
    void CloseSaveFile(BGSSaveLoadFile*, bool);
    void DeleteSaveFile(const char*, int, bool);
    uint64_t QDisplayPlayerID() const { return DisplayPlayerID; }
    uint64_t QCurrentPlayerID() const { return CurrentPlayerID; }

    void ChangeDisplayPlayerID(uint64_t player);

    void SendSaveLoadMessageEvent(SaveLoadMessageType message);

    enum SAVEFILE_TYPE { DefaultBuffer, LargeBuffer };
    BGSSaveLoadFile* OpenSaveFile(const char* name, bool write, SAVEFILE_TYPE type, int device);

    bool SaveGame(const char*, int, unsigned, bool);
};

inline BGSSaveLoadFile* BGSSaveLoadManager::OpenSaveFile(const char* name, bool write, SAVEFILE_TYPE type, int device) {
    char path[260];
    GetFullPath(name, path, write);
    unsigned bufferSize = type == LargeBuffer ? 0x200000 : 0x10000;
    if (write && _access(path, 0) != -1)
        DeleteFileA(path);
    BGSSaveLoadFile* file = BGSSaveLoadFile::CreateFileA(path, write, bufferSize);
    if (file) {
        file->SetSaveFileName(name);
        file->Open();
    }
    return file;
}

// src: PC_PDB_2019 0x140ced1d0
bool BGSSaveLoadManager::SaveGame(const char* apFileName, int aiDeviceID, unsigned auiOutputStats, bool abCompress)
{
    bool saved = false;

    if (IsSavingAllowed()) {
        char pgeneratedFileName[260];
        if (!apFileName) {
            GenerateSaveFileName(pgeneratedFileName, false, DefaultCategory);
            apFileName = pgeneratedFileName;
        }
        BGSSaveLoadFile* file = pSaveLoadFile ? pSaveLoadFile : OpenSaveFile(apFileName, true, DefaultBuffer, aiDeviceID);
        if (SaveGameOnMemory(file, aiDeviceID, auiOutputStats, abCompress)) {
            if (file != pSaveLoadFile)
                CloseSaveFile(file, true);
            saved = true;
            if (BSFixedString_QLength(&SavefileNameToDelete)) {
                DeleteSaveFile(BSFixedString_QString(&SavefileNameToDelete), -1, false);
                BSFixedString empty;
                BSFixedString_operator_assign_2(&SavefileNameToDelete, BSFixedString_ctor(&empty));
                BSFixedString_dtor(&empty);
            }
            if (!QDisplayPlayerID())
                ChangeDisplayPlayerID(QCurrentPlayerID());
            bHasSaveData = true;
        }
        SendSaveLoadMessageEvent(SaveAttempted);
    } else if ((!apFileName || _strnicmp(apFileName, "Autosave", 8)) && !(uiQueuedTasks & 2)) {
        SendSaveLoadMessageEvent(SavingDisallowed);
    }
    return saved;
}

inline void BGSSaveLoadManager::ChangeDisplayPlayerID(uint64_t player) {
    uint64_t& display = DisplayPlayerID;
    if (player != display) {
        display = player;
        BSSaveDataSystemUtility::QInstance().FilterID = player;
    }
}

inline void BGSSaveLoadManager::SendSaveLoadMessageEvent(SaveLoadMessageType message) {
    SaveLoadMessageTypeEvent event = {message, true};
    if (!BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent)
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent) MessageSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
    BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent->Notify(event);
}
