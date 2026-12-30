// src: PC_PDB_2019 0x14273b550 (BSScript::Internal::VirtualMachine::DropAllRunningData)
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int etMemContextS;

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) { p->IncRef(); }
    template <class T>
    static void Release(T* p)
    {
        if (p->DecRef() == 0) {
            delete p;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* p = arOther.pPtr;
        if (arOther.pPtr) {
            RefCount::Acquire(arOther.pPtr);
        }
        pPtr = p;
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject) {
            RefCount::Release(pObject);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        if (rhs.pPtr != pPtr) {
            T* pOld = pPtr;
            pPtr = rhs.pPtr;
            if (pPtr) {
                RefCount::Acquire(pPtr);
            }
            if (pOld) {
                RefCount::Release(pOld);
            }
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* apNew)
    {
        if (apNew != pPtr) {
            T* pOld = pPtr;
            if (apNew) {
                RefCount::Acquire(apNew);
            }
            pPtr = apNew;
            if (pOld) {
                RefCount::Release(pOld);
            }
        }
        return *this;
    }
    void reset()
    {
        T* pOld = pPtr;
        if (pOld) {
            pPtr = 0;
            RefCount::Release(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript { namespace Internal { class VirtualMachine; } }

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    friend class BSScript::Internal::VirtualMachine;
private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
public:
    struct iterator {
        T* pCur;
        iterator(T* p) : pCur(p) {}
        bool operator!=(const iterator& rhs) const { return pCur != rhs.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }
    };
    void Clear(bool abFreeMemory);
    __forceinline void ClearInline(bool abFreeMemory) {
        if (this->data) {
            T* p = static_cast<T*>(this->data);
            unsigned int n = this->size;
            for (unsigned int i = 0; i < n; ++i) {
                p->~T();
                ++p;
            }
            if (abFreeMemory) {
                this->Deallocate();
            }
            this->size = 0;
        }
    }
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};

namespace BSScript {

namespace Internal { class VirtualMachine; }

class Object {
    friend class Internal::VirtualMachine;
private:
    void UnlockForRunning(class Stack* apStack);
    void ClearRefVariables();
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

class Variable {
public:
    ~Variable() { Cleanup(); }
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
private:
    void Cleanup();
    void* pType;
    uint64_t uiValue;
};

class Struct : public BSIntrusiveRefCounted {
    friend class Internal::VirtualMachine;
private:
    void ClearRefVariables();
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    ~Struct();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

class Array : public BSIntrusiveRefCounted {
    friend class Internal::VirtualMachine;
private:
    void ClearRefVariables();
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    ~Array();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

struct StackFrame {
    uint8_t pad_00[0x8];
    StackFrame* pPrevious;      // 0x08
    uint8_t pad_10[0x18];
    Variable kSelf;             // 0x28
};

class Stack : public BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool PopFrame();
    ~Stack();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    uint8_t pad_04[0x5c];
    StackFrame* pTop;                        // 0x60
    uint8_t pad_68[0x38];
    BSTSmartPointer<Stack> spNextStack;      // 0xa0
};

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    virtual ~IFuncCallQuery();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
};

struct FunctionMessage {
    FunctionMessage() : eType(0) {}
    unsigned int eType;
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncQuery;
};

struct SuspendedStack {
    ~SuspendedStack() {}
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMsg);
    virtual bool TryPush(const T& arMsg);
    virtual bool Pop(T& arMsg);
};

struct PendingLatentReturn {
    unsigned int StackID;
    Variable ReturnValue;
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

template <class T>
struct UniquePtr {
    ~UniquePtr() { delete p; }
    T* p;
};

void BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* apThis, unsigned int auiFlags);

class AttachedScript {
public:
    AttachedScript(const AttachedScript& arOther)
    {
        Object* p = arOther.QPtr();
        uiData = reinterpret_cast<uintptr_t>(p);
        if (p) {
            p->IncRef();
        }
        uiData = arOther.uiData;
    }
    ~AttachedScript()
    {
        uiData &= ~static_cast<uintptr_t>(1);
        Object* pObject = reinterpret_cast<Object*>(uiData);
        if (pObject) {
            BSTSmartPointerIntrusiveRefCount::Release(pObject);
        }
    }
    AttachedScript& operator=(const AttachedScript& arOther)
    {
        uintptr_t uiOther = arOther.uiData;
        uiData &= ~static_cast<uintptr_t>(1);
        Object* pOld = reinterpret_cast<Object*>(uiData);
        Object* pNew = reinterpret_cast<Object*>(uiOther & ~static_cast<uintptr_t>(1));
        if (pNew != pOld) {
            if (pNew) {
                pNew->IncRef();
            }
            uiData = reinterpret_cast<uintptr_t>(pNew);
            if (pOld) {
                BSTSmartPointerIntrusiveRefCount::Release(pOld);
            }
        }
        uiData = uiOther;
        return *this;
    }
    Object* QPtr() const { return reinterpret_cast<Object*>(uiData & ~static_cast<uintptr_t>(1)); }

    uintptr_t uiData;
};

}  // namespace Internal
}  // namespace BSScript

template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            BSScript::Internal::BSScript_Internal_AttachedScript_scalar_deleting_dtor(InternalStorage, 0);
        }
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1) {
            if (uiSize == 1) {
                *reinterpret_cast<T*>(InternalStorage) = *reinterpret_cast<const T*>(arOther.InternalStorage);
            } else {
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
            }
        } else {
            if (uiSize == 1) {
                reinterpret_cast<T*>(InternalStorage)->~T();
            }
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }
    unsigned int QSize() const { return uiSize; }
    void Clear();
    T& operator[](unsigned int i) { return QPtr()[i]; }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }

    unsigned int uiSize;
    union {
        T* pExternalStorage;
        unsigned char InternalStorage[8];
    };
};

