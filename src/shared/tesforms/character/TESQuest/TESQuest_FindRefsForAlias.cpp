#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "ActorValueOwner.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <float.h>
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class Actor;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
class BGSLocation;
class BGSStoryEvent;
class ExtraDataList;
class TESBoundObject;
class TESGlobal;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;
class TESQuest;
class TESWorldSpace;
struct INSTANCE_FILTER;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;                        // BSUntypedPointerHandle<21,5>::hNull
extern __declspec(thread) unsigned int etMemContextS;              // the current thread's memory context

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// ---- arrays ----



template <class T, class TAllocator> class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiReserve) { InitialReserve(auiReserve); }
    ~BSTArray() { Clear(); }

    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }
    T* QItems() { return static_cast<T*>(TAllocator::QBuffer()); }
    const T* QItems() const { return static_cast<const T*>(TAllocator::QBuffer()); }
    T& operator[](unsigned int auiIndex) { return QItems()[auiIndex]; }
    const T& QRandomItem() const { return (*this)[BSRandom::UnsignedInt(size)]; }
    const T& operator[](unsigned int auiIndex) const { return QItems()[auiIndex]; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : QItems()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : QItems() + QSize()); }

    void Clear()
    {
        if (TAllocator::QBuffer())
        {
            DestructItems(0, size);
            TAllocator::Deallocate();
            size = 0;
        }
    }

    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
    }

    void RemoveFastInline(unsigned int auiIndex, unsigned int auiCount)
    {
        DestructItems(auiIndex, auiCount);
        const unsigned int uiLast = size - auiIndex - auiCount;
        const unsigned int uiMoved = uiLast < auiCount ? uiLast : auiCount;
        MoveItems(QItems(), auiIndex, size - uiMoved, uiMoved, sizeof(T));
        size -= auiCount;
    }

    unsigned int Add(const T& arItem);
    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);
    template <class T1, class A1> bool CopyTo(BSTArray<T1, A1>& arDest) const;

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = QItems() + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
        {
            pItem->~T();
            ++pItem;
        }
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned int auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// A few items inside the array itself, then a heap block.
template <int iBytes> class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? cBuffer : pBuffer; }
    const void* QBuffer() const { return bLocal ? cBuffer : pBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    union
    {
        void* pBuffer;
        unsigned char cBuffer[iBytes];
    };
};

template <class T> class BSTArray<T, BSTSmallArrayHeapAllocator<4> > : public BSTSmallArrayHeapAllocator<4>, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }
    const T* QItems() const { return static_cast<const T*>(QBuffer()); }
    const T& operator[](unsigned int auiIndex) const { return QItems()[auiIndex]; }
    unsigned int Add(const T& arItem);
};

template <class T, int iCount> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * iCount> >
{
};

typedef BSTSmallArray<ObjectRefHandle, 1> ObjectRefHandleSmallArray;

// ---- hash tables and scrap sets ----

struct BSTSetKeyValuePolicy {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class P> struct BSTScatterTableEntry
{
    K Key;                              // 0x0
    V Value;                            // 0x8
    BSTScatterTableEntry* pNext;        // 0x10
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, unsigned int uiMin> struct BSTScatterTableTraits {};

extern const unsigned int BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;                           // BSTScatterTable's end-of-chain marker

template <class TTraits> class BSTScatterTableBase
{
public:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy), pTable(0) {}

    unsigned int uiPad;                 // 0x0
    unsigned int uiCapacity;            // 0x4
    unsigned int uiFree;                // 0x8
    unsigned int uiLastFree;            // 0xc
    const void* pSentinel;              // 0x10
    uint64_t AllocatorPad;              // 0x18
    void* pTable;                       // 0x20

protected:
    ~BSTScatterTableBase();
    bool SetAtImpl(const unsigned int& arKey, const unsigned int& arValue);
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> >, 8> > FormIDScatterTable;

template <class K, template <class> class THash, template <class> class TAlloc> struct BSTSetTraits {};

template <class TTraits> class BSTSetBase
{
public:
    bool GetIsElement(const unsigned int& arItem) const;
};

class FormIDSetTable : public FormIDScatterTable
{
public:
    bool SetAt(const unsigned int& arItem) { return SetAtImpl(arItem, arItem); }
};

template <class K, class V> struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;

    unsigned int uiPad;                 // 0x0
    unsigned int uiCapacity;            // 0x4
    unsigned int uiFree;                // 0x8
    unsigned int uiLastFree;            // 0xc
    const Entry* pSentinel;             // 0x10
    uint64_t AllocatorPad;              // 0x18
    Entry* pTable;                      // 0x20
};

template <class K, class V, template <class, class> class TTable> class BSTHashMap
{
public:
    typedef typename TTable<K, V>::Entry Entry;

    bool GetAt(const K& arKey, V& arValue) const
    {
        const Entry* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arValue = pEntry->Value;
            return true;
        }
        return false;
    }

    uint64_t Pad;                       // 0x0
    TTable<K, V> Table;                 // 0x8

private:
    const Entry* FindEntry(const K& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (Table.pTable)
        {
            const Entry* pEntry = &Table.pTable[uiHash & (Table.uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != Table.pSentinel);
            }
        }
        return pFound;
    }
};

// BSTSet<unsigned int>
class FormIDSet : public BSTSetBase<BSTSetTraits<unsigned int, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >
{
public:
    bool SetAt(const unsigned int& arItem) { return Table.SetAt(arItem); }

    uint64_t Pad;                       // 0x0
    FormIDSetTable Table;               // 0x8
};



