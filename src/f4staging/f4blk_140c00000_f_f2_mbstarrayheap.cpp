// src/f4staging/f4blk_140c00000_f_f2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140c0fef0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140c0fef0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140c0fef0 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, the layouts of the stand-in types and
// the names of the globals; untouched ranges are gaps named by their offset)

class BSBinarySerializer;

namespace Json
{
    class Value;
}

namespace BSStringPool
{
    class Entry;
}

// not in the PDB: an always-inlined free operator leaves no record; the game compares the entry pointers (equal strings share one
// pool entry)
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PC_PDB_2019 0x141b42770 (the copy constructor), 0x141b427c0 (the move constructor), 0x141b427e0 (the
// destructor); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& arString);
    BSFixedStringCS(BSFixedStringCS&& arString);
    ~BSFixedStringCS();

    BSStringPool::Entry* pData;
};

struct PipboyValueChangedEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
// src: PDB 1.10.155 (the nested event type named in a template argument)
struct ActorEquipManagerEvent
{
    struct Event;
};
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
namespace InventoryInterface
{
    struct FavoriteChangedEvent;
}
// src: PDB 1.10.155 (the nested event type named in a template argument)
struct HolotapeStateChanged
{
    struct Event;
};
// src: PDB 1.10.155 (the nested event type named in a template argument)
struct BGSInventoryItemEvent
{
    struct Event;
};
// src: PDB 1.10.155 (the nested event type named in a template argument)
struct PlayerDifficultySettingChanged
{
    struct Event;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the comparison, the dereference
// and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the comparison, the dereference
// and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArray: the allocator and base bases, QSize, begin, end and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};


// src: PDB 1.10.155 (class template BSScrapArray: base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (class template BSTEventSink: the virtual destructor and the unnamed second slot)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual void unknown008();
};

// src: PDB 1.10.155 (class template BSTEventSource: members)
template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;                                                     // 00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;        // 08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;   // 20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA; // 38
    unsigned char cNotifying;                                             // 50
};

// src: PDB 1.10.155 (class PipboyValue: virtual slots 0..4 and members; size 0x18)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, virtual slot 5 OnValueChanged, Value and
// operator= with its parameter name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual void OnValueChanged();

    operator T() const { return Value; }

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value == aValue)
            return *this;
        Value = aValue;
        OnValueChanged();
        return *this;
    }

    T Value;
};

class PipboyArray;

// src: PDB 1.10.155 (class PipboyObject: base, MemberMap, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName);

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
    uint8_t unknown048[0x50];
};

// src: PC_PDB_2019 0x140c04260 (GetSize); src: PDB 1.10.155 (class PipboyArray: base, Elements; size 0x80)
class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;  // 18
    uint8_t unknown030[0x50];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class TESObjectWEAP: base, WeaponData and its Data::eType; size 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct Data
    {
        uint8_t unknown000[0x137];
        char eType;
    };

    uint8_t unknown068[0x130];
    Data WeaponData;
};

// src: PDB 1.10.155 (class BGSInventoryItem: member pObject)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem), 0x1401a3740 (GetObjectA); src: PDB 1.10.155 (class
// BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    TESBoundObject* GetObjectA(const unsigned int& arHandleID) const;
};

namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member, the conversion to its identifier)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;  // 00
    };
}



// src: PDB 1.10.155 (class BSCriticalSection: CriticalSection, Lock and Unlock)
class BSCriticalSection
{
public:
    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

class PipboyThrottleManager;

// src: PDB 1.10.155 (class PipboyDataGroup: base, virtual slots 0..3, PipboyDataMutex, members; size 0x98)
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent>
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool) = 0;
    virtual void DoClearData() = 0;
    virtual void DoClearSink() = 0;

    BSCriticalSection PipboyDataMutex;        // 60
    PipboyThrottleManager& rThrottleManager;  // 88
    PipboyValue& rRootValue;                  // 90
};

namespace FavoriteMgr_Events
{
    struct ComponentFavoriteEvent;
}

// src: PC_PDB_2019 0x140c0fef0 (PopulateComparisonInfo); src: PDB 1.10.155 (class PipboyInventoryData: bases,
// the nested StackEntry and PopulateComparisonInfo's declaration; size 0x198)
class PipboyInventoryData : public PipboyDataGroup,
                            public BSTEventSink<BGSInventoryListEvent::Event>,
                            public BSTEventSink<ActorEquipManagerEvent::Event>,
                            public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                            public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                            public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
                            public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
                            public BSTEventSink<HolotapeStateChanged::Event>,
                            public BSTEventSink<BGSInventoryItemEvent::Event>,
                            public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
                            public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
public:
    // src: PDB 1.10.155 (struct PipboyInventoryData::StackEntry: members)
    struct StackEntry
    {
        PipboyObject* pLinkedObject;                       // 00
        const InventoryInterface::Handle InventoryHandle;  // 08
    };

private:
    void PopulateComparisonInfo(ENUM_FORM_ID aItemTypeID, PipboyObject* apItemObj,
                                BSScrapArray<StackEntry*>& aComparisonItems);

    uint8_t unknown0E8[0xb0];
};

// Globals with no shared-map names, read through their placeholders (src: PDB 1.10.155).
extern const BSFixedString DAT_145a69378;    // PipboyInventoryData::HandleIDKeySC
extern const BSFixedStringCS DAT_145a693e0;  // PipboyInventoryData::ItemCardWeightKeySC
extern const BSFixedString DAT_145a69390;    // PipboyInventoryData::DifferenceKeySC
extern const BSFixedString DAT_145a69398;    // PipboyInventoryData::DiffRatingKeySC
extern const BSFixedStringCS DAT_145a693e8;  // PipboyInventoryData::ItemCardValueKeySC
extern const BSFixedStringCS DAT_145a693f0;  // PipboyInventoryData::ItemCardAccuracyKeySC
extern const BSFixedStringCS DAT_145a693f8;  // PipboyInventoryData::ItemCardRangeKeySC
extern const BSFixedStringCS DAT_145a69408;  // PipboyInventoryData::ItemCardRoFKeySC

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr
// (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern BGSInventoryInterface* DAT_1458d4980;  // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)

