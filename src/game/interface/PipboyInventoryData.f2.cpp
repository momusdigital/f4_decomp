// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>
#include "BSScrapArray.h"
#include <stddef.h>
#include "BSFixedString.h"
#include "shared/BSIntToType.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BSBinarySerializer.h"
#include "types/BSFixedStringCS.h"

// @f4 0x140c0b750  game/interface/PipboyInventoryData.cpp:2259
namespace ns_PipboyInventoryUtils_GetComparisonDiff {
// src: PC_PDB_2019 0x140c0b750
// Thresholds live in a table (0x18-byte stride); 1.0 appears twice, so they are data, not literals.
extern float fItemCompare_Worse3Ratio_uValue_str; // 0.6
extern float fItemCompare_Worse2Ratio_uValue_str; // 0.8
extern float fItemCompare_Worse1Ratio_uValue_str; // 1.0
extern float fItemCompare_Better3Ratio_uValue_str; // 1.4
extern float fItemCompare_Better2Ratio_uValue_str; // 1.2
extern float fItemCompare_Better1Ratio_uValue_str; // 1.0

namespace PipboyInventoryUtils
{
enum COMPARISON_DIFF { V_m3 = -3, V_m2 = -2, V_m1 = -1, V0 = 0, V1 = 1, V2 = 2, V3 = 3 };
COMPARISON_DIFF GetComparisonDiff(float aItemVal, float aCompareVal);
}

PipboyInventoryUtils::COMPARISON_DIFF PipboyInventoryUtils::GetComparisonDiff(float aItemVal, float aCompareVal)
{
    COMPARISON_DIFF eDiff = V0;
    if (aCompareVal == 0.0f)
    {
        if (aItemVal != 0.0f)
            eDiff = V3;
    }
    else
    {
        float fRatio = aItemVal / aCompareVal;
        if (fRatio < fItemCompare_Worse3Ratio_uValue_str)
            eDiff = V_m3;
        else if (fRatio < fItemCompare_Worse2Ratio_uValue_str)
            eDiff = V_m2;
        else if (fRatio < fItemCompare_Worse1Ratio_uValue_str)
            eDiff = V_m1;
        else if (fRatio > fItemCompare_Better3Ratio_uValue_str)
            eDiff = V3;
        else if (fRatio > fItemCompare_Better2Ratio_uValue_str)
            eDiff = V2;
        else if (fRatio > fItemCompare_Better1Ratio_uValue_str)
            eDiff = V1;
    }
    return eDiff;
}
}   // namespace ns_PipboyInventoryUtils_GetComparisonDiff

