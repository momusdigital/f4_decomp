// src/f4staging/f4blk_1400a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>

// @f4 0x1400a2630
namespace f4m_1400a2630 {
extern uint32_t DAT_1438cce04;  // invalid reference handle

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A rotation;  // inferred
    NiPoint3A position;  // inferred
    TESBoundObject* baseObject;  // inferred
};

class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

typedef BSPointerHandle<TESObjectREFR> RoomHandle;
typedef BSSimpleList<RoomHandle> RoomList;

class RoomRefData
{
public:
    // Field names inferred from the room and portal accessors.
    RoomList portals;
    RoomList rooms;
    bool master;
};

class ExtraRoomRefData : public BSExtraData
{
public:
    RoomRefData* roomData;  // inferred
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);
};

struct BSTObjectArenaScrapAlloc;
template <class K, class V, class Entry, class Alloc, int Size, int Flags>
class BSTBTreePolicy
{
public:
    bool SetAtIfNotPresentImpl(const K& key, const V& value);
};

template <class K, class V, class Entry, class Alloc, int Size, int Flags>
class BSTBTree : public BSTBTreePolicy<K, V, Entry, Alloc, Size, Flags> {};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

namespace
{
// src: PC_PDB_2019 0x1400a2630
RoomHandle GetMasterRoomRecurse(ExtraDataList& arEList, BSTScrapSet<RoomHandle>& arRoomsTouchedMap)
{
    RoomHandle result;
    ExtraRoomRefData* extra = static_cast<ExtraRoomRefData*>(arEList.GetByType(0x77));
    if (extra)
    {
        RoomList* node = &extra->roomData->rooms;
        while (node && node->m_item.uiHandle && result.uiHandle == DAT_1438cce04)
        {
            RoomHandle htest = node->m_item;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htest, spref);
            if (spref)
            {
                ExtraRoomRefData* linked = static_cast<ExtraRoomRefData*>(spref->spExtraList.pPtr->GetByType(0x77));
                if (!linked || linked->roomData->master ||
                    (!linked->roomData->rooms.m_pkNext && !linked->roomData->rooms.m_item.uiHandle))
                    result = htest;
            }
            node = node->m_pkNext;
        }

        node = &extra->roomData->rooms;
        while (node && node->m_item.uiHandle && result.uiHandle == DAT_1438cce04)
        {
            RoomHandle htest = node->m_item;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htest, spref);
            if (spref && arRoomsTouchedMap.Map.SetAtIfNotPresentImpl(htest, htest))
                result = GetMasterRoomRecurse(*spref->spExtraList.pPtr, arRoomsTouchedMap);
            node = node->m_pkNext;
        }
    }
    return result;
}
}
}   // namespace f4m_1400a2630

// @f4 0x1400a28f0
namespace f4m_1400a28f0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct RoomRefList {
    uint32_t item;
    uint32_t pad04;
    void* next;
    RoomRefList() : item(0), next(nullptr) {}
};

class RoomRefData {
public:
    RoomRefList portalList;
    RoomRefList roomList;
    uint8_t unk20;
    uint8_t pad21[7];
    void* unk28;
    void* unk30;

    RoomRefData()
        : unk20(0)
        , unk28(nullptr)
        , unk30(nullptr) {}

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
};

class ExtraRoomRefData : public BSExtraData {
public:
    RoomRefData* data;

    ExtraRoomRefData(RoomRefData* d);

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

extern "C" BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);

RoomRefData* FUN_1400a28f0(ExtraDataList* list) {
    ExtraRoomRefData* extra = static_cast<ExtraRoomRefData*>(list->GetByType(0x77));
    if (!extra) {
        extra = new ExtraRoomRefData(new RoomRefData());
        FUN_140042fa0(list, extra);
    }
    RoomRefData* data = extra->data;
    if (!data) {
        data = new RoomRefData();
        extra->data = data;
    }
    return data;
}
}   // namespace f4m_1400a28f0

// @f4 0x1400a2db0
namespace f4m_1400a2db0 {
class BGSKeyword;
class ExtraDataList;
class ExtraLinkedRef;
struct SmartPtr_14000ac90;
class TESForm;
class TESObjectREFR;
bool ResolveHandle_14000ac90(unsigned int const *, SmartPtr_14000ac90 &);
uint64_t FUN_1400a2db0(uint64_t *a1,uint64_t *a2);
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
    bool RemovePromotedRefOwner(TESForm *);
};
class ExtraLinkedRef {
public:
    void SetLinkedRef(BGSKeyword *, TESObjectREFR *, bool);
    static bool IsTransientLinkedRefKeyword(BGSKeyword const *);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

uint64_t FUN_1400a2db0(uint64_t *a1,uint64_t *a2)
{
    uint8_t *self;
    uint8_t *v4;
    struct { int64_t v; } w_v5;
    bool v6;
    uint8_t *this_00;
    int64_t home_10;

    home_10 = 0;
    ResolveHandle_14000ac90((unsigned int const *)((uint32_t *)(a2 + 1)), *(SmartPtr_14000ac90 *)((uint8_t *)&home_10));
    w_v5.v = home_10;
    if (home_10 != 0) {
        v6 = ExtraLinkedRef::IsTransientLinkedRefKeyword((BGSKeyword const *)((uint8_t *)*a2));
        if (!v6) {
            self = *(uint8_t **)(w_v5.v + 0x100);
            v4 = (uint8_t *)*a2;
            MemoryContextScope ctx0(0x5e);
            this_00 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('P')));
            if (this_00 != (uint8_t *)0x0) {
                ((ExtraLinkedRef *)((uint8_t *)this_00))->SetLinkedRef((BGSKeyword *)(v4), (TESObjectREFR *)((uint8_t *)0x0), false);
            }
        }
        ((ExtraDataList *)(*(uint8_t **)(w_v5.v + 0x100)))->RemovePromotedRefOwner((TESForm *)(*(uint8_t **)*a1));
        DecRefCount((uint8_t *)(w_v5.v + 0x20));
    }
    return 1;
}
}   // namespace f4m_1400a2db0
