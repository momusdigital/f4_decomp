// Functions of bsanimation/BSAnimationGraphManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include "BSTEventSink.h"
#include "types/ScrapHeap.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x141608880  bsanimation/BSAnimationGraphManager.cpp:160
namespace ns_BSAnimationGraphManager_SetActiveGraph {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString* self) throw();

class BSFixedString {
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
private:
    const char* data;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class BSScrapArrayAllocator {
public:
    void Deallocate() throw();

    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    BSScrapArray(unsigned int auiReserve) {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (allocator.data) {
            T* items = static_cast<T*>(allocator.data);
            const uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    T* GetData() { return (flags & 0x80000000) ? reinterpret_cast<T*>(&data) : static_cast<T*>(data); }
    T& operator[](unsigned int i) { return GetData()[i]; }

    uint32_t flags;
    void* data;
    BSTArrayBase base;
};


template <class Event> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* pSink) throw();
    void UnregisterSink(BSTEventSink<Event>* pSink) throw();
};

class BSAnimationGraphManager;
class BShkbAnimationGraph {
    friend class BSAnimationGraphManager;
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue) throw();
    bool ActivateImpl() throw();
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw();
public:
    char pad0[0x68];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspGraphToCacheFor) throw();
    char pad[0x40];
};


class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool SetActiveGraph(unsigned int auiGraphID);

    char spBoundChannelA[0x18];
    char spBumpedChannelA[0x18];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;
    char spSubManagersA[0x18];
    char EventQueueA[0x18];
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x141608880
bool BSAnimationGraphManager::SetActiveGraph(unsigned int auiGraphID)
{
    BSScrapArray<BSTTuple<BSFixedString, BSFixedString> > eventQueueA(32);
    const uint32_t uiOldGraph = uiActiveGraph;
    bool bResult = false;
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (auiGraphID < spGraphA.base.size) {
            bResult = true;
            spGraphA[uiActiveGraph]->DeactivateImpl(&eventQueueA);
            spGraphA[uiActiveGraph]->eventSource.UnregisterSink(this);
            spGraphA[auiGraphID]->eventSource.RegisterSink(this);
            spGraphA[auiGraphID]->ActivateImpl();
            VariableCache.SetAnimationGraph(spGraphA[auiGraphID]);
            uiActiveGraph = auiGraphID;
        }
    }
    spGraphA[uiOldGraph]->BroadcastQueuedEventsImpl(eventQueueA);
    return bResult;
}
}   // namespace ns_BSAnimationGraphManager_SetActiveGraph

// @f4 0x14160b0a0  bsanimation/BSAnimationGraphManager.cpp:557
namespace ns_BSAnimationGraphManager_RemoveDependentManagerHelper_BSScrapArrayAllocator {
// BSTArrayBase constructor, destructor, and reserve operation.
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                         uint32_t capacity, uint32_t elementSize);


class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    virtual void Update();
    virtual void Reset();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* pointer) {
        if (pointer && pointer->DecRefCount() == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCount::Release(pointer); }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    const T& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t initialCapacity) {
        BSTArrayBase_ctor(this);
        const BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, initialCapacity, sizeof(T));
    }

    ~BSTArray() {
        T* item = GetData();
        if (item) {
            DestructItems(item, size);
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return GetData()[index]; }
    BSTArrayIterator<T> begin() {
        T* first = GetData();
        if (size == 0) {
            first = nullptr;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() {
        if (size == 0) {
            return BSTArrayIterator<T>(nullptr);
        }
        return BSTArrayIterator<T>(GetData() + size);
    }
    void Remove(uint32_t index, uint32_t count);

private:
    static void DestructItems(T* item, uint32_t count) {
        if (count != 0) {
            size_t remaining = count;
            do {
                item->~T();
                ++item;
            } while (--remaining != 0);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t initialCapacity) : BSTArray<T, BSScrapArrayAllocator>(initialCapacity) {}
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

        bool UsesSharedChannels() const { return (taggedManager & 1) != 0; }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

    template <class Allocator>
    bool RemoveDependentManagerHelper(const ManagerPtr& manager, const BSTArray<ChannelPtr, Allocator>& channels);

    template <class Allocator>
    void UnregisterChannels(const BSTArray<ChannelPtr, Allocator>& channels, BSScrapArray<ChannelPtr>& removedChannels);

    unsigned char beforeDependentManagers[0x58];
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> dependentManagers;
    unsigned char beforeChannelLock[0x58];
    BSSpinLock channelLock;
    BSSpinLock dependentManagersLock;

public:
    // src: PC_PDB_2019 0x14160b4e0
    template <class Allocator>
    void ResetChannelArray(BSTArray<ChannelPtr, Allocator>& channels) {
        for (auto it = channels.begin(), end = channels.end(); it != end; ++it) {
            (*it)->Reset();
        }
    }
};

// src: PC_PDB_2019 0x14160b0a0
template <>
bool BSAnimationGraphManager::RemoveDependentManagerHelper<BSScrapArrayAllocator>(
    const ManagerPtr& manager, const BSTArray<ChannelPtr, BSScrapArrayAllocator>& channels) {
    BSAutoLock<BSSpinLock> guard(dependentManagersLock);

    const uint32_t notFound = uint32_t(-1);
    typedef BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> ManagerArray;
    ManagerArray& managers = dependentManagers;
    uint32_t index = notFound;
    const uint32_t count = managers.GetSize();
    for (uint32_t i = 0; i < count && index == notFound; ++i) {
        if (manager.get() == managers[i].GetManager()) {
            index = i;
        }
    }

    bool removed = false;
    if (index != notFound) {
        const bool unregister = managers[index].UsesSharedChannels();
        managers.Remove(index, 1);
        if (unregister) {
            BSAutoLock<BSSpinLock> channelGuard(manager->channelLock);
            BSScrapArray<ChannelPtr> removedChannels(channels.GetSize());
            manager->UnregisterChannels(channels, removedChannels);
            ResetChannelArray(removedChannels);
        }
        removed = true;
    }
    return removed;
}
}   // namespace ns_BSAnimationGraphManager_RemoveDependentManagerHelper_BSScrapArrayAllocator

// @f4 0x14160b2c0  bsanimation/BSAnimationGraphManager.cpp:557
namespace ns_BSAnimationGraphManager_RemoveDependentManagerHelper {
// src: RTTI (BSAnimationGraphChannel, reference counted through BSIntrusiveRefCounted at +8)
class BSAnimationGraphChannel
{
public:
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl();
    virtual void ResetImpl();

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes: pPtr)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0) {
            delete pObject;
        }
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}

    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray) throw();                     // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray) throw();                     // BSTArrayBase::~BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arFunctor,
                   uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve

// src: PC_PDB_2019 (BSScrapArray<T>: BSScrapArrayAllocator at +0, BSTArrayBase at +0x18)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    explicit BSScrapArray(uint32_t auiCount)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase_InitialReserve(this, kFunctor, auiCount, sizeof(T));
    }

    ~BSScrapArray()
    {
        T* pItems = static_cast<T*>(pData);
        if (pItems) {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        T* pEntry;
    };

    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(pData)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(pData) + size); }
};

class BSAnimationGraphManager;

// src: PC_PDB_2019 (BSAnimationGraphManager::DependentManagerSmartPtr: the manager pointer, bit 0 = owned)
struct DependentManagerSmartPtr
{
    BSAnimationGraphManager* Get() const { return reinterpret_cast<BSAnimationGraphManager*>(uiData & ~static_cast<uintptr_t>(1)); }
    bool IsOwned() const { return (uiData & 1) != 0; }
    bool operator==(const BSTSmartPointer<BSAnimationGraphManager>& arManager) const { return arManager.pPtr == Get(); }

    uintptr_t uiData;
};

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
class DependentManagerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    DependentManagerSmartPtr& operator[](uint32_t auiIndex) const { return static_cast<DependentManagerSmartPtr*>(data)[auiIndex]; }

    uint32_t GetItemIndex(const BSTSmartPointer<BSAnimationGraphManager>& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (static_cast<DependentManagerSmartPtr*>(data)[i] == arItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    void BSTArray_Remove_BSAnimationGraphManager(uint32_t auiIndex, uint32_t auiCount);   // Remove
};

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>
class ChannelArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

typedef BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel> > ChannelScrapArray;

// src: PC_PDB_2019 (class layout of BSAnimationGraphManager, 0xE0 bytes)
class BSAnimationGraphManager
{
public:
    bool RemoveDependentManagerHelper(const BSTSmartPointer<BSAnimationGraphManager>& aspGraphManager, const ChannelArray& arChannelsToUnlink);
    void UnregisterChannels(const ChannelArray& arChannels, ChannelScrapArray& arRestoredChannels);   // UnregisterChannels

    void* pEventSinkVtbl;
    uint32_t uiRefCount;
    uint8_t spBoundChannelA[0x18];
    uint8_t spBumpedChannelA[0x18];
    uint8_t spGraphA[0x18];
    DependentManagerArray spSubManagersA;
    uint8_t EventQueueA[0x18];
    uint8_t VariableCache[0x40];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x14160b2c0 (BSAnimationGraphManager::RemoveDependentManagerHelper<BSTArrayHeapAllocator>)
bool BSAnimationGraphManager::RemoveDependentManagerHelper(const BSTSmartPointer<BSAnimationGraphManager>& aspGraphManager, const ChannelArray& arChannelsToUnlink)
{
    BSAutoLock<BSSpinLock> kLock(slDependentManagerLock);

    uint32_t uiIndex = spSubManagersA.GetItemIndex(aspGraphManager);
    bool bResult = false;
    if (uiIndex != 0xFFFFFFFF) {
        bool bOwned = spSubManagersA[uiIndex].IsOwned();
        spSubManagersA.BSTArray_Remove_BSAnimationGraphManager(uiIndex, 1);
        if (bOwned) {
            BSAutoLock<BSSpinLock> kUpdateLock(aspGraphManager->slUpdateLock);
            ChannelScrapArray restoredChannelA(arChannelsToUnlink.size);
            aspGraphManager->UnregisterChannels(arChannelsToUnlink, restoredChannelA);
            for (BSTSmartPointer<BSAnimationGraphChannel>& spChannel : restoredChannelA) {
                spChannel->ResetImpl();
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSAnimationGraphManager_RemoveDependentManagerHelper