namespace BSScript {
namespace Internal {

typedef BSTSmallSharedArray<AttachedScript> AttachedScriptList;

template <class K, class V>
struct ScatterTableEntry {
    K key;
    V value;
    ScatterTableEntry* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(const unsigned int& akKey, const BSTSmartPointer<Stack>& akValue);

template <class K, class V>
struct ScatterTable {
    typedef ScatterTableEntry<K, V> Entry;
    uint8_t pad_00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    uint8_t pad_18[0x10];
    Entry* pEntries;           // 0x28

    struct iterator {
        Entry* pCur;
        Entry* pEnd;
        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}
        bool operator!=(const iterator& rhs) const { return pCur != rhs.pCur; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        void GetValue(V& arValue) const
        {
            if (pCur) {
                arValue = pCur->value;
            }
        }
    };
    iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries) {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            for (bool b = true; b;) {
                if (pEntry < pEnd && !pEntry->pNext) {
                    ++pEntry;
                } else {
                    b = false;
                }
            }
        }
        return iterator(pEntry, pEnd);
    }
    iterator end()
    {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }

    template <class Fn>
    void KillTable(Fn* apFunctor, bool abFreeMemory)
    {
        Entry* pEntry = pEntries;
        if (pEntry) {
            unsigned int uiCount = uiCapacity;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    apFunctor(pEntry->key, pEntry->value);
                    {
                        V kTmp;
                        kTmp.pPtr = pEntry->value.pPtr;
                        pEntry->pNext = 0;
                    }
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Free();
            }
        } else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }
    void Free();
    void clear() { KillTable(&BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTSmartPointerIntrusiveRefCount, false); }
};

typedef ScatterTable<unsigned int, BSTSmartPointer<Stack> > StackMap;

struct AttachedEntry {
    uint64_t key;
    AttachedScriptList value;
    AttachedEntry* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_AttachedScript(const uint64_t&, const AttachedScriptList&);
void BSTScatterTableKernel_NoOpFunctor_Internal_EventRelay(const uint64_t&, const void*&);
void BSTScatterTableBase_KillTable_AttachedScript(void* apTable, void (*afn)(const uint64_t&, const AttachedScriptList&), bool abFree);
void BSTScatterTableBase_KillTable_Internal_EventRelay(void* apTable, void (*afn)(const uint64_t&, const void*&), bool abFree);

struct AttachedScriptsMapBase {
    uint8_t pad_00[0x4];
    unsigned int uiCapacity;    // 0x04
    uint8_t pad_08[0x18];
    AttachedEntry* pEntries;    // 0x20

    struct iterator {
        AttachedEntry* pCur;
        AttachedEntry* pEnd;
        iterator(AttachedEntry* apCur, AttachedEntry* apEnd) : pCur(apCur), pEnd(apEnd) {}
        bool operator!=(const iterator& rhs) const { return pCur != rhs.pCur; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        void GetValue(AttachedScriptList& arValue) const
        {
            if (pCur) {
                arValue = pCur->value;
            }
        }
        void SetValue(const AttachedScriptList& arValue)
        {
            if (pCur) {
                pCur->value = arValue;
            }
        }
    };
    iterator begin()
    {
        AttachedEntry* pEntry = 0;
        AttachedEntry* pEnd = 0;
        if (pEntries) {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            for (bool b = true; b;) {
                if (pEntry < pEnd && !pEntry->pNext) {
                    ++pEntry;
                } else {
                    b = false;
                }
            }
        }
        return iterator(pEntry, pEnd);
    }
    iterator end()
    {
        AttachedEntry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }
};

struct EventRelayMapBase {
    uint8_t pad_00[0x28];
};

class CodeTasklet;

class VirtualMachine {
public:
    struct QueuedUnbindRefs {
        ~QueuedUnbindRefs();
        uint8_t pad_00[0x10];
    };

    virtual void DropAllRunningData();

    uint8_t pad_0008[0x228 - 0x8];
    BSSpinLock kFuncQueueLock;                                   // 0x0228
    uint8_t pad_0230[0x8248 - 0x230];
    BSTMessageQueue<FunctionMessage> kFuncMsgQueue;              // 0x8248
    uint8_t pad_8250[0x8270 - 0x8250];
    ::BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;                  // 0x8270
    ::BSTArray<CodeTasklet*, BSTArrayHeapAllocator> VMTaskA;                                     // 0x8288
    unsigned int uiWaitingFunctionMessages;                      // 0x82a0
    uint8_t pad_82a4[0xbd18 - 0x82a4];
    BSSpinLock kSuspendQueueLock;                                // 0xbd18
    BSTMessageQueue<SuspendedStack>* pStacksToResume;            // 0xbd20
    ::BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToResumeOverflow;                // 0xbd28
    BSTMessageQueue<SuspendedStack>* pStacksToSuspend;           // 0xbd30
    ::BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToSuspendOverflow;               // 0xbd38
    BSSpinLock kRunningStacksLock;                               // 0xbd40
    StackMap kAllRunningStacks;                                  // 0xbd48 (+8)
    StackMap kWaitingLatentReturns;                              // 0xbd80 (+8)
    unsigned int uiNextStackID;                                  // 0xbda8
    BSSpinLock kFrozenStacksLock;                                // 0xbdac
    uint8_t pad_bdb4[0x4];
    ::BSTArray<UniquePtr<PendingLatentReturn>, BSTArrayHeapAllocator> PendingLatentReturns;   // 0xbdb8
    BSTSmartPointer<Stack> kFrozenStacksListHead;                // 0xbdd0
    unsigned int uiFrozenStackCount;                             // 0xbdd8
    unsigned int eFreezeState;                                   // 0xbddc
    BSSpinLock kAttachedScriptsLock;                             // 0xbde0
    uint8_t pad_bde8[0x8];
    AttachedScriptsMapBase kAttachedScripts;                     // 0xbdf0
    unsigned int uiNextObjectToClean;                            // 0xbe18
    uint64_t NextAttachedObjToClean;                             // 0xbe20
    ::BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedScripts;         // 0xbe28
    BSSpinLock StructsLock;                                      // 0xbe40
    unsigned int uiNextStructToClean;                            // 0xbe48
    ::BSTArray<BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AllStructs;               // 0xbe50
    BSSpinLock kArraysLock;                                      // 0xbe68
    unsigned int uiNextArrayToClean;                             // 0xbe70
    ::BSTArray<BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kArrays;                   // 0xbe78
    BSSpinLock kObjectResetLock;                                 // 0xbe90
    ::BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kObjectsAwaitingReset;    // 0xbe98
    uint8_t pad_beb0[0xbf78 - 0xbeb0];
    BSSpinLock kQueuedUnbindLock;                                // 0xbf78
    ::BSTArray<QueuedUnbindRefs, BSTArrayHeapAllocator> kQueuedUnbinds;                              // 0xbf80
    BSSpinLock kEventRelayLock;                                  // 0xbf98
    uint8_t pad_bfa0[0x8];
    EventRelayMapBase kEventRelays;                              // 0xbfa8
};

}  // namespace Internal
}  // namespace BSScript

using namespace BSScript;
using namespace BSScript::Internal;

struct FrozenStacksGuard {
    explicit FrozenStacksGuard(BSSpinLock& arLock) : rLock(arLock)
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (rLock.owningThread == uiThread) {
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<uint32_t*>(&rLock.lockCount)));
        } else {
            uint32_t uiSpin = 0;
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&rLock.lockCount)), 1, 0) != 0) {
                do {
                    if (uiSpin < 10000) {
                        ++uiSpin;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&rLock.lockCount)), 1, 0) != 0);
            }
            rLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    ~FrozenStacksGuard() { rLock.Unlock(); }

    BSSpinLock& rLock;
};

