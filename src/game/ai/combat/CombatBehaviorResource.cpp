// Functions of game/ai/combat/CombatBehaviorResource in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/IProcedureTreeExecState.h"
#include "fields/CombatBehaviorAcquireResource.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatBehaviorThread.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorBranch.h"
#include "types/CombatBehaviorResource.h"
#include "shared/Handler.h"

// @f4 0x1410c5770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorResource_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorResource_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorResource_lambda_3917b636_operator_call

// @f4 0x1410c57c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorResource_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorResource_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorResource_lambda_4b841932_operator_call

// @f4 0x1410c58a0  game/ai/combat/CombatBehaviorResource.cpp:29
namespace ns_CombatBehaviorResource_dtor {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatBehaviorResource_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;
void CombatBehaviorController_RemoveResource(uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void BSFixedString_dtor(uint64_t);

void CombatBehaviorResource_dtor(uint64_t *self)

{
  *self = (uint64_t)CombatBehaviorResource_vftable;
  CombatBehaviorController_RemoveResource((uint64_t)(self[2]),(uint64_t)(self));
  if (self[8] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 8));
    *(uint32_t *)(self + 10) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 10));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 8));
  if (self[5] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 5));
    *(uint32_t *)(self + 7) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 7));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 5));
  BSFixedString_dtor((uint64_t)(self + 3));
  *self = (uint64_t)NiRefObject_vftable;
  _InterlockedDecrement((long *)(&NiRefObject_ms_uiObjects));
  return;
}
}   // namespace ns_CombatBehaviorResource_dtor

