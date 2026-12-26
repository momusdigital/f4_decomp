// src/f4staging/f4blk_142730000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <memory>

// @f4 0x142730b50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142730b50 {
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    explicit BSTArray(unsigned int auiCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiCapacity, sizeof(T));
    }
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject);
    static void Release(T* apObject);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

template <class T>
class BSTSmallSharedArray;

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
class BSTEventSink;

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

// The pool behind a message queue: N free-list elements of 32 bytes each (out-of-line constructor).
template <class T, unsigned int N>
class BSTStaticFreeList : public BSTFreeList<T>
{
public:
    BSTStaticFreeList();

    char cElements[N * 0x20];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage) = 0;
    virtual bool TryPush(const T& arMessage) = 0;
    virtual bool Pop(T& arMessage) = 0;
    virtual bool TryPop(T& arMessage) = 0;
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

namespace BSTLocklessQueue
{
template <class T, unsigned int SIZE, unsigned int FLAGS>
class PtrMultiProdCons;

template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons;

template <class Q, class T, unsigned int SIZE, unsigned int FLAGS>
class ObjQueueBase
{
    friend class ObjMultiProdCons<T, SIZE, FLAGS>;

    ObjQueueBase();

    char cData[0x1c00];
};

// A multi-producer, multi-consumer queue of SIZE objects.
template <class T, unsigned int SIZE, unsigned int FLAGS>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, SIZE * 2, FLAGS>, T, SIZE, FLAGS>
{
public:
    ObjMultiProdCons() {}
};
}

// The cache-line aligned storage of a lockless queue.
template <class T>
struct __declspec(align(128)) BSTAlignedStorage
{
    char cData[sizeof(T)];
};

// A message queue over a lockless queue built in place inside the object.
template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    typedef BSTLocklessQueue::ObjMultiProdCons<T, N, 0> QueueType;

    BSTCommonStaticMessageQueue() { pQueue = new (&kQueueStorage) QueueType(); }
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    BSTAlignedStorage<QueueType> kQueueStorage;
    QueueType* pQueue;
};

namespace BSScript
{
class ErrorLogger;
class IMemoryPagePolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;
class ObjectTypeInfo;
class StructTypeInfo;
class Stack;
class Object;
class Struct;
class Array;
struct StatsEvent;

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apTypeName) = 0;
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
};

class IVMDebugInterface
{
public:
    virtual ~IVMDebugInterface();
};

// src: modding community (virtual function names and order)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
};

class ILoader
{
public:
    virtual ~ILoader();
};

class LinkerProcessor : public ILoader
{
public:
    LinkerProcessor(ErrorLogger& arkErrorLogger,
                    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> >& arkObjectTypeMap,
                    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> >& arkStructTypeMap);

    IVirtualMachine* pVM;
    char cUnk10[0x90];
};

namespace Internal
{
struct FunctionMessage;
struct SuspendedStack;
class CodeTasklet;
struct AttachedScript;
class EventRelay;

// Width of the string indices a save writes (16 or 32 bits).
enum StringIndexSize
{
    kStringIndex16,
    kStringIndex32
};

class WritableStringTable
{
public:
    WritableStringTable(StringIndexSize aeIndexSize);

    char cUnk00[0x18];
};

class ReadableStringTable
{
public:
    ReadableStringTable();

    char cUnk00[0x18];
};

class WritableTypeTable
{
public:
    WritableTypeTable();

    char cUnk00[0x10];
};

class ReadableTypeTable
{
public:
    ReadableTypeTable();

    char cUnk00[0x10];
};

class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       public BSTEventSource<StatsEvent>
{
public:
    enum FreezeState
    {
        kNotFrozen,
        kFreezing,
        kFrozen
    };

    struct PendingLatentReturn;
    struct LoadedArrayEntry;
    struct QueuedUnbindRefs;

