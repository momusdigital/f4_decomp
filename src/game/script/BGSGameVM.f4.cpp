// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include <typeinfo>
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <functional>
#include <utility>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/BSStorage.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "fields/GameVM.h"
#include "shared/BSTMessageQueue.h"
#include "types/BSLog.h"
#include "types/PositionPlayerEvent.h"
#include "types/Calendar.h"
#include "types/BSMemStorageHeapAllocator.h"
#include "types/ScrapHeap.h"

// @f4 0x141370d60  game/script/BGSGameVM.cpp:846
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameVM_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// Files the thread's allocations under one memory context for the scope's lifetime.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) { uint32_t& ctx = etMemContextS; uiPrevious = ctx; ctx = auiContext; }
    ~MemoryContextScope() throw() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString() throw();

    const char* pString;
};

template <class T, unsigned int N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];
};

// A string in a fixed buffer of N characters.
template <class T, unsigned int N, template <class, unsigned int> class MemoryManagementPol>
class BSStringT : public MemoryManagementPol<T, N>
{
public:
    BSStringT() : pString(0), usLength(0), usBufferLength(0) {}

    int SPrintF(const char* apFormat, ...);
    const T* QString() const { return pString ? pString : ""; }

    T* pString;
    unsigned short usLength;
    unsigned short usBufferLength;
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : iRefCount(0) {}

    long iRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer() throw() { RefManager<T>::Release(pObject); }

    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The end marker every empty scatter table points at (the word 0xDEADBEEF); each instantiation has its own.
struct BSTScatterTableSentinel
{
};

template <class Key, class Value>
struct BSTScatterTableEndMarker
{
    static const BSTScatterTableSentinel* Get();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

// An empty hash map (the scatter table's fields as the modding community names them).
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableEndMarker<Key, Value>::Get()), pEntries(0) {}

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const BSTScatterTableSentinel* pSentinel;
    unsigned __int64 uiAllocatorPad;
    void* pEntries;
};

template <class Event>
class BSTEventSource;


// src: modding community (member names)
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : lock(), notifying(false) {}

    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

template <class T>
struct BSTFreeListElem;

// src: modding community (member names)
template <class T>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    unsigned int uiLock;
    BSTFreeListElem<T>* pFree;
};

// The pool behind a message queue: N free-list elements (out-of-line constructor).
template <class T, unsigned int N>
class BSTStaticFreeList : public BSTFreeList<T>
{
public:
    BSTStaticFreeList();

    char cElements[N * 0x10];
};


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    BSTCommonMessageQueue() : uiLock(0) {}
    virtual ~BSTCommonMessageQueue();

    unsigned int uiLock;
};

// A message queue whose elements come from a free list (linked list with a tail pointer).
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    explicit BSTCommonLLMessageQueue(BSTFreeList<T>* apFreeList) : pFreeList(apFreeList), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonLLMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};


// A singleton whose instance pointer is set by the instance's own construction.
template <class T, template <class> class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { InstancePointer() = static_cast<T*>(this); }

    static T*& InstancePointer();

    char cUnk00;
};

class InputEnableLayerDestroyedEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

class BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : pStreamBuffer(0), bUseStreamBuffer(false) {}
    virtual ~BSStorage();

    void* pStreamBuffer;
    bool bUseStreamBuffer;
};

namespace BSScript
{
struct StatsEvent;
struct LogEvent;
class IVMSaveLoadInterface;
class IVMDebugInterface;
class IClientVM
{
public:
    virtual ~IClientVM();
};

class IStackCallbackSaveInterface
{
public:
    virtual ~IStackCallbackSaveInterface();
};

class IProfilePolicy
{
public:
    virtual ~IProfilePolicy();
};

class ISavePatcherInterface
{
public:
    virtual ~ISavePatcherInterface();
};

struct IMemoryPagePolicy
{
    virtual ~IMemoryPagePolicy();
};

struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
};

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

    char cUnk08[0x48];
};

class IStore : public BSStorage
{
public:
    virtual ~IStore();
};

struct ILoader : public BSIntrusiveRefCounted
{
    virtual ~ILoader();
    virtual ILoader* Clone() const = 0;
    virtual void SetScriptStore(const BSTSmartPointer<IStore>& arStore) = 0;
};

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader(ILoader* apLoader) = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual void Unk44() = 0;
    virtual void Unk45() = 0;
    virtual void Unk46() = 0;
    virtual void Unk47() = 0;
    virtual void Unk48() = 0;
    virtual void Unk49() = 0;
    virtual void Unk50() = 0;
    virtual void Unk51() = 0;
    virtual void Unk52() = 0;
    virtual void Unk53() = 0;
    virtual void Unk54() = 0;
    virtual void Unk55() = 0;
    virtual void Unk56() = 0;
    virtual void Unk57() = 0;
    virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent>* apSink) = 0;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal
{
// An error message kept as its value until a listener asks for the text.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(T aValue) : kValue(aValue) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T kValue;
    BSFixedString kMessage;
};
}

class ErrorLogger : public BSTEventSource<LogEvent>
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };

    ErrorLogger(const char* apLogName);
    virtual ~ErrorLogger();

    void PostError(const ICachedErrorMessage& arMessage, Severity aeSeverity) { PostCachedError(arMessage, aeSeverity); }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);

public:
    BSFixedString sLogName;
    BSSpinLock DataLock;
    char cThreadErrors[0x30];
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy
{
public:
    SimpleAllocMemoryPagePolicy(unsigned int auiMinPageSize, unsigned int auiMaxPageSize, unsigned int auiMaxAllocatedMemory,
                                unsigned int auiMaxStackDepth);

    unsigned int uiMinPageSize;
    unsigned int uiMaxPageSize;
    unsigned int uiMaxAllocatedMemory;
    unsigned int uiMaxStackDepth;
    char cUnk18[0x18];
};

class CompiledScriptLoader : public ILoader
{
public:
    CompiledScriptLoader(ErrorLogger& arkErrorLogger, bool abLoadDebugInformation, bool abLoadDocStrings);
    virtual ILoader* Clone() const;
    virtual void SetScriptStore(const BSTSmartPointer<IStore>& arStore);

    char cUnk10[0x28];
};

bool CreateVirtualMachine(BSTSmartPointer<IVirtualMachine>& arpVM, IVMSaveLoadInterface*& arpSaveLoadInterface,
                          IVMDebugInterface*& arpDebugInterface, ErrorLogger& arkErrorLogger,
                          IMemoryPagePolicy& arkMemoryPagePolicy, IObjectHandlePolicy& arkHandlePolicy,
                          ObjectBindPolicy& arkObjectBindPolicy, IClientVM& arkClientVM,
                          IStackCallbackSaveInterface& arkStackCallbackSaveInterface, IProfilePolicy* apProfilePolicy,
                          ISavePatcherInterface& arkSavePatcherInterface);
}

class GameVM;

namespace GameScript
{
struct StatsEvent;
class DelayFunctor;

// The script log: Logs/Script, written through a BSLog.
class Logger : public BSScript::ErrorLogger
{
public:
    Logger() : BSScript::ErrorLogger("Papyrus"), sLogPath("Logs/Script"), pLog(0) {}
    virtual ~Logger();

    BSFixedString sLogPath;
    BSLog* pLog;
};

class HandlePolicy : public BSScript::IObjectHandlePolicy
{
public:
    virtual ~HandlePolicy();

    InitializedSpinLock kPersistLock;
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;
    BSTHashMap<unsigned __int64, bool> kTemporaryPersist;
    InitializedSpinLock kRemapLock;
    BSTHashMap<unsigned int, unsigned int> kSaveLoadRemap;
};

class ObjectBindPolicy : public BSScript::ObjectBindPolicy
{
public:
    ObjectBindPolicy();

    char cUnk50[0x88];
};

class FragmentSystem
{
public:
    FragmentSystem();

    char cUnk00[0x188];
};

class Profiler : public BSScript::IProfilePolicy
{
public:
    Profiler();

    char cUnk08[0xf8];
};

class SavePatcher : public BSScript::ISavePatcherInterface
{
public:
    virtual ~SavePatcher();
};

// Reads compiled scripts for the loader.
class Store : public BSScript::IStore
{
public:
    Store() : pFile(0), bUnk38(false), bUnk39(true) {}
    virtual ~Store();

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* pFile;
    BSTSmartPointer<BSStorage> spUnk28;
    BSFixedString sFileName;
    bool bUnk38;
    bool bUnk39;
};

class BasicEventHandler
{
public:
    BasicEventHandler(GameVM& arVM);
};

class CombatEventHandler
{
public:
    CombatEventHandler();
};

class CustomEventHandler
{
public:
    CustomEventHandler();
};

class DistanceEventHandler
{
public:
    DistanceEventHandler();
};

class FragmentEventHandler
{
public:
    FragmentEventHandler(GameVM* apVM);
};

class InventoryEventHandler
{
public:
    InventoryEventHandler(GameVM* apVM);
};

class LOSEventHandler
{
public:
    LOSEventHandler();
};

class MenuEventHandler
{
public:
    MenuEventHandler();
};

class SleepEventHandler
{
public:
    SleepEventHandler();
};

class TeleportEventHandler
{
public:
    TeleportEventHandler();
};

class TimerEventHandler
{
public:
    TimerEventHandler(GameVM* apVM);
};

class TrackedStatsEventHandler
{
public:
    TrackedStatsEventHandler();
};

class WaitEventHandler
{
public:
    WaitEventHandler();
};

void BindEverythingToScript(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM);
void PreloadScriptArchive(BSScript::IVirtualMachine& arVM);
}

