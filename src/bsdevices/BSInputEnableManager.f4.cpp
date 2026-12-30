// Functions of bsdevices/BSInputEnableManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <cstring>
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include <stdint.h>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSInputEnableLayer.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141b20890  bsdevices/BSInputEnableManager.cpp:84
namespace ns_BSInputEnableManager_RegisterForUserEventEnabled {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class UserEventEnabledEvent;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// src: RTTI
template <class Event>
class BSTEventSource;

template <>
class BSTEventSource<UserEventEnabledEvent> {
public:
    // BSTEventSource<UserEventEnabledEvent>::RegisterSink(BSTEventSink<UserEventEnabledEvent>*)  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<UserEventEnabledEvent>* value);
};

// class key unknown (no RTTI)
class BSInputEnableManager {
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* value);

    uint8_t pad00[0x8];
    BSTEventSource<UserEventEnabledEvent> source;
};

// Forwards to the source in memory context 86.  src: modding community (Buffout 4 PDB)
void BSInputEnableManager::RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* apSink)
{
    MemoryContextScope context(86);
    source.RegisterSink(apSink);
}
}   // namespace ns_BSInputEnableManager_RegisterForUserEventEnabled

// @f4 0x141b208e0  bsdevices/BSInputEnableManager.cpp:92
namespace ns_BSInputEnableManager_UnregisterForUserEventEnabled {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class UserEventEnabledEvent;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// src: RTTI
template <class Event>
class BSTEventSource;

template <>
class BSTEventSource<UserEventEnabledEvent> {
public:
    // BSTEventSource<UserEventEnabledEvent>::UnregisterSink(BSTEventSink<UserEventEnabledEvent>*)  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<UserEventEnabledEvent>* value);
};

// class key unknown (no RTTI)
class BSInputEnableManager {
public:
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* value);

    uint8_t pad00[0x8];
    BSTEventSource<UserEventEnabledEvent> source;
};

// Forwards to the source in memory context 86.  src: modding community (Buffout 4 PDB)
void BSInputEnableManager::UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* apSink)
{
    MemoryContextScope context(86);
    source.UnregisterSink(apSink);
}
}   // namespace ns_BSInputEnableManager_UnregisterForUserEventEnabled

// @f4 0x141b20930  bsdevices/BSInputEnableManager.cpp:100
namespace ns_BSInputEnableManager_RegisterForOtherEventEnabled {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class OtherEventEnabledEvent;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// src: RTTI
template <class Event>
class BSTEventSource;

template <>
class BSTEventSource<OtherEventEnabledEvent> {
public:
    // BSTEventSource<OtherEventEnabledEvent>::RegisterSink(BSTEventSink<OtherEventEnabledEvent>*)  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<OtherEventEnabledEvent>* value);
};

// class key unknown (no RTTI)
class BSInputEnableManager {
public:
    void RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* value);

    uint8_t pad00[0x60];
    BSTEventSource<OtherEventEnabledEvent> source;
};

// Forwards to the source in memory context 86.  src: modding community (Buffout 4 PDB)
void BSInputEnableManager::RegisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* apSink)
{
    MemoryContextScope context(86);
    source.RegisterSink(apSink);
}
}   // namespace ns_BSInputEnableManager_RegisterForOtherEventEnabled

// @f4 0x141b21020  bsdevices/BSInputEnableManager.cpp:340
namespace ns_BSInputEnableManager_SaveGame {
namespace BSStringPool
{
    class Entry;
}


namespace BSStorageDefs
{
    enum ErrorCode
    {
        kError_None = 0
    };

    class StreamBuffer
    {
    public:
        uint64_t uiBufferSize;
        uint8_t* pBufferStart;
        uint8_t* pCurrent;
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void StorageSlot1();
    virtual void StorageSlot2();
    virtual void StorageSlot3();
    virtual void StorageSlot4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const uint8_t* const apData);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiBytesNeeded);

public:
    BSStorageDefs::ErrorCode WriteString(const char* apString, bool abWriteNull);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aVal)
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kError_None;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kError_None)
            {
                BSStorageDefs::StreamBuffer* pBuf = upStreamBuffer;
                std::memcpy(pBuf->pCurrent, &aVal, sizeof(T));
                pBuf->pCurrent += sizeof(T);
            }
        }
        else
        {
            eError = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&aVal));
        }
        return eError;
    }

    uint32_t uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};