// @f4 0x140c0fef0  game/interface/PipboyInventoryData.cpp:977
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PipboyInventoryData_PopulateComparisonInfo {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140c0fef0 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, the layouts of the stand-in types and
// the names of the globals; untouched ranges are gaps named by their offset)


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
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer());
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template BSScrapArray: base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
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
extern const BSFixedString PipboyInventoryData_HandleIDKeySC;    // PipboyInventoryData::HandleIDKeySC
extern const BSFixedStringCS PipboyInventoryData_ItemCardWeightKeySC;  // PipboyInventoryData::ItemCardWeightKeySC
extern const BSFixedString PipboyInventoryData_DifferenceKeySC;    // PipboyInventoryData::DifferenceKeySC
extern const BSFixedString PipboyInventoryData_DiffRatingKeySC;    // PipboyInventoryData::DiffRatingKeySC
extern const BSFixedStringCS PipboyInventoryData_ItemCardValueKeySC;  // PipboyInventoryData::ItemCardValueKeySC
extern const BSFixedStringCS PipboyInventoryData_ItemCardAccuracyKeySC;  // PipboyInventoryData::ItemCardAccuracyKeySC
extern const BSFixedStringCS PipboyInventoryData_ItemCardRangeKeySC;  // PipboyInventoryData::ItemCardRangeKeySC
extern const BSFixedStringCS PipboyInventoryData_ItemCardRoFKeySC;  // PipboyInventoryData::ItemCardRoFKeySC

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr
// (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;  // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)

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
    case WEAP_ID:  // WEAP_ID (the shared header's enumeration declares no enumerators)
    {
        uiHandle = apItemObj->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->Value;
        const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(uiHandle);
        bool bIsWeaponType =
            pItem && (static_cast<TESObjectWEAP*>(pItem->pObject)->WeaponData.eType == WEAPON_GRENADE ||
                      static_cast<TESObjectWEAP*>(pItem->pObject)->WeaponData.eType == WEAPON_MINE);
        for (StackEntry*& pEntry : aComparisonItems)
        {
            TESBoundObject* pObject = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(pEntry->InventoryHandle);
            if (pObject)
            {
                char cWeaponType = static_cast<TESObjectWEAP*>(pObject)->WeaponData.eType;
                if ((bIsWeaponType && (cWeaponType == WEAPON_GRENADE || cWeaponType == WEAPON_MINE)) ||
                    (!bIsWeaponType && cWeaponType != WEAPON_GRENADE && cWeaponType != WEAPON_MINE))
                    pComparisonObj = pEntry->pLinkedObject;
            }
        }

        SetComparisonDifference<float>(PipboyInventoryData_ItemCardWeightKeySC, apItemObj, pComparisonObj);
        PipboyObject* pCardEntry = GetItemCardEntry(apItemObj, PipboyInventoryData_ItemCardWeightKeySC);
        if (pCardEntry)
        {
            PipboyPrimitiveValue<float>* pDifference =
                pCardEntry->GetMember<PipboyPrimitiveValue<float> >(PipboyInventoryData_DifferenceKeySC);
            PipboyPrimitiveValue<int>* pDiffRating = pCardEntry->GetMember<PipboyPrimitiveValue<int> >(PipboyInventoryData_DiffRatingKeySC);
            if (pDifference && pDiffRating)
            {
                *pDifference = *pDifference * -1.0f;
                *pDiffRating = -*pDiffRating;
            }
        }
        SetComparisonDifference<int>(PipboyInventoryData_ItemCardValueKeySC, apItemObj, pComparisonObj);
        SetComparisonDifference<float>(PipboyInventoryData_ItemCardAccuracyKeySC, apItemObj, pComparisonObj);
        SetComparisonDifference<float>(PipboyInventoryData_ItemCardRangeKeySC, apItemObj, pComparisonObj);
        SetComparisonDifference<float>(PipboyInventoryData_ItemCardRoFKeySC, apItemObj, pComparisonObj);
        SetDamageComparisonDifference(apItemObj, pComparisonObj);
        break;
    }

    case ARMO_ID:  // ARMO_ID (the shared header's enumeration declares no enumerators)
    {
        InitResistComparisonDifference(apItemObj);
        uiArmorHandle = apItemObj->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->Value;
        const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(uiArmorHandle);
        if (pItem && pItem->pObject && pItem->pObject->cFormType == 0x1d)  // ARMO_ID
        {
            TESBoundObject* pObject = pItem->pObject;
            for (unsigned int uiIndex = 0; uiIndex < aComparisonItems.QSize(); ++uiIndex)
            {
                TESBoundObject* pComparisonObject =
                    BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(aComparisonItems[uiIndex]->InventoryHandle);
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
}   // namespace ns_PipboyInventoryData_PopulateComparisonInfo
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140c130e0  game/interface/PipboyInventoryData.cpp:892
namespace ns_SetDamageComparisonDifference {
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitive : PipboyValue {
  T value;
  void set(T next) {
    if (value != next) {
      value = next;
      NotifyChange();
    }
  }
};
typedef const char *Key;
struct ValueEntry {
  Key key;
  PipboyValue *value;
  ValueEntry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, Key, unsigned);
struct MemberMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  ValueEntry *sentinel;
  void *allocation;
  ValueEntry *entries;

  bool find(const Key &key, ValueEntry *&result) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    if (entries) {
      ValueEntry *entry = entries + (static_cast<size_t>(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            return result != 0;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return false;
  }
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    PipboyValue *value = 0;
    ValueEntry *entry = 0;
    if (find(key, entry))
      value = entry->value;
    return static_cast<PipboyPrimitive<T> *>(value);
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    return members.get<T>(key);
  }
};
extern Key PipboyInventoryData_ValueKeySC, PipboyInventoryData_DifferenceKeySC, PipboyInventoryData_DiffRatingKeySC;
extern unsigned InventoryUserUIUtils_GetNumDamagePositions();
extern PipboyObject *GetItemCardDamageEntry(PipboyObject *, unsigned);
extern int PipboyInventoryUtils_GetComparisonDiff(float, float);

void SetDamageComparisonDifference(PipboyObject *apItemObj, PipboyObject *apCompareObj) {
  float total = 0.0f, previous = 0.0f;
  for (unsigned i = 0; i < InventoryUserUIUtils_GetNumDamagePositions(); ++i) {
    PipboyObject *a = GetItemCardDamageEntry(apItemObj, i + 1);
    if (a)
      total += a->get<float>(PipboyInventoryData_ValueKeySC)->value;
    PipboyObject *b = GetItemCardDamageEntry(apCompareObj, i + 1);
    if (b)
      previous += b->get<float>(PipboyInventoryData_ValueKeySC)->value;
  }
  for (unsigned i = 0; i < InventoryUserUIUtils_GetNumDamagePositions(); ++i) {
    PipboyObject *a = GetItemCardDamageEntry(apItemObj, i + 1);
    if (a) {
      PipboyPrimitive<float> *difference = a->get<float>(PipboyInventoryData_DifferenceKeySC);
      PipboyPrimitive<int> *rating = a->get<int>(PipboyInventoryData_DiffRatingKeySC);
      if (difference && rating) {
        difference->set(total - previous);
        rating->set(PipboyInventoryUtils_GetComparisonDiff(total, previous));
      }
    }
  }
}
}   // namespace ns_SetDamageComparisonDifference

// @f4 0x140c133a0  game/interface/PipboyInventoryData.cpp:929
namespace ns_InitResistComparisonDifference {
// src: PC_PDB_2019 0x140c133a0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x10];
    PipboyMemberMap Members;   // +0x18
};

namespace InventoryUserUIUtils
{
    unsigned int GetNumDamagePositions();
}

PipboyObject* GetItemCardDamageEntry(PipboyObject* apItemObj, unsigned int auiIndex);   // GetItemCardDamageEntry

extern "C" BSFixedString PipboyInventoryData_ValueKeySC;   // damage value member
extern "C" BSFixedString PipboyInventoryData_DifferenceKeySC;   // difference member
extern "C" BSFixedString PipboyInventoryData_DiffRatingKeySC;   // difference state member

namespace
{
void InitResistComparisonDifference(PipboyObject* apItemObj)
{
    for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions();) {
        PipboyObject* pEntry = GetItemCardDamageEntry(apItemObj, ++i);
        if (pEntry) {
            const float fValue = pEntry->GetPrimitiveMember<float>(PipboyInventoryData_ValueKeySC)->Value;
            PipboyPrimitiveValue<float>* pDifference = pEntry->GetPrimitiveMember<float>(PipboyInventoryData_DifferenceKeySC);
            PipboyPrimitiveValue<unsigned int>* pState = pEntry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_DiffRatingKeySC);
            if (pDifference && pState) {
                pDifference->SetValue(fValue);
                pState->SetValue(fValue == 0.0f ? 0 : 3);
            }
        }
    }
}
}
}   // namespace ns_InitResistComparisonDifference

