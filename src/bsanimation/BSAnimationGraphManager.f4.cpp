// Functions of bsanimation/BSAnimationGraphManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmallArray_SpellItem_1.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "shared/BSTArrayConstIterator.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "shared/hkbVariableValue.h"
#include "BSTSingletonImplicit.h"
#include "types/ScrapHeap.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/AnimVariableCacheInfo.h"
#include "types/BShkbAnimationGraph.h"

// @f4 0x141607f80  bsanimation/BSAnimationGraphManager.cpp:126
namespace ns_BSAnimationGraphManager_SetTargets {
class BSAnimationGraphManager;

// src: PC_PDB_2019 0x141621bb0, 0x141622180
class BShkbAnimationGraph
{
    friend class BSAnimationGraphManager;

    void SetTargetImpl(NiAVObject& target, bool mapBones);
    NiAVObject* GetTargetImpl() const;
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return Data()[index]; }
    const T* Data() const { return static_cast<const T*>(data); }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSTSmartPointer
{
    T* pointer;

public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }
};

// src: PC_PDB_2019 0x141607f80 and the inline storage selection
template <class T, unsigned InlineCount>
class BSTSmallArray
{
    uint32_t capacity;
    union
    {
        T inlineElements[InlineCount];
        T* heapElements;
    } storage;
    uint32_t size;

    const T* Data() const
    {
        if ((capacity >> 31) != 0)
            return storage.inlineElements;
        return storage.heapElements;
    }

public:
    const T& operator[](uint32_t index) const { return Data()[index]; }
    uint32_t GetSize() const { return size; }
};



template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: The manager's cache span and the graph, variable, and lock interfaces.
class BSAnimationGraphVariableCache
{
    BSTArray<BSFixedString> variableNames;
    BSTArray<void*> variableValues;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSSpinLock* updateLock;
};

// src: PC_PDB_2019 0x141607f80
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
    struct DependentManagerSmartPtr;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>> spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>> spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;

public:
    bool SetTargets(const BSScrapArray<NiAVObject*>& arNodeToAnimateA, bool abMapBonesC);
};

// src: PC_PDB_2019 0x141607f80
bool BSAnimationGraphManager::SetTargets(const BSScrapArray<NiAVObject*>& arNodeToAnimateA, bool abMapBonesC)
{
    BSAutoLock<BSSpinLock> lock(slUpdateLock);
    bool success = false;
    if (spGraphA.GetSize() == arNodeToAnimateA.GetSize())
    {
        success = true;
        uint32_t index = 0;
        if (arNodeToAnimateA.GetSize() != 0)
        {
            do
            {
                if (arNodeToAnimateA[index] && spGraphA[index])
                {
                    NiAVObject* currentTarget = spGraphA[index]->GetTargetImpl();
                    if (currentTarget && currentTarget != arNodeToAnimateA[index])
                    {
                        success = false;
                    }
                    else
                    {
                        NiAVObject* const* nodes = arNodeToAnimateA.Data();
                        spGraphA[index]->SetTargetImpl(*nodes[index], abMapBonesC);
                    }
                }
                else
                {
                    success = false;
                }
                ++index;
            } while (index < arNodeToAnimateA.GetSize());
        }
    }
    return success;
}
}   // namespace ns_BSAnimationGraphManager_SetTargets