template <class T>
class BSTSmartPointer
{
public:
    T* pObject;
};

template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    struct ConstIterator
    {
        const T* pCur;
        ConstIterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const ConstIterator& arOther) const { return pCur != arOther.pCur; }
        ConstIterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
    };

    ConstIterator begin() const
    {
        return ConstIterator(this->size == 0 ? 0 : static_cast<const T*>(this->data));
    }

    ConstIterator end() const
    {
        return ConstIterator(this->size == 0 ? 0 : static_cast<const T*>(this->data) + this->size);
    }

    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }

    template <class FunctorT>
    void ForEach(FunctorT aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator endIt = end();
        for (; it != endIt; ++it)
        {
            aFunctor(*it);
        }
    }
};

struct CountUsedLayersFunctor
{
    uint32_t& ruiNumUsedLayers;
    uint32_t& ruiMaxLayerID;

    CountUsedLayersFunctor(uint32_t& aruiNum, uint32_t& aruiMax)
        : ruiNumUsedLayers(aruiNum)
        , ruiMaxLayerID(aruiMax)
    {
    }

    void operator()(const BSTSmartPointer<BSInputEnableLayer>& arWrapper) const
    {
        if (arWrapper.pObject->uiRefCount > 1)
        {
            ruiMaxLayerID = arWrapper.pObject->uiLayerID;
            ++ruiNumUsedLayers;
        }
    }
};

struct ScopedInputEnableMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedInputEnableMemContext(uint32_t auiContext)
        : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~ScopedInputEnableMemContext()
    {
        etMemContextS = uiPrevContext;
    }
};

class BSInputEnableManager
{
public:
    struct EnableLayer
    {
        bool Save(BSStorage& arkSaveBuffer) const;

        uint32_t uiUserEventFlags;
        uint32_t uiOtherEventFlags;
    };

    bool SaveGame(BSStorage& arkSaveBuffer) const;

    uint8_t aEventSourcesData[0x110];
    mutable BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint32_t uiForceEnableInputUserEventsFlags;
    uint32_t uiForceOtherInputEventsFlags;
    mutable BSSpinLock kLayerLock;
    BSTArray<EnableLayer, BSTArrayHeapAllocator> kLayers;
    BSTArray<BSTSmartPointer<BSInputEnableLayer>, BSTArrayHeapAllocator> kLayerWrappers;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kDebugNames;
    bool IsCurrentlyInSaveLoad;
};

static const uint32_t kMemContext_InputEnable = 0x56;
static const uint16_t kInputEnableSaveVersion = 1;

// src: PC_PDB_2019 0x141b21020
bool BSInputEnableManager::SaveGame(BSStorage& arkSaveBuffer) const
{
    ScopedInputEnableMemContext kMemContext(kMemContext_InputEnable);

    bool bSuccess = (arkSaveBuffer.Write<uint16_t>(kInputEnableSaveVersion) == BSStorageDefs::kError_None);
    if (bSuccess)
    {
        BSAutoLock<BSSpinLock> kLock(kLayerLock);

        uint32_t uimaxLayerID = 0;
        uint32_t uinumUsedLayers = 0;
        kLayerWrappers.ForEach(CountUsedLayersFunctor(uinumUsedLayers, uimaxLayerID));

        bSuccess = (arkSaveBuffer.Write<uint32_t>(uimaxLayerID) == BSStorageDefs::kError_None) &&
                   (arkSaveBuffer.Write<uint32_t>(uinumUsedLayers) == BSStorageDefs::kError_None);

        for (uint32_t i = 0; bSuccess && i < kLayers.size; ++i)
        {
            if (kLayerWrappers[i].pObject->uiRefCount > 1)
            {
                bool bLayerOk = (arkSaveBuffer.Write<uint32_t>(i) == BSStorageDefs::kError_None) &&
                                kLayers[i].Save(arkSaveBuffer);
                if (i < kDebugNames.size)
                {
                    bSuccess = bLayerOk &&
                               (arkSaveBuffer.WriteString(kDebugNames[i].QString(), true) == BSStorageDefs::kError_None);
                }
                else
                {
                    bSuccess = bLayerOk &&
                               (arkSaveBuffer.WriteString(BSFixedString::QEmptyString().QString(), true) == BSStorageDefs::kError_None);
                }
            }
        }
    }

    return bSuccess;
}
}   // namespace ns_BSInputEnableManager_SaveGame