    VirtualMachine(ErrorLogger& arkErrorLogger, IMemoryPagePolicy& arkMemoryPagePolicy, IObjectHandlePolicy& arkHandlePolicy,
                   ObjectBindPolicy& arkObjectBindPolicy, IClientVM& arkClientVM,
                   IStackCallbackSaveInterface& arkStackCallbackSaveInterface, IProfilePolicy* apProfilePolicy,
                   ISavePatcherInterface& arkSavePatcherInterface);
    virtual ~VirtualMachine();
    virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apTypeName);

    ErrorLogger& rkErrorLogger;
    IMemoryPagePolicy& rkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    IClientVM& rkClientVM;
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface& rkSavePatcherInterface;
    InitializedSpinLock kTypeInfoLock;
    LinkerProcessor kLinker;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> > kObjectTypeMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> > kStructTypeMap;
    BSTHashMap<unsigned int, BSFixedString> kTypeIDToObjectType;
    BSTHashMap<BSFixedString, unsigned int> kObjectTypeToTypeID;
    BSTArray<BSTSmartPointer<ObjectTypeInfo> > kTypesToUnload;
    InitializedSpinLock kFuncQueueLock;
    BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;
    BSTArray<FunctionMessage> kOverflowFuncMsgArray;
    BSTArray<CodeTasklet*> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    bool bOverstressed;
    bool bInitialized;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue1;
    BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue2;
    BSTArray<SuspendedStack> kOverflowSuspendArray1;
    BSTArray<SuspendedStack> kOverflowSuspendArray2;
    InitializedSpinLock kSuspendQueueLock;
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;
    InitializedSpinLock kRunningStacksLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Stack> > kAllRunningStacks;
    BSTHashMap<unsigned int, BSTSmartPointer<Stack> > kWaitingLatentReturns;
    unsigned int uiNextStackID;
    InitializedSpinLock kFrozenStacksLock;
    BSTArray<std::unique_ptr<PendingLatentReturn> > PendingLatentReturns;
    BSTSmartPointer<Stack> kFrozenStacksListHead;
    unsigned int uiFrozenStackCount;
    FreezeState eFreezeState;
    InitializedSpinLock kAttachedScriptsLock;
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;
    unsigned int uiNextObjectToClean;
    unsigned __int64 NextAttachedObjToClean;
    BSTArray<BSTSmartPointer<Object> > kDetachedScripts;
    InitializedSpinLock StructsLock;
    unsigned int uiNextStructToClean;
    BSTArray<BSTSmartPointer<Struct> > AllStructs;
    InitializedSpinLock kArraysLock;
    unsigned int uiNextArrayToClean;
    BSTArray<BSTSmartPointer<Array> > kArrays;
    InitializedSpinLock kObjectResetLock;
    BSTArray<BSTSmartPointer<Object> > kObjectsAwaitingReset;
    InitializedSpinLock LoadTableLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Object> > LoadTable;
    BSTHashMap<unsigned __int64, unsigned __int64> LoadHandlesTable;
    BSTHashMap<unsigned __int64, BSTSmartPointer<Struct> > StructLoadTable;
    BSTHashMap<unsigned __int64, LoadedArrayEntry> ArrayLoadTable;
    InitializedSpinLock kQueuedUnbindLock;
    BSTArray<QueuedUnbindRefs> kQueuedUnbinds;
    InitializedSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay> > kEventRelays;
    unsigned short usCurrentSaveGameVersion;
    unsigned int uiSaveObjectCount;
    unsigned int uiSaveStructCount;
    unsigned int uiSaveArrayCount;
    WritableStringTable kWritableStringTable;
    ReadableStringTable kReadableStringTable;
    WritableTypeTable kWritableTypeTable;
    ReadableTypeTable kReadableTypeTable;
};
}
}

extern const BSFixedString DAT_14671ea18;   // sBaseObjectNameC: the type every script object type derives from