// @f4 0x140c135b0  game/interface/PipboyInventoryData.cpp:951
namespace ns_SetResistComparisonDifference {
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitive : PipboyValue {
  T value;
  void set(T next) {
    if (value != next) {
      value = next;
      NotifyChange();
    }
  }
};
typedef const char *Key;
struct ValueEntry {
  Key key;
  PipboyValue *value;
  ValueEntry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, Key, unsigned);
struct MemberMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  ValueEntry *sentinel;
  void *allocation;
  ValueEntry *entries;

  bool find(const Key &key, ValueEntry *&result) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    if (entries) {
      ValueEntry *entry = entries + (static_cast<size_t>(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            return result != 0;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return false;
  }
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    PipboyValue *value = 0;
    ValueEntry *entry = 0;
    if (find(key, entry))
      value = entry->value;
    return static_cast<PipboyPrimitive<T> *>(value);
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    return members.get<T>(key);
  }
};
extern Key PipboyInventoryData_ValueKeySC, PipboyInventoryData_DifferenceKeySC, PipboyInventoryData_DiffRatingKeySC;
extern unsigned InventoryUserUIUtils_GetNumDamagePositions();
extern PipboyObject *GetItemCardDamageEntry(PipboyObject *, unsigned);
extern int PipboyInventoryUtils_GetComparisonDiff(float, float);

void SetResistComparisonDifference(PipboyObject *apItemObj, PipboyObject *apCompareObj) {
  for (unsigned i = 0; i < InventoryUserUIUtils_GetNumDamagePositions(); ++i) {
    PipboyObject *a = GetItemCardDamageEntry(apItemObj, i + 1);
    if (a) {
      float value = a->get<float>(PipboyInventoryData_ValueKeySC)->value;
      PipboyObject *b = GetItemCardDamageEntry(apCompareObj, i + 1);
      float previous = b ? b->get<float>(PipboyInventoryData_ValueKeySC)->value : 0.0f;
      PipboyPrimitive<float> *difference = a->get<float>(PipboyInventoryData_DifferenceKeySC);
      PipboyPrimitive<int> *rating = a->get<int>(PipboyInventoryData_DiffRatingKeySC);
      if (difference && rating) {
        difference->set(difference->value - previous);
        rating->set(PipboyInventoryUtils_GetComparisonDiff(value, value - difference->value));
      }
    }
  }
}
}   // namespace ns_SetResistComparisonDifference