// @f4 0x1416086a0  bsanimation/BSAnimationGraphManager.cpp:283
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAnimationGraphManager_ProcessGraphEvent {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    bool InitialReserve(unsigned int reserve)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::InitialReserve(allocator, reserve, sizeof(T));
    }

    ~BSTArray()
    {
        T* item = static_cast<T*>(Allocator::QBuffer());
        if (item)
        {
            // Q14: Test the element count before widening the loop counter.
            if (size)
            {
                size_t remaining = size;
                do
                {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

typedef BSTTuple<BSFixedString, BSFixedString> GraphEvent; // src: reasoned name

// src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->uiRefCount);
    }

    template <class T>
    static void Release(T*& object)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
};

// src: PC_PDB_2019
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* object = other.pPtr;
        if (pPtr != object)
        {
            if (object)
                RefCount::Acquire(object);
            T* previous = pPtr;
            pPtr = object;
            if (previous)
                RefCount::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

private:
    T* pPtr;
};

class BSAnimationGraphManager;

// src: PC_PDB_2019
class BShkbAnimationGraph : public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();

private:
    friend class BSAnimationGraphManager;
    bool ReceiveRequestImpl(const BSFixedString& event, BSScrapArray<GraphEvent>* queue);
    void BroadcastQueuedEventsImpl(const BSScrapArray<GraphEvent>& queue);
};

// src: PC_PDB_2019
template <class T, unsigned int InlineCount>
class BSTSmallArray
{
public:
    T& operator[](unsigned int index)
    {
        return (usingInlineStorage ? reinterpret_cast<T*>(&inlineStorage) : heapStorage)[index];
    }

private:
    unsigned int capacity : 31;
    unsigned int usingInlineStorage : 1;
    union
    {
        T* heapStorage;
        typename std::aligned_storage<sizeof(T) * InlineCount, __alignof(T)>::type inlineStorage;
    };

public:
    unsigned int size;
};



// src: PC_PDB_2019 layout and cache helper signatures
class BSAnimationGraphVariableCache
{
    BSTArray<AnimVariableCacheInfo> namedVariables;
    BSTArray<hkbVariableValue*> indexedVariables;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSSpinLock& lock;
};

// src: PC_PDB_2019
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    unsigned int ProcessGraphEvent(const BSFixedString& arEvt);
    bool SendEventToSubManagers(const BSFixedString& arEvt);

private:
    class DependentManagerSmartPtr;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel> > spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel> > spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    BSTArray<GraphEvent> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    unsigned int uiActiveGraph;
    unsigned int uiGenerateDepth;
};

void MoveTo_BSAnimationGraphManager(BSScrapArray<GraphEvent>& source, BSTArray<GraphEvent>& destination);

// src: PC_PDB_2019 0x1416086a0
unsigned int BSAnimationGraphManager::ProcessGraphEvent(const BSFixedString& arEvt)
{
    unsigned int result = 0;
    BSScrapArray<GraphEvent> eventQueueA;
    eventQueueA.InitialReserve(32);
    BSTSmartPointer<BShkbAnimationGraph> spactiveGraph;
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (uiActiveGraph < spGraphA.size)
        {
            const BSTSmartPointer<BShkbAnimationGraph>& activeGraph = spGraphA[uiActiveGraph];
            if (activeGraph)
            {
                spactiveGraph = activeGraph;
                if (spGraphA[uiActiveGraph]->ReceiveRequestImpl(arEvt, &eventQueueA))
                    result = 1;
            }
        }
    }

    SendEventToSubManagers(arEvt);
    if (eventQueueA.size != 0)
    {
        if (uiGenerateDepth > 0)
            MoveTo_BSAnimationGraphManager(eventQueueA, EventQueueA);
        else if (spactiveGraph)
            spactiveGraph->BroadcastQueuedEventsImpl(eventQueueA);
    }
    return result;
}
}   // namespace ns_BSAnimationGraphManager_ProcessGraphEvent
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141608a90  bsanimation/BSAnimationGraphManager.cpp:355
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAnimationGraphManager_AddDependentManager_BSTArray {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019, intrusive policy named in the function signature.
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* ptr)
    {
        if (ptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
        }
    }

    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0) {
            delete ptr;
        }
    }
};

// src: PC_PDB_2019, pointer layout and policy from the function signature.
template <class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        RefCount<T>::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pPtr);
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};



// src: PC_PDB_2019, the event queue stores pairs of fixed strings.
template <class First, class Second>
struct BSTTuple;

// src: PC_PDB_2019, single-element graph array layout.
template <class T>
class BSTSmallArray<T, 1> : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)> > {
};

class BSAnimationGraphManager;
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPtr;
typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> ChannelArray;
typedef BSTArray<ChannelPtr, BSScrapArrayAllocator> ScrapChannelArray;

bool BSTArray_AppendTo_BSAnimationGraphChannel(const ChannelArray* source, ScrapChannelArray& destination);

// src: PC_PDB_2019, animation variable cache layout.
class BSAnimationGraphVariableCache {
public:
    BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCacheA;
    BSTArray<hkbVariableValue*, BSTArrayHeapAllocator> VariableQuickLookupA;
    BSSpinLock& rLock;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> spGraphToCacheFor;
};

// src: PC_PDB_2019, manager layout.
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019, dependent pointer type. Its low bit stores a flag.
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* get() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedPtr & ~uintptr_t(1));
        }

    private:
        uintptr_t taggedPtr;
    };

    bool AddDependentManager(const ManagerPtr& aspGraphManager,
                             const ChannelArray& arAdditionalChannelsToLink);

private:
    template <class Allocator>
    bool RegisterChannelsHelper(const BSTArray<ChannelPtr, Allocator>& channels,
                                ChannelArray* bumpedChannels);

    ChannelArray spBoundChannelA;
    ChannelArray spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