class GameVM : public BSTSingletonSDM<GameVM>,
               public BSScript::IClientVM,
               public BSScript::IStackCallbackSaveInterface,
               public BSTEventSink<BSScript::StatsEvent>,
               public BSTEventSink<InputEnableLayerDestroyedEvent>,
               public BSTEventSink<PositionPlayerEvent>,
               public BSTEventSink<TESFormDeleteEvent>,
               public BSTEventSink<TESFormIDRemapEvent>,
               public BSTEventSink<TESInitScriptEvent>,
               public BSTEventSink<TESResolveNPCTemplatesEvent>,
               public BSTEventSink<TESUniqueIDChangeEvent>,
               public BSTEventSource<GameScript::StatsEvent>
{
public:
    typedef BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > FunctorQueue;
    typedef BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> FunctorPool;

    GameVM();
    virtual ~GameVM();

private:
    void RegisterForAllGameEvents();

public:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    BSScript::IVMDebugInterface* pDebugInterface;
    BSScript::SimpleAllocMemoryPagePolicy kMemoryPagePolicy;
    BSScript::CompiledScriptLoader kScriptLoader;
    GameScript::Logger kLogger;
    GameScript::HandlePolicy kHandlePolicy;
    GameScript::ObjectBindPolicy kObjectBindPolicy;
    BSTSmartPointer<BSScript::IStore> pScriptStore;
    GameScript::FragmentSystem kFragmentSystem;
    GameScript::Profiler kProfiler;
    GameScript::SavePatcher kSavePatcher;
    InitializedSpinLock kFreezeLock;
    bool bFrozen;
    InitializedSpinLock kVMTimeLock;
    unsigned int uiCurrentTime;
    unsigned int uiCurrentMenuModeTime;
    unsigned int uiCurrentGameTime;
    bool bUpdateHasBeenRun;
    bool bSaveLoad;
    FunctorPool kRenderSafeFunctorPool1;
    FunctorQueue kRenderSafeFunctorQueue1;
    FunctorPool kRenderSafeFunctorPool2;
    FunctorQueue kRenderSafeFunctorQueue2;
    FunctorPool kPostRenderFunctorPool1;
    FunctorQueue kPostRenderFunctorQueue1;
    FunctorPool kPostRenderFunctorPool2;
    FunctorQueue kPostRenderFunctorQueue2;
    InitializedSpinLock kRenderSafeQueueLock;
    FunctorQueue* pRenderSafeQueueToReadFrom;
    FunctorQueue* pRenderSafeQueueToWriteTo;
    InitializedSpinLock kPostRenderQueueLock;
    FunctorQueue* pPostRenderQueueToReadFrom;
    FunctorQueue* pPostRenderQueueToWriteTo;
    InitializedSpinLock kUserLogLock;
    BSTHashMap<BSFixedString, BSScript::ErrorLogger*> kUserLogs;
    InitializedSpinLock kStatsWarningLock;
    unsigned int uiInitialSuspendOverageTime;
    unsigned int uiInitialRunningOverageTime;
    unsigned int uiInitialStackMemoryOverageTime;
    unsigned int uiLastWarningTime;
    unsigned int uiOverflowFlags;
};

extern SettingT<INISettingCollection> fVMUpdateBudgetMS;
extern SettingT<INISettingCollection> fVMExtraTaskletBudgetMS;
extern SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS;
extern SettingT<INISettingCollection> iVMMinMemoryPageSize;
extern SettingT<INISettingCollection> iVMMaxMemoryPageSize;
extern SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes;
extern SettingT<INISettingCollection> iVMMaxStackDepth;
extern SettingT<INISettingCollection> bVMLoadDebugInfo;
extern SettingT<INISettingCollection> bVMEnableProfiling;

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // BSTSingletonSDM<GameVM>::pinstanceS
template <> inline GameVM*& BSTSingletonSDM<GameVM>::InstancePointer() { return BSTSingletonSDMBase_pinstanceS_GameVM; }

extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_uint64_uint;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_uint64_bool;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef;
extern BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_BSScript_ErrorLogger;
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, unsigned int>::Get() { return &BSTScatterTableKernel_deadbeef_uint64_uint; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, bool>::Get() { return &BSTScatterTableKernel_deadbeef_uint64_bool; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned int, unsigned int>::Get() { return &BSTScatterTableKernel_deadbeef; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, BSScript::ErrorLogger*>::Get() { return &BSTScatterTableKernel_deadbeef_BSScript_ErrorLogger; }

// The event handlers' singletons: each instance pointer (pinstanceS) and the static buffer it is built in (cBuffer).
extern GameScript::BasicEventHandler* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BasicEventHandler[];
extern GameScript::CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CombatEventHandler[];
extern GameScript::CustomEventHandler* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CustomEventHandler[];
extern GameScript::DistanceEventHandler* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_DistanceEventHandler[];
extern GameScript::FragmentEventHandler* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_FragmentEventHandler[];
extern GameScript::InventoryEventHandler* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_InventoryEventHandler[];
extern GameScript::LOSEventHandler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_GameScript_LOSEventHandler_QBuffer_cBuffer[];
extern GameScript::MenuEventHandler* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_MenuEventHandler[];
extern GameScript::SleepEventHandler* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_SleepEventHandler[];
extern GameScript::TeleportEventHandler* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_TeleportEventHandler[];
extern GameScript::TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_TimerEventHandler[];
extern GameScript::TrackedStatsEventHandler* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_TrackedStatsEventHandler[];
extern GameScript::WaitEventHandler* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_WaitEventHandler[];

// TESObjectREFR_Events::UnregisterForInitScript / UnregisterForFormIDRemap
void TESObjectREFR_Events_RegisterForInitScript(BSTEventSink<TESInitScriptEvent>* apSink);
void TESObjectREFR_Events_RegisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent>* apSink);

// src: PC_PDB_2019 0x141370d60
GameVM::GameVM()
    : kMemoryPagePolicy(iVMMinMemoryPageSize.uValue.u, iVMMaxMemoryPageSize.uValue.u, iVMMaxAllocatedMemoryBytes.uValue.u,
                        iVMMaxStackDepth.uValue.u),
      kScriptLoader(kLogger, bVMLoadDebugInfo.uValue.b, false),
      bFrozen(false),
      uiCurrentTime(0),
      uiCurrentMenuModeTime(0),
      uiCurrentGameTime(0),
      bUpdateHasBeenRun(false),
      bSaveLoad(false),
      kRenderSafeFunctorQueue1(&kRenderSafeFunctorPool1),
      kRenderSafeFunctorQueue2(&kRenderSafeFunctorPool2),
      kPostRenderFunctorQueue1(&kPostRenderFunctorPool1),
      kPostRenderFunctorQueue2(&kPostRenderFunctorPool2),
      pRenderSafeQueueToReadFrom(&kRenderSafeFunctorQueue1),
      pRenderSafeQueueToWriteTo(&kRenderSafeFunctorQueue2),
      pPostRenderQueueToReadFrom(&kPostRenderFunctorQueue1),
      pPostRenderQueueToWriteTo(&kPostRenderFunctorQueue2),
      uiInitialSuspendOverageTime(0),
      uiInitialRunningOverageTime(0),
      uiInitialStackMemoryOverageTime(0),
      uiLastWarningTime(0),
      uiOverflowFlags(0)
{
    BSScript::IProfilePolicy* pProfilePolicy = 0;
    if (bVMEnableProfiling.uValue.b)
        pProfilePolicy = &kProfiler;
    MemoryContextScope kContext(0x12);
    if (!BSScript::CreateVirtualMachine(pImpl, pSaveLoadInterface, pDebugInterface, kLogger, kMemoryPagePolicy, kHandlePolicy,
                                        kObjectBindPolicy, *this, *this, pProfilePolicy, kSavePatcher))
    {
        pImpl = 0;
        pSaveLoadInterface = 0;
        kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Unable to initialize script virtual machine"),
                          BSScript::ErrorLogger::kError);
        return;
    }

    pScriptStore = new GameScript::Store;
    kScriptLoader.SetScriptStore(pScriptStore);
    pImpl->SetLoader(&kScriptLoader);
    GameScript::BindEverythingToScript(pImpl);

    if (!BSTSingletonSDMBase_pinstanceS_BasicEventHandler)
        BSTSingletonSDMBase_pinstanceS_BasicEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BasicEventHandler) GameScript::BasicEventHandler(*this);
    if (!BSTSingletonSDMBase_pinstanceS_CombatEventHandler)
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_CombatEventHandler) GameScript::CombatEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_CustomEventHandler)
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_CustomEventHandler) GameScript::CustomEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_DistanceEventHandler)
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_DistanceEventHandler) GameScript::DistanceEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_FragmentEventHandler)
        BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_FragmentEventHandler) GameScript::FragmentEventHandler(this);
    if (!BSTSingletonSDMBase_pinstanceS_InventoryEventHandler)
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_InventoryEventHandler) GameScript::InventoryEventHandler(this);
    if (!BSTSingletonSDMBase_pinstanceS_LOSEventHandler)
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler = new (BSTSingletonSDMOpStaticBuffer_GameScript_LOSEventHandler_QBuffer_cBuffer) GameScript::LOSEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_MenuEventHandler)
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_MenuEventHandler) GameScript::MenuEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_SleepEventHandler)
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_SleepEventHandler) GameScript::SleepEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_TeleportEventHandler)
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_TeleportEventHandler) GameScript::TeleportEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_TimerEventHandler)
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_TimerEventHandler) GameScript::TimerEventHandler(this);
    if (!BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler)
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_TrackedStatsEventHandler) GameScript::TrackedStatsEventHandler;
    if (!BSTSingletonSDMBase_pinstanceS_WaitEventHandler)
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler = new (BSTSingletonSDMOpStaticBuffer_cBuffer_WaitEventHandler) GameScript::WaitEventHandler;

    RegisterForAllGameEvents();
    pImpl->RegisterForStatsEvent(this);
    TESObjectREFR_Events_RegisterForInitScript(this);
    TESObjectREFR_Events_RegisterForFormIDRemap(this);

    if (fVMUpdateBudgetMS.uValue.f > 10.0f)
        fVMUpdateBudgetMS.uValue.f = 10.0f;
    else if (!(fVMUpdateBudgetMS.uValue.f >= 0.1f))
        fVMUpdateBudgetMS.uValue.f = 0.1f;
    if (fVMExtraTaskletBudgetMS.uValue.f > 10.0f)
        fVMExtraTaskletBudgetMS.uValue.f = 10.0f;
    else if (!(fVMExtraTaskletBudgetMS.uValue.f >= 0.1f))
        fVMExtraTaskletBudgetMS.uValue.f = 0.1f;
    if (fVMPostLoadUpdateTimeMS.uValue.f > 10000.0f)
        fVMPostLoadUpdateTimeMS.uValue.f = 10000.0f;
    else if (!(fVMPostLoadUpdateTimeMS.uValue.f >= 0.1f))
        fVMPostLoadUpdateTimeMS.uValue.f = 0.1f;

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> messageBuffer;
    messageBuffer.SPrintF("Update budget: %fms (Extra tasklet budget: %fms, Load screen budget: %fms)",
                          fVMUpdateBudgetMS.uValue.f, fVMExtraTaskletBudgetMS.uValue.f, fVMPostLoadUpdateTimeMS.uValue.f);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(messageBuffer.QString()), BSScript::ErrorLogger::kInfo);
    messageBuffer.SPrintF("Memory page: %u (min) %u (max) %u (max total)", kMemoryPagePolicy.uiMinPageSize,
                          kMemoryPagePolicy.uiMaxPageSize, kMemoryPagePolicy.uiMaxAllocatedMemory);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(messageBuffer.QString()), BSScript::ErrorLogger::kInfo);
    messageBuffer.SPrintF("Maximum stack depth: %u", kMemoryPagePolicy.uiMaxStackDepth);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(messageBuffer.QString()), BSScript::ErrorLogger::kInfo);
    kLogger.PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(
                          "This is a script log only and does not contain information on any other part of the game, including crashes."),
                      BSScript::ErrorLogger::kInfo);

    GameScript::PreloadScriptArchive(*pImpl);
}
}   // namespace ns_GameVM_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141371e70  game/script/BGSGameVM.cpp:1007
namespace ns_GameVM_SaveStackCallback {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};


namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        void Write(const unsigned char& value)
        {
            *current++ = value;
        }

    private:
        size_t capacity;
        void* buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);

    template <class T> bool WriteValue(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            const BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                upStreamBuffer->Write(value);
            }
            return result == BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &value) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript
{
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual bool CanSave() const;
        bool BaseCallbackAdapter_Save(BSStorage& aStorage) const;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T text) : message(text) {}
            virtual const BSFixedString& GetMessage() const;

        private:
            T message;
            BSFixedString cachedMessage;
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity { kInfo, kWarning, kError };
    };

    class IVirtualMachine
    {
    public:
        void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const
        {
            vtable->PostCachedErrorToLogger(this, message, severity);
        }

    private:
        struct VTable
        {
            const void* precedingMethods[0x1e8 / sizeof(void*)];
            void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, ErrorLogger::Severity);
        };

        const VTable* vtable;
    };
}

class GameVM
{
public:
    virtual ~GameVM();
    virtual bool SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const;

private:
    char precedingSaveInterfaceData[0xa0];
    BSScript::IVirtualMachine* virtualMachine;
};

// src: PC_PDB_2019 0x141371e70
bool GameVM::SaveStackCallback(BSStorage& arBuffer, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& akCallback) const
{
    const bool hasCallback = akCallback;
    if (hasCallback && akCallback->CanSave()) {
        return akCallback->BaseCallbackAdapter_Save(arBuffer);
    }
    if (hasCallback) {
        const BSScript::IVirtualMachine* vm = virtualMachine;
        const BSScript::Internal::CachedErrorMessageImpl<const char*> message(
            "Attempting to save callback that cannot be saved");
        vm->PostCachedErrorToLogger(message, BSScript::ErrorLogger::kError);
    }
    return arBuffer.WriteValue(static_cast<unsigned char>(0));
}
}   // namespace ns_GameVM_SaveStackCallback

// @f4 0x141371fd0  game/script/BGSGameVM.cpp:1049
namespace ns_GameVM_UpdateTime {

struct GameState {
    uint8_t unk000[0x1d0];
    bool menuMode;      // +0x1d0
};

extern float appTimer_fDelta;
extern GameState* appMain;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

class GameVM {
public:
    void UpdateTime();

    uint8_t unk000[0x5f8];
    BSSpinLock pauseLock;      // +0x5f8
    bool paused;               // +0x600
    uint8_t unk601[3];
    BSSpinLock timeLock;       // +0x604
    uint32_t gameTime;         // +0x60c
    uint32_t realTime;         // +0x610
    uint32_t calendarTime;     // +0x614
};

// src: PC_PDB_2019 0x141371fd0
// Adds the frame time (in milliseconds) to the script clocks unless paused, and stores the calendar time.
void GameVM::UpdateTime()
{
    bool isPaused;
    {
        BSAutoLock<BSSpinLock> guard(pauseLock);
        isPaused = paused;
    }
    BSAutoLock<BSSpinLock> guard(timeLock);
    if (!isPaused) {
        const float seconds = appTimer_fDelta > 0.0f ? appTimer_fDelta : 0.0f;
        const uint32_t milliseconds = static_cast<uint32_t>(seconds * 1000.0f);
        realTime += milliseconds;
        if (!appMain->menuMode) {
            gameTime += milliseconds;
        }
    }
    calendarTime = static_cast<uint32_t>(BSTSingletonSDMBase_pinstanceS_Calendar->GetDaysPassedExact() * 1000.0f);
}
}   // namespace ns_GameVM_UpdateTime

// @f4 0x1413726e0  game/script/BGSGameVM.cpp:1225
namespace ns_GameVM_OpenUserLog {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const char *);
  const char *QString() const;
};
namespace BSScript {
class ErrorLogger {
public:
  ErrorLogger(const char *);
  virtual ~ErrorLogger();
  char loggerState[152];
};
} // namespace BSScript
namespace GameScript {
class Logger : public BSScript::ErrorLogger {
public:
  BSFixedString sLogFolder;
  BSLog *pLog;
  virtual ~Logger();
  Logger(const char *name)
      : ErrorLogger(name), sLogFolder("Logs/Script/User"), pLog(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
};
} // namespace GameScript
extern bool ValidateUserLogName(const BSFixedString &);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(void *, void *, unsigned, const BSFixedString &,
                          BSScript::ErrorLogger *const &, void *);
extern void BSTScatterTableBase_Rehash_BSScript_ErrorLogger(void *);
struct LoggerMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *value;
    Entry *next;
  };
  unsigned tableFlags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(key.entry), 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.entry == key.entry) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }

  __forceinline bool get(const BSFixedString &key,
                         BSScript::ErrorLogger *&out) const {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
  __forceinline void set(const BSFixedString &name,
                         BSScript::ErrorLogger *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(name.entry), 0);
    unsigned hashValue = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(this, entries, hashValue, name, value, &previous))
      BSTScatterTableBase_Rehash_BSScript_ErrorLogger(this);
  }
};
class GameVM {
public:
  char stateAndQueues[0x8750];
  BSSpinLock kUserLogLock;
  void *logMapPolicy;
  LoggerMap kUserLogs;
  bool OpenUserLog(const BSFixedString &asLogName);
};
// src: PC_PDB_2019 0x1413726e0
bool GameVM::OpenUserLog(const BSFixedString &asLogName) {
  bool valid = ValidateUserLogName(asLogName);
  BSAutoLock<BSSpinLock> lock(kUserLogLock);
  BSScript::ErrorLogger *logger = 0;
  bool result = (valid && (!kUserLogs.get(asLogName, logger) || !logger));
  if (result) {
    MemoryContext context(18);
    BSScript::ErrorLogger *pnewLogger =
        new GameScript::Logger(asLogName.QString());
    kUserLogs.set(asLogName, pnewLogger);
  }
  return result;
}
}   // namespace ns_GameVM_OpenUserLog

// @f4 0x141372940  game/script/BGSGameVM.cpp:1257
namespace ns_GameVM_CloseUserLog {
// GameVM::CloseUserLog (0x141372940): closes a script user log and forgets it.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        virtual ~ErrorLogger();
    };
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& asLogName);

    char cPad0000[0x8750];
    BSSpinLock kUserLogLock;                                        // 8750
    BSTHashMap<BSFixedString, BSScript::ErrorLogger*> kUserLogs;    // 8758 (table at 8760)
};

// src: PC_PDB_2019 0x141372940
void GameVM::CloseUserLog(const BSFixedString& asLogName)
{
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    const BSFixedString* const& rpName = &asLogName;
    BSScript::ErrorLogger* pLog;
    if (kUserLogs.GetValue(*rpName, pLog))
    {
        MemoryContextScope kContext(0x12);
        delete pLog;
        kUserLogs.Remove(*rpName);
    }
}
}   // namespace ns_GameVM_CloseUserLog

// @f4 0x141372be0  game/script/BGSGameVM.cpp:1289
namespace ns_GameVM_UnregisterForAllEvents_uint64 {
// src: PC_PDB_2019, script object reference-counting methods.
namespace BSScript {
class Object {
public:
    ~Object() throw(); // Q14: Script object lifetime operations are nonthrowing.
    void IncRef() throw(); // Q14: Intrusive reference increment.
    unsigned int DecRef() throw(); // Q14: Intrusive reference decrement.

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

    void Attach(const BSTSmartPointer& other)
    {
        pointer = other.pointer;
        if (pointer)
            pointer->IncRef();
    }

    void Release()
    {
        T* object = pointer;
        if (object && object->DecRef() == 0)
            delete object;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019, scrap allocator used by the arena.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase() throw(); // Q14: The constructor acquires the thread scrap allocator.
    ~BSTObjectArenaScrapAllocBase() throw(); // Q14: Scrap allocator teardown.

protected:
    ScrapHeap* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
    void Deallocate(void* memory) const throw(); // Q14: Scrap page release.
};

// src: PC_PDB_2019, arena of fixed-capacity linked pages.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    union Storage {
        typename std::aligned_storage<sizeof(T), __alignof(T)>::type raw;
        T* Item() { return reinterpret_cast<T*>(&raw); }
    };

    struct Page {
        Storage slots[PageSize];
        Page* next;
    };

public:
    class Iterator {
    public:
        Iterator(Storage* item, Page* page)
        {
            currentPage = page;
            current = item;
        }
        explicit Iterator(Storage* end) : current(end), currentPage(nullptr) {}
        Iterator(const Iterator& other) : current(other.current), currentPage(other.currentPage) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }
        const T& operator*() const { return *current->Item(); }

        void operator++()
        {
            ++current;
            if (current >= currentPage->slots + PageSize) {
                currentPage = currentPage->next;
                if (currentPage)
                    current = currentPage->slots;
            }
        }

    private:
        Storage* current;
        Page* currentPage;
    };

    void AcquireAllocator()
    {
        new (&allocatorStorage) Allocator;
    }

    void Initialize()
    {
        freePages = nullptr;
        nextSlot = nullptr;
        firstPage = nullptr;
        lastPage = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
        size = 0;
    }

    __forceinline void Release()
    {
        while (size)
            ClearFront();
        while (firstPage)
            RemoveHeadPage();
        Reset();
        while (freePages) {
            Page* next = freePages->next;
            GetAllocator().Deallocate(freePages);
            freePages = next;
        }
        GetAllocator().BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase();
    }

    const Iterator begin() const
    {
        return firstSlot == nextSlot
            ? end()
            : Iterator(firstPage ? firstSlot : nullptr, firstPage);
    }