void VirtualMachine::DropAllRunningData()
{
    AllocationTagScope kTag(0x12);
    {
        BSAutoLock<BSSpinLock> kLock(kFuncQueueLock);
        FunctionMessage ktemp;
        while (kFuncMsgQueue.Pop(ktemp)) {
        }
        if (kOverflowFuncMsgArray.data) {
            kOverflowFuncMsgArray.DestructItems(0, kOverflowFuncMsgArray.size);
            kOverflowFuncMsgArray.Deallocate();
            kOverflowFuncMsgArray.size = 0;
        }
        uiWaitingFunctionMessages = 0;
        if (VMTaskA.data) {
            VMTaskA.size = 0;
        }
    }
    {
        BSAutoLock<BSSpinLock> kLock(kSuspendQueueLock);
        SuspendedStack ktemp;
        while (pStacksToResume->Pop(ktemp)) {
        }
        ::BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pResumeOverflow = pStacksToResumeOverflow;
        if (pResumeOverflow->data) {
            SuspendedStack* pStack = static_cast<SuspendedStack*>(pResumeOverflow->data);
            unsigned int uiCount = pResumeOverflow->size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pStack->~SuspendedStack();
                ++pStack;
            }
            pResumeOverflow->Deallocate();
            pResumeOverflow->size = 0;
        }
        while (pStacksToSuspend->Pop(ktemp)) {
        }
        pStacksToSuspendOverflow->Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kRunningStacksLock);
        StackMap::iterator it = kAllRunningStacks.begin();
        StackMap::iterator* pIt = &it;
        BSTSmartPointer<Stack> kcurStack;
        while (*pIt != kAllRunningStacks.end()) {
            pIt->GetValue(kcurStack);
            if (kcurStack) {
                for (StackFrame* pFrame = kcurStack->pTop; pFrame;) {
                    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& rObject = pFrame->kSelf.AsObjectReference();
                    if (rObject) {
                        rObject->UnlockForRunning(kcurStack.get());
                    }
                    pFrame = pFrame->pPrevious;
                    kcurStack->PopFrame();
                }
            }
            ++(*pIt);
        }
        kAllRunningStacks.clear();
        kWaitingLatentReturns.clear();
        uiNextStackID = 0;
    }
    {
        FrozenStacksGuard kLock(kFrozenStacksLock);
        Stack* pCur = kFrozenStacksListHead.pPtr;
        if (pCur) pCur->IncRef();
        {
            BSTSmartPointer<Stack> kNext;
            while (pCur) {
                kNext = pCur->spNextStack;
                pCur->spNextStack.reset();
                if (kNext.pPtr != pCur) {
                    Stack* pOld = pCur;
                    if (kNext.pPtr) kNext.pPtr->IncRef();
                    pCur = kNext.pPtr;
                    if (pOld) BSTSmartPointerIntrusiveRefCount::Release(pOld);
                }
            }
            kFrozenStacksListHead.reset();
            uiFrozenStackCount = 0;
            PendingLatentReturns.ClearInline(true);
        }
        if (pCur) BSTSmartPointerIntrusiveRefCount::Release(pCur);
    }
    {
        FrozenStacksGuard kLock(kAttachedScriptsLock);
        AttachedScriptsMapBase& rAttached = kAttachedScripts;
        AttachedScriptsMapBase::iterator it = rAttached.begin();
        AttachedScriptsMapBase::iterator* pIt = &it;
        while (*pIt != rAttached.end()) {
            AttachedScriptList kscriptList;
            pIt->GetValue(kscriptList);
            for (unsigned int i = 0; i < kscriptList.QSize(); ++i) {
                Object* pObject = kscriptList[i].QPtr();
                if (pObject) {
                    pObject->ClearRefVariables();
                }
            }
            kscriptList.Clear();
            pIt->SetValue(kscriptList);
            ++(*pIt);
        }
        BSTScatterTableBase_KillTable_AttachedScript(&rAttached, BSTScatterTableKernel_NoOpFunctor_AttachedScript, false);
        {
            ::BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::iterator it = kDetachedScripts.begin();
            ::BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::iterator end = kDetachedScripts.end();
            ::BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::iterator* pIt = &it;
            for (; *pIt != end; ++(*pIt)) {
                if (**pIt) {
                    (**pIt)->ClearRefVariables();
                }
            }
        }
        kDetachedScripts.Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kObjectResetLock);
        kObjectsAwaitingReset.Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> kLock(StructsLock);
        for (unsigned int i = 0; i < AllStructs.size; ++i) {
            BSTSmartPointer<Struct> kStruct(AllStructs[i]);
            if (kStruct) {
                kStruct->ClearRefVariables();
            }
        }
        AllStructs.Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kArraysLock);
        for (unsigned int i = 0; i < kArrays.size; ++i) {
            BSTSmartPointer<Array> kArray(kArrays[i]);
            if (kArray) {
                kArray->ClearRefVariables();
            }
        }
        kArrays.Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kQueuedUnbindLock);
        kQueuedUnbinds.Clear(true);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kEventRelayLock);
        BSTScatterTableBase_KillTable_Internal_EventRelay(&kEventRelays, BSTScatterTableKernel_NoOpFunctor_Internal_EventRelay, false);
    }
}