typedef BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator> DependentManagerArray;
uint32_t BSTArray_Add_DependentManagerSmartPtr(DependentManagerArray* managers, ManagerPtr manager, bool bindChannels);


// src: PC_PDB_2019 0x141608a90
bool BSAnimationGraphManager::AddDependentManager(const ManagerPtr& aspGraphManager,
                                                 const ChannelArray& arAdditionalChannelsToLink)
{
    const uint32_t additionalCount = arAdditionalChannelsToLink.size;
    const uint32_t boundCount = spBoundChannelA.size;
    ScrapChannelArray channelsToBind;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&channelsToBind);
        channelsToBind.InitialReserve(functor, boundCount + additionalCount, sizeof(ChannelPtr));
    }
    BSTArray_AppendTo_BSAnimationGraphChannel(&spBoundChannelA, channelsToBind);
    BSTArray_AppendTo_BSAnimationGraphChannel(&arAdditionalChannelsToLink, channelsToBind);

    bool result;
    {
        BSAutoLock<BSSpinLock> lock(slDependentManagerLock);
        DependentManagerArray& managers = spSubManagersA;  // Q14: Share the array reference across lookup and insertion.
        const uint32_t noIndex = UINT32_MAX;
        uint32_t index = noIndex;
        for (uint32_t i = 0; i < managers.size && index == noIndex; ++i) {
            if (aspGraphManager.get() == static_cast<DependentManagerSmartPtr*>(managers.data)[i].get()) {
                index = i;
            }
        }

        result = index != noIndex;
        if (aspGraphManager.get() && !result) {
            BSTArray_Add_DependentManagerSmartPtr(&managers, aspGraphManager, true);
            {
                BSAutoLock<BSSpinLock> updateLock(aspGraphManager->slUpdateLock);
                aspGraphManager->RegisterChannelsHelper(channelsToBind, &aspGraphManager->spBumpedChannelA);
            }
            result = true;
        }
    }
    ChannelPtr* items = static_cast<ChannelPtr*>(channelsToBind.data);
    if (items) {
        const uint32_t count = channelsToBind.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~ChannelPtr();
        }
        channelsToBind.Deallocate();
        channelsToBind.size = 0;
    }
    return result;
}
}   // namespace ns_BSAnimationGraphManager_AddDependentManager_BSTArray
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141608e00  bsanimation/BSAnimationGraphManager.cpp:387
namespace ns_BSAnimationGraphManager_Save {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct IAnimationStreamWrite {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60(uint32_t* pSize);
    virtual void v68();
    virtual void v70(uint64_t* pVal);
};

struct Obj_1608e00 {
    uint8_t unk00[0x40];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" void* __fastcall BShkbAnimationGraph_GetGraphTypeImpl(void* item);
extern "C" uint64_t __fastcall BSFixedString_QString(void* p);
extern "C" uint8_t __fastcall BShkbAnimationGraph_SaveImpl(void* item, IAnimationStreamWrite* s, uint8_t flag);

uint8_t __fastcall LocalTarget(Obj_1608e00* self, IAnimationStreamWrite* s, uint8_t abSaveClipInfo) {
    uint8_t ok = 1;
    LockGuard guard(&self->lock);
    uint32_t sz = self->size;
    s->v60(&sz);
    for (uint32_t i = 0; i < self->size; ++i) {
        uint64_t val = BSFixedString_QString(BShkbAnimationGraph_GetGraphTypeImpl(self->at(i)));
        s->v70(&val);
        if (BShkbAnimationGraph_SaveImpl(self->at(i), s, abSaveClipInfo) && ok) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
}   // namespace ns_BSAnimationGraphManager_Save

// @f4 0x141608f50  bsanimation/BSAnimationGraphManager.cpp:414
namespace ns_BSAnimationGraphManager_Load {
// src: PC_PDB_2019 0x141608f50

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    const char* pData;
};

class IAnimationStreamRead
{
public:
    virtual ~IAnimationStreamRead();
    virtual void DoGetVersion();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual void ReadUInt(unsigned int& aruiValue);  // +0x68
    virtual void Vf70();
    virtual void ReadString(BSFixedString& arValue); // +0x78
};

class BSAnimationGraphLoadScrapper
{
public:
    virtual ~BSAnimationGraphLoadScrapper();
    virtual bool Load(IAnimationStreamRead& arReadFrom) const;
};


template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key kKey;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0xe0 - 0x20];
    Entry* pEntries;                  // +E0
};

typedef BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, BSTSingletonImplicit> GraphLoadScrapperFactory;

class BShkbAnimationGraph
{
public:
    const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl() const;
private:
    friend class BSAnimationGraphManager;
    bool LoadImpl(IAnimationStreamRead& arReadFrom);
};


template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};

template <class T>
struct PointerArray
{
    typedef BSTArrayIterator<T*> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    T** pData;                 // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

template <class T>
struct SmallPointerArray
{
    T* operator[](unsigned int auiIndex) const
    {
        T* const* ppData = (uiFlags & 0x80000000) ? reinterpret_cast<T* const*>(&pHeap) : pHeap;
        return ppData[auiIndex];
    }

    unsigned int uiFlags;      // +0x00
    unsigned int uiPad04;
    T** pHeap;                 // +0x08 (or the local element)
    unsigned int uiSize;       // +0x10
    unsigned int uiPad14;
};

class BSAnimationGraphManager
{
public:
    bool Load(IAnimationStreamRead& arReadFrom);

    void* pVtbl;                                          // +0x00
    unsigned int uiRefCount;                              // +0x08
    unsigned int uiPad0c;
    PointerArray<BSAnimationGraphChannel> spBoundChannelA;   // +0x10
    char pad28[0x40 - 0x28];
    SmallPointerArray<BShkbAnimationGraph> spGraphA;        // +0x40
    char pad58[0xc8 - 0x58];
    BSSpinLock slUpdateLock;                              // +0xc8
};

bool BSAnimationGraphManager::Load(IAnimationStreamRead& arReadFrom)
{
    bool bResult = true;
    unsigned int uinumGraphToLoad = 0;
    arReadFrom.ReadUInt(uinumGraphToLoad);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < uinumGraphToLoad; ++i) {
        const bool bSameGraphs = uinumGraphToLoad == spGraphA.uiSize;
        BSFixedString graphType;
        arReadFrom.ReadString(graphType);
        if (bSameGraphs && graphType == spGraphA[i]->BShkbAnimationGraph_GetGraphTypeImpl()) {
            if (spGraphA[i]->LoadImpl(arReadFrom) && bResult)
                bResult = true;
            else
                bResult = false;
        }
        else {
            const GraphLoadScrapperFactory::Entry* pEntry = BSTSingletonImplicit<GraphLoadScrapperFactory>::QInstance().Find(graphType);
            if (pEntry) {
                const BSAnimationGraphLoadScrapper* pScrapper = pEntry->pValue;
                if (pScrapper)
                    pScrapper->Load(arReadFrom);
            }
            bResult = false;
        }
    }
    for (PointerArray<BSAnimationGraphChannel>::iterator it = spBoundChannelA.begin(), itEnd = spBoundChannelA.end(); it != itEnd; ++it)
        (*it)->ResetImpl();
    return bResult;
}
}   // namespace ns_BSAnimationGraphManager_Load

// @f4 0x141609160  bsanimation/BSAnimationGraphManager.cpp:448
namespace ns_BSAnimationGraphManager_RevertManager {
template <class T>
class BSScrapArray {
public:
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t size;
};

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

struct Obj;
bool __fastcall TargetFunc(Obj* self);

class BShkbAnimationGraph {
    friend bool __fastcall TargetFunc(Obj* self);
    bool DeactivateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* out);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph);
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        T* ptr;
        uint64_t inlineBuf[N];
    };                         // 0x08
    uint32_t size;             // 0x10
    uint32_t pad14;

    T& operator[](uint32_t i) {
        T* p = local ? (T*)inlineBuf : ptr;
        return p[i];
    }
};

struct Obj {
    uint64_t unk00[8];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> arr_40; // 0x40
    uint64_t unk58[6];
    BSAnimationGraphVariableCache cache_88; // 0x88
    uint64_t unk90[7];
    BSSpinLock lock_c8; // 0xc8
    uint64_t unkD0;
    uint32_t idx_d8;    // 0xd8
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

bool __fastcall TargetFunc(Obj* self) {
    bool ok = true;
    LockGuard guard(&self->lock_c8);
    for (uint32_t i = 0; i < self->arr_40.size; ++i) {
        ok = self->arr_40[i].ptr && self->arr_40[i].ptr->DeactivateImpl(0) && ok;
    }
    if (self->idx_d8 < self->arr_40.size) {
        self->cache_88.SetAnimationGraph(self->arr_40[self->idx_d8]);
    }
    return ok;
}
}   // namespace ns_BSAnimationGraphManager_RevertManager

// @f4 0x141609910  bscore/BSTArray.inl:641
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_Add_DependentManagerSmartPtr {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141609910 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};