    const Iterator end() const
    {
        Storage* endSlot = nextSlot;
        if (lastPage && endSlot >= lastPage->slots + PageSize && lastPage->next)
            endSlot = lastPage->next->slots;
        return Iterator(endSlot);
    }

private:
    Allocator& GetAllocator() { return *reinterpret_cast<Allocator*>(&allocatorStorage); }

    void ClearFront()
    {
        firstSlot->Item()->Release();
        ++firstSlot;
        if (firstSlot >= firstPage->slots + PageSize)
            RemoveHeadPage();
        --size;
    }

    void RemoveHeadPage()
    {
        Page* page = firstPage;
        Page* next = page->next;
        if (page == lastPage) {
            nextSlot = nullptr;
            firstSlot = nullptr;
            tailLink = &firstPage;
            lastPage = nullptr;
        } else {
            firstSlot = next->slots;
        }
        GetAllocator().Deallocate(page);
        firstPage = next;
    }

    void Reset()
    {
        lastPage = nullptr;
        nextSlot = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
    }

    typename std::aligned_storage<sizeof(Allocator), __alignof(Allocator)>::type allocatorStorage;
    Page* firstPage;
    Page** tailLink;
    Page* lastPage;
    Page* freePages;
    Storage* nextSlot;
    Storage* firstSlot;
    unsigned int size;
};

namespace BSContainer {
enum ForEachResult { kContinue, kStop };
}

typedef BSTObjectArena<BSTSmartPointer<BSScript::Object>, BSTObjectArenaScrapAlloc, 32>
    UnregisterObjectArena;

template <class Signature> class BSTThreadScrapFunction;

// src: PC_PDB_2019, in-place storage for the bound-object visitor.
template <>
class __declspec(align(16)) BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> {
public:
    struct Callable;
    struct Operations {
        Callable* (*copy)(const Callable*, void*);
        Callable* (*move)(Callable*, void*);
        BSContainer::ForEachResult (*invoke)(Callable*, BSScript::Object*&);
        const std::type_info& (*targetType)(const Callable*);
        void (*destroy)(Callable*, bool);
    };

    struct Callable {
        const Operations* operations;
        UnregisterObjectArena* objects;
        struct VisitorScrapAllocator {} allocator;
    };

    explicit BSTThreadScrapFunction(UnregisterObjectArena& objects);

    void Reset() throw()
    {
        if (target)
            target->operations->destroy(target, target != &storage);
    }

private:
    Callable storage;
    Callable* target;
};

typedef BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> BoundObjectVisitor;
extern const BoundObjectVisitor::Operations std_Func_impl_vftable_lambda_f3f42e8e;

inline BoundObjectVisitor::BSTThreadScrapFunction(UnregisterObjectArena& objects)
{
    storage.operations = &std_Func_impl_vftable_lambda_f3f42e8e;
    storage.objects = &objects;
    target = &storage;
}

namespace BSScript {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback() = 0;
    virtual void TraceStack() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void TasksToJobs() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void GetScriptObjectTypeByID() = 0;
    virtual void GetScriptObjectTypeByName() = 0;
    virtual void GetScriptObjectTypeNoLoadByID() = 0;
    virtual void GetScriptObjectTypeNoLoadByName() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void CreateObject() = 0;
    virtual void CreateObjectWithProperties() = 0;
    virtual void InitObjectProperties() = 0;
    virtual void CreateStruct() = 0;
    virtual void CreateArray() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void SetCallableFromTasklets() = 0;
    virtual void SetPropertyCallableFromTasklets() = 0;
    virtual void FindBoundObject() = 0;
    virtual void GetBoundHandle() = 0;
    virtual void ForEachBoundObject(
        uint64_t handle, const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& callback) throw() = 0; // Q14: Bound object enumeration.
};

class IClientVM { public: virtual ~IClientVM(); };
class IStackCallbackSaveInterface { public: virtual ~IStackCallbackSaveInterface(); };
struct StatsEvent;
}

namespace GameScript { struct StatsEvent; }
struct InputEnableLayerDestroyedEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;




// src: PC_PDB_2019 0x141372be0, GameVM bases and VM implementation member.
class GameVM :
    public BSScript::IClientVM,
    public BSScript::IStackCallbackSaveInterface,
    public BSTEventSink<BSScript::StatsEvent>,
    public BSTEventSink<InputEnableLayerDestroyedEvent>,
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESFormDeleteEvent>,
    public BSTEventSink<TESFormIDRemapEvent>,
    public BSTEventSink<TESInitScriptEvent>,
    public BSTEventSink<TESResolveNPCTemplatesEvent>,
    public BSTEventSink<TESUniqueIDChangeEvent>,
    public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<GameScript::StatsEvent> {
public:
    void UnregisterForAllEvents(uint64_t ahObject);
    void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object>& object) throw(); // Q14: Event registration teardown.

private:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141372be0
void GameVM::UnregisterForAllEvents(uint64_t ahObject)
{
    UnregisterObjectArena unregisterobjects;
    unregisterobjects.AcquireAllocator();
    BSScript::IVirtualMachine* vm = pImpl.operator->();
    unregisterobjects.Initialize();
    {
        BoundObjectVisitor visitor(unregisterobjects);
        vm->ForEachBoundObject(ahObject, visitor);
        visitor.Reset();
    }

    for (const auto& attachedObject : unregisterobjects) {
        BSTSmartPointer<BSScript::Object> spobj;
        spobj.Attach(attachedObject);
        UnregisterForAllEvents(spobj);
        spobj.Release();
    }

    unregisterobjects.Release();
}
}   // namespace ns_GameVM_UnregisterForAllEvents_uint64

// @f4 0x1413730b0  game/script/BGSGameVM.cpp:1333
namespace ns_GameVM_QueueRenderSafeCall {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class FunctorQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr& a_object);
};

class GameVM {
public:
    bool QueueRenderSafeCall(const ObjectPtr& apFunctor);


    uint8_t unk0000[0x8720];
    BSSpinLock lock;              // +0x8720
    uint64_t pRenderSafeQueueToReadFrom;
    FunctorQueue* policy;     // +0x8730
};

// src: PC_PDB_2019 0x1413730b0
// Queues the functor on the render-safe queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueueRenderSafeCall(const ObjectPtr& apFunctor)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && policy->Push(apFunctor);
}
}   // namespace ns_GameVM_QueueRenderSafeCall

// @f4 0x141373170  game/script/BGSGameVM.cpp:1345
namespace ns_GameVM_QueuePostRenderCall {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class FunctorQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr& a_object);
};

class GameVM {
public:
    bool QueuePostRenderCall(const ObjectPtr& apFunctor);


    uint8_t unk0000[0x8738];
    BSSpinLock lock;              // +0x8738
    uint64_t pPostRenderQueueToReadFrom;
    FunctorQueue* queue;     // +0x8748
};

// src: PC_PDB_2019 0x141373170
// Queues the functor on the post-render queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueuePostRenderCall(const ObjectPtr& apFunctor)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && queue->Push(apFunctor);
}
}   // namespace ns_GameVM_QueuePostRenderCall

// @f4 0x1413737f0  game/script/BGSGameVM.cpp:1547
namespace ns_GameVM_ProcessEvent_TESUniqueIDChangeEvent {
extern __declspec(thread) int etMemContextS;  // thread-local VM processing marker

unsigned __int64 GameScript_HandlePolicy_GetHandleForFormID(unsigned int auiFormID);
unsigned __int64 GameScript_HandlePolicy_GetHandleForInventoryID(unsigned __int16 ausUniqueID, unsigned int auiContainerFormID);
void GameScript_ObjectBindPolicy_InitInventoryItemScripts(void* apBindPolicy, unsigned __int64 auiHandle, unsigned __int64 auiObjectHandle);
void GameVM_ForceReleaseObject(void* apVM, unsigned __int64 auiHandle);
void GameVM_HandleChanged(void* apVM, unsigned __int64 auiOldHandle, unsigned __int64 auiNewHandle);

enum NotifyControl {
    kNotifyContinue = 0,
    kNotifyStop = 1
};

struct TESUniqueIDChangeEvent {
    unsigned int uiOldBaseID;         // 0x00
    unsigned int uiNewBaseID;         // 0x04
    unsigned int uiObjectID;          // 0x08
    unsigned __int16 usOldUniqueID;   // 0x0C
    unsigned __int16 usNewUniqueID;   // 0x0E
};

template <class Event> struct EventSource;

template <class Event> struct EventSink {
    virtual NotifyControl ProcessEvent(const Event& arEvent, EventSource<Event>* apSource);
};

struct ScriptStatsEvent {};
struct InputLayerEvent {};
struct FormDeleteEvent {};
struct FormRemapEvent {};
struct InitScriptEvent {};
struct ResolveNpcEvent {};

// The script object handle policy; slot 6 is the empty-handle value.
struct HandlePolicyBase {
    virtual void PolicySlot0();
    virtual void PolicySlot1();
    virtual void PolicySlot2();
    virtual void PolicySlot3();
    virtual void PolicySlot4();
    virtual void PolicySlot5();
    virtual unsigned __int64 EmptyHandle() const;
};

struct HandlePolicy : HandlePolicyBase {
    unsigned char ucUnused[160];  // persist and remap maps
};

struct ObjectBindPolicy {
    unsigned char ucUnused[216];
};

struct ClientVmBase {
    virtual void ClientSlot0();
    virtual void ClientSlot1();
    virtual void ClientSlot2();
};

struct SaveInterfaceBase {
    virtual void SaveSlot0();
    virtual void SaveSlot1();
    virtual void SaveSlot2();
};

template <class Event> struct EventSourceOf {
    unsigned char ucUnused[88];
};

// The singleton's static storage, an empty-base stand-in of 8 bytes.
struct SingletonStorage {
    unsigned char ucStorage[8];
};

// Saves a thread-local marker for the lifetime of the scope.
struct TlsMarkerScope {
    int iSaved;
    TlsMarkerScope(int iValue) : iSaved(etMemContextS) { etMemContextS = iValue; }
    ~TlsMarkerScope() { etMemContextS = iSaved; }
};

struct GameVM :
    ClientVmBase,                                  // 0x00
    SaveInterfaceBase,                // 0x08
    EventSink<ScriptStatsEvent>,                   // 0x10
    EventSink<InputLayerEvent>,       // 0x18
    EventSink<PositionPlayerEvent>,                  // 0x20
    EventSink<FormDeleteEvent>,                   // 0x28
    EventSink<FormRemapEvent>,                  // 0x30
    EventSink<InitScriptEvent>,                   // 0x38
    EventSink<ResolveNpcEvent>,          // 0x40
    EventSink<TESUniqueIDChangeEvent>,               // 0x48
    SingletonStorage,                             // 0x50
    EventSourceOf<ScriptStatsEvent>                // 0x58
{
    unsigned char ucInterface[24];            // 0xB0
    unsigned char ucMemoryPagePolicy[48];     // 0xC8
    unsigned char ucScriptLoader[56];         // 0xF8
    unsigned char ucLogger[176];              // 0x130
    HandlePolicy kHandlePolicy;     // 0x1E0
    ObjectBindPolicy kObjectBindPolicy;  // 0x288

    NotifyControl ProcessEvent(const TESUniqueIDChangeEvent& arEvt, EventSource<TESUniqueIDChangeEvent>* apSource);
};

// Handles a change of a reference's unique ID: releases the stale handle and rebinds or rewires the scripts.
// GameVMStub::ProcessEvent  // src: PC_PDB_2019 0x1413737f0
NotifyControl GameVM::ProcessEvent(const TESUniqueIDChangeEvent& arEvt, EventSource<TESUniqueIDChangeEvent>* apSource)
{
    TlsMarkerScope scope(18);

    unsigned __int64 uiOldHandle = kHandlePolicy.EmptyHandle();
    unsigned __int64 uiNewHandle = kHandlePolicy.EmptyHandle();

    bool bOldIsNull = false;
    bool bNewIsNull = false;

    if (arEvt.usOldUniqueID == 0)
    {
        bOldIsNull = (arEvt.uiOldBaseID == 0);
        uiOldHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiOldBaseID);
    }
    else
    {
        uiOldHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usOldUniqueID, arEvt.uiOldBaseID);
    }

    if (arEvt.usNewUniqueID == 0)
    {
        bNewIsNull = (arEvt.uiNewBaseID == 0);
        uiNewHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiNewBaseID);
    }
    else
    {
        uiNewHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usNewUniqueID, arEvt.uiNewBaseID);
    }

    unsigned __int64 uiReleaseHandle = bNewIsNull ? uiOldHandle : uiNewHandle;
    if (uiReleaseHandle != kHandlePolicy.EmptyHandle())
    {
        GameVM_ForceReleaseObject(this, uiReleaseHandle);
    }

    if (bOldIsNull)
    {
        unsigned __int64 uiObjectHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiObjectID);
        GameScript_ObjectBindPolicy_InitInventoryItemScripts(&kObjectBindPolicy, uiNewHandle, uiObjectHandle);
    }
    else if (!bNewIsNull)
    {
        GameVM_HandleChanged(this, uiOldHandle, uiNewHandle);
    }

    return kNotifyContinue;
}
}   // namespace ns_GameVM_ProcessEvent_TESUniqueIDChangeEvent