// @f4 0x141b217d0  bsdevices/BSInputEnableManager.cpp:451
namespace ns_BSInputEnableManager_Revert {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

// Counts the turns of a wait loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn
struct BSSpinCount {
    BSSpinCount() : uiCount(0) {}
    void Yield()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSSpinLock::Lock as this function has it inline for the cache lock
static __forceinline void LockSpinLock(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&arLock.lockCount);
    } else {
        BSSpinCount spin;
        while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0)
            spin.Yield();
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};


struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char str_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

class BSInputEnableManager {
public:
    class EnableLayer {
    public:
        void Apply(uint32_t& arUserFlags, uint32_t& arOtherFlags) const
        {
            arUserFlags &= uiInputUserEventsFlags;
            arOtherFlags &= uiOtherInputEventsFlags;
        }

        void Reset()
        {
            uiInputUserEventsFlags = 0xFFFFFFFF;
            uiOtherInputEventsFlags = 0xFFFFFFFF;
        }

        uint32_t uiInputUserEventsFlags;
        uint32_t uiOtherInputEventsFlags;
    };

    void Revert();

    // Rebuilds the cached flags from the layers that are in use
    __forceinline void UpdateCachedFlags()
    {
        LockSpinLock(kCacheLock);
        uiForceEnableInputUserEventsFlags = 0;
        uiForceOtherInputEventsFlags = 0;
        uiCachedInputUserEventsFlags = 0xFFFFFFFF;
        uiCachedOtherInputEventsFlags = 0xFFFFFFFF;
        for (uint32_t i = 0; i < kLayers.QSize(); ++i) {
            if (kLayerWrappers[i]->uiRefCount > 1) {
                kLayers[i].Apply(uiCachedInputUserEventsFlags, uiCachedOtherInputEventsFlags);
            }
        }
        kCacheLock.Unlock();
    }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    void* unk100;
    void* unk108;
    BSSpinLock kCacheLock;
    uint32_t uiCachedInputUserEventsFlags;
    uint32_t uiCachedOtherInputEventsFlags;
    uint32_t uiForceEnableInputUserEventsFlags;
    uint32_t uiForceOtherInputEventsFlags;
    BSSpinLock kLayerLock;
    BSTArray<EnableLayer> kLayers;
    BSTArray<BSTSmartPointer<BSInputEnableLayer> > kLayerWrappers;
    BSTArray<BSFixedString> kDebugNames;
    bool IsCurrentlyInSaveLoad;
};

// src: PC_PDB_2019 0x141b217d0
void BSInputEnableManager::Revert()
{
    MemoryContextScope scope(0x56);
    BSAutoLock<BSSpinLock> lock(kLayerLock);
    if (kLayers.QSize() > 100) {
        kLayers.SetSize(100);
        kLayerWrappers.SetSize(100);
        if (kDebugNames.QSize() > 0)
            kDebugNames.SetSize(100);
    }
    for (uint32_t i = 0; i < kLayers.QSize(); ++i) {
        kLayers[i].Reset();
        if (i < kDebugNames.QSize()) {
            // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names
            // for it or its guard yet
            if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
                BSFixedString_QEmptyString_local_static_guard |= 1;
                new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
                atexit(atexit_BSFixedString_QEmptyString_empty);
            }
            kDebugNames[i] = BSFixedString_QEmptyString_empty;
        }
    }
    UpdateCachedFlags();
}
}   // namespace ns_BSInputEnableManager_Revert

// @f4 0x141b21a30  bsdevices/BSInputEnableManager.cpp:482
namespace ns_BSInputEnableManager_GetAllActiveDisables {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};

// Holds a lock for the lifetime of the object.