namespace
{
    // src: PC_PDB_2019 0x140c17f10 (the float instance), 0x140c17e10 (the int instance)
    template <class T>
    void SetComparisonDifference(const BSFixedStringCS& arKey, PipboyObject* apItemObj, PipboyObject* apComparisonObj);

    // src: PC_PDB_2019 0x140c130e0
    void SetDamageComparisonDifference(PipboyObject* apItemObj, PipboyObject* apComparisonObj);
    // src: PC_PDB_2019 0x140c133a0
    void InitResistComparisonDifference(PipboyObject* apItemObj);
    // src: PC_PDB_2019 0x140c135b0
    void SetResistComparisonDifference(PipboyObject* apItemObj, PipboyObject* apComparisonObj);
    // src: PC_PDB_2019 0x140c12e60
    PipboyObject* GetItemCardEntry(PipboyObject* apItemObj, const BSFixedStringCS& aValueID);
}

// src: PDB 1.10.155 (enumeration WEAPON_TYPE, the enumerators used here)
enum WEAPON_TYPE
{
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11
};

// src: PC_PDB_2019 0x140c0fef0
void PipboyInventoryData::PopulateComparisonInfo(ENUM_FORM_ID aItemTypeID, PipboyObject* apItemObj,
                                                  BSScrapArray<StackEntry*>& aComparisonItems)
{
    PipboyObject* pComparisonObj = 0;
    // Q14: the two handles are declared at function scope, kept for the bytes (the PDB lists no locals; scoped inside each case, or as one shared
    // handle, the target DIFFERs: the armor handle then shares the weapon handle's stack slot)
    unsigned int uiHandle;
    unsigned int uiArmorHandle;
    switch (aItemTypeID)
    {
    case 0x2b:  // WEAP_ID (the shared header's enumeration declares no enumerators)
    {
        uiHandle = apItemObj->GetPrimitiveMember<unsigned int>(DAT_145a69378)->Value;
        const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(uiHandle);
        bool bIsWeaponType =
            pItem && (static_cast<TESObjectWEAP*>(pItem->pObject)->WeaponData.eType == WEAPON_GRENADE ||
                      static_cast<TESObjectWEAP*>(pItem->pObject)->WeaponData.eType == WEAPON_MINE);
        for (StackEntry*& pEntry : aComparisonItems)
        {
            TESBoundObject* pObject = DAT_1458d4980->GetObjectA(pEntry->InventoryHandle);
            if (pObject)
            {
                char cWeaponType = static_cast<TESObjectWEAP*>(pObject)->WeaponData.eType;
                if ((bIsWeaponType && (cWeaponType == WEAPON_GRENADE || cWeaponType == WEAPON_MINE)) ||
                    (!bIsWeaponType && cWeaponType != WEAPON_GRENADE && cWeaponType != WEAPON_MINE))
                    pComparisonObj = pEntry->pLinkedObject;
            }
        }

        SetComparisonDifference<float>(DAT_145a693e0, apItemObj, pComparisonObj);
        PipboyObject* pCardEntry = GetItemCardEntry(apItemObj, DAT_145a693e0);
        if (pCardEntry)
        {
            PipboyPrimitiveValue<float>* pDifference =
                pCardEntry->GetMember<PipboyPrimitiveValue<float> >(DAT_145a69390);
            PipboyPrimitiveValue<int>* pDiffRating = pCardEntry->GetMember<PipboyPrimitiveValue<int> >(DAT_145a69398);
            if (pDifference && pDiffRating)
            {
                *pDifference = *pDifference * -1.0f;
                *pDiffRating = -*pDiffRating;
            }
        }
        SetComparisonDifference<int>(DAT_145a693e8, apItemObj, pComparisonObj);
        SetComparisonDifference<float>(DAT_145a693f0, apItemObj, pComparisonObj);
        SetComparisonDifference<float>(DAT_145a693f8, apItemObj, pComparisonObj);
        SetComparisonDifference<float>(DAT_145a69408, apItemObj, pComparisonObj);
        SetDamageComparisonDifference(apItemObj, pComparisonObj);
        break;
    }

    case 0x1d:  // ARMO_ID (the shared header's enumeration declares no enumerators)
    {
        InitResistComparisonDifference(apItemObj);
        uiArmorHandle = apItemObj->GetPrimitiveMember<unsigned int>(DAT_145a69378)->Value;
        const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(uiArmorHandle);
        if (pItem && pItem->pObject && pItem->pObject->cFormType == 0x1d)  // ARMO_ID
        {
            TESBoundObject* pObject = pItem->pObject;
            for (unsigned int uiIndex = 0; uiIndex < aComparisonItems.QSize(); ++uiIndex)
            {
                TESBoundObject* pComparisonObject =
                    DAT_1458d4980->GetObjectA(aComparisonItems[uiIndex]->InventoryHandle);
                bool bSharesSlots = false;
                if (pObject && pComparisonObject)
                {
                    bSharesSlots = (pComparisonObject->GetFilledSlots() & pObject->GetFilledSlots()) != 0;
                }
                if (bSharesSlots)
                    SetResistComparisonDifference(apItemObj, aComparisonItems[uiIndex]->pLinkedObject);
            }
        }
        break;
    }
    }
}
}   // namespace f4m_140c0fef0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