extern BSTScatterTableSentinel DAT_1438bec9c;
extern BSTScatterTableSentinel DAT_1438beca0;
extern BSTScatterTableSentinel DAT_1436dba00;
extern BSTScatterTableSentinel DAT_1438469f4;
extern BSTScatterTableSentinel DAT_1438beca4;
extern BSTScatterTableSentinel DAT_1438beca8;
extern BSTScatterTableSentinel DAT_1438becac;
extern BSTScatterTableSentinel DAT_1438becb0;
extern BSTScatterTableSentinel DAT_1438becb4;
extern BSTScatterTableSentinel DAT_1438becb8;
extern BSTScatterTableSentinel DAT_1438becbc;

template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo> >::Get() { return &DAT_1438bec9c; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo> >::Get() { return &DAT_1438beca0; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned int, BSFixedString>::Get() { return &DAT_1436dba00; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<BSFixedString, unsigned int>::Get() { return &DAT_1438469f4; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned int, BSTSmartPointer<BSScript::Stack> >::Get() { return &DAT_1438beca4; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmallSharedArray<BSScript::Internal::AttachedScript> >::Get() { return &DAT_1438beca8; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmartPointer<BSScript::Object> >::Get() { return &DAT_1438becac; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, unsigned __int64>::Get() { return &DAT_1438becb0; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmartPointer<BSScript::Struct> >::Get() { return &DAT_1438becb4; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSScript::Internal::VirtualMachine::LoadedArrayEntry>::Get() { return &DAT_1438becb8; }
template <> inline const BSTScatterTableSentinel* BSTScatterTableEndMarker<unsigned __int64, BSTSmartPointer<BSScript::Internal::EventRelay> >::Get() { return &DAT_1438becbc; }

// src: PC_PDB_2019 0x142730b50
BSScript::Internal::VirtualMachine::VirtualMachine(ErrorLogger& arkErrorLogger, IMemoryPagePolicy& arkMemoryPagePolicy,
                                                   IObjectHandlePolicy& arkHandlePolicy, ObjectBindPolicy& arkObjectBindPolicy,
                                                   IClientVM& arkClientVM,
                                                   IStackCallbackSaveInterface& arkStackCallbackSaveInterface,
                                                   IProfilePolicy* apProfilePolicy, ISavePatcherInterface& arkSavePatcherInterface)
    : rkErrorLogger(arkErrorLogger),
      rkMemoryPagePolicy(arkMemoryPagePolicy),
      rkHandlePolicy(arkHandlePolicy),
      rkObjectBindPolicy(arkObjectBindPolicy),
      rkClientVM(arkClientVM),
      rkStackCallbackSaveInterface(arkStackCallbackSaveInterface),
      pProfilePolicy(apProfilePolicy),
      rkSavePatcherInterface(arkSavePatcherInterface),
      kLinker(arkErrorLogger, kObjectTypeMap, kStructTypeMap),
      kFuncMsgQueue(&kFuncMsgPool),
      VMTaskA(128),
      uiWaitingFunctionMessages(0),
      bOverstressed(false),
      bInitialized(false),
      pStacksToResume(&kSuspendQueue1),
      pStacksToResumeOverflow(&kOverflowSuspendArray1),
      pStacksToSuspend(&kSuspendQueue2),
      pStacksToSuspendOverflow(&kOverflowSuspendArray2),
      uiNextStackID(0),
      uiFrozenStackCount(0),
      eFreezeState(kNotFrozen),
      uiNextObjectToClean(0),
      NextAttachedObjToClean(arkHandlePolicy.EmptyHandle()),
      uiNextStructToClean(0),
      uiNextArrayToClean(0),
      uiSaveObjectCount(0),
      uiSaveStructCount(0),
      uiSaveArrayCount(0),
      kWritableStringTable(kStringIndex32)
{
    rkObjectBindPolicy.pVM = this;
    rkObjectBindPolicy.pBindInterface = this;
    kLinker.pVM = this;
    RegisterObjectType(static_cast<unsigned int>(-1), DAT_14671ea18.QString());
}
}   // namespace f4m_142730b50
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