// A paged arena of objects, filled at the back and emptied at the front.
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T aItems[N];
        Page* pNext;
    };

    void ReleaseFrontPage() {
        Page* pNext = pHead->pNext;
        if (pHead == pTail) {
            pReserved = nullptr;
            pFront = nullptr;
            ppTailLink = &pHead;
            pTail = nullptr;
        } else {
            pFront = pNext->aItems;
        }
        this->Deallocate(pHead);
        pHead = pNext;
    }

    void PopFront() {
        pFront->~T();
        Page* pPage = pHead;
        ++pFront;
        T* pEnd = pPage->aItems + N;
        if (pFront >= pEnd) {
            Page* pNext = pPage->pNext;
            if (pPage == pTail) {
                pReserved = nullptr;
                pFront = nullptr;
                ppTailLink = &pHead;
                pTail = nullptr;
            } else {
                pFront = pNext->aItems;
            }
            this->Deallocate(pPage);
            pHead = pNext;
        }
        --uiSize;
    }

    void Clear() {
        while (uiSize) {
            PopFront();
        }
        while (pHead) {
            ReleaseFrontPage();
        }
        ppTailLink = &pHead;
        pTail = nullptr;
        pReserved = nullptr;
        pFront = nullptr;
        while (pFreePages) {
            Page* pPage = pFreePages;
            Page* pNext = pPage->pNext;
            this->Deallocate(pPage);
            pFreePages = pNext;
        }
    }

    void Add(const T& arItem) {
        void* pMemory = Reserve();
        if (pMemory) {
            new (pMemory) T(arItem);
        }
    }

    Page* pHead;
    Page** ppTailLink;
    Page* pTail;
    Page* pFreePages;
    T* pReserved;
    T* pFront;
    uint32_t uiSize;

private:
    void* Reserve();
};

class BSInputEnableLayerOwner {
public:
    uint32_t uiUnknown0;
    uint32_t uiRefCount;
};

class BSInputEnableManager {
public:
    // One input layer's disabled events.
    struct EnableLayer {
        uint32_t uiUserEventFlags;
        uint32_t uiOtherEventFlags;
    };

    struct ActiveDisableLayerInfo {
        ActiveDisableLayerInfo(uint32_t auiLayer, const BSFixedString& arName, uint32_t auiUserEventFlags,
                               uint32_t auiOtherEventFlags)
            : uiLayerIndex(auiLayer),
              strName(arName),
              uiUserEventFlags(auiUserEventFlags),
              uiOtherEventFlags(auiOtherEventFlags) {}

        uint32_t uiLayerIndex;
        BSFixedString strName;
        uint32_t uiUserEventFlags;
        uint32_t uiOtherEventFlags;
    };

    void GetAllActiveDisables(BSTObjectArena<ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>& arDisables,
                              uint32_t& auiUserEventFlags, uint32_t& auiOtherEventFlags) const;

    uint8_t aUnknown[0x110];
    mutable BSSpinLock kEventLock;
    uint64_t uiUnknown118;
    uint32_t uiCurrentUserEventFlags;
    uint32_t uiCurrentOtherEventFlags;
    mutable BSSpinLock kLayerLock;
    BSTArray<EnableLayer> kLayers;
    BSTArray<BSInputEnableLayerOwner*> kLayerOwners;
    BSTArray<BSFixedString> kLayerNames;
};

