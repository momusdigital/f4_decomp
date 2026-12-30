// src/f4staging/f4blk_140230000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14023d2f0
namespace f4m_14023d2f0 {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
class HandleManager;
struct LOADED_REF_DATA;

// src: PC_PDB_2019 (reference handle layout)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: reasoned name (the invalid reference handle)
extern const ObjectRefHandle DAT_1438cce04;

// src: RTTI (reference handle base); modding community (packed count)
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t QHandleIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (form layout)
class TESForm
{
public:
    virtual ~TESForm();

    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: RTTI (reference event sink bases)
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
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

// src: modding community (event source layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingUnregistrations;
    bool notifying;
};

// src: RTTI (base classes); modding community (reference data layout)
class TESObjectREFR :
    public TESForm,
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
    ObjectRefHandle GetHandle(); // src: PC_PDB_2019 0x140411410

    TESObjectCELL* parentCell;
    NiPoint3 angle;
    NiPoint3 location;
    uint64_t unresolvedReferenceData;
    TESBoundObject* objectReference;
    uint16_t refScale;
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 (smart pointer type)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(T* replacement)
    {
        if (object != replacement) {
            T* previous = object;
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return object; }
    T* operator->() const { return object; }
    T& operator*() const { return *object; }

private:
    T* object;
};

// src: modding community (handle table entry layout)
struct BSPointerHandleManagerEntry
{
    uint32_t handle;
    BSHandleRefObject* object;
};

// src: reasoned name (the table indexed by reference handles)
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (reference handle lookup)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result)
    {
        uint32_t value = handle.handle;
        if (value) {
            uint32_t index = value & 0x1fffff;
            uint32_t age = value & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[index];
            result = static_cast<T*>(entry.object);
            if (!(entry.handle & 0x4000000) || (entry.handle & 0x3e00000) != age ||
                result->QHandleIndex() != index) {
                handle.handle = 0;
                result = nullptr;
            }
        } else {
            result = nullptr;
        }
        return result != nullptr;
    }
};

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};

// src: PC_PDB_2019 (BaseExtraList)
// src: modding-community layout (head of the list, tail link, presence flags)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;    // src: PC_PDB_2019 0x140080680

    BSExtraData* pHead;         // 00
    BSExtraData** ppTail;       // 08
    uint8_t* pFlags;            // 10
};

// src: reasoned name (one power link of a reference: the form id of the linked reference, then the link index)
struct PowerLinkEntry
{
    uint32_t uiFormID;          // 00
    uint32_t uiIndex;           // 04
};

// src: PC_PDB_2019 (ExtraPowerLinks; extra data type 0xd0)
// src: reasoned name (the member: the links of the reference)
class ExtraPowerLinks : public BSExtraData
{
public:
    BSTArray<PowerLinkEntry, BSTArrayHeapAllocator> kLinks;     // 18
};

// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    template <class F>
    void ForEachPowerLink(F& arFunc);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x14021f080
template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, const T& value);

// src: reasoned name (splines recorded after the update attempt)
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> DAT_1458df740;

namespace BSContainer
{
    // src: PC_PDB_2019 (callback return type)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace Workshop
{
    struct ContextData;

    // src: PC_PDB_2019 0x14023d2f0 (class layout)
    struct UpdateAllSplinesFunc
    {
        BSContainer::ForEachResult operator()(ObjectRefHandle ahSplineRef, unsigned int aLinkType);

        const ContextData& rContext;
        ObjectRefHandle hRef;
        bool bAllSplinesValid;
    };
}

namespace SplineUtils
{
    // src: PC_PDB_2019 (callback type); reasoned names (known and discovered endpoints)
    struct FindOtherEndpointFunc
    {
        explicit FindOtherEndpointFunc(const ObjectRefHandle& endpoint) :
            hEndpoint(endpoint), hOtherEnd(DAT_1438cce04), uiOtherLinkType(0)
        {
        }

        BSContainer::ForEachResult operator()(ObjectRefHandle reference, unsigned int linkType)
        {
            if (reference.handle != hEndpoint.handle) {
                hOtherEnd = reference;
                uiOtherLinkType = linkType;
            }
            return hOtherEnd.handle != DAT_1438cce04.handle ? BSContainer::kStop : BSContainer::kContinue;
        }

        ObjectRefHandle hEndpoint;
        ObjectRefHandle hOtherEnd;
        unsigned int uiOtherLinkType;
    };

    // src: PC_PDB_2019 0x140200b50
    bool UpdateSpline(const Workshop::ContextData* context, TESObjectREFR& spline,
                      TESObjectREFR& firstEnd, unsigned int firstLinkType,
                      TESObjectREFR& otherEnd, unsigned int otherLinkType);
}

// src: PC_PDB_2019 0x140227430 (ExtraDataList::ForEachPowerLink<SplineUtils::FindOtherEndpointFunc>)
// Hands the handle and link index of every power link of the list to the function until it answers stop; the
// list's read lock is held only for the search.
template <class F>
void ExtraDataList::ForEachPowerLink(F& arFunc)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(GetExtraDataLocked(0xd0));
    if (pLinks) {
        PowerLinkEntry* pIt = pLinks->kLinks.size ? static_cast<PowerLinkEntry*>(pLinks->kLinks.data) : 0;
        PowerLinkEntry* pEnd =
            pLinks->kLinks.size ? static_cast<PowerLinkEntry*>(pLinks->kLinks.data) + pLinks->kLinks.size : 0;
        for (; pIt != pEnd; ++pIt) {
            TESObjectREFR* pLinked = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pIt->uiFormID));
            BSPointerHandle<TESObjectREFR> hLinked(pLinked ? pLinked->GetHandle() : DAT_1438cce04);
            if (arFunc(hLinked, pIt->uiIndex) == BSContainer::kStop)
                break;
        }
    }
}

// src: PC_PDB_2019 0x14023d2f0
BSContainer::ForEachResult Workshop::UpdateAllSplinesFunc::operator()(ObjectRefHandle ahSplineRef,
                                                                     unsigned int aLinkType)
{
    NiPointer<TESObjectREFR> spupdateRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spupdateRef);
    NiPointer<TESObjectREFR> spwireSpline;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahSplineRef, spwireSpline);

    if (spwireSpline && spupdateRef) {
        SplineUtils::FindOtherEndpointFunc wireEndFunc(hRef);
        spwireSpline->extraList->ForEachPowerLink(wireEndFunc);

        NiPointer<TESObjectREFR> spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(wireEndFunc.hOtherEnd, spotherEnd);
        if (spotherEnd) {
            bool updated = SplineUtils::UpdateSpline(&rContext, *spwireSpline, *spupdateRef, aLinkType,
                                                     *spotherEnd, wireEndFunc.uiOtherLinkType);
            bAllSplinesValid = bAllSplinesValid && updated;
        }

        AddUnique(DAT_1458df740, spwireSpline->GetHandle());
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_14023d2f0