// @f4 0x141373ab0  game/script/BGSGameVM.cpp:1665
namespace ns_GameVM_SaveGame {
class BSStorage;
class GameVM;
namespace BSStorageDefs {
enum ErrorCode {};
}
void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
class BSStorage {
    friend void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64);
};
class GameVM {
    friend void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
public:
    bool IsCompletelyFrozen() const;
private:
    bool SaveGameImpl(BSStorage &, bool);
};

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern int64_t pSaveLoadManager;
extern __declspec(thread) uint32_t etMemContextS;

void BSScript_ErrorLogger_PostError_char_56_BGSGameVM(uint8_t *, char *, uint32_t);
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(uint8_t *, uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void GameVM_SaveGame(uint8_t *self,uint8_t *arStorage)
{
    int64_t *v2;
    int64_t v3;
    bool v4;
    bool v5;
    uint32_t EVar6;
    uint16_t home_18;
    struct { uint8_t **f0; char *f1; } m_s38;
    uint8_t s28[16];

    MemoryContextScope ctx0(0x12);
    v4 = ((GameVM *)(self))->IsCompletelyFrozen();
    if (v4) {
        if (*(int64_t *)&((fields::GameVM *)self)->pSaveLoadInterface != 0) {
            v4 = *(bool *)(pSaveLoadManager + 0x3c);
            v5 = ((GameVM *)(self))->SaveGameImpl(*(BSStorage *)(arStorage), v4);
            if (!v5) {
                BSScript_ErrorLogger_PostError_char_56_BGSGameVM ((uint8_t *)(self + 0x130), "Errors occurred while saving the Papyrus save game data",2);
            }
            if (v4 == false) {
                (*(void (**)(int64_t *))(**(int64_t * *)&((fields::GameVM *)self)->pSaveLoadInterface + 0x28))(*(int64_t * *)&((fields::GameVM *)self)->pSaveLoadInterface);
                return;
            }
        }
    }
    else {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s38.f0);
        m_s38.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable);
        m_s38.f1 = "Someone tried to save without freezing the Papyrus VM first. Script save will be flagged as invalid!" ;
        BSFixedString_ctor(s28);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger((uint8_t *)(self + 0x130),(uint8_t *)&m_s38.f0,2);
        BSFixedString_dtor(s28);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s38.f0);
        v2 = *(int64_t * *)&((fields::GameVM *)self)->pSaveLoadInterface;
        if (v2 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x18))(v2,arStorage);
            home_18 = 0xffff;
            if (!((arStorage[0x18] == (uint8_t)0x0) || (*(int64_t *)(arStorage + 0x10) == 0))) {
                EVar6 = ((uint32_t)(((BSStorage *)(arStorage))->PrepareStreamBuffer(2)));
                if (EVar6 == 0) {
                    v3 = *(int64_t *)(arStorage + 0x10);
                    **(uint16_t **)(v3 + 0x10) = home_18;
                    v2 = (int64_t *)(v3 + 0x10);
                    *v2 = *v2 + 2;
                    return;
                }
            }
            else {
                (*(void (**)(uint8_t *, uint64_t, uint16_t *))(*(int64_t *)arStorage + 0x28))(arStorage,2,&home_18);
            }
        }
    }
    return;
}
}   // namespace ns_GameVM_SaveGame

// @f4 0x141373c50  game/script/BGSGameVM.cpp:1784
namespace ns_GameVM_LoadGame {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};


// The engine's main heap.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : errorMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    void PostError(const char* apMessage, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<const char*>(apMessage), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};
}

class GameVM;

// Binds the scripts of every reference in a cell (the lambda of GameVM::LoadGame).
struct InitScriptsFunctor {
    GameVM* pVM;
};

class TESObjectCELL {
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult ForEachReference(InitScriptsFunctor& arFunctor);

    char aUnknown00[0x44];
    uint8_t cCellState;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    char aUnknown00[0x10];
    uint32_t uiDimension;
};

class TES {
public:
    TESObjectCELL* GetSkyCell() const;

    char aUnknown00[0x18];
    GridCellArray* pGridCells;
    char aUnknown20[0x38];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;

// The game's message box callback: a vtable and a reference count. The vtable pointer is a plain member here because
// the one class built in this function, ExitToMainMenuCallback, is local to the game's GameVM.cpp and its vtable can
// only be referenced by address.
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    const void* pVTable;
    uint32_t uiRefCount;
};

// The vtable of the game's ExitToMainMenuCallback (a class local to GameVM.cpp).
extern const void* const ExitToMainMenuCallback_vftable[];

// Returns to the main menu when the message box is closed.
class ExitToMainMenuCallback : public IMessageBoxCallback {
public:
    ExitToMainMenuCallback() { pVTable = ExitToMainMenuCallback_vftable; }
};

enum WARNING_TYPES {
    WARNING_SAVE_LOAD = 6
};

class MessageMenuManager {
public:
    void CreateOKMessage(const char* apTitle, const char* apMessage, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                         bool abShowAgain);
};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern const char str_empty[];
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;

class GameVM {
public:
    void LoadGame(const BSStorage& aStorage);
    void UpdateGameTime();

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& abFatalLoad);

public:
    char aUnknown00[0xb8];
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    char aUnknownC0[0x70];
    BSScript::ErrorLogger kLogger;
};

// Loads the script state of a save game.
// src: PC_PDB_2019 0x141373c50
void GameVM::LoadGame(const BSStorage& aStorage) {
    if (pSaveLoadInterface) {
        UpdateGameTime();
        TES* pTES = tes_2;
        {
            InitScriptsFunctor kInitScripts = {this};
            if (pTES->pInteriorCell) {
                pTES->pInteriorCell->ForEachReference(kInitScripts);
            } else {
                GridCellArray* pGrid = pTES->pGridCells;
                BSContainer::ForEachResult eResult = BSContainer::kContinue;
                for (uint32_t uiX = 0; uiX < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiX) {
                    for (uint32_t uiY = 0; uiY < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiY) {
                        TESObjectCELL* pCell = pGrid->Get(uiX, uiY)->pCell;
                        if (pCell && pCell->IsAttached()) {
                            eResult = pCell->ForEachReference(kInitScripts);
                        }
                    }
                }
                if (eResult == BSContainer::kContinue) {
                    TESObjectCELL* pSkyCell = pTES->GetSkyCell();
                    if (pSkyCell && pSkyCell->IsAttached()) {
                        pSkyCell->ForEachReference(kInitScripts);
                    }
                }
            }
        }
        {
            bool bfatalLoad = false;
            if (!LoadGameImpl(aStorage, bfatalLoad)) {
                kLogger.PostError("Errors occurred while loading the Papyrus save game data", BSScript::ErrorLogger::kFatal);
            }
            if (bfatalLoad) {
                BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage(str_empty, sSaveGameCorruptMenuMessage.uValue.str, new ExitToMainMenuCallback,
                                               WARNING_SAVE_LOAD, false);
            }
        }
        pSaveLoadInterface->CleanupLoad();
    }
}
}   // namespace ns_GameVM_LoadGame

// @f4 0x141373e80  game/script/BGSGameVM.cpp:1830
namespace ns_GameVM_Revert {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_BSFixedString_ctor {
    CachedString_BSFixedString_ctor();
    BSFixedString str;
};

class ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ErrorMessageCore_BSScript_ICachedErrorMessage_ctor();
    virtual void Unk00();
};

class ErrorMessage_BSScript_ICachedErrorMessage_dtor : public ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ~ErrorMessage_BSScript_ICachedErrorMessage_dtor();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_BSScript_ICachedErrorMessage_dtor {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;
    CachedString_BSFixedString_ctor cached;
};
}
}