// @f4 0x140c17e10  game/interface/PipboyInventoryData.cpp:849
namespace ns_SetComparisonDifference_int {
namespace BSStringPool
{
    struct Entry;
}


typedef BSFixedStringCS BSFixedString;

// src: RTTI (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();   // slot 5: marks the value changed for the next Pipboy update

    char unk08[0x18 - 0x08];
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    void SetValue(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;   // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
};

PipboyPrimitiveValue<int>* PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(PipboyObject* apObject, const BSFixedString& aName);     // PipboyObject::GetPrimitiveMember<int>
PipboyPrimitiveValue<float>* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* apObject, const BSFixedString& aName);   // PipboyObject::GetPrimitiveMember<float>

namespace PipboyInventoryUtils
{
    enum COMPARISON_DIFF
    {
    };

    COMPARISON_DIFF GetComparisonDiff(float afItemValue, float afCompareValue);
}

// `anonymous namespace'::GetItemCardEntry
PipboyObject* GetItemCardEntry(PipboyObject* apItemObj, const BSFixedStringCS& aValueID);

// static Pipboy member names: the value, its difference and the difference rating
extern const BSFixedString PipboyInventoryData_ValueKeySC;
extern const BSFixedString PipboyInventoryData_DifferenceKeySC;
extern const BSFixedString PipboyInventoryData_DiffRatingKeySC;

namespace
{
    template <class T>
    void SetComparisonDifference(const BSFixedStringCS& aValueID, PipboyObject* apItemObj, PipboyObject* apCompareObj);

    // src: PC_PDB_2019 0x140c17e10
    template <>
    void SetComparisonDifference<int>(const BSFixedStringCS& aValueID, PipboyObject* apItemObj, PipboyObject* apCompareObj)
    {
        PipboyObject* pItemEntry = GetItemCardEntry(apItemObj, aValueID);
        if (pItemEntry)
        {
            PipboyObject* pCompareEntry = GetItemCardEntry(apCompareObj, aValueID);
            float fItemValue = (float)PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(pItemEntry, PipboyInventoryData_ValueKeySC)->Value;
            float fCompareValue = pCompareEntry ? (float)PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(pCompareEntry, PipboyInventoryData_ValueKeySC)->Value : 0.0f;
            PipboyPrimitiveValue<float>* pDiff = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(pItemEntry, PipboyInventoryData_DifferenceKeySC);
            PipboyPrimitiveValue<int>* pDiffRating = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(pItemEntry, PipboyInventoryData_DiffRatingKeySC);
            if (pDiff && pDiffRating)
            {
                pDiff->SetValue(fItemValue - fCompareValue);
                pDiffRating->SetValue(PipboyInventoryUtils::GetComparisonDiff(fItemValue, fCompareValue));
            }
        }
    }
}
}   // namespace ns_SetComparisonDifference_int

// @f4 0x140c17f10  game/interface/PipboyInventoryData.cpp:849
namespace ns_SetComparisonDifference_float {
extern void* GetItemCardEntry(void* a, void* b);
extern void* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(void* a, void* b);
extern void* PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(void* a, void* b);
extern int PipboyInventoryUtils_GetComparisonDiff(float a, float b);

extern int PipboyInventoryData_ValueKeySC;
extern int PipboyInventoryData_DifferenceKeySC;
extern int PipboyInventoryData_DiffRatingKeySC;

struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// SetComparisonDifference_float: 248 bytes. src: reasoned from disassembly.
void SetComparisonDifference_float(void* aValueID, void* apItemObj, void* apCompareObj) {
    void* p = GetItemCardEntry(apItemObj, aValueID);
    if (!p) {
        return;
    }

    void* q = GetItemCardEntry(apCompareObj, aValueID);

    void* r = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p, &PipboyInventoryData_ValueKeySC);
    float xmm7 = *(float*)((char*)r + 0x18);

