// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/BGSSaveLoadFile.h"

// @f4 0x140cec640  game/savegame/BGSSaveLoadManager.cpp:912
namespace ns_BGSSaveLoadManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the manager's maps.  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_uint64_BSFixedString;
extern uint32_t BSTScatterTableKernel_deadbeef_BSFixedString_BSTScatterTableHeapAllocator;
extern uint32_t BSTScatterTableKernel_deadbeef_uint_BSFixedString;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};
// A thread of the engine.  src: PC_PDB_2019 (class name)
class BSThread {
public:
    // The stack size of a new thread.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum StackSize {
        kStackSize_32K = 0x8000
    };
    virtual ~BSThread();
    // src: PC_PDB_2019 (bound names)
    bool Initialize(StackSize stackSize, const char* name);
    void SetThreadPriority(int priority);
};
// The thread that writes and reads save games.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadThread : public BSThread {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadThread();
    virtual ~BGSSaveLoadThread();
    uint8_t pad08[0x58];
};

namespace SPECIALMenuEvent {
    // The player renamed the character.  src: PC_PDB_2019 (struct name)
    struct NameChangedEvent;
}
namespace PlayerDifficultySettingChanged {
    // The player changed the difficulty.  src: PC_PDB_2019 (struct name)
    struct Event;
}
// SPECIALMenuEvent::UnregisterSink, which the Buffout 4 PDB calls RegisterSink(BSTEventSink<NameChangedEvent>*)
// src: PC_PDB_2019 0x140bb8650
void SPECIALMenuEvent_RegisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* sink);
// PlayerDifficultySettingChanged::UnregisterSink, which the Buffout 4 PDB calls RegisterSink(BSTEventSink<Event>*)
// src: PC_PDB_2019 0x140e96820
void PlayerDifficultySettingChanged_RegisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
// The anonymous-namespace player ID updater, the sink that watches the difficulty.  src: PC_PDB_2019 (data name)
extern BSTEventSink<PlayerDifficultySettingChanged::Event> IDUpdater;

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// A save game image for the system's save utility.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pBuffer(0), uiSize(0), pFileName(0) {}
    void* pBuffer;
    uint32_t uiSize;
    const char* pFileName;
};
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
class BGSSaveLoadFileEntry;
class NiTexture;

// Writes and loads save games.  src: PC_PDB_2019 (class name, base and layout)
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadManager();
    virtual ~BGSSaveLoadManager();

    SaveArray SaveGameListA;                                // +08  (of BGSSaveLoadFileEntry pointers)
    bool bIsSaveListBuilt;                                  // +20
    uint32_t iSaveGameCount;                                // +24
    uint32_t iCurrentSaveGameNumber;                        // +28
    uint64_t SaveGameListBuildID;                           // +30
    uint32_t uiCurrentAutoSaveNumber;                       // +38
    bool bSimulatedMode;                                    // +3C
    bool bAutosaveDisabledForDiskspace;                     // +3D
    uint32_t uiQueuedTasks;                                 // +40
    uint32_t SaveOperationDelayCounter;                     // +44
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;               // +48
    uint64_t uiLastSaveTime;                                // +50
    bool bSavingAllowed;                                    // +58
    char* pMostRecentSaveGame;                              // +60
    int32_t iMostRecentSaveGameDeviceID;                    // +68
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint64_BSFixedString> PlayerIDNameMap;             // +70  (uint64_t to BSFixedString)
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSFixedString_BSTScatterTableHeapAllocator> EditorIdLocationMap;         // +A0  (BSFixedString to BSFixedString)
    uint64_t CurrentPlayerID;                               // +D0
    uint64_t DisplayPlayerID;                               // +D8
    BSFixedString SavefileNameToDelete;                     // +E0
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_BSFixedString> AutosaveFileNames;           // +E8  (uint32_t to BSFixedString)
    BSFixedString QuicksaveFileName;                        // +118
    BSFixedString ExitsaveFileName;                         // +120
    bool bHasSaveData;                                      // +128
    BGSSaveLoadFile* pSaveLoadFile;                         // +130
    bool bReturnedFromSysUtil;                              // +138
    bool bSysUtilLoadDataComplete;                          // +139
    void (*pSysUtilSaveCompleteCallback)();                 // +140
    void (*pSysUtilLoadCompleteCallback)();                 // +148
    BSSaveDataSystemUtilityImage SaveDataCreateImage;       // +150
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;   // +168
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;  // +180
    NiPointer<NiTexture> spScreenshot;                      // +198
    uint8_t pad1A0[0x60];                                   // +1A0
    BGSSaveLoadThread SaveLoadTasksThread;                  // +200
};