typedef BSScript::Internal::CachedErrorMessageImpl<const char*> ErrorText;

class ErrorLog;
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLog* log, ErrorText& error, int severity);
void GameScript_ObjectBindPolicy_ResetAllScripts(void* p);

class GameVM {
public:
    void GameVM_DropAllRunningData();
    void GameVM_Revert();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* mLock;
    void* pSinksA_pBuffer;
    void* unk68;
    void* unk70;
    void* pPendingRegistersA_pBuffer;
    void* unk80;
    void* unk88;
    void* pPendingUnregistersA_pBuffer;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* pImpl;
    void* pSaveLoadInterface;
    void* pDebugInterface;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* kScriptLoader_rErrorHandler;
    void* kScriptLoader_pScriptStore;
    void* kScriptLoader_StringTable_spScrapPages;
    void* kScriptLoader_StringTable_spEntries;
    void* unk120;
    void* unk128;
    void* errorLog;
    void* kLogger_mLock;
    void* kLogger_pSinksA_pBuffer;
    void* unk148;
    void* unk150;
    void* kLogger_pPendingRegistersA_pBuffer;
    void* unk160;
    void* unk168;
    void* kLogger_pPendingUnregistersA_pBuffer;
    void* unk178;
    void* unk180;
    void* unk188;
    void* kLogger_sLogName;
    void* kLogger_DataLock;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* kLogger_ThreadErrors_pTerminator;
    void* unk1C0;
    void* kLogger_ThreadErrors_pTable;
    void* kLogger_sLogFolder;
    BSLog* kLogger_pLog;
    void* unk1E0;
    void* kHandlePolicy_kPersistLock;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* kHandlePolicy_kPersistRefCount_pTerminator;
    void* unk210;
    void* kHandlePolicy_kPersistRefCount_pTable;
    void* unk220;
    void* unk228;
    void* unk230;
    void* kHandlePolicy_kQueuedPromotes_pTerminator;
    void* unk240;
    void* kHandlePolicy_kQueuedPromotes_pTable;
    void* kHandlePolicy_RemapLock;
    void* unk258;
    void* unk260;
    void* unk268;
    void* kHandlePolicy_ChangedFormIDs_pTerminator;
    void* unk278;
    void* kHandlePolicy_ChangedFormIDs_pTable;
    void* subsystem;
};

void GameVM::GameVM_Revert()
{
    {
        ErrorText error("Reverting game...");
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger((ErrorLog*)&errorLog, error, 0);
    }
    GameVM_DropAllRunningData();
    GameScript_ObjectBindPolicy_ResetAllScripts(&subsystem);
}
}   // namespace ns_GameVM_Revert

// @f4 0x141373f00  game/script/BGSGameVM.cpp:1848
namespace ns_GameVM_DumpRunningStacksToLog {
// src: reasoned timer factors and timeout diagnostic referenced by the stack dump.
extern const float BSPrecisionTimer_fFrequencyMS;
extern const float real_46ea6000;
extern const char str_error_VM_timed_out_while_waiting_to_free[];

// src: PC_PDB_2019 0x141b158f0
class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {

// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& result) const;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};

} // namespace Internal

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    virtual ~ErrorLogger();

    enum Severity { kInfo, kWarning, kError, kFatal };

    template <class Message>
    void PostError(Message message, Severity severity) {
        Internal::CachedErrorMessageImpl<Message> cachedError(message);
        PostCachedError(cachedError, severity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

// src: RTTI and the VM update and freeze calls.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback();
    virtual void TraceStack();
    virtual void Update(float seconds);
    virtual void UpdateTasklets(float seconds);
    virtual void SetFrozen(bool frozen);
    virtual bool IsCompletelyFrozen() const;
};

// src: RTTI and the stack dump call.
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog();
};

class IVMSaveLoadInterface;

} // namespace BSScript

namespace GameScript {

// src: RTTI and the GameVM member layout.
class Logger : public BSScript::ErrorLogger {
private:
    std::aligned_storage<168, 8>::type loggerState;
};

} // namespace GameScript

// src: PC_PDB_2019 GameVM base layout and the event source's sink lists.
struct GameVMEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 GameVM layout through bFrozen.
class GameVM {
public:
    void DumpRunningStacksToLog();
    void Update(float seconds);

private:
    const void* clientVMVtable;
    const void* stackCallbackSaveVtable;
    const void* scriptStatsSinkVtable;
    const void* inputLayerDestroyedSinkVtable;
    const void* positionPlayerSinkVtable;
    const void* formDeleteSinkVtable;
    const void* formIDRemapSinkVtable;
    const void* initScriptSinkVtable;
    const void* resolveNPCTemplatesSinkVtable;
    const void* uniqueIDChangeSinkVtable;
    bool singletonInitialized;
    GameVMEventSource statsEventSource;
    BSScript::IVirtualMachine* pImpl;
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    BSScript::IVMDebugInterface* pDebugInterface;
    std::aligned_storage<48, 8>::type kMemoryPagePolicy;
    std::aligned_storage<56, 8>::type kScriptLoader;
    GameScript::Logger kLogger;
    std::aligned_storage<168, 8>::type kHandlePolicy;
    std::aligned_storage<216, 8>::type kObjectBindPolicy;
    const void* pScriptStore;
    std::aligned_storage<392, 8>::type kFragmentSystem;
    std::aligned_storage<256, 8>::type kProfiler;
    std::aligned_storage<8, 8>::type kSavePatcher;
    BSSpinLock kFreezeLock;
    bool bFrozen;
};

// src: reasoned alias for the atomic lock operations' count type.
typedef volatile long InterlockedCount;

// src: PC_PDB_2019 0x141373f00
void GameVM::DumpRunningStacksToLog() {
    if (pDebugInterface == nullptr) {
        return;
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = true;
    }

    const int64_t startTime = BSPrecisionTimer::GetTimer();
    bool timedOut = false;
    const int64_t timeout = static_cast<int64_t>(real_46ea6000 * BSPrecisionTimer_fFrequencyMS);
    BSSpinLock* freezeLock = &kFreezeLock;
    for (;;) {
        bool frozen = false;
        const uint32_t threadID = GetCurrentThreadId();
        InterlockedCount* count = reinterpret_cast<InterlockedCount*>(&freezeLock->lockCount);
        if (freezeLock->owningThread == threadID) {
            _InterlockedIncrement(count);
        } else {
            unsigned int spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0) != 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            freezeLock->owningThread = threadID;
            _mm_mfence();
        }

        if (bFrozen) {
            frozen = pImpl->IsCompletelyFrozen();
        }
        freezeLock->Unlock();

        if (frozen || timedOut) {
            break;
        }

        Update(0.0f);
        pImpl->UpdateTasklets(0.0f);
        if (BSPrecisionTimer::GetTimer() - startTime > timeout) {
            kLogger.PostError(str_error_VM_timed_out_while_waiting_to_free, BSScript::ErrorLogger::kError);
            timedOut = true;
        }
    }

    if (!timedOut) {
        pDebugInterface->DumpRunningStacksToLog();
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = false;
    }
}
}   // namespace ns_GameVM_DumpRunningStacksToLog

// @f4 0x141374840  game/script/BGSGameVM.cpp:2034
namespace ns_GameVM_ReloadScripts {
// src: PC_PDB_2019 0x141374840

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

void BSFixedString_ctor(BSFixedString* apString);
void BSFixedString_dtor(BSFixedString* apString);
const char* BSFixedString_QString(const BSFixedString* apString);

int BSsprintf_char_uint64(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Starting_script_reload[];
extern const char str_Reloaded_s[];
extern const char str_Failed_to_reload_s[];
extern const char str_Script_reload_FAILED[];
extern const char str_Script_reload_SUCCESS[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        pText = apText;
        BSFixedString_ctor(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct CachedBufferErrorMessage : ICachedErrorMessage {
    explicit CachedBufferErrorMessage(char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        pText = apText;
        BSFixedString_ctor(&sCached);
    }
    ~CachedBufferErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    char* pText;
    BSFixedString sCached;
};

class Logger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(Logger* apLogger, const ICachedErrorMessage& arMessage, Logger::Severity aeSeverity);

class BSStorage {
public:
    enum SeekMode { kSeekSet = 0 };
    BSStorage() : uiRefCount(0), pStreamBuffer(0) {}
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, SeekMode aeMode) const;

    uint32_t uiRefCount;
    void* pStreamBuffer;
};
uint64_t BSCounterStorage_GetSize(const BSStorage* apStorage);
void BSStorage_dtor(BSStorage* apStorage);

extern const void* const BSCounterStorage_vftable[];

struct BSCounterStorage {
    BSCounterStorage()
    {
        pVTable = BSCounterStorage_vftable;
        uiRefCount = 0;
        pStreamBuffer = 0;
        bFlag = false;
        uiCount = 0;
        uiPosition = 0;
    }
    ~BSCounterStorage() { BSStorage_dtor(reinterpret_cast<BSStorage*>(this)); }
    BSStorage& AsStorage() { return *reinterpret_cast<BSStorage*>(this); }

    const void* const* pVTable;
    uint32_t uiRefCount;
    void* pStreamBuffer;
    bool bFlag;
    uint64_t uiCount;
    uint64_t uiPosition;
};


template <class Allocator>
class BSMemStorageAllocated : public BSStorage {
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    explicit BSMemStorageAllocated(uint64_t auiSize);
    char pad20[0x38 - 0x18];
};

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* pAllocator;
};
void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apThis);

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* apArena);

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        T& operator*() const { return *pCurr; }
        bool operator!=(const iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        iterator& operator++()
        {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(this); }

    char* GetAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
        return pPos;
    }
    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    iterator end() const { return iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

struct BSTScatterTableDefaultHashPolicy;
template <class T, class Policy>
class BSTSet;

class IVirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual bool ReloadType(const char* apTypeName);
    virtual void V17();
    virtual void GetScriptsToReload(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arFullReloadList);
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void PostError(const ICachedErrorMessage& arMessage, Logger::Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual void V00(); virtual void SaveGame(); virtual void LoadGame(); virtual void MarkSaveInvalid(); virtual void GetSaveGameVersion();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};

class GameVM;
void GameVM_FreezeAndWait(GameVM* apThis);
bool GameVM_IsCompletelyFrozen(const GameVM* apThis);
void GameVM_EndSaveLoad(GameVM* apThis);
void GameVM_UnregisterForAllGameEvents(GameVM* apThis);
void GameVM_DropAllRunningData(GameVM* apThis);
bool GameVM_SaveGameImpl(GameVM* apThis, BSStorage& arStorage, bool abCounting);
bool GameVM_LoadGameImpl(GameVM* apThis, const BSStorage& aStorage, bool& arbFatalLoad);
void GameScript_ObjectBindPolicy_StartSaveLoad(void* apPolicy);
void GameScript_ObjectBindPolicy_ResetAllScripts(void* apPolicy);

class GameVM {
public:
    char pad000[0xb0];
    IVirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    Logger kLogger;
    char pad131[0x288 - 0x131];
    char kObjectBindPolicy[0xd8];
    char pad360[0x619 - 0x360];
    bool bSaveLoad;

    void ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed);
};