// @f4 0x1410c5940  game/ai/combat/CombatBehaviorResource.cpp:39
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorResource_AcquireResource {
#define BSTARRAYHEAP_SPECIAL_MEMBERS



template <class First, class Second>
struct BSTTuple
{
    BSTTuple(const First& first, const Second& second) : first(first), second(second) {}

    First first;
    Second second;
};

typedef BSTTuple<unsigned int, CombatBehaviorThread*> ThreadEntry;
typedef BSTArray<ThreadEntry, BSTArrayHeapAllocator> RequestArray;
typedef BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadStack;

extern "C" unsigned int BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Add(ThreadStack* threads, CombatBehaviorThread* const& thread);

// src: PC_PDB_2019 0x1410c5940
class CombatBehaviorResource : public NiRefObject
{
public:
    bool AcquireResource(CombatBehaviorThread* apThread, unsigned int auiPriority, bool abInterrupt);

private:
    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    ThreadStack InterruptedThreadStack;
    RequestArray ThreadArray;
};

inline unsigned int LastIndex(const BSTArrayBase& array)
{
    return array.size - 1;
}

struct RequestView
{
    struct Index
    {
        Index(unsigned int i) : value(i) {}
        unsigned int value;
    };

    explicit RequestView(const RequestArray& requests)
        : data(static_cast<const ThreadEntry*>(requests.QBuffer())) {}

    const ThreadEntry& operator[](Index i) const { return data[i.value]; }

    const ThreadEntry* data;
};

// src: PC_PDB_2019 0x1410c5940
bool CombatBehaviorResource::AcquireResource(CombatBehaviorThread* apThread, unsigned int auiPriority,
                                             bool abInterrupt)
{
    RequestArray& threads = ThreadArray;
    const ThreadEntry request(auiPriority, apThread);
    int insertionIndex = -1;
    int low = 0;
    const unsigned int count = threads.size;
    if (count == 0) {
        insertionIndex = low;
    } else {
        int high = static_cast<int>(count - 1);
        while (low <= high && insertionIndex == -1) {
            const int middle = low + ((high - low) >> 1);
            const ThreadEntry& entry = RequestView(threads)[middle];
            if (request.first <= entry.first) {
                if (entry.first > request.first) {
                    high = middle - 1;
                } else {
                    insertionIndex = middle;
                }
            } else {
                low = middle + 1;
            }
        }
        if (insertionIndex == -1) {
            insertionIndex = low;
        }
    }

    if (insertionIndex != -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&threads);
        if (threads.InsertUninitialized(allocator, threads.QBuffer(), threads.QAllocSize(),
                                        static_cast<unsigned int>(insertionIndex), sizeof(ThreadEntry))) {
            ThreadEntry* entry = static_cast<ThreadEntry*>(threads.QBuffer()) + static_cast<unsigned int>(insertionIndex);
            if (entry) {
                new (entry) ThreadEntry(request.first, request.second);
            }
        }
    }

    if (pOwner && (apThread == pOwner || apThread->CheckParent(pOwner))) {
        return true;
    }

    const RequestView entries(threads);
    if (entries[LastIndex(threads)].second == apThread) {
        if (pOwner) {
            if (!abInterrupt) {
                pOwner->Abort();
            } else {
                pOwner->Suspend();
                BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_Add(&InterruptedThreadStack, pOwner);
                return true;
            }
        } else {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatBehaviorResource_AcquireResource
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1410c5a90  game/ai/combat/CombatBehaviorResource.cpp:72
namespace ns_CombatBehaviorResource_ReleaseResource {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The plain heap block, with its buffer accessor inline.
class BSTArrayInlineHeapAllocator : public BSTArrayHeapAllocator
{
public:
    void* QBuffer() { return data; }
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayInlineHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
    T& Last() { return (*this)[size - 1]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    // a tuple keyed by its second value
    bool operator==(const T2& arSecond) const { return arSecond == second; }

    T1 first;
    T2 second;
};

class CombatBehaviorController;


// src: PC_PDB_2019 (CombatBehaviorThread, 408 bytes; only the child threads are used here)
class CombatBehaviorThread
{
public:
    bool CheckParent(const CombatBehaviorThread* apThread) const;
    bool CheckRelated(const CombatBehaviorThread* apThread) const;
    void Abort();

    char cThreadData[0x148];
    int eStatus;                                                                            // 0x148 STATUS
    char cThreadData2[0x14];
    CombatBehaviorThread* pParentThread;                                                    // 0x160
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<4 * sizeof(CombatBehaviorThread*)> > ChildThreadArray;   // 0x168
};

// src: PC_PDB_2019 (CombatBehaviorResource, 88 bytes)
class CombatBehaviorResource
{
public:
    void ReleaseResource(CombatBehaviorThread* apThread);
    void ClearOwner(CombatBehaviorThread* apThread);

    char cRefObjectData[0x10];                                                              // NiRefObject base
    CombatBehaviorController* pController;                                                  // 0x10
    char cResourceID[8];                                                                    // 0x18 BSFixedString
    CombatBehaviorThread* pOwner;                                                           // 0x20
    BSTArray<CombatBehaviorThread*> InterruptedThreadStack;                                 // 0x28
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*> > ThreadArray;                   // 0x40
};

// src: PC_PDB_2019 0x1410c5a90
void CombatBehaviorResource::ReleaseResource(CombatBehaviorThread* apThread)
{
    const unsigned int uiIndex = ThreadArray.Find(apThread);
    if (uiIndex != (unsigned int)-1)
        ThreadArray.RemoveAt(uiIndex);
    if (pOwner && ThreadArray.GetSize())
    {
        if (pOwner->pParentThread == apThread)
            ClearOwner(pOwner);
        else if (pOwner->eStatus != 2 && (pOwner == apThread || apThread->CheckParent(pOwner)))
        {
            if (!ThreadArray.Last().second->CheckRelated(pOwner))
                pOwner->Abort();
        }
    }
}
}   // namespace ns_CombatBehaviorResource_ReleaseResource

// @f4 0x1410c5ba0  game/ai/combat/CombatBehaviorResource.cpp:98
// Offers a node as the best candidate: unless the top entry of the stack (+0x40, count at +0x50) is blocked (id -1),
// a node accepted by CombatBehaviorResource_AcquireResource (with its key at +0x160) replaces the current best (+0x20) when there is none or
// CombatBehaviorThread_CheckParent doesn't prefer the current one. Returns whether the node is now the best. Real names unknown.

struct Node
{
    bool CombatBehaviorThread_CheckParent(Node* other);

    char unk000[0x160];
    void* key;   // 160
};

struct StackEntry
{
    uint32_t id;      // 00
    uint32_t unk04;   // 04
    void* data;       // 08
};

struct EntryStack
{
    bool empty() const { return size == 0; }
    const StackEntry& back() const { return data[size - 1]; }

    StackEntry* data;   // 00
    uint32_t capacity;           // 08
    uint32_t unk0c;              // 0c
    uint32_t size;               // 10
};

struct Selector
{
    bool Offer(Node* node);
    bool CombatBehaviorResource_AcquireResource(void* key, uint32_t index, bool flag);

    char unk00[0x20];
    Node* best;           // 20
    char unk28[0x40 - 0x28];
    EntryStack stack;     // 40
};

bool Selector::Offer(Node* node)
{
    if (stack.empty() || stack.back().id < 0xffffffff) {
        if (CombatBehaviorResource_AcquireResource(node->key, 0xffffffff, true)) {
            if (!best || !node->CombatBehaviorThread_CheckParent(best))
                best = node;
        }
    }
    return best == node;
}

// @f4 0x1410c5c20  game/ai/combat/CombatBehaviorResource.cpp:108
// src: reasoned
struct Actor
{
    uint8_t unk000[0x160];
    void*   process; // 0x160
};

// src: reasoned
struct Watcher
{
    void CombatBehaviorResource_ForceReleaseResource(Actor* actor);
    void CombatBehaviorResource_ReleaseResource(void* process);

    uint8_t          unk00[0x20];
    Actor* actor; // 0x20
};

// Passes on the actor's process when it is the watched actor.
void Watcher::CombatBehaviorResource_ForceReleaseResource(Actor* other)
{
    if (actor == other)
    {
        CombatBehaviorResource_ReleaseResource(other->process);
    }
}

// @f4 0x1410c5c40  game/ai/combat/CombatBehaviorResource.cpp:116
namespace ns_CombatBehaviorResource_ResetResource {
struct ScriptRequest;
struct ScriptThread;
struct RequestAllocator;
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct PendingRequest
{
    uint32_t stackId;
    ScriptRequest* request;

    explicit PendingRequest(ScriptRequest* pending) : stackId(UINT32_MAX), request(pending) {}
};

struct PendingRequests
{
    PendingRequest* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void Push(ScriptRequest* request);
};

struct RequestAllocator
{
    const void* const* dispatch;
    PendingRequests* array;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, RequestAllocator* allocator,
    uint32_t capacity, uint32_t entrySize);

inline void PendingRequests::Push(ScriptRequest* request)
{
    RequestAllocator allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, capacity, sizeof(PendingRequest));
    if (index != UINT32_MAX)
        new (entries + index) PendingRequest(request);
}

struct CombatBehaviorResource
{
    unsigned char schedulerState[0x20];
    ScriptThread* pOwner;
    ScriptThread** InterruptedThreadStack_pBuffer;
    uint32_t InterruptedThreadStack_iAllocSize;
    uint32_t allocatorFlags;
    uint32_t InterruptedThreadStack_iSize;
    PendingRequests pending;

    bool CombatBehaviorResource_ResetResource(ScriptRequest* request);
};

void CombatBehaviorResource_ClearOwner(CombatBehaviorResource* queue, ScriptThread* activeThread);

bool CombatBehaviorResource::CombatBehaviorResource_ResetResource(ScriptRequest* apThread)
{
    pending.Push(apThread);
    bool wasIdle = InterruptedThreadStack_iSize == 0;
    CombatBehaviorResource_ClearOwner(this, pOwner);
    return wasIdle;
}
}   // namespace ns_CombatBehaviorResource_ResetResource

// @f4 0x1410c5cd0  game/ai/combat/CombatBehaviorResource.cpp:129
namespace ns_CombatBehaviorResource_FinishReset {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The plain heap block, with its buffer accessor inline.
class BSTArrayInlineHeapAllocator : public BSTArrayHeapAllocator
{
public:
    void* QBuffer() { return data; }
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayInlineHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
    T& Last() { return (*this)[size - 1]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    // a tuple keyed by its second value
    bool operator==(const T2& arSecond) const { return arSecond == second; }

    T1 first;
    T2 second;
};

class CombatBehaviorController;

// src: PC_PDB_2019 (CombatBehaviorThread, 408 bytes; only the child threads are used here)
class CombatBehaviorThread
{
public:
    char cThreadData[0x168];
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<4 * sizeof(CombatBehaviorThread*)> > ChildThreadArray;   // 0x168
};

// src: PC_PDB_2019 (CombatBehaviorResource, 88 bytes)
class CombatBehaviorResource
{
public:
    void FinishReset(CombatBehaviorThread* apThread);

    char cRefObjectData[0x10];                                                              // NiRefObject base
    CombatBehaviorController* pController;                                                  // 0x10
    char cResourceID[8];                                                                    // 0x18 BSFixedString
    CombatBehaviorThread* pOwner;                                                           // 0x20
    BSTArray<CombatBehaviorThread*> InterruptedThreadStack;                                 // 0x28
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*> > ThreadArray;                   // 0x40
};

// src: PC_PDB_2019 0x1410c5cd0
void CombatBehaviorResource::FinishReset(CombatBehaviorThread* apThread)
{
    const unsigned int uiIndex = ThreadArray.Find(apThread);
    if (uiIndex != (unsigned int)-1)
        ThreadArray.RemoveAt(uiIndex);
    if (!pOwner && ThreadArray.GetSize())
        pOwner = ThreadArray.Last().second->ChildThreadArray[0];
}
}   // namespace ns_CombatBehaviorResource_FinishReset

// @f4 0x1410c5da0  game/ai/combat/CombatBehaviorResource.cpp:143
namespace ns_CombatBehaviorResource_ChangePriority {
// src: PC_PDB_2019 CombatBehaviorThread
struct CombatBehaviorThread;

// src: PC_PDB_2019 0x1410c7d50 (CombatBehaviorThread::CheckParent)
bool CombatBehaviorThread_CheckParent(const CombatBehaviorThread* apThis, const CombatBehaviorThread* apThread);

struct ThreadEntry {
    uint32_t uiPriority;
    CombatBehaviorThread* pThread;
};

struct LocalThreadArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ThreadEntry& operator[](uint32_t auiIndex) {
        ThreadEntry* const pEntries = static_cast<ThreadEntry*>(allocator.data);
        return pEntries[auiIndex];
    }
};

// src: RTTI
class CombatBehaviorResource {
public:
    uint32_t ChangePriority(const CombatBehaviorThread& arThread, uint32_t auiPriority);

    char pad00[0x40];
    LocalThreadArray ThreadArray;
};

// src: PC_PDB_2019 0x1410c5da0
uint32_t CombatBehaviorResource::ChangePriority(const CombatBehaviorThread& arThread, uint32_t auiPriority)
{
    const uint32_t uiCount = ThreadArray.base.size;
    const uint32_t uiLast = uiCount - 1;
    uint32_t uiOld = 0;
    if (uiCount != 0) {
        if (CombatBehaviorThread_CheckParent(&arThread, ThreadArray[uiLast].pThread)
            && (uiLast == 0 || ThreadArray[uiLast - 1].uiPriority <= auiPriority)) {
            uiOld = ThreadArray[uiLast].uiPriority;
            ThreadArray[uiLast].uiPriority = auiPriority;
        }
    }
    return uiOld;
}
}   // namespace ns_CombatBehaviorResource_ChangePriority

// @f4 0x1410c5e40  game/ai/combat/CombatBehaviorResource.cpp:160
namespace ns_CombatBehaviorResource_SetOwner {
extern "C" bool CombatBehaviorThread_CheckParent(void* self, void* arg);


extern "C" void CombatBehaviorResource_SetOwner(CombatBehaviorResource* self, CombatBehaviorThread* apThread)
{
    void* existing = self->pOwner;
    if (existing != nullptr) {
        if (CombatBehaviorThread_CheckParent(apThread, existing)) {
            return;
        }
    }
    self->pOwner = apThread;
}
}   // namespace ns_CombatBehaviorResource_SetOwner

// @f4 0x1410c5e80  game/ai/combat/CombatBehaviorResource.cpp:169
namespace ns_CombatBehaviorResource_ClearOwner {
struct Entry_CombatBehaviorResource_ClearOwner { void* first; void* second; };

void CombatBehaviorThread_Unsuspend(void* n);
bool CombatBehaviorThread_CheckRelated(void* n, void* x);
void CombatBehaviorThread_Abort(void* n);
void CombatBehaviorThread_Resume(void* x);

template <class T>
struct Arr_CombatBehaviorResource_ClearOwner
{
    T* data;
    uint32_t cap;
    uint32_t pad2;
    uint32_t size;
    uint32_t pad3;
    bool empty() const { return size == 0; }
    T& back() { return data[size - 1]; }
};

class CombatBehaviorThread;
struct CombatBehaviorResource
{
    char pad0[0x20];
    void* pOwner;                                  // 0x20
    Arr_CombatBehaviorResource_ClearOwner<void*> stack;                 // 0x28 (data,cap,size at 0x38)
    Arr_CombatBehaviorResource_ClearOwner<Entry_CombatBehaviorResource_ClearOwner> entries; // 0x40

    void CombatBehaviorResource_ClearOwner(CombatBehaviorThread* item);
};

void CombatBehaviorResource::CombatBehaviorResource_ClearOwner(CombatBehaviorThread* apThread)
{
    if (apThread == pOwner)
    {
        pOwner = 0;
        if (!entries.empty())
        {
            void* x = entries.back().second;
            if (!stack.empty())
            {
                pOwner = stack.back();
                CombatBehaviorThread_Unsuspend(pOwner);
                if (!CombatBehaviorThread_CheckRelated(pOwner, x))
                    CombatBehaviorThread_Abort(pOwner);
                --stack.size;
            }
            else
            {
                CombatBehaviorThread_Resume(x);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorResource_ClearOwner

// @f4 0x1410c5f10  game/ai/combat/CombatBehaviorResource.cpp:198
namespace ns_CombatBehaviorResource_SaveGame {

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};



// src: PC_PDB_2019 (CombatBehaviorResource)
class CombatBehaviorResource : public NiRefObject
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    __forceinline uint32_t OwnerThreadID() const { uint32_t id; if (pOwner) id = pOwner->uiThreadID; else id = (uint32_t)-1; return id; }

    CombatBehaviorController* pController;                                  // 10
    BSFixedString ResourceID;                                               // 18
    CombatBehaviorThread* pOwner;                                           // 20
    BSTArray<CombatBehaviorThread*> InterruptedThreadStack;                 // 28
    BSTArray<BSTTuple<uint32_t, CombatBehaviorThread*> > ThreadArray;      // 40
};

// src: PC_PDB_2019 0x1410c5f10
void CombatBehaviorResource::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t uiownerThreadID = OwnerThreadID();
    apSaveGameBuffer->Write(uiownerThreadID);
    {
        const BSTArray<CombatBehaviorThread*>* threads = &InterruptedThreadStack;
        const uint32_t count = threads ? InterruptedThreadStack.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t uithreadID = (*threads)[i]->uiThreadID;
            apSaveGameBuffer->Write(uithreadID);
        }
    }
    {
        const BSTArray<BSTTuple<uint32_t, CombatBehaviorThread*> >* threads = &ThreadArray;
        const uint32_t count = threads ? ThreadArray.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const BSTTuple<uint32_t, CombatBehaviorThread*>& entry = (*threads)[i];
            apSaveGameBuffer->Write(entry.first);
            uint32_t uithreadID = entry.second->uiThreadID;
            apSaveGameBuffer->Write(uithreadID);
        }
    }
}
}   // namespace ns_CombatBehaviorResource_SaveGame

// @f4 0x1410c6090  game/ai/combat/CombatBehaviorResource.cpp:218
namespace ns_CombatBehaviorResource_LoadGame {
// src: symbol map (BSTArrayHeapAllocator::Allocate)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: symbol map (BSTArrayHeapAllocator::Reallocate)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count)
    {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool allocated;
            if (capacity == 0)
                allocated = BSTArrayHeapAllocator_Allocate(this, count, sizeof(T));
            else
                allocated = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    // BSTArray::RemoveAt, inlined.  src: reasoned name
    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    T& back() const { return (*this)[size - 1]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


// out of line in the game (symbol map)
template <>
bool BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator>::SetSize(uint32_t count);





// src: PC_PDB_2019
class CombatBehaviorResource : public NiRefObject
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    CombatBehaviorController* pController;                                              // 10
    BSFixedString ResourceID;                                                           // 18
    CombatBehaviorThread* pOwner;                                                       // 20
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;      // 28
    BSTArray<BSTTuple<uint32_t, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray; // 40
};

// src: PC_PDB_2019 0x1410c6090
void CombatBehaviorResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uiownerThreadID = (uint32_t)-1;
    apLoadGameBuffer->LoadDataEndian(&uiownerThreadID, sizeof(uiownerThreadID), sizeof(uiownerThreadID));
    pOwner = uiownerThreadID != (uint32_t)-1 ? pController->GetThread(uiownerThreadID) : 0;

    uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    InterruptedThreadStack.SetSize(uicount);
    for (uint32_t i = 0; i < uicount; ++i) {
        CombatBehaviorThread*& pThread = InterruptedThreadStack[i];
        uint32_t uithreadID = 0;
        apLoadGameBuffer->LoadDataEndian(&uithreadID, sizeof(uithreadID), sizeof(uithreadID));
        pThread = pController->GetThread(uithreadID);
        if (!pThread) {
            InterruptedThreadStack.RemoveAt(i);
            --uicount;
            --i;
        }
    }

    uint32_t uiarraySize = apLoadGameBuffer->LoadVariableSizedValue();
    ThreadArray.SetSize(uiarraySize);
    for (uint32_t i = 0; i < uiarraySize; ++i) {
        BSTTuple<uint32_t, CombatBehaviorThread*>& entry = ThreadArray[i];
        apLoadGameBuffer->LoadDataEndian(&entry.first, sizeof(entry.first), sizeof(entry.first));
        uint32_t uithreadID = 0;
        apLoadGameBuffer->LoadDataEndian(&uithreadID, sizeof(uithreadID), sizeof(uithreadID));
        entry.second = pController->GetThread(uithreadID);
        if (!entry.second) {
            ThreadArray.RemoveAt(i);
            --uiarraySize;
            --i;
        }
    }

    if (ThreadArray.size && !pOwner)
        ThreadArray.back().second->Resume();
}
}   // namespace ns_CombatBehaviorResource_LoadGame

// @f4 0x1410c62f0  game/ai/combat/CombatBehaviorResource.cpp:246
namespace ns_CombatBehaviorAcquireResource_ctor_CombatBehaviorResource {
struct CombatBehaviorAcquireResource
{
    uint64_t spResource;
    uint64_t unknown008;
    uint64_t pChildThread;
};

CombatBehaviorAcquireResource* CombatBehaviorAcquireResource_ctor_CombatBehaviorResource(CombatBehaviorAcquireResource* object)
{
    object->spResource = 0;
    object->unknown008 = 0;
    object->pChildThread = 0;
    return object;
}
}   // namespace ns_CombatBehaviorAcquireResource_ctor_CombatBehaviorResource

// @f4 0x1410c6310  game/ai/combat/CombatBehaviorResource.cpp:254
namespace ns_CombatBehaviorAcquireResource_ctor_BSFixedString {
// src: PC_PDB_2019 0x1410c6310 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;
bool CombatBehaviorController_GetResource(uint8_t*, uint8_t*, uint8_t*);

uint64_t CombatBehaviorAcquireResource_ctor_BSFixedString(uint8_t* self, uint64_t arResourceID, uint32_t auiPriority, uint32_t aFlags)
{
    *(uint64_t*)(self) = (uint64_t)0;
    ((uint32_t*)(self + 0x8))[0] = auiPriority;
    *(uint64_t *)&((fields::CombatBehaviorAcquireResource *)self)->pChildThread = (uint64_t)0;
    *(uint32_t *)&((fields::CombatBehaviorAcquireResource *)self)->Flags_Flags = aFlags;
    CombatBehaviorController_GetResource((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)CombatBehaviorController_pCurrentThread + 0x158), (uint8_t*)arResourceID, self);
    return (uint64_t)self;
}
}   // namespace ns_CombatBehaviorAcquireResource_ctor_BSFixedString

// @f4 0x1410c63f0  game/ai/combat/CombatBehaviorResource.cpp:266
namespace ns_CombatBehaviorAcquireResource_Enter {
class CombatBehaviorThread; // src: PC_PDB_2019 callee signatures

// src: reasoned from the resource's priority-ordered thread requests
struct CombatResourceRequest {
    unsigned int priority;
    CombatBehaviorThread* thread;
};

// src: PC_PDB_2019 callee signatures
class CombatBehaviorResource {
public:
    bool AcquireResource(CombatBehaviorThread* thread, unsigned int priority, bool queue);

    CombatBehaviorThread* GetOwner() const
    {
        if (!requests.Empty()) {
            return requests.Back().thread;
        }
        return nullptr;
    }

private:
    // The prefix contains resource state outside the request list.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    // src: PC_PDB_2019 array methods
    struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool Empty() const { return size == 0; }
        const CombatResourceRequest& Back() const
        {
            return static_cast<const CombatResourceRequest*>(data)[size - 1];
        }
    };
    BSTTupleUintCombatBehaviorThreadArray requests;
};

// src: PC_PDB_2019 callee signatures
class CombatBehaviorThread {
public:
    void SetFailed(bool failed);
    void Ascend();

    // Thread state preceding the flags.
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
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    // src: reasoned name for the flag set while waiting for a resource
    enum { WaitingForResource = 1 };
    unsigned int flags;
};


// src: PC_PDB_2019 layout
template <class T>
class CombatFlagsT {
public:
    bool IsSet(unsigned int bit) const { return ((static_cast<unsigned int>(flags) >> bit) & 1) != 0; }

private:
    T flags;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 layout
class CombatBehaviorAcquireResource {
public:
    void Enter();

private:
    // src: reasoned from the acquisition and owner checks
    enum { QueueRequest, RequireOtherOwner };
    NiPointer<CombatBehaviorResource> spResource;
    unsigned int uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

// src: PC_PDB_2019 0x1410c63f0
void CombatBehaviorAcquireResource::Enter()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (spResource->AcquireResource(thread, uiPriority, Flags.IsSet(QueueRequest))) {
        return;
    }
    if (!Flags.IsSet(QueueRequest) &&
        (!Flags.IsSet(RequireOtherOwner) || spResource->GetOwner() == thread)) {
        thread->flags |= CombatBehaviorThread::WaitingForResource;
    } else {
        CombatBehaviorThread* failedThread = CombatBehaviorController_pCurrentThread;
        failedThread->SetFailed(true);
        failedThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorAcquireResource_Enter

// @f4 0x1410c64b0  game/ai/combat/CombatBehaviorResource.cpp:279
namespace ns_CombatBehaviorAcquireResource_Update {
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;     // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

template <class T> class CombatFlagsT
{
public:
    // Operation names inferred from flag use.
    void Clear(T bits) { Flags &= ~bits; }
    bool Any(T bits) const { return (Flags & bits) != 0; }
    void Set(T bits) { Flags |= bits; }
    T Flags;
};


template <class T, class U> struct BSTTuple { T first; U second; };
template <class T, unsigned N> class BSTSmallArray
{
public:
    unsigned uiCapacity;
    union {
        T* pHeapBuffer;
        char localBuffer[sizeof(T) * N]; // inline element storage
    };
    BSTArrayBase base;
};

class CombatBehaviorThread
{
public:
    ~CombatBehaviorThread();
    void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }
    void Ascend();
    void SetFailed(bool);
    bool CheckParent(const CombatBehaviorThread*) const;

    // ObjectPtr member names inferred from context access.
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned uiStackPosition;
    };
    enum STATUS { kFailed = 1, kStatus2 = 2 }; // names inferred
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

namespace BSStringPool { struct Entry; }
class CombatBehaviorResource : public NiRefObject
{
public:
    void ClearOwner(CombatBehaviorThread*);
    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
};

template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class CombatBehavior
{
protected:
    CombatBehaviorThread* CreateChildThread(unsigned, bool) const;
};
class CombatBehaviorBranch : public CombatBehavior {};
class CombatBehaviorAcquireResource : public CombatBehaviorBranch
{
public:
    void Update();
    NiPointer<CombatBehaviorResource> spResource;
    unsigned uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

// src: PC_PDB_2019 0x1410c64b0
void CombatBehaviorAcquireResource::Update()
{
    CombatBehaviorThread* current = CombatBehaviorController_pCurrentThread;
    if (pChildThread)
    {
        if (pChildThread->eStatus == CombatBehaviorThread::kStatus2)
        {
            spResource->ClearOwner(pChildThread);
            delete pChildThread;
            pChildThread = 0;
            Flags.Clear(0x80000000);
            if (Flags.Any(5))
            {
                CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
                thread->SetFailed(true);
                thread->Ascend();
                return;
            }
        }
        else
        {
            if (pChildThread->eStatus == CombatBehaviorThread::kFailed)
                current->SetFailed(true);
            CombatBehaviorController_pCurrentThread->Ascend();
            return;
        }
    }
    else
    {
        pChildThread = CreateChildThread(0, true);
        CombatBehaviorResource* resource = spResource.m_pObject;
        CombatBehaviorThread* child = pChildThread;
        if (!resource->pOwner || !child->CheckParent(resource->pOwner))
            resource->pOwner = child;
        Flags.Set(0x80000000);
    }
    current->Flags.Set(1);
}
}   // namespace ns_CombatBehaviorAcquireResource_Update

// @f4 0x1410c65f0  game/ai/combat/CombatBehaviorResource.cpp:316
namespace ns_CombatBehaviorAcquireResource_Exit {
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
void CombatBehaviorResource_ReleaseResource(void* obj, void* context);
void ForwardWithThreadContext(void** self) { CombatBehaviorResource_ReleaseResource(*self, CombatBehaviorController_pCurrentThread); }
}   // namespace ns_CombatBehaviorAcquireResource_Exit

// @f4 0x1410c6620  game/ai/combat/CombatBehaviorResource.cpp:322
namespace ns_CombatBehaviorAcquireResource_Abort {
// Thread-local combat state; its layout is known by offset from the engine's usage.
struct CombatBehaviorThread
{
    char padding[0x138];
    CombatBehaviorTreeNode* pCurrentNode;          // +0x138
    char padding2[0x10];        // +0x140
    uint32_t Flags;             // +0x150
};

// Owner object holding a pointer to the thread data at +0x10.
struct CombatBehaviorAcquireResource
{
    char padding[0x10];
    CombatBehaviorThread* pChildThread;     // +0x10
    void Abort();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Abort(CombatBehaviorThread* data);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* data);

void CombatBehaviorAcquireResource::Abort()
{
    CombatBehaviorThread* data = pChildThread;
    if (data != nullptr && data->pCurrentNode != nullptr)
    {
        CombatBehaviorThread_Abort(data);
        CombatBehaviorController_pCurrentThread->Flags |= 1;
    }
    else
    {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorAcquireResource_Abort

// @f4 0x1410c66a0  game/ai/combat/CombatBehaviorResource.cpp:335
namespace ns_CombatBehaviorAcquireResource_SaveGame {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BGSSaveGameBuffer_SaveString(void* self, void* a, uint32_t b);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void CombatFlagsT_int_SaveGame(void* self, void* dst);
extern "C" void CombatBehaviorThread_Save(void* self, void* src);

class CombatBehaviorThread;
struct CombatBehaviorAcquireResource {
    CombatBehaviorResource* spResource;
    uint32_t uiPriority;
    uint32_t Flags;
    CombatBehaviorThread* pChildThread;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorAcquireResource_SaveGame(CombatBehaviorAcquireResource* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    void* r = BSFixedString_QString(reinterpret_cast<uint8_t*>(self->spResource) + 0x18);
    BGSSaveGameBuffer_SaveString(apSaveGameBuffer, r, 0);

    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    uint32_t v = self->uiPriority;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = v;
    apSaveGameBuffer->iBufferPosition = idx;

    CombatFlagsT_int_SaveGame(&self->Flags, apSaveGameBuffer);
    if (self->Flags & 0x80000000U) {
        CombatBehaviorThread_Save(apSaveGameBuffer, self->pChildThread);
    }
}
}   // namespace ns_CombatBehaviorAcquireResource_SaveGame

// @f4 0x1410c6860  game/ai/combat/CombatBehaviorResource.cpp:373
namespace ns_CombatBehaviorResetResource_ctor {
uint64_t CombatBehaviorController_GetResource(uint64_t, uint64_t, uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorResetResource_ctor(uint64_t self, uint64_t arResourceID)
{
    *reinterpret_cast<uint64_t*>(self) = 0;
    const uint64_t value411 = CombatBehaviorController_pCurrentThread;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value411 + 0x158);
    CombatBehaviorController_GetResource(value481, arResourceID, self);
    return self;
}
}   // namespace ns_CombatBehaviorResetResource_ctor

// @f4 0x1410c68b0  game/ai/combat/CombatBehaviorResource.cpp:380
namespace ns_CombatBehaviorResetResource_Enter {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern bool CombatBehaviorResource_ResetResource(uint64_t, uint64_t);

void CombatBehaviorResetResource_Enter(uint64_t *self)
{
  char resetResource;
  uint32_t *value1;

  resetResource = (char)CombatBehaviorResource_ResetResource((uint64_t)(*self), (uint64_t)(*(int64_t *)&CombatBehaviorController_pCurrentThread));
  if (resetResource == '\0') {
    value1 = (uint32_t *)(*(int64_t *)&CombatBehaviorController_pCurrentThread + 0x150);
    *value1 = *value1 | 1;
  }
  return;
}
}   // namespace ns_CombatBehaviorResetResource_Enter

// @f4 0x1410c6900  game/ai/combat/CombatBehaviorResource.cpp:387
struct LoadContext;

extern __declspec(thread) LoadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(LoadContext* context);

void CombatBehaviorResetResource_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x1410c6930  game/ai/combat/CombatBehaviorResource.cpp:393
namespace ns_CombatBehaviorResetResource_Exit {
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
void CombatBehaviorResource_FinishReset(void* obj, void* context);
void ForwardWithThreadContext(void** self) { CombatBehaviorResource_FinishReset(*self, CombatBehaviorController_pCurrentThread); }
}   // namespace ns_CombatBehaviorResetResource_Exit

// @f4 0x1410c6960  game/ai/combat/CombatBehaviorResource.cpp:401
namespace ns_CombatBehaviorResetResource_SaveGame {
struct CombatBehaviorResetResource;

struct CombatBehaviorResetResource
{
	unsigned __int64 spResource;
    void SaveGame(unsigned __int64 auiArg1);
};

unsigned __int64 BSFixedString_QString(unsigned __int64);
void BGSSaveGameBuffer_SaveString(unsigned __int64, unsigned __int64, unsigned int);

void CombatBehaviorResetResource::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	unsigned __int64 string = BSFixedString_QString(spResource + 0x18);
	BGSSaveGameBuffer_SaveString(apSaveGameBuffer, string, 0);
}
}   // namespace ns_CombatBehaviorResetResource_SaveGame

// @f4 0x1410c6a10  game/ai/combat/CombatBehaviorResource.cpp:424
namespace ns_CombatBehaviorChangeResourcePriority_ctor {
struct VariableKey;
struct CombatBehaviorChangeResourcePriority;

struct VariableTable {
    void CombatBehaviorController_GetResource(const VariableKey& key, CombatBehaviorChangeResourcePriority* ref);
};

struct BehaviorThread {
    VariableTable* GetTable() { return *reinterpret_cast<VariableTable**>(reinterpret_cast<uint8_t*>(this) + 0x158); }
};

extern __declspec(thread) BehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorResource;
struct CombatBehaviorChangeResourcePriority {
    void* spResource;
    uint32_t uiPriority;
    uint32_t uiPreviousPriority;


    CombatBehaviorChangeResourcePriority* CombatBehaviorChangeResourcePriority_ctor(const VariableKey& key, uint32_t variableType);
};

// Initialises the reference and binds it to the named variable of the running behavior thread.
CombatBehaviorChangeResourcePriority* CombatBehaviorChangeResourcePriority::CombatBehaviorChangeResourcePriority_ctor(const VariableKey& arResourceID, uint32_t auiPriority)
{
    void** slot = &spResource;
    *slot = 0;
    uiPriority = auiPriority;
    uiPreviousPriority = 0;
    CombatBehaviorController_pCurrentThread->GetTable()->CombatBehaviorController_GetResource(arResourceID, this);
    return this;
}
}   // namespace ns_CombatBehaviorChangeResourcePriority_ctor

// @f4 0x1410c6a60  game/ai/combat/CombatBehaviorResource.cpp:431
namespace ns_CombatBehaviorChangeResourcePriority_Enter {
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

extern int CombatBehaviorResource_ChangePriority(void*, void*, uint32_t);
extern void CombatBehaviorThread_Descend_uint(void*, int);
extern void CombatBehaviorThread_SetFailed(void*, bool);
extern void CombatBehaviorThread_Ascend(void*);

// Stand-in (Q5 flagged until include/ has the class).
class CombatBehaviorResource;
class CombatBehaviorChangeResourcePriority {
public:
    CombatBehaviorResource* spResource;          // +0x00
    uint32_t uiPriority;       // +0x08
    int uiPreviousPriority;            // +0x0c

    void CombatBehaviorChangeResourcePriority_Enter();
};

void CombatBehaviorChangeResourcePriority::CombatBehaviorChangeResourcePriority_Enter()
{
    uiPreviousPriority = CombatBehaviorResource_ChangePriority(spResource, CombatBehaviorController_pCurrentThread, uiPriority);
    if (uiPreviousPriority != 0) {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, 0);
    } else {
        void* v = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(v, true);
        CombatBehaviorThread_Ascend(v);
    }
}
}   // namespace ns_CombatBehaviorChangeResourcePriority_Enter

// @f4 0x1410c6ae0  game/ai/combat/CombatBehaviorResource.cpp:442
namespace ns_CombatBehaviorChangeResourcePriority_Exit {

class CombatBehaviorResource
{
public:
    unsigned int ChangePriority(const CombatBehaviorThread& thread, unsigned int priority);
};


extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorChangeResourcePriority : public CombatBehaviorBranch
{
public:
    void Exit();
    CombatBehaviorResource* spResource;
    unsigned int uiPriority;
    unsigned int uiPreviousPriority;
};

// src: PC_PDB_2019 0x1410c6ae0
void CombatBehaviorChangeResourcePriority::Exit()
{
    if (uiPreviousPriority)
        spResource->ChangePriority(*CombatBehaviorController_pCurrentThread, uiPreviousPriority);
}
}   // namespace ns_CombatBehaviorChangeResourcePriority_Exit

// @f4 0x1410c6b20  game/ai/combat/CombatBehaviorResource.cpp:452
namespace ns_CombatBehaviorChangeResourcePriority_SaveGame {
struct BGSSaveFormBuffer
{
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

const char* BSFixedString_QString(void* str);
void BGSSaveGameBuffer_SaveString(BGSSaveFormBuffer* writer, const char* str, int flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);

struct CombatBehaviorResource
{
    char pad00[0x18];
    char name[8];               // 0x18
};

struct CombatBehaviorChangeResourcePriority
{
    CombatBehaviorResource* owner;     // 0x00
    uint32_t uiPriority;           // 0x08
    uint32_t uiPreviousPriority;           // 0x0c

    void CombatBehaviorChangeResourcePriority_SaveGame(BGSSaveFormBuffer* writer);
};

void CombatBehaviorChangeResourcePriority::CombatBehaviorChangeResourcePriority_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(owner->name), 0);
    uint32_t a = uiPriority;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(uint32_t*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = a;
    apSaveGameBuffer->iBufferPosition = newSize;
    uint32_t b = uiPreviousPriority;
    newSize += 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(uint32_t*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = b;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorChangeResourcePriority_SaveGame

// @f4 0x1410c6bc0  game/ai/combat/CombatBehaviorResource.cpp:464
namespace ns_CombatBehaviorChangeResourcePriority_LoadGame {
struct SaveStream;
struct Owner { char pad[0x158]; void* handler; };
struct Thread;

void BSFixedString_ctor(BSFixedString* key);
void BSFixedString_dtor(BSFixedString* key);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(SaveStream* stream, BSFixedString* key);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* buffer, uint32_t size, uint32_t elementSize);

void CombatBehaviorController_GetResource(Handler* h, BSFixedString* key, void* obj);

struct ThreadCtx { char pad[0x158]; Handler* handler; };
extern __declspec(thread) ThreadCtx* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorChangeResourcePriority {
    void CombatBehaviorChangeResourcePriority_LoadGame(SaveStream* stream);
    char pad[8];
    float uiPriority;
    float uiPreviousPriority;
};

void CombatBehaviorChangeResourcePriority::CombatBehaviorChangeResourcePriority_LoadGame(SaveStream* apLoadGameBuffer)
{
    BSFixedString resourceID;
    BSFixedString_ctor(&resourceID);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &resourceID);
    CombatBehaviorController_GetResource(CombatBehaviorController_pCurrentThread->handler, &resourceID, this);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiPriority, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiPreviousPriority, 4, 4);
    BSFixedString_dtor(&resourceID);
}
}   // namespace ns_CombatBehaviorChangeResourcePriority_LoadGame

// @f4 0x1410c6c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorResource_lambda_de2ae3fa_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorResource_lambda_de2ae3fa_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorResource_lambda_de2ae3fa_operator_call

// @f4 0x1410c6cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorResource_lambda_e9ba6685_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorResource_lambda_e9ba6685_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorResource_lambda_e9ba6685_operator_call

// @f4 0x1410c6d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorResource_lambda_b6ee7851_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorResource_lambda_b6ee7851_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorResource_lambda_b6ee7851_operator_call

// @f4 0x1410c6da0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorResource_lambda_b6ee7851_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorResource_lambda_b6ee7851_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorResource_lambda_b6ee7851_helper_func_cdecl

// @f4 0x1410c6df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorResource_lambda_7ab95d23_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorResource_lambda_7ab95d23_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorResource_lambda_7ab95d23_operator_call

// @f4 0x1410c6e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorResource_lambda_7ab95d23_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorResource_lambda_7ab95d23_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorResource_lambda_7ab95d23_helper_func_cdecl

// @f4 0x1410c6ea0  bscore/BSTArray.inl:641
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int BSTArray_Add_CombatBehaviorThread(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	}
	}
	return r0;
}

// @f4 0x1410c6fb0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_CombatBehaviorResource {

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted_CombatBehaviorThread(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x1410c6fb0
template unsigned int FindFirstGreaterEqualSorted_CombatBehaviorThread<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace ns_FindFirstGreaterEqualSorted_CombatBehaviorResource

// @f4 0x1410c7030  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_CombatBehaviorThread_TupleUtils_FirstObjectSortingFunctor_bool {


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct FirstObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
        {
            if (a.first > b.first)
                return 1;
            if (b.first > a.first)
                return -1;
            return 0;
        }
    };
}

typedef BSTTuple<unsigned int, CombatBehaviorThread* > KnowledgeTuple;
typedef TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread* > KnowledgeFunctor;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x1410c7030
template <>
unsigned int FindFirstGreaterEqualSorted<KnowledgeTuple, KnowledgeFunctor, BSTArrayHeapAllocator, KnowledgeTuple>(const BSTArray<KnowledgeTuple, BSTArrayHeapAllocator>& arArray, const KnowledgeTuple& arKey, const KnowledgeFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_CombatBehaviorThread_TupleUtils_FirstObjectSortingFunctor_bool

// @f4 0x1410c70d0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_CombatBehaviorThread {
struct Entry {
    uint64_t a;
    uint64_t b;
};

struct Arr {
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

bool RemoveFirstEqual_CombatBehaviorThread(Arr* arArray, const uint64_t* arValue) {
    uint32_t size = arArray->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (*arValue == arArray->data[i].b) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (arArray->base.size == 1) {
            if (arArray->data) {
                arArray->base.size = 0;
            }
        } else {
            arArray->base.MoveItems(arArray->data, (uint32_t)idx, (uint32_t)idx + 1, arArray->base.size - (uint32_t)idx - 1, sizeof(Entry));
            arArray->base.size--;
        }
    }
    return idx != -1;
}
}   // namespace ns_RemoveFirstEqual_CombatBehaviorThread

// @f4 0x1410c7170  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_CombatBehaviorThread {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_CombatBehaviorThread(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert_CombatBehaviorThread(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_CombatBehaviorThread(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_CombatBehaviorThread(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_Insert_CombatBehaviorThread(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_CombatBehaviorThread

// @f4 0x1410c71b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_ctor_CombatBehaviorResource {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_ctor_CombatBehaviorResource(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_ctor_CombatBehaviorResource

// @f4 0x1410c71d0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_CombatBehaviorThread: construct the array allocator and base, then return it.
void* BSTArray_ctor_CombatBehaviorThread(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410c7240  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CombatBehaviorThread {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_CombatBehaviorThread();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintCombatBehaviorThreadArray::BSTArray_dtor_CombatBehaviorThread()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_CombatBehaviorThread

// @f4 0x1410c72d0
namespace ns_CombatBehaviorResource_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorResource;

void CombatBehaviorResource_dtor(CombatBehaviorResource* object);  // CombatBehaviorResource's destructor

// src: RTTI (slot 0 of CombatBehaviorResource's vtable, .?AVCombatBehaviorResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorResource* object, unsigned int flags)
{
    CombatBehaviorResource_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorResource_scalar_deleting_dtor

// @f4 0x1410c7330  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_uint_CombatBehaviorThread {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintCombatBehaviorThreadArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,CombatBehaviorThread*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_uint_CombatBehaviorThread

// @f4 0x1410c7370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CombatBehaviorThread {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintCombatBehaviorThreadArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatBehaviorThread

// @f4 0x1410c73d0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_CombatBehaviorThread {
struct Item16
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct HeapPointerArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert_CombatBehaviorThread(HeapPointerArray* array, uint32_t aiIndex, const Item16* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->count, allocator, static_cast<void**>(array->data),
                                  array->capacity, aiIndex, sizeof(Item16));
    if (inserted)
    {
        Item16* slot = static_cast<Item16*>(array->data) + aiIndex;
        if (slot != 0)
        {
            slot->unk00 = aValue->unk00;
            slot->unk08 = aValue->unk08;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_Insert_CombatBehaviorThread

// @f4 0x1410c7450  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_CombatBehaviorThread {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_CombatBehaviorThread(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_CombatBehaviorThread(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatBehaviorThread

// @f4 0x1410c7490  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CombatBehaviorThread {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintCombatBehaviorThreadArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<uint,CombatBehaviorThread*>) */);
}
}   // namespace ns_BSTArray_MoveItems_CombatBehaviorThread

// @f4 0x1410c7500  bscore/BSTArray.inl:1040
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_Remove_CombatBehaviorThread(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x1410c7570  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_CombatBehaviorThread {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,bool>,BSTArrayHeapAllocator>::SetSize(uint) (0x1400dd3a0); the declarations below are named after that copy's types.

struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize_CombatBehaviorThread(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::BSTArray_SetSize_CombatBehaviorThread(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_CombatBehaviorThread

// @f4 0x142abbcf0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorResource {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorResource();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorResource() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorResource);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorResource

// @f4 0x142abbd20  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorResource()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abbd30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorResource {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorResource();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorResource()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorResource);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorResource

// @f4 0x142abbd40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource

// @f4 0x142abbd50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource

// @f4 0x142abbd60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorResource {
extern float DEG_1_CombatBehaviorResource;
extern float DEG_15_CombatBehaviorResource;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorResource()
{
    DEG_15_CombatBehaviorResource = DEG_1_CombatBehaviorResource * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorResource

// @f4 0x142abbd80  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CombatBehaviorResource;
extern float DEG_1_CombatBehaviorResource;

void init_DEG_1_CombatBehaviorResource()
{
    DEG_1_CombatBehaviorResource = DEG_TO_RAD_CombatBehaviorResource;
}

// @f4 0x142abbda0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorResource[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorResource()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorResource, 0);
}

// @f4 0x142abbdb0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorResource {
extern float fHk2BSScaleSC_CombatBehaviorResource;
extern float fBS2HkScaleSC_CombatBehaviorResource;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorResource()
{
    fBS2HkScaleSC_CombatBehaviorResource = 1.0f / fHk2BSScaleSC_CombatBehaviorResource;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorResource

// @f4 0x142abbdd0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorResource {
extern float DEG_15_CombatBehaviorResource;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorResource;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorResource()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorResource = DEG_15_CombatBehaviorResource;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorResource

// @f4 0x142abbdf0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorResource {
extern float DEG_1_CombatBehaviorResource;
extern float fSmallAngleS_CombatBehaviorResource;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorResource()
{
    fSmallAngleS_CombatBehaviorResource = DEG_1_CombatBehaviorResource;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorResource

// @f4 0x142abbe10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorResource {
extern float DEG_1_CombatBehaviorResource;
extern float fSmallAngleSpeedS_CombatBehaviorResource;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorResource()
{
    fSmallAngleSpeedS_CombatBehaviorResource = DEG_1_CombatBehaviorResource;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorResource

// @f4 0x142abbe30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorResource {
extern float fBS2HkScaleSC_CombatBehaviorResource;
extern float vBS2HkScaleSC_CombatBehaviorResource;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorResource;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorResource;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorResource()
{
	vBS2HkScaleSC_CombatBehaviorResource = fBS2HkScaleSC_CombatBehaviorResource;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorResource = fBS2HkScaleSC_CombatBehaviorResource;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorResource = fBS2HkScaleSC_CombatBehaviorResource;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorResource

// @f4 0x142abbe60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorResource {
struct Vec3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC_CombatBehaviorResource;
extern Vec3 vHk2BSScaleSC_CombatBehaviorResource;

// Sets every component of a three-float global to one value.
void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorResource()
{
    float v = fHk2BSScaleSC_CombatBehaviorResource;
    vHk2BSScaleSC_CombatBehaviorResource.x = v;
    vHk2BSScaleSC_CombatBehaviorResource.y = v;
    vHk2BSScaleSC_CombatBehaviorResource.z = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorResource

// @f4 0x142beb480
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142beb4e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorResource()
{
}

// @f4 0x142beb4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorResource

// @f4 0x142beb500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorResource
