// src/f4staging/f4blk_142730000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x14273c390
namespace f4m_14273c390 {
void* FUN_14273c390(void* object, void* value)
{
    return value;
}
}   // namespace f4m_14273c390

// @f4 0x14273c3a0
namespace f4m_14273c3a0 {
// Does nothing (an empty override or callback).
void FUN_14273c3a0()
{
}
}   // namespace f4m_14273c3a0

// @f4 0x14273c720
namespace f4m_14273c720 {
struct Item;

Item* FUN_14273c720(const void* owner, Item* item)
{
    return item;
}
}   // namespace f4m_14273c720

// @f4 0x14273c730
namespace f4m_14273c730 {
// Does nothing (an empty override or callback).
void FUN_14273c730()
{
}
}   // namespace f4m_14273c730

// @f4 0x14273c810
namespace f4m_14273c810 {
struct Item;

Item* FUN_14273c810(const void* owner, Item* item)
{
    return item;
}
}   // namespace f4m_14273c810

// @f4 0x14273c820
namespace f4m_14273c820 {
// Does nothing (an empty override or callback).
void FUN_14273c820()
{
}
}   // namespace f4m_14273c820

// @f4 0x14273cab0
namespace f4m_14273cab0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14273cab0(Obj* self) { return (Obj*)((char*)self + 0xbfe0); }
}   // namespace f4m_14273cab0

// @f4 0x14273cac0
namespace f4m_14273cac0 {
// src: reasoned â€” getter returning the address of the sub-object at offset 0xbfe0
// (the script virtual machine's writable string table; see resolved/0x1425d8d40.cpp
// for the lambda that populates it from BSPlatform).
// shortcut: the owner's layout is not in include/, so the member is reached by byte
// offset; replace with a named field when the class lands.
void* FUN_14273cac0(void* self)
{
    return (char*)self + 0xbfe0;
}
}   // namespace f4m_14273cac0

// @f4 0x14273cad0
namespace f4m_14273cad0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14273cad0(Obj* self) { return (Obj*)((char*)self + 0xbff8); }
}   // namespace f4m_14273cad0

// @f4 0x14273cae0
namespace f4m_14273cae0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14273cae0(Obj* self) { return (Obj*)((char*)self + 0xc010); }
}   // namespace f4m_14273cae0

// @f4 0x14273caf0
namespace f4m_14273caf0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14273caf0(Obj* self) { return (Obj*)((char*)self + 0xc010); }
}   // namespace f4m_14273caf0

// @f4 0x14273cb00
namespace f4m_14273cb00 {
struct Obj { char m_pad[1]; };
Obj* FUN_14273cb00(Obj* self) { return (Obj*)((char*)self + 0xc020); }
}   // namespace f4m_14273cb00

// @f4 0x14273cc00
namespace f4m_14273cc00 {
// src: reasoned from the lock's scoped lifetime
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { lock->Lock(); }

    bool Unlock() {
        if (!lock)
            return false;
        lock->Unlock();
        return true;
    }

private:
    BSSpinLock* lock;
};

// src: PC_PDB_2019 0x141b13830
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();

    class ScrapHeap* heap;
};

// src: PC_PDB_2019 0x141b138a0
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
};

// src: PC_PDB_2019 0x14024c670
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Options>
class BSTBTreePolicy : private Allocator {
    struct Node {
        Entry entries[8];
        Node* children[9];
        unsigned int count;
    };

public:
    BSTBTreePolicy() : size(0), nodeCapacity(8), root(0), spare(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->children[0] = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

private:
    unsigned int size;
    unsigned int nodeCapacity;
    Node* root;
    Node* spare;
};

extern void FUN_14018e110(void* tree);

// src: PC_PDB_2019 0x14024c670
template <class Key>
class BSTScrapSet {
public:
    struct Entry {
        Key key;
    };

    void Destroy() { FUN_14018e110(&tree); }
    void Insert(const Key& key) { tree.SetAtImpl(key, key); }

private:
    BSTBTreePolicy<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

// src: PC_PDB_2019 0x1427053e0
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x14274a990
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    class Iterator {
    public:
        explicit Iterator(T* item) : item(item) {}
        Iterator& operator++() {
            ++item;
            return *this;
        }
        T* Get() const { return item; }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

    private:
        T* item;
    };