template <class K, class V, class E, class A, int iNodeSize, int iFlag> class BSTBTreePolicy : public A
{
public:
    struct Node
    {
        unsigned char Entries[0x20];    // 0x0
        Node* pNext;                    // 0x20
        unsigned char Children[0x40];   // 0x28
        unsigned int uiCount;           // 0x68
    };

    BSTBTreePolicy() : uiSize(0), uiMinimum(8), pRoot(0), pFree(0)
    {
        Node* pNode = static_cast<Node*>(A::Allocate(iNodeSize));
        pNode->uiCount = 0;
        pNode->pNext = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();
    bool SetAtIfNotPresentImpl(const K& arKey, const V& arValue);

    unsigned int uiSize;                // 0x8
    unsigned int uiMinimum;             // 0xc
    Node* pRoot;                        // 0x10
    Node* pFree;                        // 0x18
};

template <class T> class BSTScrapSet
{
public:
    struct Entry {};

    explicit BSTScrapSet(unsigned int auiReserve) {}
    bool SetAtIfNotPresent(const T& arItem) { return Tree.SetAtIfNotPresentImpl(arItem, arItem); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Tree;
};
template <> BSTScrapSet<unsigned int>::BSTScrapSet(unsigned int auiReserve);

// The memory context of the current thread, set for the length of a scope.
class AutoMemContext
{
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

// ---- timers and locks ----

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 iStartTime;                 // 0x0
    __int64 iInterval;                  // 0x8
};

class PeriodicUpdateTimer : public BSPrecisionTimer
{
public:
    bool QTimedOut() const { return GetTimer() - iStartTime > iInterval; }

    unsigned int uiUpdateCount;         // 0x10
    bool bStopped;                      // 0x14
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class Calendar
{
public:
    unsigned int GetHoursPassed() const;
};
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

// ---- forms ----

namespace TESObjectREFRDef
{
    class ILinkedReferenceFunctor
    {
    public:
        virtual ~ILinkedReferenceFunctor() {}
        virtual BSContainer::ForEachResult operator()(BGSKeyword* apKeyword, TESObjectREFR* apRef) const = 0;
    };
}


namespace
{
    class CheckRefAgainstConditionsFunc;
}

class ExtraDataList
{
public:
    void SetOverrideName(const char* apName);
    void AddLocationRefType(BGSLocationRefType* apRefType);
    void SetLocation(BGSLocation* apLocation);
    void ForEachLinkedRefChild(TESObjectREFRDef::ILinkedReferenceFunctor& arFunctor);
    void ForEachLinkedRef(const CheckRefAgainstConditionsFunc& arFunctor);   // ForEachLinkedRef<CheckRefAgainstConditionsFunc>
};

class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    TESObjectREFR();
    static void* operator new(size_t auiSize);

    virtual void UnkVf250();
    virtual void UnkVf258();
    virtual void UnkVf260();
    virtual void UnkVf268();
    virtual void UnkVf270();
    virtual void SetEditorLocation(BGSLocation* apLocation);           // slot 79 (+0x278)
    virtual void UnkVf280();
    virtual void UnkVf288();
    virtual void UnkVf290();
    virtual void UnkVf298();
    virtual void UnkVf2A0();
    virtual void UnkVf2A8();
    virtual void UnkVf2B0();
    virtual void UnkVf2B8();
    virtual void UnkVf2C0();
    virtual void UnkVf2C8();
    virtual void UnkVf2D0();
    virtual void UnkVf2D8();
    virtual void UnkVf2E0();
    virtual void UnkVf2E8();
    virtual void UnkVf2F0();
    virtual void UnkVf2F8();
    virtual void UnkVf300();
    virtual void UnkVf308();
    virtual void UnkVf310();
    virtual void UnkVf318();
    virtual void UnkVf320();
    virtual void UnkVf328();
    virtual void UnkVf330();
    virtual void UnkVf338();
    virtual void UnkVf340();
    virtual void UnkVf348();
    virtual void UnkVf350();
    virtual void UnkVf358();
    virtual void UnkVf360();
    virtual void UnkVf368();
    virtual void UnkVf370();
    virtual void UnkVf378();
    virtual void UnkVf380();
    virtual void UnkVf388();
    virtual void UnkVf390();
    virtual void UnkVf398();
    virtual void UnkVf3A0();
    virtual void UnkVf3A8();
    virtual void UnkVf3B0();
    virtual void UnkVf3B8();
    virtual void UnkVf3C0();
    virtual void UnkVf3C8();
    virtual void UnkVf3D0();
    virtual void UnkVf3D8();
    virtual void UnkVf3E0();
    virtual void UnkVf3E8();
    virtual void UnkVf3F0();
    virtual void UnkVf3F8();
    virtual void UnkVf400();
    virtual void UnkVf408();
    virtual void UnkVf410();
    virtual void UnkVf418();
    virtual void UnkVf420();
    virtual void UnkVf428();
    virtual void UnkVf430();
    virtual void UnkVf438();
    virtual void UnkVf440();
    virtual void UnkVf448();
    virtual void UnkVf450();
    virtual void UnkVf458();
    virtual void UnkVf460();
    virtual void UnkVf468();
    virtual void UnkVf470();
    virtual void UnkVf478();
    virtual void UnkVf480();
    virtual void UnkVf488();
    virtual void UnkVf490();
    virtual void UnkVf498();
    virtual void UnkVf4A0();
    virtual void UnkVf4A8();
    virtual void UnkVf4B0();
    virtual void UnkVf4B8();
    virtual void UnkVf4C0();
    virtual void UnkVf4C8();
    virtual void UnkVf4D0();
    virtual void UnkVf4D8();
    virtual void UnkVf4E0();
    virtual void UnkVf4E8();
    virtual void UnkVf4F0();
    virtual void UnkVf4F8();
    virtual void UnkVf500();
    virtual void UnkVf508();
    virtual void UnkVf510();
    virtual void UnkVf518();
    virtual void UnkVf520();
    virtual void UnkVf528();
    virtual void UnkVf530();
    virtual void UnkVf538();
    virtual void UnkVf540();
    virtual void UnkVf548();
    virtual void SetObjectReference(TESBoundObject* apObject);         // slot 170 (+0x550)
    virtual void UnkVf558();
    virtual void UnkVf560();
    virtual void UnkVf568();
    virtual void UnkVf570();
    virtual void UnkVf578();
    virtual void UnkVf580();
    virtual void UnkVf588();
    virtual void UnkVf590();
    virtual void UnkVf598();
    virtual void UnkVf5A0();
    virtual void UnkVf5A8();
    virtual void UnkVf5B0();
    virtual void UnkVf5B8();
    virtual void UnkVf5C0();
    virtual void UnkVf5C8();
    virtual void UnkVf5D0();
    virtual void UnkVf5D8();
    virtual void UnkVf5E0();
    virtual void UnkVf5E8();
    virtual void UnkVf5F0();
    virtual void UnkVf5F8();
    virtual bool IsDead(bool abNotEssential) const;                    // slot 192 (+0x600)

    ObjectRefHandle GetHandle();
    bool MustRefPersist(bool abCheckContainer);
    bool GetRefRespawns() const;
    TESWorldSpace* GetWorldSpace() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreDisabled, bool abIgnoreWorldSpace, bool abUseParentCell) const;
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);

    bool GetDeleted() const { return (iFormFlags & 0x20) != 0; }
    bool GetDisabled() const { return (iFormFlags & 0x800) != 0; }
    bool GetFormFlag14() const { return (iFormFlags & 0x4000) != 0; }
    const NiPoint3A& GetLocation() const { return data.Location; }
    void SetLocation(const NiPoint3A& arLocation) { data.Location = arLocation; }

    uint64_t ActorValueEventSource[11];   // 0x60
    TESObjectCELL* pParentCell;         // 0xb8
    OBJ_REFR data;                      // 0xc0
    LOADED_REF_DATA* pLoadedData;                  // 0xf0
    BGSInventoryList* pInventoryList;               // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;          // 0x108
    unsigned char eModelState;          // 0x10a
    bool bPredestroyed;                 // 0x10b
    unsigned char pad_010c[0x4];
};

class Actor : public TESObjectREFR
{
public:
    explicit Actor(bool abPlayer);
    bool ShouldReset(unsigned int auiHours, bool abForce) const;
    unsigned short GetLevel() const;

    unsigned char ActorData[0x380];     // 0x110
};

class HandleManager;
template <class THandle> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int QAge() const { return uiHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return uiHandleEntryBits & 0x4000000; }

        unsigned int uiHandleEntryBits;         // 0x0
        NiPointer<BSHandleRefObject> spPointer; // 0x8
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class TManager> class BSPointerHandleManagerInterface
{
public:
    // The look-up through a handle that may not be changed.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                arspSmartPointerOut = 0;
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

inline NiPointer<TESObjectREFR> QSmartPointer(const ObjectRefHandle& arhRef)
{
    NiPointer<TESObjectREFR> spref;
    ObjectRefHandleManager::GetSmartPointer(arhRef, spref);
    return spref;
}

class PlayerCharacter : public Actor
{
};
extern NiPointer<PlayerCharacter> pPlayer;

class TESBoundObject : public TESForm
{
};
extern TESBoundObject* pXMarker;                              // the default marker base object

class TESNPC : public TESBoundObject
{
public:
    static Actor* GetUniqueActor(TESNPC* apNPC);
};

class TESWorldSpace
{
public:
    static bool IsFixedRef(TESObjectREFR* apRef);
    static int GetKeyForWorldCoord(const NiPoint3& arPoint);
};

struct UniqueNPCData
{
    TESNPC* pNPC;                       // 0x0
    unsigned int uiFormID;              // 0x8
    BGSLocation* pEditorLocation;       // 0x10
};

struct SPECIAL_REF_DATA
{
    BGSLocationRefType* pRefType;       // 0x0
    unsigned int uiFormID;              // 0x8
    unsigned int uiPad0c;               // 0xc
    uint64_t Unk10;                     // 0x10
};

struct ConditionCheckParams
{
    ConditionCheckParams();
    void InitFromForm(const TESForm* apForm);

    TESObjectREFR* pActionRef;          // 0x0
    uint64_t Unk08[11];                 // 0x8
    unsigned int uiUnk60;               // 0x60
    bool bUnk64;                        // 0x64
};

class TESConditionItem;
class TESCondition
{
public:
    bool IsEmpty() const { return pHead == 0; }
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;                        // 0x0
};

// ---- leveled lists and object templates ----

struct INSTANCE_FILTER
{
    INSTANCE_FILTER() : uiUnk00(0), bUnk04(false), bUnk05(false), bUnk06(false) {}
    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arFilter);
    bool IsEmpty() const { return uiUnk00 == 0 && !bUnk04 && !bUnk05 && KeywordsA.QEmpty(); }

    unsigned int uiUnk00;               // 0x0
    bool bUnk04;                        // 0x4
    bool bUnk05;                        // 0x5
    bool bUnk06;                        // 0x6
    BSScrapArray<BGSKeyword*> KeywordsA;   // 0x8
};

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();

    uint64_t Unk00[3];
};