// src: PDB 1.10.155 (Acquire and Release and their parameter, with the bodies of the game's own copies 0x1400b07d0 and
// 0x1400b3f80)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the copy constructor and its parameter, the destructor); the copy constructor with the
// body of the game's own copy 0x1400d1f90, the destructor with that of 0x1400ab940
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructor from a pointer object and SetFlag with their parameters); the constructor
// with the body of the game's own copy 0x14160be80 (the pointer object is built in the storage), SetFlag with that of
// 0x14160dc50; a private stand-in until include/ has it
template <class T, unsigned int FlagCount>
class BSTPointerAndFlags
{
public:
    BSTPointerAndFlags(const T& arspInitial) { new (&uiPtrAndFlagsStorage) T(arspInitial); }

    void SetFlag(unsigned int auiFlagIndex, bool abValue)
    {
        uiPtrAndFlagsStorage = (uiPtrAndFlagsStorage & ~(1ull << auiFlagIndex)) |
                               (static_cast<unsigned __int64>(abValue) << auiFlagIndex);
    }

private:
    unsigned __int64 uiPtrAndFlagsStorage;
};

// src: PDB 1.10.155 (bases, the nested dependent manager type, the virtual destructor); a private stand-in until
// include/ has it
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    class DependentManagerSmartPtr;

    virtual ~BSAnimationGraphManager();
};

// src: PDB 1.10.155 (base, the constructor from a manager and a flag); the flag is bit 0, the bit QChannelsLinked reads
// (its copy 0x14160d740); the parameter names are ours; a private stand-in until include/ has it
class BSAnimationGraphManager::DependentManagerSmartPtr
    : public BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>
{
public:
    DependentManagerSmartPtr(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager,
                             const bool abChannelsLinked)
        : BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>(arspManager)
    {
        SetFlag(0, abChannelsLinked);
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add and ConstructItems with their
// parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    template <class FirstArgument, class SecondArgument>
    unsigned int Add(FirstArgument aP0, SecondArgument aP1);

private:
    template <class FirstArgument, class SecondArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, FirstArgument aP0, SecondArgument aP1)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1);
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member template; the body is the template's for this element and these arguments. A slot is added
// at the end (growing the block when it is full) and the dependent manager entry is built in it from the given manager
// and flag; the slot's index is returned, or 0xFFFFFFFF when nothing could be added.
template <>
template <>
unsigned int BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::Add<
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, bool>(
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> aP0, bool aP1)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(BSAnimationGraphManager::DependentManagerSmartPtr));
    if (index != 0xFFFFFFFF)
        ConstructItems<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, bool>(index, 1, aP0,
                                                                                                          aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_DependentManagerSmartPtr
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416099f0  bsanimation/BSAnimationGraphManager.cpp:526
namespace ns_BSAnimationGraphManager_AddDependentManagerHelper_BSScrapArrayAllocator {
class BSAnimationGraphChannel;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer();

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class First, class Second>
    uint32_t Add(First first, Second second);
};

class BSAnimationGraphManager {
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* GetManager() const {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedManager & ~uintptr_t(1));
        }

    private:
        uintptr_t taggedManager;
    };

    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;

    template <class Allocator>
    bool AddDependentManagerHelper(const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
                                   const BSTArray<ChannelPtr, Allocator>& arChannelsToLink);

    template <class Allocator>
    bool RegisterChannelsHelper(const BSTArray<ChannelPtr, Allocator>& arChannelsToLink,
                                BSTArray<ChannelPtr>* bumpedChannels);

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    friend class BSTSmartPointer<BSAnimationGraphManager>;

    void* eventSinkVtable;
    volatile long refCount;
    BSTArray<ChannelPtr> spBoundChannelA;
    BSTArray<ChannelPtr> spBumpedChannelA;
    unsigned char spGraphA[24];
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    unsigned char eventQueueAndVariableCache[88];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
};

// src: PC_PDB_2019 0x1416099f0
template <>
bool BSAnimationGraphManager::AddDependentManagerHelper<BSScrapArrayAllocator>(
    const ManagerPtr& aspGraphManager, bool abLinkChannelsC,
    const BSTArray<ChannelPtr, BSScrapArrayAllocator>& arChannelsToLink) {
    BSAutoLock<BSSpinLock> dependentLock(slDependentManagerLock);
    BSTArray<DependentManagerSmartPtr>& subManagers = spSubManagersA;
    const uint32_t count = subManagers.size;
    const uint32_t notFound = uint32_t(-1);
    uint32_t foundIndex = notFound;
    for (uint32_t index = 0; index < count && foundIndex == notFound; ++index) {
        if (aspGraphManager.pPtr == subManagers[index].GetManager())
            foundIndex = index;
    }

    bool found = foundIndex != notFound;
    if (aspGraphManager.pPtr && !found) {
        subManagers.Add(aspGraphManager, abLinkChannelsC);
        if (abLinkChannelsC) {
            BSAutoLock<BSSpinLock> updateLock(aspGraphManager.pPtr->slUpdateLock);
            aspGraphManager.pPtr->RegisterChannelsHelper(arChannelsToLink, &aspGraphManager.pPtr->spBumpedChannelA);
        }
        found = true;
    }
    return found;
}
}   // namespace ns_BSAnimationGraphManager_AddDependentManagerHelper_BSScrapArrayAllocator