    T* Begin() const {
        T* data = 0;
        if (this->size)
            data = static_cast<T*>(this->data);
        return data;
    }
    T* End() const {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }
    Iterator begin() const {
        T* first = 0;
        if (this->size)
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const {
        if (this->size == 0)
            return Iterator(0);
        return Iterator(static_cast<T*>(this->data) + this->size);
    }
};

// src: PC_PDB_2019 0x14273cc00
template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<void*> sinks;
    BSTArray<void*> pendingRegistrations;
    BSTArray<void*> pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 0x14273cc00
template <class Key, class Value>
class BSTHashMap {
public:
    struct ScatterTable {
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        const void* sentinel;
        void* entries;
        void* allocatorState;
    };

    const void* allocator;
    ScatterTable table;
};

// src: PC_PDB_2019 0x14273cc00
template <class T, unsigned int Capacity>
class BSTStaticFreeList {
    struct Node {
        T item;
        Node* next;
    };

public:
    virtual ~BSTStaticFreeList();

private:

    Node* freeHead;
    unsigned __int64 freeCount;
    Node nodes[Capacity];
};

// src: reasoned from the queue traversal and lock
template <class T>
class BSTCommonLLMessageQueue {
public:
    struct Node : T {
        Node* next;
    };

    virtual ~BSTCommonLLMessageQueue();

    void Lock() {
        bool locked;
        do {
            locked = _InterlockedCompareExchange(&queueLock, 1, 0) == 0;
        } while (!locked);
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(&queueLock, 0, 1);
    }

    volatile long queueLock;
    unsigned int size;
    void* allocator;
    Node* head;
    Node* tail;
};

// src: PC_PDB_2019 0x14273cc00
template <class T, unsigned int Capacity>
class BSTCommonStaticMessageQueue;

// src: PC_PDB_2019 0x14273cc00
namespace BSScript {
class ErrorLogger;
class IMemoryPagePolicy;
class IObjectHandlePolicy;
class ObjectBindPolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;
class ObjectTypeInfo;
class StructTypeInfo;
class StackFrame;
class StatsEvent;

// src: PC_PDB_2019 0x14273cc00
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    unsigned int refCount;
};

// src: PC_PDB_2019 0x14273cc00
class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

// src: PC_PDB_2019 0x14273cc00
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

// src: PC_PDB_2019 0x14273cc00
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog() = 0;
};

namespace Internal {
class IFuncCallQuery;
class CodeTasklet;
}

// src: PC_PDB_2019 0x1427053e0; field names reasoned from their use
class Stack {
public:
    void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery>& call, ErrorLogger& logger) const;

    unsigned int refCount;
    IMemoryPagePolicy* memoryPagePolicy;
    IProfilePolicy* profilePolicy;
    std::aligned_storage<64, 8>::type pages;
    unsigned int frames;
    StackFrame* top;
    unsigned int state;
    unsigned int freezeState;
    std::aligned_storage<16, 8>::type returnValue;
    unsigned int stackID;
};

namespace Internal {
// src: PC_PDB_2019 0x14273cc00; field names reasoned from their use
struct SuspendedStack {
    BSTSmartPointer<Stack> stack;
    BSTSmartPointer<IFuncCallQuery> call;
};

struct FunctionMessage {
    enum Type { kCall = 1 };

    Type type;
    SuspendedStack waitingCall;
};

// src: PC_PDB_2019 0x14273cc00
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       public BSTEventSource<StatsEvent> {
public:
    virtual void DumpRunningStacksToLog();

private:
    typedef BSTCommonStaticMessageQueue<SuspendedStack, 128> SuspendQueue;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<Stack> > RunningStackMap;

    ErrorLogger& rkErrorLogger;
    IMemoryPagePolicy& rkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    IClientVM& rkClientVM;
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface& rkSavePatcherInterface;
    BSSpinLock kTypeInfoLock;
    // The linker is opaque here. Its extent is given by the surrounding members.
    std::aligned_storage<160, 8>::type kLinker;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> > kObjectTypeMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> > kStructTypeMap;
    BSTHashMap<unsigned int, BSFixedString> kTypeIDToObjectType;
    BSTHashMap<BSFixedString, unsigned int> kObjectTypeToTypeID;
    BSTArray<BSTSmartPointer<ObjectTypeInfo> > kTypesToUnload;
    BSSpinLock kFuncQueueLock;
    BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;
    BSTArray<FunctionMessage> kOverflowFuncMsgArray;
    BSTArray<CodeTasklet*> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    bool bOverstressed;
    bool bInitialized;
    // The two queue instances are opaque. This method traverses them through the active queue pointers.
    __declspec(align(128)) std::aligned_storage<7424, 8>::type kSuspendQueue1;
    __declspec(align(128)) std::aligned_storage<7424, 8>::type kSuspendQueue2;
    BSTArray<SuspendedStack> kOverflowSuspendArray1;
    BSTArray<SuspendedStack> kOverflowSuspendArray2;
    BSSpinLock kSuspendQueueLock;
    SuspendQueue* pStacksToResume;
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;
    SuspendQueue* pStacksToSuspend;
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;
    BSSpinLock kRunningStacksLock;
    RunningStackMap kAllRunningStacks;
};

namespace {
// src: PC_PDB_2019 0x14273cc00
struct DumpEmptyWaitingCallsFunctor {
    BSTScrapSet<unsigned int>& stacksAlreadyDumped;
    ErrorLogger& logger;