void GameVM::ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed)
{
    MemoryContextScope scope(0x12);
    bool bsuccess = false;
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, CachedStringErrorMessage(str_Starting_script_reload), Logger::kInfo);
    uint32_t uiSucceeded = 0;
    uint32_t uiFailed = 0;
    BSStorage* pStorage = 0;
    if (abKeepData) {
        GameVM_FreezeAndWait(this);
        GameScript_ObjectBindPolicy_StartSaveLoad(kObjectBindPolicy);
        bSaveLoad = true;
        GameVM_UnregisterForAllGameEvents(this);
        if (GameVM_IsCompletelyFrozen(this) && pSaveLoadInterface) {
            BSCounterStorage kcounterStorage;
            bsuccess = GameVM_SaveGameImpl(this, kcounterStorage.AsStorage(), true);
            pStorage = new BSMemStorageAllocated<BSMemStorageHeapAllocator>(BSCounterStorage_GetSize(&kcounterStorage.AsStorage()));
            bsuccess = bsuccess && GameVM_SaveGameImpl(this, *pStorage, false);
            pSaveLoadInterface->CleanupSave();
        }
    } else {
        bsuccess = true;
    }
    if (bsuccess) {
        GameVM_DropAllRunningData(this);
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kfullReloadList;
        pImpl->GetScriptsToReload(akScriptFiles, kfullReloadList);
        char sbuffer[1024];
        for (BSFixedString& rname : kfullReloadList) {
            IVirtualMachine* pTypeVM = pImpl;
            const char* pName = BSFixedString_QString(&rname);
            if (pTypeVM->ReloadType(pName)) {
                BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), str_Reloaded_s, BSFixedString_QString(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), Logger::kInfo);
                ++uiSucceeded;
            } else {
                BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), str_Failed_to_reload_s, BSFixedString_QString(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), Logger::kError);
                ++uiFailed;
            }
        }
        GameScript_ObjectBindPolicy_ResetAllScripts(kObjectBindPolicy);
        if (abKeepData && pStorage) {
            pStorage->Seek(0, BSStorage::kSeekSet);
            bool bfatalLoad;
            bsuccess = GameVM_LoadGameImpl(this, *pStorage, bfatalLoad);
            pSaveLoadInterface->CleanupLoad();
        }
    }
    if (abKeepData)
        GameVM_EndSaveLoad(this);
    delete pStorage;
    if (!bsuccess)
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, CachedStringErrorMessage(str_Script_reload_FAILED), Logger::kError);
    else
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, CachedStringErrorMessage(str_Script_reload_SUCCESS), Logger::kInfo);

    if (apuiScriptsSucceeded)
        *apuiScriptsSucceeded = uiSucceeded;
    if (apuiScriptsFailed)
        *apuiScriptsFailed = uiFailed;
}
}   // namespace ns_GameVM_ReloadScripts

// @f4 0x141375ad0  game/script/BGSGameVM.cpp:2411
#pragma push_macro("BS_NOVTABLE")
namespace ns_GameVM_SetPropertyValueLatent {
#define BS_NOVTABLE __declspec(novtable)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }

    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }

    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    uint32_t uiRefCount;
};

namespace BSScript
{
    class Object;
    class Variable;

    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;
        uint64_t uiValue;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arspObject, const char* apPropName, const Variable& arValue, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable[];

struct SetPropertyErrorLambda
{
    SetPropertyErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arPropName)
        : rspObject(arspObject), rPropName(arPropName)
    {
    }

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rPropName;
};

namespace BSScript
{
    namespace Internal
    {
        class BS_NOVTABLE CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *reinterpret_cast<const void* const**>(this) = apVftable; }
        };

        class BS_NOVTABLE SetPropertyErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit SetPropertyErrorMessage(const SetPropertyErrorLambda& arFunctor)
                : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable), rFunctor(arFunctor)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const SetPropertyErrorLambda& rFunctor;
            BSFixedString sMessage;
        };
    }
}

struct SpinLockInit : public BSSpinLock
{
    SpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace
{
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        SpinLockInit kLock;
        uint32_t uiState;
        BSScript::Variable kResult;
    };

    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag {};

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID, NoReturnValueTag)
            : pVM(arpVM), uiStackID(auiStackID), bReturnsValue(false)
        {
        }
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        uint32_t uiStackID;
        bool bReturnsValue;
    };
}

class GameVM
{
public:
    void SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID);

    uint8_t pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141375ad0
void GameVM::SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID)
{
    bool bFailed;
    {
        LatentCallback* pCallback = new LatentCallback(pImpl, auiStackID, LatentCallback::NoReturnValueTag());
        BSScript::IVirtualMachine* pVM = pImpl.pObject;
        BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback(pCallback);
        const char* pName = aPropName.QString();
        bFailed = !pVM->SetPropertyValue(aspObject, pName, aValue, spCallback);
    }

    if (bFailed)
    {
        pImpl->PostError(
            BSScript::Internal::SetPropertyErrorMessage(SetPropertyErrorLambda(aspObject, aPropName)),
            auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace ns_GameVM_SetPropertyValueLatent
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141376930  game/script/BGSGameVM.cpp:2624
namespace ns_GameVM_SaveUserLogs {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

namespace BSScript {
class ErrorLogger;
}

struct UserLogEntry {
  BSFixedString key;
  BSScript::ErrorLogger *value;
  UserLogEntry *next;
};

struct UserLogIterator {
  UserLogEntry *cur;
  UserLogEntry *limit;
};

struct UserLogMap {
  __forceinline UserLogIterator Begin() const {
    UserLogIterator it = {0, 0};
    if (entries) {
      it.limit = entries + capacity;
      it.cur = entries;
      bool found = false;
      while (!found && it.cur < it.limit) {
        if (it.cur->next)
          found = true;
        else
          ++it.cur;
      }
    }
    return it;
  }

  __forceinline UserLogIterator End() const {
    UserLogIterator it;
    if (entries) {
      it.limit = entries + capacity;
      it.cur = it.limit;
    } else {
      it.cur = 0;
      it.limit = 0;
    }
    return it;
  }

  template <class F> __forceinline void ForEach(F &f) const {
    UserLogIterator it = Begin();
    UserLogIterator end = End();
    int result = 1;
    while (it.cur != end.cur && result == 1) {
      result = f(it.cur->key, it.cur->value);
      do {
        ++it.cur;
      } while (it.cur < it.limit && !it.cur->next);
    }
  }

  uint64_t pad00;
  uint32_t pad08;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t good;
  void *sentinel;
  void *allocator;
  UserLogEntry *entries;
};

struct SaveUserLogFunctor {
  bool bResult;
  BSStorage *pStorage;
  BSContainer::ForEachResult operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
};
extern int SaveUserLogFunctor_operator_call(SaveUserLogFunctor *self, const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
inline BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger) {
  return static_cast<BSContainer::ForEachResult>(SaveUserLogFunctor_operator_call(this, asLogName, apLogger));
}

class GameVM {
private:
  bool SaveUserLogs(BSStorage &arkStorage);
  char pad[0x8750];
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
};

// src: PC_PDB_2019 0x141376930
bool GameVM::SaveUserLogs(BSStorage &arkStorage) {
  BSAutoLock<BSSpinLock> kAutoLock(kUserLogLock);
  unsigned int uiCount = kUserLogs.capacity - kUserLogs.freeCount;
  bool bResult = arkStorage.WriteData(uiCount) == 0;
  if (bResult) {
    SaveUserLogFunctor kfunctor;
    kfunctor.bResult = true;
    kfunctor.pStorage = &arkStorage;
    kUserLogs.ForEach(kfunctor);
    bResult = kfunctor.bResult;
  }
  return bResult;
}
}   // namespace ns_GameVM_SaveUserLogs

// @f4 0x1413771f0  game/script/BGSGameVM.cpp:2783
namespace ns_GameVM_LoadUserLogs {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t getSize() const = 0;
    virtual size_t getPosition() const = 0;
    virtual int seek(size_t, int) const = 0;
    virtual int read(size_t, unsigned char*) const = 0;
    virtual int write(size_t, const unsigned char*) = 0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    void* data;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedStringCS&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    void* data;
};

extern void** AssignStringHandle(void**, const char*);

extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern unsigned BSFixedStringCS_QEmptyString_local_static_guard;
extern const char str_empty[];
extern void atexit_BSFixedStringCS_QEmptyString_empty();

class GameVM {
public:
    bool LoadUserLogs(const BSStorage& arStream, bool* apbSuccess);
    bool OpenUserLog(const BSFixedString& asLogName);

    char state[0x8750];
    BSSpinLock slUserLogLock;
};

template <class T>
__forceinline int ReadValue(const BSStorage& s, T& out) {
    T raw;
    int err = s.read(sizeof(T), reinterpret_cast<unsigned char*>(&raw));
    if (!err)
        out = raw;
    return err;
}

// src: PC_PDB_2019 0x1413771f0
bool GameVM::LoadUserLogs(const BSStorage& akStorage, bool* arbDataValid)
{
    BSAutoLock<BSSpinLock> lock(slUserLogLock);
    unsigned uiCount = 0;
    int err = ReadValue(akStorage, uiCount);
    bool bOk = err == 0;
    BSFixedString slogName;
    for (unsigned i = 0; i < uiCount && bOk; ++i) {
        {
            BSFixedStringCS cs;
            unsigned length = 0;
            err = ReadValue(akStorage, length);
            if (!err) {
                if (length) {
                    MemoryManager::AutoScrapBuffer buffer(length + 1u, 8);
                    char* chars = static_cast<char*>(buffer.pPtr);
                    err = akStorage.read(length, reinterpret_cast<unsigned char*>(chars));
                    chars[length] = 0;
                    AssignStringHandle(&cs.data, chars);
                } else {
                    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
                        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
                        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(str_empty);
                        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
                    }
                    cs = BSFixedStringCS_QEmptyString_empty;
                }
            }
            slogName = BSFixedString(cs);
        }
        bOk = err == 0;
        if (bOk)
            *arbDataValid = OpenUserLog(slogName) && *arbDataValid;
    }
    return bOk;
}
}   // namespace ns_GameVM_LoadUserLogs

// @f4 0x141377560  game/script/BGSGameVM.cpp:2936
namespace ns_GameVM_HandleIDRemap {
// src: PC_PDB_2019 0x141377560
// GameVM::HandleIDRemap: a form ID was remapped; tells the VM the old handle became the new one (allocations made
// meanwhile are tagged with memory context 0x12).

extern __declspec(thread) uint32_t etMemContextS;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~BSAutoMemContext() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

namespace GameScript
{
class HandlePolicy
{
public:
    static uint64_t GetHandleForFormID(unsigned int aFormID);
};
}

class GameVM
{
private:
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);
};

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID)
{
    BSAutoMemContext kContext(0x12);
    const uint64_t oldHandle = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    const uint64_t newHandle = GameScript::HandlePolicy::GetHandleForFormID(aNewID);
    HandleChanged(oldHandle, newHandle);
}
}   // namespace ns_GameVM_HandleIDRemap