    float xmm6;
    if (q) {
        void* s = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(q, &PipboyInventoryData_ValueKeySC);
        xmm6 = *(float*)((char*)s + 0x18);
    } else {
        xmm6 = 0.0f;
    }

    void* u = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p, &PipboyInventoryData_DifferenceKeySC);
    void* w = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(p, &PipboyInventoryData_DiffRatingKeySC);

    if (!u) {
        return;
    }
    if (!w) {
        return;
    }

    float diff = xmm7 - xmm6;
    float* pu = (float*)((char*)u + 0x18);
    if (diff != *pu) {
        *pu = diff;
        reinterpret_cast<VObj*>(u)->v5();
    }

    int rv = PipboyInventoryUtils_GetComparisonDiff(xmm7, xmm6);
    int* pw = (int*)((char*)w + 0x18);
    if (*pw != rv) {
        *pw = rv;
        reinterpret_cast<VObj*>(w)->v5();
    }
}
}   // namespace ns_SetComparisonDifference_float

// @f4 0x140c18b50  game/interface/PipboyPrimitiveValue.h:87
class ScaledObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void OnChanged();

    ScaledObject* PipboyPrimitiveValue_float_operator_assign(float value);

    uint64_t unk08;
    uint64_t unk10;
    float value;
};

// Stores value and notifies when it changes.
ScaledObject* ScaledObject::PipboyPrimitiveValue_float_operator_assign(float newValue) {
    if (newValue != value) {
        value = newValue;
        OnChanged();
    }
    return this;
}

// @f4 0x140c1a9b0  game/interface/PipboyInventoryData.cpp:1065
namespace ns_ItemEntrySorter_ItemCardValueSorter {
// The original is a member of an anonymous-namespace sorter class, which cannot be spelled here, so the
// function keeps its address placeholder.

struct PipboyObject;

struct PipboyIntValue { uint8_t pad[0x18]; int value; };
struct PipboyFloatValue { uint8_t pad[0x18]; float value; };
struct PipboyUIntValue { uint8_t pad[0x18]; uint32_t value; };

extern const uint8_t PipboyInventoryData_ValueTypeKeySC[];
extern const uint8_t PipboyInventoryData_ValueKeySC[];

PipboyObject* GetItemCardEntry(PipboyObject* apObject, const BSFixedStringCS& arEntryName);
PipboyUIntValue* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* apObject, const uint8_t* key);
PipboyFloatValue* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* apObject, const uint8_t* key);
PipboyIntValue* PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(PipboyObject* apObject, const uint8_t* key);

template <class T>
static __forceinline int CompareNullable(T* a, T* b)
{
    int result = 0;
    if (a) {
        if (!b) result = -1;
    } else if (b) {
        result = 1;
    }
    return result;
}

int ItemEntrySorter_ItemCardValueSorter(void* self, PipboyObject* apP0, PipboyObject* apP1, const BSFixedStringCS& arEntryName)
{
    PipboyObject* p0 = GetItemCardEntry(apP0, arEntryName);
    PipboyObject* p1 = GetItemCardEntry(apP1, arEntryName);
    int result = CompareNullable(p0, p1);
    if (!p0 || !p1) return result;
    PipboyUIntValue* format = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(p0, PipboyInventoryData_ValueTypeKeySC);
    switch (format->value) {
    case 0: {
        PipboyIntValue* a = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(p0, PipboyInventoryData_ValueKeySC);
        PipboyIntValue* b = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(p1, PipboyInventoryData_ValueKeySC);
        result = CompareNullable(a, b);
        if (!a || !b) return result;
        if (a->value < b->value) result = 1;
        else if (a->value > b->value) result = -1;
        break;
    }
    case 2: {
        PipboyFloatValue* a = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p0, PipboyInventoryData_ValueKeySC);
        PipboyFloatValue* b = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p1, PipboyInventoryData_ValueKeySC);
        result = CompareNullable(a, b);
        if (!a || !b) return result;
        if (a->value < b->value) result = 1;
        else if (a->value > b->value) result = -1;
        break;
    }
    }
    return result;
}
}   // namespace ns_ItemEntrySorter_ItemCardValueSorter