    void operator()(const SuspendedStack& waitingCall) const {
        if (waitingCall.stack->frames == 0) {
            unsigned int stackID = waitingCall.stack->stackID;
            stacksAlreadyDumped.Insert(stackID);
            waitingCall.stack->DumpDebugInfo(waitingCall.call, logger);
        }
    }

    void DumpOverflow(const BSTArray<SuspendedStack>* overflow) const {
        BSTArray<SuspendedStack>::Iterator begin = overflow->begin();
        BSTArray<SuspendedStack>::Iterator& entry = begin;
        const SuspendedStack* const last = overflow->End();
        while (entry.Get() != last) {
            (*this)(*entry);
            ++entry;
        }
    }
};

// src: PC_PDB_2019 0x14273cc00
struct DumpRunningStacksFunctor {
    BSTScrapSet<unsigned int>& stacksAlreadyDumped;
    ErrorLogger& logger;
};
}

extern void FUN_142750a20(BSTCommonStaticMessageQueue<SuspendedStack, 128>* queue,
                          const DumpEmptyWaitingCallsFunctor& functor);
extern void FUN_142751cc0(void* table, const DumpRunningStacksFunctor& functor);

// src: PC_PDB_2019 0x14273cc00
void VirtualMachine::DumpRunningStacksToLog() {
    BSTScrapSet<unsigned int> kstacksAlreadyDumped;
    DumpEmptyWaitingCallsFunctor kcallDumpFunctor = {kstacksAlreadyDumped, rkErrorLogger};

    BSAutoSpinLock functionQueueLock(&kFuncQueueLock);
    kFuncMsgQueue.Lock();
    auto* head = kFuncMsgQueue.head;
    if (head) {
        DumpEmptyWaitingCallsFunctor pendingCalls = {kstacksAlreadyDumped, kcallDumpFunctor.logger};
        for (auto* message = head; message; message = message->next) {
            if (message->type == FunctionMessage::kCall)
                pendingCalls(message->waitingCall);
        }
    }
    kFuncMsgQueue.Unlock();

    auto message = kOverflowFuncMsgArray.Begin();
    auto end = kOverflowFuncMsgArray.End();
    DumpEmptyWaitingCallsFunctor overflowCalls = {kstacksAlreadyDumped, kcallDumpFunctor.logger};
    for (; message != end; ++message) {
        if (message->type == FunctionMessage::kCall)
            overflowCalls(message->waitingCall);
    }
    ErrorLogger* suspendLogger = &overflowCalls.logger;
    if (functionQueueLock.Unlock())
        suspendLogger = &kcallDumpFunctor.logger;
    BSAutoSpinLock suspendQueueLock(&kSuspendQueueLock);
    FUN_142750a20(pStacksToResume, kcallDumpFunctor);
    DumpEmptyWaitingCallsFunctor resumeOverflow = {kstacksAlreadyDumped, *suspendLogger};
    resumeOverflow.DumpOverflow(pStacksToResumeOverflow);
    FUN_142750a20(pStacksToSuspend, kcallDumpFunctor);
    DumpEmptyWaitingCallsFunctor suspendOverflow = {kstacksAlreadyDumped, *suspendLogger};
    suspendOverflow.DumpOverflow(pStacksToSuspendOverflow);
    suspendQueueLock.Unlock();

    BSAutoSpinLock runningStacksLock(&kRunningStacksLock);
    DumpRunningStacksFunctor kfunctor = {kstacksAlreadyDumped, rkErrorLogger};
    FUN_142751cc0(&kAllRunningStacks.table, kfunctor);
    runningStacksLock.Unlock();
    kstacksAlreadyDumped.Destroy();
}
}
}
}   // namespace f4m_14273cc00