// Lists every layer that still has an owner, with the event flags it disables, and returns the combined flags.
// src: PC_PDB_2019 0x141b21a30
void BSInputEnableManager::GetAllActiveDisables(
    BSTObjectArena<ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>& arkActiveDisables, uint32_t& aruiForceEnabledUserFlags,
    uint32_t& aruiForceEnabledOtherFlags) const {
    while (arkActiveDisables.uiSize) {
        arkActiveDisables.PopFront();
    }
    while (arkActiveDisables.pHead) {
        arkActiveDisables.ReleaseFrontPage();
    }
    arkActiveDisables.ppTailLink = &arkActiveDisables.pHead;
    arkActiveDisables.pTail = nullptr;
    arkActiveDisables.pReserved = nullptr;
    arkActiveDisables.pFront = nullptr;
    if (arkActiveDisables.pFreePages) {
        do {
            BSTObjectArena<ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>::Page* pNext =
                arkActiveDisables.pFreePages->pNext;
            arkActiveDisables.Deallocate(arkActiveDisables.pFreePages);
            arkActiveDisables.pFreePages = pNext;
        } while (arkActiveDisables.pFreePages);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kEventLock);
        aruiForceEnabledUserFlags = uiCurrentUserEventFlags;
        aruiForceEnabledOtherFlags = uiCurrentOtherEventFlags;
    }
    BSAutoLock<BSSpinLock> kLock(kLayerLock);
    for (uint32_t i = 0; i < kLayers.GetSize(); ++i) {
        if (kLayerOwners[i]->uiRefCount > 1) {
            BSFixedString sdebugName;
            if (kLayerNames.GetSize() > i) {
                sdebugName = kLayerNames[i];
            }
            const EnableLayer& kLayer = kLayers[i];
            ActiveDisableLayerInfo kInfo(i, sdebugName, kLayer.uiUserEventFlags, kLayer.uiOtherEventFlags);
            arkActiveDisables.Add(kInfo);
        }
    }
}
}   // namespace ns_BSInputEnableManager_GetAllActiveDisables

// @f4 0x141b21d70  bsdevices/BSInputEnableManager.cpp:569
namespace ns_BSInputEnableManager_LayerFreed {
// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class InputEnableLayerDestroyedEvent {
public:
    uint32_t uiLayer;
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class BSInputEnableManager;

// <lambda_6bafdd8240735051c835d825c7a7dc06>: the callback LayerFreed passes to NotifyLayerChanged; it captures the
// blayerFreed flag, the layer index and the manager by reference.
struct LayerFreedFunctor {
    bool& rbLayerFreed;
    unsigned int& ruiLayer;
    BSInputEnableManager* pManager;
};

class BSInputEnableManager {
public:
    // BSInputEnableManager::NotifyLayerChanged<<lambda_6bafdd8240735051c835d825c7a7dc06> >
    void NotifyLayerChanged(const LayerFreedFunctor& arFunctor, bool abUnknown);

private:
    void LayerFreed(unsigned int auiLayer);

    void* pSingletonUnknown00;
    BSTEventSource<UserEventEnabledEvent> UserEventEnabledSource;
    BSTEventSource<OtherEventEnabledEvent> OtherEventEnabledSource;
    BSTEventSource<InputEnableLayerDestroyedEvent> LayerDestroyedSource;
};

// src: PC_PDB_2019 0x141b21d70
void BSInputEnableManager::LayerFreed(unsigned int auiLayer) {
    ScopedMemoryContext context(0x56);
    bool blayerFreed = false;
    LayerFreedFunctor functor = { blayerFreed, auiLayer, this };
    NotifyLayerChanged(functor, false);
    if (blayerFreed) {
        InputEnableLayerDestroyedEvent event;
        event.uiLayer = auiLayer;
        LayerDestroyedSource.Notify(event);
    }
}
}   // namespace ns_BSInputEnableManager_LayerFreed

// @f4 0x141b22690  bsdevices/BSInputEnableManager.cpp:530
namespace ns_BSInputEnableManager_lambda_3abba1c1_operator_call {
// src: PC_PDB_2019 0x141b22690
// Lambda in BSDevices/BSInputEnableManager.cpp mapping a user-event flag to its name.

class BSFixedString
{
public:
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arString);
	BSFixedString& operator=(const char* apString);

	const char* pData;
};

struct FlagReferenceC
{
	unsigned int uiFlag;
	const char*  pName;
};

extern const FlagReferenceC kFlagReferenceMapC_BSInputEnableManager[11];   // kFlagReferenceMapC
extern BSFixedString sUnknownFlagC_BSInputEnableManager;                // sUnknownFlagC, runtime-initialized
extern unsigned int S1_BSInputEnableManager;                 // its init guard, runtime-initialized
void __cdecl atexit_lambda_3abba1c1_operator_sUnknownFlagC();                      // destroys sUnknownFlagC

struct BSInputEnableManager_lambda_3abba1c1_operator_call
{
	bool operator()(unsigned int auiFlag, BSFixedString& arName) const;
};