struct CALCED_OBJECT
{
    TESBoundObject* pObject;            // 0x0
    const char* pOverrideName;          // 0x8
    uint64_t Unk10;                     // 0x10
    ContainerItemExtra Extra;           // 0x18
    INSTANCE_FILTER Filter;             // 0x30
};

enum LeveledListAllBelowForce
{
    LEVELED_LIST_ALL_BELOW_DEFAULT = 0
};

class TESLeveledList
{
public:
    void CalculateCurrentFormList(unsigned short ausLevel, unsigned short ausCount, BSScrapArray<CALCED_OBJECT>& arOutA, LeveledListAllBelowForce aeForce,
                                  bool abUnk, INSTANCE_FILTER* apFilter, const char* apName);
};

class TESBoundObject_68 : public TESBoundObject
{
public:
    unsigned char BoundData[0x48];      // 0x20
};

class TESLevItem : public TESBoundObject_68, public TESLeveledList
{
};

namespace BGSMod
{
    namespace Template
    {
        class Items
        {
        public:
            static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtra, const INSTANCE_FILTER* apFilter, bool abUnk);
        };
    }
}

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);                    // TESForm::GetFormByNumericID
void TESForm_SetTemporary(TESForm* apForm);                               // TESForm::SetTemporary

namespace
{
    class CheckEventRefFunc;
    class FindUnloadedSpecialRefsForRefTypeVisitor;
}

class BGSLocation : public TESForm
{
public:
    static bool IsRefDisabled(unsigned int auiFormID);
    void ForEachSpecialRef(FindUnloadedSpecialRefsForRefTypeVisitor& arVisitor) const;   // ForEachSpecialRef<FindUnloadedSpecialRefsForRefTypeVisitor>
    template <class TFunctor> BSContainer::ForEachResult ForEachUniqueNPC(TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        const unsigned int uiCount = UniqueNPCsA.QSize();
        for (unsigned int i = 0; i < uiCount && eResult == BSContainer::FOR_EACH_CONTINUE; ++i)
            eResult = arFunctor(UniqueNPCsA[i]);
        return eResult;
    }
    bool GetDeleted() const { return (iFormFlags & 0x20) != 0; }
    ObjectRefHandle QWorldRef() const { return hWorldRef; }

    unsigned char Data20[0x50];         // 0x20
    ObjectRefHandle hWorldRef;          // 0x70
    unsigned char Data74[0x24];         // 0x74
    BSTArray<UniqueNPCData, BSTArrayHeapAllocator> UniqueNPCsA;   // 0x98
};

class TESDataHandler
{
public:
    enum { FORM_LOCATION = 107 };

    template <class TFunctor> void ForEachFormOfType(int aeType, TFunctor& arFunctor)
    {
        for (TESForm* pForm : FormArraysA[aeType])
        {
            if (pForm && arFunctor(pForm) == BSContainer::FOR_EACH_STOP)
                break;
        }
    }