// Builds the manager, registers it for name and difficulty changes and starts its thread.
// src: PC_PDB_2019 0x140cec640
BGSSaveLoadManager::BGSSaveLoadManager()
    : bIsSaveListBuilt(false), iSaveGameCount(0), iCurrentSaveGameNumber(0), SaveGameListBuildID(0),
      uiCurrentAutoSaveNumber(0), bSimulatedMode(false), bAutosaveDisabledForDiskspace(false), uiQueuedTasks(0),
      SaveOperationDelayCounter(0), pQueuedEntryToLoad(0), bSavingAllowed(true), pMostRecentSaveGame(0),
      iMostRecentSaveGameDeviceID(-1), CurrentPlayerID(0), DisplayPlayerID(0), SavefileNameToDelete(0),
      bHasSaveData(false), pSaveLoadFile(0), bReturnedFromSysUtil(true), bSysUtilLoadDataComplete(false),
      pSysUtilSaveCompleteCallback(0), pSysUtilLoadCompleteCallback(0)
{
    SPECIALMenuEvent_RegisterSink(this);
    PlayerDifficultySettingChanged_RegisterSink(&IDUpdater);
    uiLastSaveTime = GetTickCount64();
    SaveLoadTasksThread.Initialize(BSThread::kStackSize_32K, "SaveLoad thread");
    SaveLoadTasksThread.SetThreadPriority(-1);
}
}   // namespace ns_BGSSaveLoadManager_ctor

// @f4 0x140cec800  game/savegame/BGSSaveLoadManager.cpp:929
namespace ns_BGSSaveLoadManager_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};



class NiTexture : public NiRefObject
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& key, const typename Traits::key_type& value);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

private:
    template <class Func>
    void KillTable(Func& func, bool bFree);

    uint64_t pad00[5];
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8>
    FixedStringTraits;

template <>
inline BSTScatterTableBase<FixedStringTraits>::~BSTScatterTableBase()
{
    KillTable(NoOpFunctor, true);
}

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

template <class Key, class Value>
class BSTHashMap
{
public:
    uint64_t pad00;
    BSTScatterTable<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        kTable;
};

class BSThread
{
public:
    virtual ~BSThread();

    unsigned char pad08[0x50 - 0x08];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}

    struct Count
    {
        ~Count() { uiCount = 0; }

        uint64_t uiCount;
    };

    unsigned char pad08[0x680 - 0x08];
    Count kCount;
    unsigned char pad688[0x700 - 0x688];
};

class BSEventFlag
{
public:
    ~BSEventFlag() { CloseHandle(hHandle); }

    HANDLE hHandle;
};

class __declspec(novtable) BGSSaveLoadThread : public BSThread
{
public:
    struct AsyncRequest
    {
    };

    ~BGSSaveLoadThread() { bRunning = false; }

    bool bRunning;
    BSEventFlag kRequestEvent;
    unsigned char pad60[0x80 - 0x60];
    BSTMessageQueue<AsyncRequest> RequestQueue;
};

namespace SPECIALMenuEvent
{
struct NameChangedEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

void SPECIALMenuEvent_UnregisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* pSink);
void PlayerDifficultySettingChanged_UnregisterSink(void* pSink);

extern char IDUpdater[];

class BGSSaveLoadFileEntry;

inline void BSFree(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& rArray, bool bDelete);

struct BSSaveDataSystemUtilityImage
{
    unsigned char pad00[0x18];
};

// src: PC_PDB_2019 0x140cec800
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
{
public:
    virtual ~BGSSaveLoadManager();

    BSTArray<BGSSaveLoadFileEntry*> SaveGameListA;
    bool bIsSaveListBuilt;
    unsigned int iSaveGameCount;
    unsigned int iCurrentSaveGameNumber;
    unsigned __int64 SaveGameListBuildID;
    unsigned int uiCurrentAutoSaveNumber;
    bool bSimulatedMode;
    bool bAutosaveDisabledForDiskspace;
    unsigned int uiQueuedTasks;
    unsigned int SaveOperationDelayCounter;
    BGSSaveLoadFileEntry* pQueuedEntryToLoad;
    unsigned __int64 uiLastSaveTime;
    bool bSavingAllowed;
    char* pMostRecentSaveGame;
    int iMostRecentSaveGameDeviceID;
    BSTHashMap<unsigned __int64, BSFixedString> PlayerIDNameMap;
    BSTHashMap<BSFixedString, BSFixedString> EditorIdLocationMap;
    unsigned __int64 CurrentPlayerID;
    unsigned __int64 DisplayPlayerID;
    BSFixedString SavefileNameToDelete;
    BSTHashMap<unsigned int, BSFixedString> AutosaveFileNames;
    BSFixedString QuicksaveFileName;
    BSFixedString ExitsaveFileName;
    bool bHasSaveData;
    BGSSaveLoadFile* pSaveLoadFile;
    bool bReturnedFromSysUtil;
    bool bSysUtilLoadDataComplete;
    void* pSysUtilSaveCompleteCallback;
    void* pSysUtilLoadCompleteCallback;
    BSSaveDataSystemUtilityImage SaveDataCreateImage;
    BSSaveDataSystemUtilityImage SaveDataBackgroundImage;
    BSSaveDataSystemUtilityImage SaveDataIconEncodedImage;
    NiPointer<NiTexture> spScreenshot;
    unsigned char pad1a0[0x200 - 0x1a0];
    BGSSaveLoadThread SaveLoadTasksThread;
};

BGSSaveLoadManager::~BGSSaveLoadManager()
{
    SPECIALMenuEvent_UnregisterSink(this);
    PlayerDifficultySettingChanged_UnregisterSink(IDUpdater);
    ClearArray<BGSSaveLoadFileEntry, BSTArrayHeapAllocator>(SaveGameListA, true);
    bIsSaveListBuilt = false;
    iSaveGameCount = 0;
    BSFree(pMostRecentSaveGame);
}
}   // namespace ns_BGSSaveLoadManager_dtor