bool BSInputEnableManager_lambda_3abba1c1_operator_call::operator()(unsigned int auiFlag, BSFixedString& arName) const
{
	if (!(S1_BSInputEnableManager & 1)) {
		S1_BSInputEnableManager |= 1;
		new (&sUnknownFlagC_BSInputEnableManager) BSFixedString("<UNKNOWN>");
		atexit(atexit_lambda_3abba1c1_operator_sUnknownFlagC);
	}
	arName = sUnknownFlagC_BSInputEnableManager;
	bool bFound = false;
	unsigned int i = 0;
	do {
		if (i >= 11)
			break;
		bFound = kFlagReferenceMapC_BSInputEnableManager[i].uiFlag == auiFlag;
		if (bFound)
			arName = kFlagReferenceMapC_BSInputEnableManager[i].pName;
		++i;
	} while (!bFound);
	return bFound;
}
}   // namespace ns_BSInputEnableManager_lambda_3abba1c1_operator_call

// @f4 0x141b22df0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BSInputEnableLayer {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };   // src: PC_PDB_2019 BSContainer::ForEachResult (enumerator names src: reasoned; 1 keeps going)
}

class BSInputEnableLayer;

template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSInputEnableManager (layout not needed here)
class BSInputEnableManager
{
private:
    void LayerFreed(unsigned int auiLayerID);   // src: PC_PDB_2019 BSInputEnableManager::LayerFreed (private; parameter name src: reasoned)

    friend struct BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>;
};