// @f4 0x1413789b0  game/script/BGSGameVM.cpp:1983
namespace ns_BGSGameVM_lambda_452e3826_operator_call {
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const char* apString);

	unsigned int QLength() const;
	const char* QString() const;

	const char* pData;
};


template <class CharT, int MAX_LENGTH, class MemoryPolicy>
class BSStringT
{
public:
	BSStringT() : pString(0), usLength(0), usMaxLength(0) {}
	~BSStringT() { pString = 0; }

	int SPrintF(const char* apFormat, ...);

	operator const CharT*() const { return pString ? pString : ""; }

	CharT Buffer[MAX_LENGTH];
	CharT* pString;
	unsigned short usLength;
	unsigned short usMaxLength;
};

namespace BSScript
{
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual void Unk08();
		virtual void Unk10();
		virtual void Unk18();
		virtual void Unk20();
		virtual void Unk28();
		virtual void Unk30();
		virtual void Unk38();
		virtual void Unk40();
		virtual void Unk48();
		virtual void Unk50();
		virtual void Unk58();
		virtual void Unk60();
		virtual void Unk68();
		virtual void Unk70();
		virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;
	};

	class VirtualMachine
	{
	public:
		unsigned char pad00[0x1e0];
		IObjectHandlePolicy HandlePolicy;
	};
}

// A closure that builds the heading for an event-registration dump: which object, and which script on it (all
// scripts when no name was given).
struct EventRegistrationHeadingLambda
{
	void BGSGameVM_lambda_452e3826_operator_call(BSFixedString& arHeading) const;

	unsigned __int64 hObject;
	BSFixedString sScriptName;
	BSScript::VirtualMachine* pVM;
};

void EventRegistrationHeadingLambda::BGSGameVM_lambda_452e3826_operator_call(BSFixedString& aMessage) const
{
	BSFixedString objectString;
	pVM->HandlePolicy.ConvertHandleToString(hObject, objectString);
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
	if (sScriptName.QLength() == 0)
	{
		buffer.SPrintF("Event registrations for all scripts on %s:", objectString.QString());
	}
	else
	{
		buffer.SPrintF("Event registrations for [%s <%s>]:", sScriptName.QString(), objectString.QString());
	}
	aMessage = buffer;
}
}   // namespace ns_BGSGameVM_lambda_452e3826_operator_call

// @f4 0x14137a2c0  shared/tesforms/world/TESObjectCELL.h:780
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct VObj {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void* vf38(uint32_t a, void* item);
};

struct Self {
    uint8_t unk0[0x70];
    void** data;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

extern void GameScript_ObjectBindPolicy_InitScripts(void* dst, void* val);

int TESObjectCELL_ForEachReference_lambda_d9281a0a(Self* self, uint8_t** aFunc) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        void* item = self->data[i];
        if (item) {
            VObj* v = reinterpret_cast<VObj*>(*aFunc + 0x1e0);
            void* r = v->vf38(0x40, item);
            GameScript_ObjectBindPolicy_InitScripts(*aFunc + 0x288, r);
        }
    }
    return 1;
}

// @f4 0x14137bd30  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_83 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_83

// @f4 0x14137bdc0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4483c9eb {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4483c9eb_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4483c9eb

// @f4 0x14137be50  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4b1b5559 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4b1b5559_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4b1b5559

// @f4 0x14137bee0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_70e12aa8 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_70e12aa8_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_70e12aa8

// @f4 0x14137bf70  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad1e7e20 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ad1e7e20_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ad1e7e20

// @f4 0x14137f910  game/script/BGSGameVM.cpp:180
namespace ns_ScriptFoundCallback_operator_call {
class BSStringPool { public: class Entry; };
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSResource
{
    struct FileID { uint32_t uiFile, uiExt; };
    struct ID : FileID { uint32_t uiDir; };
    class ArchiveFoundStreamCB
    {
    public:
        virtual ~ArchiveFoundStreamCB();
        virtual void operator()(const char*, const char*, const ID&) = 0;
    };
}

extern uint32_t ScriptExtIDC_uiExt;

template <class K, class V> struct BSTSetKeyValuePolicy;
template <class K, class V, template<class, class> class P> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template<class, class> class P, class H, class A, unsigned N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef BSTScatterTableEntry<K, V, P> entry_type;
    typedef H hash_policy;
    typedef A allocator;
};

template <class T>
class BSTScatterTableKernel : public T, public T::hash_policy
{
    unsigned uiSize, uiFree, uiLastFree;
    typename T::entry_type* pTerminator;
};

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T>
{
protected:
    bool SetAtImpl(const typename T::key_type&, const typename T::key_type&);
    typename T::allocator allocator;
    typename T::entry_type* pTable;
};

template <class K, template<class> class Hash, template<class> class Alloc>
struct BSTSetTraits
{
    typedef K key_type;
    typedef BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
        Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> table_traits;
};

template <class T>
class BSTSetBase : public T, public BSTScatterTableBase<typename T::table_traits>
{
public:
    // The insertion helper name is inferred from RemoveElement.
    bool AddElement(const typename T::key_type& key) { return this->SetAtImpl(key, key); }
};

template <class K, template<class> class H = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<K, H, BSTScatterTableHeapAllocator> > {};

// Scope guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace
{
    class ScriptFoundCallback : public BSResource::ArchiveFoundStreamCB
    {
    public:
        virtual void operator()(const char*, const char* apName, const BSResource::ID& arID);
        BSSpinLock lock;
        BSTSet<BSFixedString> scriptNames; // member name is a guess
    };

    // src: PC_PDB_2019 0x14137f910
    void ScriptFoundCallback::operator()(const char*, const char* apName, const BSResource::ID& arID)
    {
        if (arID.uiExt != ScriptExtIDC_uiExt)
            return;

        char sbuffer[1024]; // script filename buffer
        strcpy_s(sbuffer, sizeof(sbuffer), apName);
        unsigned int length = static_cast<unsigned int>(strlen(sbuffer));
        if (length > 4)
            length -= 4;
        sbuffer[length] = 0;

        MemoryContextScope context(18);
        BSAutoLock<BSSpinLock> guard(lock);
        scriptNames.AddElement(BSFixedString(sbuffer));
    }
}
}   // namespace ns_ScriptFoundCallback_operator_call

// @f4 0x142ad5490  game/script/BGSGameVM.cpp:71
namespace ns_init_bVMAssertOnOverflow {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace ns_init_bVMAssertOnOverflow

// @f4 0x142ad54f0  game/script/BGSGameVM.cpp:70
namespace ns_init_bVMEnableProfiling {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace ns_init_bVMEnableProfiling

// @f4 0x142ad5550  game/script/BGSGameVM.cpp:69
namespace ns_init_bVMLoadDebugInfo {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace ns_init_bVMLoadDebugInfo

// @f4 0x142ad5780  game/script/BGSGameVM.cpp:67
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);

// @f4 0x142ad57e0  game/script/BGSGameVM.cpp:66
namespace ns_init_iVMMaxMemoryPageSize {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace ns_init_iVMMaxMemoryPageSize

// @f4 0x142ad5840  game/script/BGSGameVM.cpp:68
namespace ns_init_iVMMaxStackDepth {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace ns_init_iVMMaxStackDepth

// @f4 0x142ad58a0  game/script/BGSGameVM.cpp:65
namespace ns_init_iVMMinMemoryPageSize {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace ns_init_iVMMinMemoryPageSize

// @f4 0x142bf7f70
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);

// @f4 0x142bf7fb0
namespace ns_atexit_bVMEnableProfiling {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace ns_atexit_bVMEnableProfiling

// @f4 0x142bf7ff0
namespace ns_atexit_bVMLoadDebugInfo {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace ns_atexit_bVMLoadDebugInfo

// @f4 0x142bf8030
namespace ns_atexit_fVMExtraTaskletBudgetMS {
// src: PC_PDB_2019 0x142ad5630: fVMExtraTaskletBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5630 and its atexit
// destructor 0x142bf8030.
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
}   // namespace ns_atexit_fVMExtraTaskletBudgetMS

// @f4 0x142bf8070
// src: PC_PDB_2019 0x142ad56a0: fVMPostLoadUpdateTimeMS. One definition, two functions: its dynamic initializer 0x142ad56a0 and its atexit
// destructor 0x142bf8070.
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);

// @f4 0x142bf80b0
namespace ns_atexit_fVMUpdateBudgetMS {
// src: PC_PDB_2019 0x142ad5710: fVMUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5710 and its atexit
// destructor 0x142bf80b0.
SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
}   // namespace ns_atexit_fVMUpdateBudgetMS

// @f4 0x142bf80f0
namespace ns_atexit_iVMMaxAllocatedMemoryBytes {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace ns_atexit_iVMMaxAllocatedMemoryBytes

// @f4 0x142bf8130
namespace ns_atexit_iVMMaxMemoryPageSize {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace ns_atexit_iVMMaxMemoryPageSize

// @f4 0x142bf8170
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);

// @f4 0x142bf81b0
namespace ns_atexit_iVMMinMemoryPageSize {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace ns_atexit_iVMMinMemoryPageSize