// @f4 0x141609cd0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSAnimationGraphChannel {
// src: PC_PDB_2019 0x141609cd0
#define BSTARRAY_SPECIAL_MEMBERS

class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arSource) : pObject(arSource.pObject)
    {
        if (arSource.pObject)
            _InterlockedIncrement(&arSource.pObject->iRefCount);
    }

    T* pObject;
};

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<ChannelPointer, BSTArrayHeapAllocator>::AppendTo<ChannelPointer, BSScrapArrayAllocator>(
    BSTArray<ChannelPointer, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSAnimationGraphChannel
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14160a4d0  bsanimation/BSAnimationGraphManager.cpp:48
namespace ns_MoveTo_BSAnimationGraphManager {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    uint32_t Add(const T& item);
    void Clear()
    {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

typedef BSTTuple<BSFixedString, BSFixedString> Tuple;

// MoveTo<BSScrapArray<Tuple>, BSTArray<Tuple, BSTArrayHeapAllocator> > in an anonymous namespace
void MoveTo_BSAnimationGraphManager(BSScrapArray<Tuple>& arSource, BSTArray<Tuple, BSTArrayHeapAllocator>& arDest)
{
    uint32_t newSize = arDest.size + arSource.size;
    if (newSize > arDest.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arDest);
        BSTArrayBase_SetAllocSize(&arDest, allocator, arDest.capacity, newSize, 16);
    }
    Tuple* first = arSource.begin();
    Tuple* last = arSource.end();
    for (Tuple* it = first; it != last; ++it)
        arDest.Add(*it);
    arSource.Clear();
}
}   // namespace ns_MoveTo_BSAnimationGraphManager

// @f4 0x14160b600  bsanimation/BSAnimationGraphManager.cpp:634
namespace ns_BSAnimationGraphManager_UnregisterChannels_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A counted reference to a channel.  src: PC_PDB_2019 (BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>)
class Unknown_ChannelPtr {
public:
    Unknown_ChannelPtr(const Unknown_ChannelPtr& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&aRhs.pPtr->uiRefCount));
        }
    }
    ~Unknown_ChannelPtr()
    {
        BSAnimationGraphChannel* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    BSAnimationGraphChannel* operator->() const { return pPtr; }
    operator BSAnimationGraphChannel*() const { return pPtr; }

    BSAnimationGraphChannel* pPtr;
};

// `anonymous namespace'::ChannelFindFunctor: whether the channel has the name.  src: PC_PDB_2019 0x141609690
bool ChannelFindFunctor(Unknown_ChannelPtr aspChannel, const BSFixedString& arName);

// A BSTArrayAllocatorFunctor<...>, its vtable set by hand.
struct Unknown_HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct Unknown_ScrapFunctor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A BSTArray of channel references on the heap allocator.
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_ChannelPtr& operator[](uint32_t auiIndex) { return static_cast<Unknown_ChannelPtr*>(data)[auiIndex]; }

    // src: f4decomp_symbols.json (BSTArray<BSTSmartPointer<BSAnimationGraphChannel,...>,BSTArrayHeapAllocator>::Remove)
    void BSTArray_Remove_BSAnimationGraphChannel(uint32_t auiIndex, uint32_t auiCount);

    void Add(const Unknown_ChannelPtr& aItem)
    {
        Unknown_HeapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ChannelPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_ChannelPtr* pSlot = static_cast<Unknown_ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown_ChannelPtr(aItem);
            }
        }
    }

    uint32_t Find(bool (*aFunc)(Unknown_ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    uint32_t ReverseFind(bool (*aFunc)(Unknown_ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = size - 1; i != 0xffffffff && uiIndex == 0xffffffff; --i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

// A BSScrapArray of channel references.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    const Unknown_ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown_ChannelPtr*>(data)[auiIndex]; }

    void Add(const Unknown_ChannelPtr& aItem)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ChannelPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_ChannelPtr* pSlot = static_cast<Unknown_ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown_ChannelPtr(aItem);
            }
        }
    }
};