// BSTSingletonSDM<BSInputEnableManager> instance pointer (pinstanceS)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: PC_PDB_2019 BSInputEnableLayer
class BSInputEnableLayer
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiLayerID;    // 0x0
    unsigned int uiRefCount;   // 0x4
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount (bodies from the disassembly)
template <>
struct BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>
{
    static __forceinline void Acquire(BSInputEnableLayer* apObject) { _InterlockedIncrement((long*)&apObject->uiRefCount); }   // Q14: inlined in the game
    static __forceinline void Release(BSInputEnableLayer* apObject)   // Q14: inlined in the game, too big for the default inliner here
    {
        const long lCount = _InterlockedDecrement((long*)&apObject->uiRefCount);   // src: reasoned (local name)
        if (lCount == 1)
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->LayerFreed(apObject->uiLayerID);
        else if (lCount == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer (members src: reasoned)
template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // Q14: inlined in the game
    {
        if (arRHS.pObject != pObject) {   // Q14: the test before the old pointer is read keeps the functor in rdi and the end in rsi
            T0* pOld = pObject;           // src: reasoned (local name)
            T0* pNew = arRHS.pObject;     // src: reasoned (local name)
            if (pNew)
                T1<T0>::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                T1<T0>::Release(pOld);
        }
        return *this;
    }
    T0* get() const { return pObject; }
    T0* operator->() const { return pObject; }

    T0* pObject;
};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> BSInputEnableLayerPtr;   // src: reasoned (typedef name)

// the lambda in BSInputEnableManager.cpp that picks the first layer wrapper no one else holds
struct LocalLambda   // src: reasoned (stands for <lambda_0f518b3e0ef6b254e04ff3be5fd23ae1>)
{
    BSInputEnableLayerPtr& rspLayer;   // src: reasoned (captured by reference)

    __forceinline BSContainer::ForEachResult operator()(const BSInputEnableLayerPtr& arspLayer) const   // Q14: the game inlines the lambda body
    {
        if (arspLayer->uiRefCount <= 1)
            rspLayer = arspLayer;
        return rspLayer.get() == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x141b22df0
template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;   // src: reasoned (local name)
    for (T& rElement : *this)   // src: reasoned (local name)
    {
        eResult = functor(rElement);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSInputEnableLayerPtr, BSTArrayHeapAllocator>::ForEach<LocalLambda>(const LocalLambda&);
}   // namespace ns_BSTArray_ForEach_BSInputEnableLayer

// @f4 0x141b23440  bsdevices/BSInputEnableManager.cpp:213
namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_614d467d {

void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(BSInputEnableLayer* apLayer);

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSInputEnableLayer* p) {
        _InterlockedIncrement(reinterpret_cast<long*>(&p->uiRefCount));
    }
    static void Release(BSInputEnableLayer* p) {
        BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(p);
    }
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (rhs.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = rhs.pPtr;
            if (pNew != nullptr)
                RefPolicy::Acquire(pNew);
            pPtr = pNew;
            RefPolicy::Release(pOld);
        }
        return *this;
    }
};

template <class T>
struct BSTArrayHeap {
    T* pBuffer;
    unsigned __int64 uiReserved;
    unsigned int iSize;
};

namespace UserEvents {
    typedef int SENDER_ID;
}

struct UserEventEnabledEvent {
    int iNewUserEventFlag;
    int iOldUserEventFlag;
    UserEvents::SENDER_ID eSenderID;
    UserEventEnabledEvent(int n, int o, UserEvents::SENDER_ID s)
        : iNewUserEventFlag(n), iOldUserEventFlag(o), eSenderID(s) {}
};

struct OtherEventEnabledEvent {
    int iNewOtherEventFlag;
    int iOldOtherEventFlag;
    UserEvents::SENDER_ID eSenderID;
    OtherEventEnabledEvent(int n, int o, UserEvents::SENDER_ID s)
        : iNewOtherEventFlag(n), iOldOtherEventFlag(o), eSenderID(s) {}
};

struct InputEnableLayerDestroyedEvent {
    unsigned int uiLayerID;
};

class BSInputEnableManager;

class LayerChangedFunctor {
public:
    unsigned int* puiLayerID;
    BSInputEnableManager* pManager;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* pNewLayer;

    bool operator()() const;
};

class BSInputEnableManager {
public:
    struct EnableLayer {
        unsigned int uiInputUserEvents;
        unsigned int uiOtherInputEvents;
    };

    void NotifyLayerChanged(LayerChangedFunctor const& akFunctor, UserEvents::SENDER_ID aeSender);
    void UpdateCachedResults();

    unsigned __int64 uiSingletonBuffer;
    BSTEventSource<UserEventEnabledEvent> kUserEventSource;
    BSTEventSource<OtherEventEnabledEvent> kOtherEventSource;
    BSTEventSource<InputEnableLayerDestroyedEvent> kLayerDestroyedEventSource;
    BSSpinLock kCacheLock;
    unsigned int uiCachedInputUserEventsFlags;
    unsigned int uiCachedOtherInputEventsFlags;
    unsigned int uiForceEnableInputUserEventsFlags;
    unsigned int uiForceOtherInputEventsFlags;
    BSSpinLock kLayerLock;
    BSTArrayHeap<EnableLayer> kLayers;
    BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> > kLayerWrappers;
    BSTArrayHeap<BSFixedString> kDebugNames;
    bool IsCurrentlyInSaveLoad;
};

void BSTEventSource_UserEventEnabledEvent_Notify(BSTEventSource<UserEventEnabledEvent>* apSource, const UserEventEnabledEvent& arEvent);
void BSTEventSource_OtherEventEnabledEvent_Notify(BSTEventSource<OtherEventEnabledEvent>* apSource, const OtherEventEnabledEvent& arEvent);

inline bool LayerChangedFunctor::operator()() const {
    BSInputEnableManager* pMgr = pManager;
    const unsigned int uiLayerID = *puiLayerID;
    if (uiLayerID < pMgr->kLayerWrappers.iSize) {
        const bool bLastRef = (pMgr->kLayerWrappers.pBuffer[uiLayerID].pPtr->uiRefCount <= 1);
        *pNewLayer = pMgr->kLayerWrappers.pBuffer[uiLayerID];
        return bLastRef;
    }
    return false;
}

// src: PC_PDB_2019 0x141b23440
void BSInputEnableManager::NotifyLayerChanged(LayerChangedFunctor const& akFunctor, UserEvents::SENDER_ID aeSender) {
    unsigned int uiOldUserFlags = 0;
    unsigned int uiNewUserFlags = 0;
    unsigned int uiOldOtherFlags = 0;
    unsigned int uiNewOtherFlags = 0;
    {
        BSAutoLock<BSSpinLock> layerLock(kLayerLock);
        if (akFunctor()) {
            BSAutoLock<BSSpinLock> cacheLock(kCacheLock);
            uiOldUserFlags = uiCachedInputUserEventsFlags;
            uiOldOtherFlags = uiCachedOtherInputEventsFlags;
            UpdateCachedResults();
            uiNewUserFlags = uiCachedInputUserEventsFlags;
            uiNewOtherFlags = uiCachedOtherInputEventsFlags;
        }
    }
    if (uiOldUserFlags != uiNewUserFlags) {
        BSTEventSource_UserEventEnabledEvent_Notify(&kUserEventSource, UserEventEnabledEvent(uiNewUserFlags, uiOldUserFlags, aeSender));
    }
    if (uiOldOtherFlags != uiNewOtherFlags) {
        BSTEventSource_OtherEventEnabledEvent_Notify(&kOtherEventSource, OtherEventEnabledEvent(uiNewOtherFlags, uiOldOtherFlags, aeSender));
    }
}
}   // namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_614d467d

// @f4 0x141b235b0  bsdevices/BSInputEnableManager.cpp:213
namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_6bafdd82 {
class UserEventEnabledEvent {
public:
    UserEventEnabledEvent(uint32_t n, uint32_t o, uint32_t a) : newVal(n), oldVal(o), arg(a) {}
    uint32_t newVal;
    uint32_t oldVal;
    uint32_t arg;
};

class OtherEventEnabledEvent {
public:
    OtherEventEnabledEvent(uint32_t n, uint32_t o, uint32_t a) : newVal(n), oldVal(o), arg(a) {}
    uint32_t newVal;
    uint32_t oldVal;
    uint32_t arg;
};

template <typename T>
class BSTEventSource {
public:
    void Notify(const T& ev);
    uint64_t m00[11];
};

class BSInputEnableManager {
    friend void BSInputEnableManager_NotifyLayerChanged_lambda_6bafdd82(BSInputEnableManager* self, void* arg1, uint32_t arg2);
    void UpdateCachedResults();
public:
    uint64_t m00;
    BSTEventSource<UserEventEnabledEvent> source008;
    BSTEventSource<OtherEventEnabledEvent> source060;
    uint64_t mB8[11];
    BSSpinLock lock110;
    uint32_t val118;
    uint32_t val11C;
    uint64_t m120;
    BSSpinLock lock128;
};

extern "C" bool BSInputEnableManager_lambda_6bafdd82_operator_call(void* arg1);

void BSInputEnableManager_NotifyLayerChanged_lambda_6bafdd82(BSInputEnableManager* self, void* akFunctor, uint32_t aeSender) {
    uint32_t oldA = 0, newA = 0, oldB = 0, newB = 0;
    {
        BSAutoLock<BSSpinLock> g1(self->lock128);
        if (BSInputEnableManager_lambda_6bafdd82_operator_call(akFunctor)) {
            BSAutoLock<BSSpinLock> g2(self->lock110);
            oldA = self->val118;
            oldB = self->val11C;
            self->UpdateCachedResults();
            newA = self->val118;
            newB = self->val11C;
        }
    }
    if (oldA != newA) {
        self->source008.Notify(UserEventEnabledEvent(newA, oldA, aeSender));
    }
    if (oldB != newB) {
        self->source060.Notify(OtherEventEnabledEvent(newB, oldB, aeSender));
    }
}
}   // namespace ns_BSInputEnableManager_NotifyLayerChanged_lambda_6bafdd82

// @f4 0x141b24310  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialSetup {
// BSTArrayBase::InitialReserve (not declared in BSTArray.h yet).
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount,
                   uint32_t auiItemSize);

class BSFixedString {
public:
    BSFixedString();

    const char* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PC_PDB_2019 0x141b24310
template <>
bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    size = 0;
    const bool bReserved = BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(&this->size),
                                         BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                                         aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize,
                                         sizeof(BSFixedString));
    if (bReserved && aiInitialSize) {
        BSFixedString* pItems = static_cast<BSFixedString*>(data);
        for (unsigned int i = 0; i < aiInitialSize; ++i) {
            new (&pItems[i]) BSFixedString();
        }
        size = aiInitialSize;
    }
    return bReserved;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_InitialSetup