    unsigned char Data000[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> FormArraysA[159];   // 0x68
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TES
{
public:
    unsigned short GetDeadCount(TESNPC* apNPC);
    void ForEachLoadedReference(const CheckRefAgainstConditionsFunc& arFunctor, TESObjectCELL* apFirstCell) const;   // ForEachLoadedReference<CheckRefAgainstConditionsFunc>
};
extern TES* tes;

class ActorHandleArray : public BSTArray<ActorHandle, BSTArrayHeapAllocator>
{
public:
    void BSTArray_ForEach_Actor_CheckRefAgainstConditionsFunc(const CheckRefAgainstConditionsFunc& arFunctor);   // ForEach<CheckRefAgainstConditionsFunc>
};

class ProcessLists
{
public:
    void ForAllActors(const CheckRefAgainstConditionsFunc& arFunctor) const;   // ForAllActors<CheckRefAgainstConditionsFunc>

    unsigned char Data000[0xa0];
    ActorHandleArray* pLoadedActorsA;   // 0xa0
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class BGSStoryEvent
{
public:
    ObjectRefHandle QRef(unsigned int auiMember) const;
    void ForEachRefMember(const CheckEventRefFunc& arFunctor) const;   // ForEachRefMember<CheckEventRefFunc>

    unsigned int uiID;                  // 0x0
    unsigned int uiIndex;               // 0x4
    uint64_t MemberArray[6];            // 0x8
};

extern BSFixedString BGSRefAlias_CollType;                                // the type name of a reference collection alias

class BGSBaseAlias
{
public:
    enum ALIAS_FLAGS
    {
        ALIAS_ALLOW_REUSE = 1 << 3,
        ALIAS_ALLOW_DEAD = 1 << 4,
        ALIAS_LOADED_ONLY = 1 << 5,
        ALIAS_ALLOW_DISABLED = 1 << 7,
        ALIAS_ALLOW_RESERVED = 1 << 9,
        ALIAS_ALLOW_DESTROYED = 1 << 12,
        ALIAS_CLOSEST = 1 << 13,
        ALIAS_ACTORS_ONLY = 1 << 18
    };

    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(TESQuest* apQuest);
    virtual const BSFixedString& QType() const;
    virtual const TESQuest* QExternalQuest() const;

    bool QAllowReuse() const { return (uiFlags & ALIAS_ALLOW_REUSE) != 0; }
    bool QAllowDead() const { return (uiFlags & ALIAS_ALLOW_DEAD) != 0; }
    bool QLoadedOnly() const { return (uiFlags & ALIAS_LOADED_ONLY) != 0; }
    bool QAllowDisabled() const { return (uiFlags & ALIAS_ALLOW_DISABLED) != 0; }
    bool QAllowReserved() const { return (uiFlags & ALIAS_ALLOW_RESERVED) != 0; }
    bool QAllowDestroyed() const { return (uiFlags & ALIAS_ALLOW_DESTROYED) != 0; }
    bool QClosest() const { return (uiFlags & ALIAS_CLOSEST) != 0; }
    bool QActorsOnly() const { return (uiFlags & ALIAS_ACTORS_ONLY) != 0; }

    const char* pName;                  // 0x8
    TESQuest* pOwnerQuest;              // 0x10
    unsigned int uiAliasID;             // 0x18
    unsigned int uiFlags;               // 0x1c
    unsigned short usFillType;          // 0x20
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    enum FILL_TYPE
    {
        FILL_CONDITIONS = 0,
        FILL_FORCED = 1,
        FILL_LOCATION = 2,
        FILL_EVENT = 3,
        FILL_CREATED = 4,
        FILL_EXTERNAL = 5,
        FILL_UNIQUE_ACTOR = 6,
        FILL_NEAR = 7
    };
    enum
    {
        NO_ALIAS = 0xffffffff,
        ANY_EVENT_REF = 0x7fffffff
    };
    enum NEAR_TYPE
    {
        NEAR_LINKED_CHILD = 0,
        NEAR_LINKED_REF = 1
    };

    union GenericFillData
    {
        struct { unsigned int uiClosestAliasID; } Conditions;
        struct { unsigned int hRefBits; } Forced;
        struct { unsigned int uiLocAliasID; BGSLocationRefType* pRefType; } Location;
        struct { unsigned int uiEventIndex; unsigned int uiPad; unsigned int uiMember; } Event;
        struct { TESBoundObject* pObject; unsigned int uiAliasID : 31; unsigned int bInAlias : 1; } Created;
        struct { const TESQuest* pQuest; unsigned int uiAliasID; } External;
        struct { TESNPC* pNPC; } UniqueActor;
        struct { unsigned int uiAliasID; uint64_t eNearType; } Near;
        uint64_t Data[3];
    };

    // Each of these reads one member of the fill data; an alias that is filled another way gives the default.
    unsigned int QClosestAliasID() const { return usFillType == FILL_CONDITIONS ? FillData.Conditions.uiClosestAliasID : NO_ALIAS; }
    const ObjectRefHandle& QForcedRef() const
    {
        return usFillType == FILL_FORCED ? reinterpret_cast<const ObjectRefHandle&>(FillData.Forced.hRefBits) : BSUntypedPointerHandle_21_5_hNull;
    }
    unsigned int QLocationAliasID() const { return usFillType == FILL_LOCATION ? FillData.Location.uiLocAliasID : NO_ALIAS; }
    // The reference type a location fill looks for.
    // @f4-second-body 0x1405856c0
    BGSLocationRefType* QForcedRefType() const { return usFillType == FILL_LOCATION ? FillData.Location.pRefType : 0; }
    unsigned int QEventIndex() const { return usFillType == FILL_EVENT ? FillData.Event.uiEventIndex : NO_ALIAS; }
    unsigned int QEventMember() const { return usFillType == FILL_EVENT ? FillData.Event.uiMember : NO_ALIAS; }
    // The object a created fill places.
    // @f4-second-body 0x140585660
    TESBoundObject* QCreateObject() const { return usFillType == FILL_CREATED ? FillData.Created.pObject : 0; }
    unsigned int QCreateAtAliasID() const { return usFillType == FILL_CREATED ? FillData.Created.uiAliasID : NO_ALIAS; }
    unsigned int QExternalAliasID() const { return usFillType == FILL_EXTERNAL ? FillData.External.uiAliasID : NO_ALIAS; }
    TESNPC* QUniqueActor() const { return usFillType == FILL_UNIQUE_ACTOR ? FillData.UniqueActor.pNPC : 0; }
    unsigned int QNearAliasID() const { return usFillType == FILL_NEAR ? FillData.Near.uiAliasID : NO_ALIAS; }
    // Q14: written as a choice with a default, like the accessors above
    bool QNearLinkedChild() const { return usFillType == FILL_NEAR ? FillData.Near.eNearType == NEAR_LINKED_CHILD : false; }
    bool QNearLinkedRef() const { return usFillType == FILL_NEAR ? FillData.Near.eNearType == NEAR_LINKED_REF : false; }

    TESCondition* QConditions() const { return pConditions; }
    bool QHasConditions() const { return pConditions && !pConditions->IsEmpty(); }

    GenericFillData FillData;           // 0x28
    TESCondition* pConditions;          // 0x40
};

struct QUEST_DATA
{
    enum { QUEST_CACHE_CONDITIONS = 1 << 12 };
    bool QCacheConditions() const { return (usFlags & QUEST_CACHE_CONDITIONS) != 0; }

    float fDelay;                       // 0x0
    unsigned short usFlags;             // 0x4
    unsigned char ucPriority;           // 0x6
    unsigned char ucType;               // 0x7
};

// Looks for one reference among the aliased ones.
struct FindAliasedRef
{
    FindAliasedRef(bool& arbFound, unsigned int auiFormID) : bFound(arbFound), uiFormID(auiFormID) {}
    BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const
    {
        if (apRef && apRef->iFormID == uiFormID)
            bFound = true;
        return bFound ? BSContainer::FOR_EACH_STOP : BSContainer::FOR_EACH_CONTINUE;
    }

    bool& bFound;                       // 0x0
    unsigned int uiFormID;              // 0x8
};

class TESQuest : public TESForm
{
public:
    static bool CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
    static bool IsFormReserved(unsigned int auiFormID);

    template <class TFunctor> void ForEachAliasedRef(const TFunctor& arFunctor) const;
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const;

private:
    ObjectRefHandle FindRefsForAlias(BGSRefAlias* apAlias, ObjectRefHandleSmallArray* apOutRefCollA, const BGSStoryEvent* apTriggerEvent,
                                     PeriodicUpdateTimer* apTimer, bool& arbTimedOut) const;
    ObjectRefHandle DoGetAliasedRef(unsigned int auiAliasID) const;
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    bool CheckIsRefAlreadyAliased(unsigned int auiFormID) const;
    bool IsRefInAlias(unsigned int auiFormID) const
    {
        bool bfound = false;
        ForEachAliasedRef(FindAliasedRef(bfound, auiFormID));
        return bfound;
    }

public:
    unsigned char Data020[0x50];        // 0x20
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;      // 0x70
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;   // 0x88
    BSTArray<ObjectRefHandleSmallArray, BSTArrayHeapAllocator> hAliasedHandlesA;   // 0xb8
    mutable BSReadWriteLock AliasAccessLock;   // 0xd0
    BGSLocation* pNonDormantLocation;   // 0xd8
    TESGlobal* pQuestCompleteXPGlobal;  // 0xe0
    BSFixedString cSWFFile;             // 0xe8
    QUEST_DATA data;                    // 0xf0
};

extern const ObjectRefHandle hPlayer_2;                        // the player's handle

// @f4-second-body 0x1405f3840
inline ObjectRefHandle TESQuest::DoGetAliasedRef(unsigned int auiAliasID) const
{
    ObjectRefHandle hresult(BSUntypedPointerHandle_21_5_hNull);
    if (auiAliasID == 0xfffffffe)
    {
        hresult = hPlayer_2;
    }
    else
    {
        const unsigned int uiIndex = GetAliasIndex(auiAliasID);
        if (uiIndex != 0xffffffff)
            hresult = hAliasedHandlesA[uiIndex].QSize() > 0 ? hAliasedHandlesA[uiIndex][0] : BSUntypedPointerHandle_21_5_hNull;
    }
    return hresult;
}

// @f4-second-body 0x1405dcf60
ObjectRefHandle TESQuest::GetAliasedRef(unsigned int auiAliasID) const
{
    BSAutoReadLock Locker(AliasAccessLock);
    return DoGetAliasedRef(auiAliasID);
}

// ---- the search functors ----

namespace
{

struct UNLOADED_NPC_DATA
{
    UNLOADED_NPC_DATA() : uiFormID(0), pNPC(0), pLocation(0), pEditorLocation(0) {}

    unsigned int uiFormID;              // 0x0
    TESNPC* pNPC;                       // 0x8
    BGSLocation* pLocation;             // 0x10
    BGSLocation* pEditorLocation;       // 0x18
};

typedef BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> ObjectRefHandleArray;
typedef BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> UnloadedNPCArray;
typedef BSTArray<SPECIAL_REF_DATA, BSTArrayHeapAllocator> SpecialRefArray;

class CheckRefAgainstConditionsFunc : public TESObjectREFRDef::ILinkedReferenceFunctor
{
public:
    CheckRefAgainstConditionsFunc()
        : pGoodRefsA(0), pTimer(0), pConditions(0), pTimedOutRef(0), uiTimedOutRefID(0), bAllowDead(false), bAllowDisabled(false),
          bAllowReserved(false), bAllowDestroyed(false), bContinued(false) {}
    virtual BSContainer::ForEachResult operator()(BGSKeyword* apKeyword, TESObjectREFR* apRef) const;

    // Sets what the next references are checked for and forgets the last timed out one.
    // @f4-second-body 0x1405f7c10
    void SetEvalData(TESCondition* apConditions, const TESForm* apForm, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed)
    {
        pConditions = apConditions;
        bAllowDead = abAllowDead;
        bAllowDisabled = abAllowDisabled;
        bAllowReserved = abAllowReserved;
        bAllowDestroyed = abAllowDestroyed;
        uiTimedOutRefID = 0;
        pTimedOutRef = 0;
        bContinued = false;
        ParamData.InitFromForm(apForm);
    }
    void ReGetTimedOutRef(NiPointer<TESObjectREFR>& arspRef);

    ConditionCheckParams ParamData;     // 0x8
    ObjectRefHandleArray* pGoodRefsA;   // 0x70
    PeriodicUpdateTimer* pTimer;        // 0x78
    TESCondition* pConditions;          // 0x80
    TESObjectREFR* pTimedOutRef;        // 0x88
    unsigned int uiTimedOutRefID;       // 0x90
    bool bAllowDead;                    // 0x94
    bool bAllowDisabled;                // 0x95
    bool bAllowReserved;                // 0x96
    bool bAllowDestroyed;               // 0x97
    bool bContinued;                    // 0x98
};

// @f4-second-body 0x1405f5d90
void CheckRefAgainstConditionsFunc::ReGetTimedOutRef(NiPointer<TESObjectREFR>& arspRef)
{
    TESForm* pform = TESForm_GetFormByNumericID(uiTimedOutRefID);
    arspRef = pform ? pform->IsReference() : 0;
    pTimedOutRef = arspRef;
}

// Keeps the references of an event that an alias may take.
class CheckEventRefFunc
{
public:
    CheckEventRefFunc(BGSRefAlias*& arpAlias, const TESQuest* apQuest, BSScrapArray<ObjectRefHandle>& arGoodRefsA)
        : pAlias(arpAlias), pQuest(apQuest), GoodRefsA(arGoodRefsA) {}
    void operator()(const ObjectRefHandle& arhRef) const;

    BGSRefAlias*& pAlias;               // 0x0
    const TESQuest* pQuest;             // 0x8
    BSScrapArray<ObjectRefHandle>& GoodRefsA;   // 0x10
};

// Orders references by their distance from another one.
class CompareRefDistanceFunc
{
public:
    explicit CompareRefDistanceFunc(const NiPointer<TESObjectREFR>& arspCloseRef) : spCloseRef(arspCloseRef) {}
    bool operator()(const ObjectRefHandle& arhLeft, const ObjectRefHandle& arhRight) const
    {
        NiPointer<TESObjectREFR> spleft;
        NiPointer<TESObjectREFR> spright;
        ObjectRefHandleManager::GetSmartPointer(arhLeft, spleft);
        ObjectRefHandleManager::GetSmartPointer(arhRight, spright);
        return spleft && spright
            && spleft->GetDistanceSqFromReference(spCloseRef, false, false, true) < spright->GetDistanceSqFromReference(spCloseRef, false, false, true);
    }

    const NiPointer<TESObjectREFR>& spCloseRef;   // 0x0
};

class FindUnloadedSpecialRefsForRefTypeVisitor
{
public:
    FindUnloadedSpecialRefsForRefTypeVisitor(SpecialRefArray& arGoodDataA, BGSRefAlias* apAlias)
        : GoodDataA(arGoodDataA), pRefType(apAlias->QForcedRefType()), pAlias(apAlias), bAllowDead(apAlias->QAllowDead()),
          bAllowDisabled(apAlias->QAllowDisabled()), bAllowReserved(apAlias->QAllowReserved()), bAllowDestroyed(apAlias->QAllowDestroyed()) {}

    SpecialRefArray& GoodDataA;         // 0x0
    BGSLocationRefType* pRefType;       // 0x8
    BGSRefAlias* pAlias;                // 0x10
    bool bAllowDead;                    // 0x18
    bool bAllowDisabled;                // 0x19
    bool bAllowReserved;                // 0x1a
    bool bAllowDestroyed;               // 0x1b
};

class FindUnloadedUniqueActorForAliasVisitor
{
public:
    FindUnloadedUniqueActorForAliasVisitor(UNLOADED_NPC_DATA& arData, BGSRefAlias* apAlias) : Data(arData), pAlias(apAlias), bFound(false) {}
    // @f4-second-body 0x1405f0680
    BSContainer::ForEachResult operator()(const UniqueNPCData& arData)
    {
        if (arData.pNPC == pAlias->QUniqueActor())
        {
            if ((pAlias->QAllowDead() || !tes->GetDeadCount(arData.pNPC)) && (pAlias->QAllowDisabled() || !BGSLocation::IsRefDisabled(arData.uiFormID))
                && (pAlias->QAllowReserved() || !TESQuest::IsFormReserved(arData.uiFormID)))
            {
                Data.uiFormID = arData.uiFormID;
                Data.pEditorLocation = arData.pEditorLocation;
            }
            bFound = true;
        }
        return bFound ? BSContainer::FOR_EACH_STOP : BSContainer::FOR_EACH_CONTINUE;
    }

    UNLOADED_NPC_DATA& Data;            // 0x0
    BGSRefAlias* pAlias;                // 0x8
    bool bFound;                        // 0x10
};

// Finds the location that holds the unloaded unique actor of an alias.
struct LocationUnloadedUniqueActorFunctor
{
    explicit LocationUnloadedUniqueActorFunctor(FindUnloadedUniqueActorForAliasVisitor& arVisitor) : Visitor(arVisitor), pLocation(0) {}
    // @f4-second-body 0x1405f0ac0
    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        BGSLocation* plocation = static_cast<BGSLocation*>(apForm);
        plocation->ForEachUniqueNPC(Visitor);
        if (Visitor.bFound)
        {
            pLocation = plocation;
            eResult = BSContainer::FOR_EACH_STOP;
        }
        return eResult;
    }

    FindUnloadedUniqueActorForAliasVisitor& Visitor;               // 0x0
    BGSLocation* pLocation;             // 0x8
};

class FindUnloadedUniqueNPCRefsForAliasVisitor
{
public:
    FindUnloadedUniqueNPCRefsForAliasVisitor(UnloadedNPCArray* apDataA, BGSRefAlias* apAlias, BGSLocation* apLocation, const TESQuest* apQuest);   // 0x1405ee2e0
    BSContainer::ForEachResult FindUnloadedUniqueNPCRefsForAliasVisitor_operator_call(const UniqueNPCData& arData);   // operator()
    BSContainer::ForEachResult operator()(const UniqueNPCData& arData) { return FindUnloadedUniqueNPCRefsForAliasVisitor_operator_call(arData); }

    UnloadedNPCArray* pDataA;           // 0x0
    BGSRefAlias* pAlias;                // 0x8
    const TESQuest* pQuest;             // 0x10
    BGSLocation* pLocation;             // 0x18
    NiPointer<TESObjectREFR> spTestRef; // 0x20
    ConditionCheckParams ParamData;     // 0x28
};

struct FindRefConditionalStateData
{
    void Reset();                                          // Reset

    CheckRefAgainstConditionsFunc ConditionChecker;                // 0x0
    ObjectRefHandleArray GoodRefsA;                                // 0xa0
    UnloadedNPCArray GoodUnloadedDataA;                            // 0xb8
    BGSLocation* pTimedOutLocation;     // 0xd0
    bool bCheckedLoaded;                // 0xd8
    bool bCheckedUnloaded;              // 0xd9
    bool bCheckedAttached;              // 0xda
    bool bFillingCache;                 // 0xdb
};
struct CheckUnloadedRefsFunctor
{
    CheckUnloadedRefsFunctor(FindRefConditionalStateData& arState, BGSRefAlias* apAlias, const TESQuest* apQuest, PeriodicUpdateTimer* apTimer)
        : State(arState), pAlias(apAlias), pQuest(apQuest), pTimer(apTimer) {}
    // @f4-second-body 0x1405f0450
    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        BGSLocation* plocation = static_cast<BGSLocation*>(apForm);
        if (State.pTimedOutLocation)
        {
            if (State.pTimedOutLocation == plocation)
                State.pTimedOutLocation = 0;
        }
        else if (!plocation->GetDeleted())
        {
            FindUnloadedUniqueNPCRefsForAliasVisitor visitor(&State.GoodUnloadedDataA, pAlias, plocation, pQuest);
            plocation->ForEachUniqueNPC(visitor);
            if (pTimer && pTimer->QTimedOut())
            {
                State.pTimedOutLocation = plocation;
                eResult = BSContainer::FOR_EACH_STOP;
            }
        }
        return eResult;
    }

    FindRefConditionalStateData& State;   // 0x0
    BGSRefAlias* pAlias;                // 0x8
    const TESQuest* pQuest;             // 0x10
    PeriodicUpdateTimer* pTimer;        // 0x18
};

struct SharedConditionCache
{
    TESCondition* pConditions;          // 0x0
    ObjectRefHandleArray GoodRefsA;     // 0x8
    UnloadedNPCArray GoodUnloadedDataA;   // 0x20
};
}

extern FindRefConditionalStateData TimedStateData;                  // the state kept between timed updates
extern FindRefConditionalStateData LocalStateData;                  // the state of a search done in one go
SharedConditionCache* FindCacheForConditions(TESCondition* apConditions);   // FindCacheForConditions
void AddConditionCache(TESCondition* apConditions, const ObjectRefHandleArray& arGoodRefsA, const UnloadedNPCArray& arGoodUnloadedDataA);   // AddConditionCache
unsigned int MaxInitialHelper(BGSRefAlias* apAlias, unsigned int auiCount, ObjectRefHandleSmallArray* apOutRefCollA);   // MaxInitialHelper
void ForEachPersistentCellReference_CheckRefAgainstConditionsFunc(CheckRefAgainstConditionsFunc& arFunctor, TESObjectCELL* apFirstCell, TESWorldSpace* apFirstWorld, unsigned int auiFirstKey);   // ForEachPersistentCellReference
void QuickSort_lambda_f1dca098(ObjectRefHandleArray& arRefsA, const CompareRefDistanceFunc& arLess);   // QuickSort

// src: PC_PDB_2019 0x1405e0950
ObjectRefHandle TESQuest::FindRefsForAlias(BGSRefAlias* apAlias, ObjectRefHandleSmallArray* apOutRefCollA, const BGSStoryEvent* apTriggerEvent,
                                           PeriodicUpdateTimer* apTimer, bool& arbTimedOut) const
{
    ObjectRefHandle hresult(BSUntypedPointerHandle_21_5_hNull);
    arbTimedOut = false;
    if (apAlias)
    {
        switch (apAlias->usFillType)
        {
        case BGSRefAlias::FILL_FORCED:
            {
                hresult = apAlias->QForcedRef();
                if (apAlias->QHasConditions())
                {
                    ConditionCheckParams paramdata;
                    NiPointer<TESObjectREFR> spref;
                    ObjectRefHandleManager::GetSmartPointer(hresult, spref);
                    paramdata.pActionRef = spref;
                    paramdata.InitFromForm(this);
                    if (!apAlias->QConditions()->IsTrue(paramdata))
                        hresult = BSUntypedPointerHandle_21_5_hNull;
                }
                if (!(hresult == BSUntypedPointerHandle_21_5_hNull) && !apAlias->QAllowReserved())
                {
                    NiPointer<TESObjectREFR> spref;
                    ObjectRefHandleManager::GetSmartPointer(hresult, spref);
                    if (spref)
                    {
                        bool bclear = IsFormReserved(spref->iFormID);
                        if (!bclear && spref->GetDeleted())
                        {
                            Actor* pactor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
                            bclear = !pactor || !pactor->GetRefRespawns() || !pactor->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false);
                        }
                        if (bclear)
                            hresult = BSUntypedPointerHandle_21_5_hNull;
                    }
                }
            }
            break;

        case BGSRefAlias::FILL_EXTERNAL:
            if (apAlias->QExternalAliasID() != BGSRefAlias::NO_ALIAS && apAlias->QExternalQuest())
            {
                const unsigned int uialiasid = apAlias->QExternalAliasID();
                hresult = apAlias->QExternalQuest()->GetAliasedRef(uialiasid);
                if (apAlias->QHasConditions())
                {
                    ConditionCheckParams paramdata;
                    NiPointer<TESObjectREFR> spref;
                    ObjectRefHandleManager::GetSmartPointer(hresult, spref);
                    paramdata.pActionRef = spref;
                    paramdata.InitFromForm(this);
                    if (!apAlias->QConditions()->IsTrue(paramdata))
                        hresult = BSUntypedPointerHandle_21_5_hNull;
                }
            }
            break;

        case BGSRefAlias::FILL_LOCATION:
            if (apAlias->QLocationAliasID() != BGSRefAlias::NO_ALIAS && apAlias->QForcedRefType())
            {
                if (apAlias->QHasConditions())
                {
                    ConditionCheckParams paramdata;
                    paramdata.pActionRef = pPlayer;
                    paramdata.InitFromForm(this);
                    if (!apAlias->QConditions()->IsTrue(paramdata))
                        break;
                }

                BGSLocation* plocation = 0;
                pAliasedLocMap.GetAt(apAlias->QLocationAliasID(), plocation);
                if (plocation)
                {
                    SpecialRefArray gooddataA;
                    FindUnloadedSpecialRefsForRefTypeVisitor FindUnloadedSpecialRefsForRefType(gooddataA, apAlias);
                    plocation->ForEachSpecialRef(FindUnloadedSpecialRefsForRefType);

                    unsigned int uinum = gooddataA.QSize();
                    unsigned int uimax = MaxInitialHelper(apAlias, uinum, apOutRefCollA);
                    FormIDSet pickedIDA;
                    while (uinum && uimax)
                    {
                        const unsigned int uipick = BSRandom::UnsignedInt(uinum);
                        if (!pickedIDA.GetIsElement(gooddataA[uipick].uiFormID) && (apAlias->QAllowReuse() || !IsRefInAlias(gooddataA[uipick].uiFormID)))
                        {
                            NiPointer<TESObjectREFR> spref;
                            TESForm* pform = TESForm_GetFormByNumericID(gooddataA[uipick].uiFormID);
                            if (pform && pform->IsReference() && pform->IsReference()->MustRefPersist(true))
                            {
                                spref = pform->IsReference();
                            }
                            else
                            {
                                AutoMemContext memcontext(100);
                                spref = new TESObjectREFR;
                                TESForm_SetTemporary(spref);
                                spref->SetObjectReference(pXMarker);
                                spref->SetFormID(gooddataA[uipick].uiFormID, true);
                                spref->spExtraList.pPtr->SetLocation(plocation);
                                spref->SetEditorLocation(plocation);
                                spref->spExtraList.pPtr->AddLocationRefType(apAlias->QForcedRefType());
                                NiPointer<TESObjectREFR> splocref(QSmartPointer(plocation->QWorldRef()));
                                if (splocref)
                                    spref->SetLocation(splocref->GetLocation());
                            }

                            pickedIDA.SetAt(gooddataA[uipick].uiFormID);
                            hresult = spref->GetHandle();
                            if (apOutRefCollA)
                                apOutRefCollA->Add(hresult);
                            --uimax;
                            if (uimax)
                            {
                                gooddataA.RemoveFastInline(uipick, 1);
                                --uinum;
                            }
                        }
                        else
                        {
                            gooddataA.RemoveFastInline(uipick, 1);
                            --uinum;
                        }
                    }
                }
            }
            break;

        case BGSRefAlias::FILL_EVENT:
            if (apTriggerEvent && apTriggerEvent->uiIndex == apAlias->QEventIndex())
            {
                if (apAlias->QEventMember() == BGSRefAlias::ANY_EVENT_REF)
                {
                    BSScrapArray<ObjectRefHandle> goodrefsA(8);
                    apTriggerEvent->ForEachRefMember(CheckEventRefFunc(apAlias, this, goodrefsA));

                    unsigned int uinum = goodrefsA.QSize();
                    if (uinum)
                    {
                        unsigned int uimax = MaxInitialHelper(apAlias, uinum, apOutRefCollA);
                        while (uimax && uinum)
                        {
                            const unsigned int uipick = BSRandom::UnsignedInt(uinum);
                            hresult = goodrefsA[uipick];
                            if (apOutRefCollA)
                                apOutRefCollA->Add(hresult);
                            --uimax;
                            if (uimax)
                            {
                                goodrefsA.RemoveFastInline(uipick, 1);
                                --uinum;
                            }
                        }
                    }
                }
                else
                {
                    hresult = apTriggerEvent->QRef(apAlias->QEventMember());
                    if (apAlias->QHasConditions())
                    {
                        ConditionCheckParams paramdata;
                        NiPointer<TESObjectREFR> spref;
                        ObjectRefHandleManager::GetSmartPointer(hresult, spref);
                        paramdata.pActionRef = spref;
                        paramdata.InitFromForm(this);
                        if (!apAlias->QConditions()->IsTrue(paramdata))
                            hresult = BSUntypedPointerHandle_21_5_hNull;
                    }
                }

                NiPointer<TESObjectREFR> spref;
                ObjectRefHandleManager::GetSmartPointer(hresult, spref);
                if (spref && !CanRefBeAlias(spref, apAlias->QAllowDead(), apAlias->QAllowDisabled(), apAlias->QAllowReserved(), apAlias->QAllowDestroyed()))
                    hresult = BSUntypedPointerHandle_21_5_hNull;
            }
            break;

        case BGSRefAlias::FILL_NEAR:
            {
                NiPointer<TESObjectREFR> spref(QSmartPointer(DoGetAliasedRef(apAlias->QNearAliasID())));
                if (spref && !spref->GetFormFlag14())
                {
                    ObjectRefHandleArray goodrefsA;
                    CheckRefAgainstConditionsFunc checker;
                    checker.SetEvalData(apAlias->pConditions, this, apAlias->QAllowDead(), apAlias->QAllowDisabled(), apAlias->QAllowReserved(), apAlias->QAllowDestroyed());
                    checker.pGoodRefsA = &goodrefsA;
                    if (apAlias->QNearLinkedChild())
                        spref->spExtraList.pPtr->ForEachLinkedRefChild(checker);
                    else if (apAlias->QNearLinkedRef())
                        spref->spExtraList.pPtr->ForEachLinkedRef(checker);

                    unsigned int uinum = goodrefsA.QSize();
                    unsigned int uimax = MaxInitialHelper(apAlias, uinum, apOutRefCollA);
                    while (uimax && uinum)
                    {
                        const unsigned int uipick = BSRandom::UnsignedInt(uinum);
                        hresult = goodrefsA[uipick];
                        NiPointer<TESObjectREFR> sptempref;
                        ObjectRefHandleManager::GetSmartPointer(hresult, sptempref);
                        if (apAlias->QAllowReuse() || (sptempref && !IsRefInAlias(sptempref->iFormID)))
                        {
                            if (apOutRefCollA)
                                apOutRefCollA->Add(hresult);
                            --uimax;
                            if (uimax)
                            {
                                goodrefsA.RemoveFastInline(uipick, 1);
                                --uinum;
                            }
                        }
                        else
                        {
                            goodrefsA.RemoveFastInline(uipick, 1);
                            --uinum;
                        }
                    }
                }
            }
            break;

        case BGSRefAlias::FILL_CREATED:
            if (apAlias->QCreateObject())
            {
                bool bcreate = true;
                if (apAlias->QHasConditions())
                {
                    ConditionCheckParams paramdata;
                    paramdata.pActionRef = pPlayer;
                    paramdata.InitFromForm(this);
                    if (!apAlias->QConditions()->IsTrue(paramdata))
                        bcreate = false;
                }

                NiPointer<TESObjectREFR> spcreateatref(QSmartPointer(DoGetAliasedRef(apAlias->QCreateAtAliasID())));
                if (spcreateatref && bcreate)
                {
                    unsigned int uimax = MaxInitialHelper(apAlias, 1, apOutRefCollA);
                    while (uimax)
                    {
                        --uimax;
                        TESBoundObject* pobject = apAlias->QCreateObject();
                        const char* pname = 0;
                        INSTANCE_FILTER instancefilter;
                        if (pobject->cFormType == 0x38 || pobject->cFormType == 0x2e)
                        {
                            BSScrapArray<CALCED_OBJECT> calcobjA(16);
                            static_cast<TESLevItem*>(pobject)->CalculateCurrentFormList(pPlayer->GetLevel(), 1, calcobjA, LEVELED_LIST_ALL_BELOW_DEFAULT, true, 0, 0);
                            if (!calcobjA.QEmpty())
                            {
                                pobject = calcobjA[0].pObject;
                                pname = calcobjA[0].pOverrideName;
                                if (!calcobjA[0].Filter.IsEmpty())
                                    instancefilter = calcobjA[0].Filter;
                            }
                            else
                            {
                                pobject = 0;
                            }
                        }

                        if (pobject)
                        {
                            AutoMemContext memcontext(100);
                            NiPointer<TESObjectREFR> spref(new TESObjectREFR);
                            TESForm_SetTemporary(spref);
                            spref->SetObjectReference(pobject);
                            if (!instancefilter.IsEmpty())
                                BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(*pobject, *spref->spExtraList.pPtr, &instancefilter, false);
                            spref->SetLinkedRef(spcreateatref, 0);
                            hresult = spref->GetHandle();
                            if (pname && *pname)
                                spref->spExtraList.pPtr->SetOverrideName(pname);
                            if (apOutRefCollA)
                                apOutRefCollA->Add(hresult);
                        }
                    }
                }
            }
            break;

        case BGSRefAlias::FILL_UNIQUE_ACTOR:
            {
                if (apAlias->QHasConditions())
                {
                    ConditionCheckParams paramdata;
                    paramdata.pActionRef = pPlayer;
                    paramdata.InitFromForm(this);
                    if (!apAlias->QConditions()->IsTrue(paramdata))
                        break;
                }

                NiPointer<Actor> spref(TESNPC::GetUniqueActor(apAlias->QUniqueActor()));
                if (spref)
                {
                    if (!spref->GetDeleted() && (apAlias->QAllowDead() || !spref->IsDead(true)) && (apAlias->QAllowDisabled() || !spref->GetDisabled())
                        && (apAlias->QAllowReserved() || !IsFormReserved(spref->iFormID)))
                        hresult = spref->GetHandle();
                }
                else
                {
                    UNLOADED_NPC_DATA data;
                    data.pNPC = apAlias->QUniqueActor();
                    FindUnloadedUniqueActorForAliasVisitor unloadedfinder(data, apAlias);
                    LocationUnloadedUniqueActorFunctor findlocation(unloadedfinder);
                    BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(TESDataHandler::FORM_LOCATION, findlocation);
                    data.pLocation = findlocation.pLocation;
                    if (unloadedfinder.bFound && data.uiFormID)
                    {
                        AutoMemContext memcontext(100);
                        NiPointer<Actor> spactor(new Actor(false));
                        TESForm_SetTemporary(spactor);
                        spactor->SetObjectReference(data.pNPC);
                        spactor->SetFormID(data.uiFormID, true);
                        spactor->spExtraList.pPtr->SetLocation(data.pLocation);
                        spactor->SetEditorLocation(data.pEditorLocation);
                        NiPointer<TESObjectREFR> splocref(QSmartPointer(data.pLocation->QWorldRef()));
                        if (splocref)
                            spactor->SetLocation(splocref->GetLocation());
                        hresult = spactor->GetHandle();
                    }
                }
            }
            break;

        case BGSRefAlias::FILL_CONDITIONS:
            {
                FindRefConditionalStateData& state = apTimer ? TimedStateData : LocalStateData;
                if (data.QCacheConditions() && apAlias->pConditions && apTimer && !state.bFillingCache)
                {
                    SharedConditionCache* pcache = FindCacheForConditions(apAlias->pConditions);
                    if (pcache)
                    {
                        pcache->GoodRefsA.CopyTo(state.GoodRefsA);
                        pcache->GoodUnloadedDataA.CopyTo(state.GoodUnloadedDataA);
                        state.bCheckedAttached = true;
                        state.bCheckedLoaded = true;
                        state.bCheckedUnloaded = true;
                    }
                    else
                    {
                        state.bFillingCache = true;
                    }
                }

                while (!state.bCheckedLoaded || !state.bCheckedAttached)
                {
                    bool bfoundtimedout = false;
                    TESObjectCELL* pfirstcell = 0;
                    TESWorldSpace* pfirstworld = 0;
                    unsigned int uifirstkey = 0x7fff7fff;
                    if (state.ConditionChecker.uiTimedOutRefID)
                    {
                        NiPointer<TESObjectREFR> sptimeoutref;
                        state.ConditionChecker.ReGetTimedOutRef(sptimeoutref);
                        if (sptimeoutref)
                        {
                            bfoundtimedout = true;
                            state.ConditionChecker.bContinued = false;
                            pfirstcell = sptimeoutref->pParentCell;
                            pfirstworld = sptimeoutref->GetWorldSpace();
                            if (pfirstworld && TESWorldSpace::IsFixedRef(sptimeoutref))
                                uifirstkey = TESWorldSpace::GetKeyForWorldCoord(sptimeoutref->GetLocation());
                        }
                    }
                    if (!bfoundtimedout)
                        state.ConditionChecker.SetEvalData(apAlias->pConditions, this, apAlias->QAllowDead(), apAlias->QAllowDisabled(), apAlias->QAllowReserved(), apAlias->QAllowDestroyed());

                    state.ConditionChecker.pTimer = apTimer;
                    if (!state.bCheckedAttached)
                    {
                        if (!apAlias->QActorsOnly())
                            tes->ForEachLoadedReference(state.ConditionChecker, pfirstcell);
                        else
                            BSTSingletonSDMBase_pinstanceS_ProcessLists->pLoadedActorsA->BSTArray_ForEach_Actor_CheckRefAgainstConditionsFunc(state.ConditionChecker);
                    }
                    else if (!apAlias->QLoadedOnly())
                    {
                        if (!apAlias->QActorsOnly())
                            ForEachPersistentCellReference_CheckRefAgainstConditionsFunc(state.ConditionChecker, pfirstcell, pfirstworld, uifirstkey);
                        else
                            BSTSingletonSDMBase_pinstanceS_ProcessLists->ForAllActors(state.ConditionChecker);
                    }
                    else
                    {
                        state.bCheckedLoaded = true;
                    }

                    if (bfoundtimedout && !state.ConditionChecker.bContinued)
                    {
                        state.ConditionChecker.SetEvalData(apAlias->pConditions, this, apAlias->QAllowDead(), apAlias->QAllowDisabled(), apAlias->QAllowReserved(), apAlias->QAllowDestroyed());
                        continue;
                    }
                    if (state.ConditionChecker.uiTimedOutRefID != 0)
                        break;
                    if (!state.bCheckedAttached)
                    {
                        state.bCheckedAttached = true;
                        if (!apAlias->QLoadedOnly())
                        {
                            state.ConditionChecker.SetEvalData(apAlias->pConditions, this, apAlias->QAllowDead(), apAlias->QAllowDisabled(), apAlias->QAllowReserved(), apAlias->QAllowDestroyed());
                            continue;
                        }
                    }
                    state.bCheckedLoaded = true;
                }

                if (!state.bCheckedUnloaded && (!apTimer || !apTimer->QTimedOut()))
                {
                    if (!apAlias->QLoadedOnly())
                    {
                        CheckUnloadedRefsFunctor func(state, apAlias, this, apTimer);
                        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(TESDataHandler::FORM_LOCATION, func);
                        if (!state.pTimedOutLocation)
                            state.bCheckedUnloaded = true;
                    }
                    else
                    {
                        state.bCheckedUnloaded = true;
                    }
                }

                if (state.bCheckedLoaded && state.bCheckedUnloaded && state.bCheckedAttached)
                {
                    if (state.bFillingCache)
                        AddConditionCache(apAlias->pConditions, state.GoodRefsA, state.GoodUnloadedDataA);

                    NiPointer<TESObjectREFR> spcloseref;
                    if (!apAlias->QClosest())
                    {
                        if (apAlias->QClosestAliasID() != BGSRefAlias::NO_ALIAS)
                        {
                            ObjectRefHandle hclosealias(DoGetAliasedRef(apAlias->QClosestAliasID()));
                            ObjectRefHandleManager::GetSmartPointer(hclosealias, spcloseref);
                        }
                    }
                    else
                    {
                        spcloseref = pPlayer;
                    }

                    if (spcloseref)
                    {
                        const unsigned int uinum = state.GoodRefsA.QSize();
                        unsigned int uimax = MaxInitialHelper(apAlias, uinum, apOutRefCollA);
                        if (uimax > 1)
                        {
                            QuickSort_lambda_f1dca098(state.GoodRefsA, CompareRefDistanceFunc(spcloseref));
                            BSTScrapSet<ObjectRefHandle> pickedset(uinum);
                            unsigned int i = 0;
                            while (uimax && i < uinum)
                            {
                                NiPointer<TESObjectREFR> sptempref;
                                ObjectRefHandleManager::GetSmartPointer(state.GoodRefsA[i], sptempref);
                                if (sptempref && (apAlias->QAllowReuse() || !CheckIsRefAlreadyAliased(sptempref->iFormID)) && pickedset.SetAtIfNotPresent(state.GoodRefsA[i]))
                                {
                                    hresult = state.GoodRefsA[i];
                                    if (apOutRefCollA)
                                        apOutRefCollA->Add(hresult);
                                    --uimax;
                                }
                                ++i;
                            }
                        }
                        else
                        {
                            float fclosest = FLT_MAX;
                            ObjectRefHandle hcloseto(BSUntypedPointerHandle_21_5_hNull);
                            for (unsigned int i = 0; i < state.GoodRefsA.QSize(); ++i)
                            {
                                NiPointer<TESObjectREFR> sptempref;
                                ObjectRefHandleManager::GetSmartPointer(state.GoodRefsA[i], sptempref);
                                if (sptempref && (apAlias->QAllowReuse() || !CheckIsRefAlreadyAliased(sptempref->iFormID)))
                                {
                                    const float fdistance = sptempref->GetDistanceSqFromReference(spcloseref, false, false, true);
                                    if (fdistance < fclosest)
                                    {
                                        fclosest = fdistance;
                                        hcloseto = state.GoodRefsA[i];
                                    }
                                }
                                else
                                {
                                    state.GoodRefsA.Remove(i, 1);
                                    --i;
                                }
                            }
                            if (fclosest != FLT_MAX)
                                hresult = hcloseto;
                            else if (!state.GoodRefsA.QEmpty())
                                hresult = state.GoodRefsA.QRandomItem();
                        }
                    }
                    else
                    {
                        unsigned int uinum = state.GoodRefsA.QSize() + state.GoodUnloadedDataA.QSize();
                        unsigned int uimax = MaxInitialHelper(apAlias, uinum, apOutRefCollA);
                        BSTScrapSet<unsigned int> pickedIDA(uinum);
                        while (uinum && uimax)
                        {
                            unsigned int uipick = BSRandom::UnsignedInt(uinum);
                            if (uipick >= state.GoodRefsA.QSize())
                            {
                                uipick -= state.GoodRefsA.QSize();
                                const UNLOADED_NPC_DATA& gooddata = state.GoodUnloadedDataA[uipick];
                                if ((!apAlias->QAllowReuse() && CheckIsRefAlreadyAliased(gooddata.uiFormID)) || !pickedIDA.SetAtIfNotPresent(gooddata.uiFormID))
                                {
                                    state.GoodUnloadedDataA.RemoveFast(uipick, 1);
                                    --uinum;
                                }
                                else
                                {
                                    AutoMemContext memcontext(100);
                                    NiPointer<Actor> spactor(new Actor(false));
                                    TESForm_SetTemporary(spactor);
                                    spactor->SetObjectReference(gooddata.pNPC);
                                    spactor->SetFormID(gooddata.uiFormID, true);
                                    spactor->spExtraList.pPtr->SetLocation(gooddata.pLocation);
                                    spactor->SetEditorLocation(gooddata.pEditorLocation);
                                    NiPointer<TESObjectREFR> splocref(QSmartPointer(gooddata.pLocation->QWorldRef()));
                                    if (splocref)
                                        spactor->SetLocation(splocref->GetLocation());
                                    hresult = spactor->GetHandle();
                                    if (apOutRefCollA)
                                        apOutRefCollA->Add(hresult);
                                    --uimax;
                                    if (uimax)
                                    {
                                        state.GoodUnloadedDataA.RemoveFast(uipick, 1);
                                        --uinum;
                                    }
                                }
                            }
                            else
                            {
                                hresult = state.GoodRefsA[uipick];
                                NiPointer<TESObjectREFR> sptempref;
                                ObjectRefHandleManager::GetSmartPointer(hresult, sptempref);
                                if (sptempref && (apAlias->QAllowReuse() || !CheckIsRefAlreadyAliased(sptempref->iFormID)) && pickedIDA.SetAtIfNotPresent(sptempref->GetFormID()))
                                {
                                    if (apOutRefCollA)
                                        apOutRefCollA->Add(hresult);
                                    --uimax;
                                    if (uimax)
                                    {
                                        state.GoodRefsA.RemoveFast(uipick, 1);
                                        --uinum;
                                    }
                                }
                                else
                                {
                                    state.GoodRefsA.RemoveFast(uipick, 1);
                                    hresult = BSUntypedPointerHandle_21_5_hNull;
                                    --uinum;
                                }
                            }
                        }
                    }
                    state.Reset();
                }
                else
                {
                    arbTimedOut = true;
                }
            }
            break;
        }
    }

    if ((!apOutRefCollA || apOutRefCollA->QEmpty()) && apAlias && apAlias->QType().pData == BGSRefAlias_CollType.pData && !(hresult == BSUntypedPointerHandle_21_5_hNull))
    {
        NiPointer<TESObjectREFR> spretRef;
        ObjectRefHandleManager::GetSmartPointer(hresult, spretRef);
        if (spretRef)
            apOutRefCollA->Add(hresult);
    }
    return hresult;
}