// src: PC_PDB_2019 BSAnimationGraphManager (layout up to spBumpedChannelA)
class BSAnimationGraphManager {
public:
    virtual void Unk00();

    // Takes the given channels out of the bound channels and binds again the bumped channels of the same name.
    // src: PC_PDB_2019 0x14160b600 (UnregisterChannels<BSScrapArrayAllocator>)
    void UnregisterChannels(const Unknown_ScrapArray& aspGraphChanA, Unknown_ScrapArray& arRestoredChanA);

    uint32_t uiRefCount;
    Unknown_HeapArray spBoundChannelA;
    Unknown_HeapArray spBumpedChannelA;
};

void BSAnimationGraphManager::UnregisterChannels(const Unknown_ScrapArray& aspGraphChanA, Unknown_ScrapArray& arRestoredChanA)
{
    for (uint32_t i = 0; i < aspGraphChanA.size; ++i) {
        if (aspGraphChanA[i]) {
            uint32_t uiIndex = spBoundChannelA.Find(ChannelFindFunctor, aspGraphChanA[i]->ChannelName);
            if (uiIndex != 0xffffffff) {
                spBoundChannelA.BSTArray_Remove_BSAnimationGraphChannel(uiIndex, 1);
                uint32_t uiBumped = spBumpedChannelA.ReverseFind(ChannelFindFunctor, aspGraphChanA[i]->ChannelName);
                if (uiBumped != 0xffffffff) {
                    Unknown_ChannelPtr spChannel(spBumpedChannelA[uiBumped]);
                    spBumpedChannelA.BSTArray_Remove_BSAnimationGraphChannel(uiBumped, 1);
                    spBoundChannelA.Add(spChannel);
                    arRestoredChanA.Add(spChannel);
                }
            }
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_UnregisterChannels_BSScrapArrayAllocator

// @f4 0x14160b880  bsanimation/BSAnimationGraphManager.cpp:634
namespace ns_BSAnimationGraphManager_UnregisterChannels_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A counted reference to a channel.  src: PC_PDB_2019 (BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>)
class Unknown_ChannelPtr {
public:
    Unknown_ChannelPtr(const Unknown_ChannelPtr& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&aRhs.pPtr->uiRefCount));
        }
    }
    ~Unknown_ChannelPtr()
    {
        BSAnimationGraphChannel* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    BSAnimationGraphChannel* operator->() const { return pPtr; }
    operator BSAnimationGraphChannel*() const { return pPtr; }

    BSAnimationGraphChannel* pPtr;
};

// `anonymous namespace'::ChannelFindFunctor: whether the channel has the name.  src: PC_PDB_2019 0x141609690
bool ChannelFindFunctor(Unknown_ChannelPtr aspChannel, const BSFixedString& arName);

// A BSTArrayAllocatorFunctor<...>, its vtable set by hand.
struct Unknown_HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* pHeap;
    void* data;
    uint32_t capacity;
};

struct Unknown_ScrapFunctor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A BSTArray of channel references on the heap allocator.
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_ChannelPtr& operator[](uint32_t auiIndex) { return static_cast<Unknown_ChannelPtr*>(data)[auiIndex]; }
    const Unknown_ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown_ChannelPtr*>(data)[auiIndex]; }

    // src: f4decomp_symbols.json (BSTArray<BSTSmartPointer<BSAnimationGraphChannel,...>,BSTArrayHeapAllocator>::Remove)
    void BSTArray_Remove_BSAnimationGraphChannel(uint32_t auiIndex, uint32_t auiCount);

    void Add(const Unknown_ChannelPtr& aItem)
    {
        Unknown_HeapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ChannelPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_ChannelPtr* pSlot = static_cast<Unknown_ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown_ChannelPtr(aItem);
            }
        }
    }

    uint32_t Find(bool (*aFunc)(Unknown_ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }

    uint32_t ReverseFind(bool (*aFunc)(Unknown_ChannelPtr, const BSFixedString&), const BSFixedString& arKey)
    {
        uint32_t uiIndex = 0xffffffff;
        for (uint32_t i = size - 1; i != 0xffffffff && uiIndex == 0xffffffff; --i) {
            if (aFunc((*this)[i], arKey)) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

// A BSScrapArray of channel references.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    const Unknown_ChannelPtr& operator[](uint32_t auiIndex) const { return static_cast<const Unknown_ChannelPtr*>(data)[auiIndex]; }

    void Add(const Unknown_ChannelPtr& aItem)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ChannelPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_ChannelPtr* pSlot = static_cast<Unknown_ChannelPtr*>(data) + index;
            if (pSlot) {
                new (pSlot) Unknown_ChannelPtr(aItem);
            }
        }
    }
};

// src: PC_PDB_2019 BSAnimationGraphManager (layout up to spBumpedChannelA)
class BSAnimationGraphManager {
public:
    virtual void Unk00();

    // Takes the given channels out of the bound channels and binds again the bumped channels of the same name.
    // src: PC_PDB_2019 0x14160b880 (UnregisterChannels<BSTArrayHeapAllocator>)
    void UnregisterChannels(const Unknown_HeapArray& aspGraphChanA, Unknown_ScrapArray& arRestoredChanA);

    uint32_t uiRefCount;
    Unknown_HeapArray spBoundChannelA;
    Unknown_HeapArray spBumpedChannelA;
};

void BSAnimationGraphManager::UnregisterChannels(const Unknown_HeapArray& aspGraphChanA, Unknown_ScrapArray& arRestoredChanA)
{
    for (uint32_t i = 0; i < aspGraphChanA.size; ++i) {
        if (aspGraphChanA[i]) {
            uint32_t uiIndex = spBoundChannelA.Find(ChannelFindFunctor, aspGraphChanA[i]->ChannelName);
            if (uiIndex != 0xffffffff) {
                spBoundChannelA.BSTArray_Remove_BSAnimationGraphChannel(uiIndex, 1);
                uint32_t uiBumped = spBumpedChannelA.ReverseFind(ChannelFindFunctor, aspGraphChanA[i]->ChannelName);
                if (uiBumped != 0xffffffff) {
                    Unknown_ChannelPtr spChannel(spBumpedChannelA[uiBumped]);
                    spBumpedChannelA.BSTArray_Remove_BSAnimationGraphChannel(uiBumped, 1);
                    spBoundChannelA.Add(spChannel);
                    arRestoredChanA.Add(spChannel);
                }
            }
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_UnregisterChannels_BSTArrayHeapAllocator

// @f4 0x14160bb00  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_ef7c0a6e {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct BSActiveGraphIfInactiveEvent {
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class BShkbAnimationGraph {
public:
    uint64_t vtable;                                                    // 00
    uint64_t refCount;                                                  // 08
    BSTEventSource<BSActiveGraphIfInactiveEvent> ActiveGraphIfInactiveEventSource; // 10
};

// src: PC_PDB_2019 0x14160bb00
class BSAnimationGraphManager {
public:
    template <class Functor>
    void VisitActiveGraph(const Functor& arFunctorC) const;

    uint64_t vtable;                    // 00 BSTEventSink<BSAnimationGraphEvent>
    uint32_t refCount;                  // 08 BSIntrusiveRefCounted
    uint32_t pad0C;
    uint8_t spBoundChannelA[0x18];      // 10
    uint8_t spBumpedChannelA[0x18];     // 28
    uint32_t spGraphCapacity;           // 40 BSTSmallArray: high bit set = local storage
    uint32_t pad44;
    BShkbAnimationGraph* spGraphData;   // 48 heap pointer, or the local element
    uint32_t spGraphSize;               // 50
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];       // 58
    uint8_t EventQueueA[0x18];          // 70
    uint8_t VariableCache[0x40];        // 88
    mutable BSSpinLock slUpdateLock;    // c8
    mutable BSSpinLock slDependentManagerLock; // d0
    uint32_t uiActiveGraph;             // d8
    uint32_t uiGenerateDepth;           // dc
};

// The lambda: tells the active graph that it is active again.
struct NotifyActiveGraphIfInactive {
    void operator()(BShkbAnimationGraph* apGraph) const
    {
        BSActiveGraphIfInactiveEvent event;
        apGraph->ActiveGraphIfInactiveEventSource.Notify(event);
    }
};

template <class Functor>
void BSAnimationGraphManager::VisitActiveGraph(const Functor& arFunctorC) const
{
    MemoryContextScope context(0x73);
    BSAutoLock<BSSpinLock> locker(slUpdateLock);
    if (uiActiveGraph < spGraphSize) {
        BShkbAnimationGraph* const* graphs = (spGraphCapacity & 0x80000000) ? &spGraphData : (BShkbAnimationGraph* const*)spGraphData;
        arFunctorC(graphs[uiActiveGraph]);
    }
}

template void BSAnimationGraphManager::VisitActiveGraph<NotifyActiveGraphIfInactive>(const NotifyActiveGraphIfInactive&) const;
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_ef7c0a6e
