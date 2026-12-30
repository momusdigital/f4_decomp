#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <functional>
#include <new>
#include "NiPointer.h"
#include "shared/BSIntToType.h"
#include "types/BSBinarySerializer.h"

// src: PC_PDB_2019 0x140c287e0 (function name and locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, virtual function and template argument names, the layouts
// of the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class HandleManager;
class TeleportPath;
class TESObjectREFR;
class TESQuest;

namespace Json
{
    class Value;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enum ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (operator== over two BSFixedString, its parameters), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, conversion and operator->)
// The kit's BSPointerHandle.h is flag-only and declares no members, so a private stand-in carries the PDB's members
// this function needs; the copy constructor makes a handle argument or result travel through memory, as in the game.
// src: PDB 1.10.155 (class template BSPointerHandle: the base, the default constructor, the constructor from the untyped
// handle and the copy constructor, their parameter names)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const THandle& ahThat) : THandle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (class template BSPointerHandleManagerInterface,
// GetSmartPointer's parameter names)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(typename TInterface::ObjectType* apObject)  // Q14: receives pointer resolved via GetSmartPointer so spobjectRefr stays in a register
    {
        this->m_pObject = apObject;
    }
};

// src: PDB 1.10.155 (class TESBoundObject: base TESForm)
// The kit's TESObjectREFR.h pulls in headers this row does not need, so a private stand-in carries the PDB layout
// the row touches: the data member at +0xc0.
class TESBoundObject : public TESForm
{
};

// src: PDB 1.10.155 (struct OBJ_REFR: pObjectReference at +0x20; size 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;  // 20
    uint8_t unknown028[0x8];
};

// src: PDB 1.10.155 (class TESObjectREFR: bases TESForm and BSHandleRefObject, data at +0xc0; size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;         // c0
    uint8_t unknown0F0[0x20];
};

// src: PC_PDB_2019 0x140af8790 (GetTrackingRef); src: PDB 1.10.155 (class MapMarker, MARKER_SCOPE, GetTrackingRef's
// parameter names)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
        const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope,
        bool abValidatePath);
};

// src: PDB 1.10.155 (class TeleportPath; size 0x50)
class TeleportPath
{
public:
    uint8_t unknown000[0x50];
};

// src: PDB 1.10.155 (struct TESQuestTarget::REF_DATA: members and GetReference; size 0x68)
struct TESQuestTarget
{
    struct REF_DATA
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetReference(bool abAllowPickUpActor) const;

        TeleportPath _TeleportPath;                                                         // 0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;          // 50
        uint8_t unknown058[0x10];
    };
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned int*>(&aData), aInitialValue);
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
    BSTScatterTableDefaultKVStorage(const TLookupKey& aKey, const TMappedValue& aValue) : Key(aKey), Value(aValue) {}
    const TLookupKey& QKey() const { return Key; }
    TLookupKey& QKey() { return Key; }
    const TMappedValue& QValue() const { return Value; }
    TMappedValue& QValue() { return Value; }
    void SetValue(const TMappedValue& aValue) { Value = aValue; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: Item, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    BSTSetKeyValuePolicy(const TLookup& aKey, const TStored&) : Item(aKey) {}
    const TLookup& QKey() const { return Item; }
    TLookup& QKey() { return Item; }
    const TStored& QValue() const { return Item; }
    TStored& QValue() { return Item; }
    void SetValue(const TStored&) {}

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext) : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext) {}
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    TLookup& QKey() { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    TStored& QValue() { return TStorage<TLookup, TStored>::QValue(); }
    void SetValue(const TStored& aValue) { TStorage<TLookup, TStored>::SetValue(aValue); }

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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, GetAt and SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pResult = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        if (pEntry)
        {
            aValue = pEntry->QValue();
            return true;
        }
        return false;
    }

    EntryType* GetNewEntry(EntryType* apTable)
    {
        EntryType* pNewEntry = 0;
        if (uiFree)
        {
            while (!pNewEntry)
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                EntryType* pCandidate = &apTable[uiLastFree];
                if (!pCandidate->pNext)
                    pNewEntry = pCandidate;
            }
            --uiFree;
        }
        return pNewEntry;
    }

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        unsigned int uiMask = uiSize - 1;
        EntryType* pEntry = &apTable[auiHashValue & uiMask];
        if (!pEntry->pNext)
        {
            pEntry->SetValue(aValue);
            KeyType key = aKey;
            EntryType* pNext = pTerminator;
            pEntry->QKey() = key;
            pEntry->pNext = pNext;
            --uiFree;
            return true;
        }

        EntryType* pCurr = pEntry;
        do
        {
            if (pCurr->QKey() == aKey)
            {
                pCurr->SetValue(aValue);
                return true;
            }
            pCurr = pCurr->pNext;
        } while (pCurr != pTerminator);

        EntryType* pFreeEntry = GetNewEntry(apTable);
        if (!pFreeEntry)
            return false;

        EntryType* pDest = &apTable[this->Hash(pEntry->QKey()) & (uiSize - 1)];
        if (pEntry == pDest)
        {
            new (pFreeEntry) EntryType(aKey, aValue, pEntry->pNext);
            pEntry->pNext = pFreeEntry;
        }
        else
        {
            EntryType* pPrev = pDest;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pFreeEntry, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pFreeEntry;
            new (pEntry) EntryType(aKey, aValue, pTerminator);
        }
        return true;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable, GetAtImpl, QContainsKeyImpl, SetAtImpl and Rehash)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }
    bool QContainsKeyImpl(const KeyType& aKey) const { return this->GetAt(pTable, this->Hash(aKey), aKey) != 0; }
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)  // Q14: inlines SetAtImpl as in the game
    {
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        unsigned int uiHash = this->Hash(aKey);
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }

private:
    void Rehash();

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

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; typedef names are ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef TLookup KeyType;
    typedef TLookup ValueType;
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: bases, GetIsElement and AddElementUnique)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    bool GetIsElement(const typename TTraits::KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }

    bool AddElementUnique(const typename TTraits::KeyType& aKey) { return this->SetAtImpl(aKey, aKey); }
};

// src: PDB 1.10.155 (class template BSTSet: base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PDB 1.10.155 (class DynamicMemoryManagementPol: the string storage policy base)
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template BSStringT: the storage base, members and the default constructor; size 0x10)
template <class TChar, int TLength, class TMemoryManagementPol>
class BSStringT : private TMemoryManagementPol
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    TChar* pString;          // 0
    unsigned short sLen;     // 8
    unsigned short sMaxLen;  // a
    uint8_t unknown00C[0x4];
};

// src: PDB 1.10.155 (class PipboyValue: virtual slots 0..4, the constructor and members; size 0x18)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    PipboyValue(PipboyValue* apparentValue);

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, the constructor, virtual slots and Value)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const;
    virtual void OnValueChanged();

    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

class IPipboyThrottledValue;
class PipboyThrottleManager;

// src: PDB 1.10.155 (struct template PipboyThrottleSettings: members; size 0x28)
template <class T>
struct PipboyThrottleSettings
{
    float DelayMs;          // 0
    uint8_t unknown004[0x4];
    std::function<bool(T, T)> Predicate;  // 8
};

// src: PDB 1.10.155 (class IPipboyThrottledValue: secondary base and its virtual slots)
class IPipboyThrottledValue
{
public:
    virtual ~IPipboyThrottledValue();
    virtual void Update() = 0;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveThrottledValue: bases, the constructor and members; size 0x70)
template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue
{
public:
    virtual ~PipboyPrimitiveThrottledValue();
    virtual void OnValueChanged();
    virtual void Update();

    PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent, const PipboyThrottleSettings<T>& arSettings);

    PipboyThrottleManager& rManager;  // 28
    T LastCleanValue;                 // 30
    uint8_t unknown031[0x38 - 0x30 - sizeof(T)];
    uint8_t unknown038[0x10];
    float DelayMs;                    // 48
    uint8_t unknown04C[0x4];
    std::function<bool(T, T)> Predicate;  // 50
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: operator[]; size 0x18)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class PipboyArray: base, Elements, GetSize and CreateElement; size 0x80)
class PipboyArray : public PipboyValue
{
public:
    template <class T>
    T& CreateElement();

    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T aValue);

    unsigned int GetSize() const;

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;  // 18
    uint8_t unknown030[0x50];
};

class lambda_c0c602dd18c66440fed55adf833614e5;

// src: PDB 1.10.155 (class PipboyObject: base, MemberMap, GetMember, CreateMember and AddMember; size 0x98)
class PipboyObject : public PipboyValue
{
    friend class lambda_c0c602dd18c66440fed55adf833614e5;

public:
    template <class T>
    T* GetMember(const BSFixedString& arName);

    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& aValue);

    template <class T>
    T& CreateMember(const BSFixedString& arName);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apMember);

public:
    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
    uint8_t unknown048[0x50];
};

// src: PDB 1.10.155 (class PipboyThrottleManager: ValueMap; size 0x30)
class PipboyThrottleManager
{
public:
    BSTHashMap<unsigned int, IPipboyThrottledValue*, BSTDefaultScatterTable> ValueMap;
};

// src: PDB 1.10.155 (class BGSQuestObjective: pOwnerQuest)
class BGSQuestObjective
{
public:
    uint8_t unknown000[0x8];
    TESQuest* pOwnerQuest;  // 8
    uint8_t unknown010[0x18];
};

class TESQuest : public TESForm
{
};

// src: PDB 1.10.155 (class BGSInstancedQuestObjective: members and QOwner; size 0x10)
class BGSInstancedQuestObjective
{
public:
    TESQuest* QOwner() const { return pObjective->pOwnerQuest; }

    BGSQuestObjective* pObjective;  // 0
    unsigned int uiInstanceID;      // 8
    uint8_t unknown00C[0x4];
};

// src: PDB 1.10.155 (class PipboyMapData: the nested functor, UpdateQuestTargetMarker and the size)
class PipboyMapData
{
    friend class lambda_c0c602dd18c66440fed55adf833614e5;

public:
    // src: PDB 1.10.155 (class PipboyMapData::UpdateQuestTargetFunctor: members; size 0xd0)
    struct UpdateQuestTargetFunctor
    {
        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject*, BSTDefaultScatterTable>& rQuestMarkerMap;              // 0
        PipboyArray& rQuestMarkers;                                                                                                                       // 8
        BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy>& rActiveMarkerHandles;                  // 10
        const BGSInstancedQuestObjective& rObjective;                                                                                                       // 18
        MapMarker::MARKER_SCOPE eScope;                                                                                                                   // 20
        const float fHeightReference;                                                                                                                     // 24
        PipboyThrottleManager& rThrottleManager;                                                                                                          // 28
        PipboyThrottleSettings<float> LocalPositionThrottleSettings;                                                                                      // 30
        PipboyThrottleSettings<float> WorldPositionThrottleSettings;                                                                                      // 58
        PipboyThrottleSettings<unsigned char> HeightThrottleSettings;                                                                                     // 80
        PipboyThrottleSettings<bool> SharedFlagThrottleSettings;                                                                                          // a8
    };

private:
    static void UpdateQuestTargetMarker(PipboyObject& arMarker, const BGSInstancedQuestObjective& arObjective, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr, bool abSharedMarker, MapMarker::MARKER_SCOPE aeScope, float afHeightReference);

public:
    uint8_t unknown000[0x238];
};

// Globals with no shared-map names, read through their placeholders.
extern const BSFixedString PipboyMapData_MarkerNameKeySC;  // PipboyMapData::MarkerNameKeySC
extern const BSFixedString PipboyMapData_MarkerPositionXKeySC;  // PipboyMapData::MarkerPositionXKeySC
extern const BSFixedString PipboyMapData_MarkerPositionYKeySC;  // PipboyMapData::MarkerPositionYKeySC
extern const BSFixedString PipboyMapData_MarkerHeightStateKeySC;  // PipboyMapData::MarkerHeightStateKeySC
extern const BSFixedString PipboyMapData_QuestMarkerSharedFlagSC;  // PipboyMapData::QuestMarkerSharedFlagSC
extern const BSFixedString PipboyMapData_QuestMarkerOnDoorFlagSC;  // PipboyMapData::QuestMarkerOnDoorFlagSC
extern const BSFixedString PipboyMapData_QuestMarkerQuestIdSC;  // PipboyMapData::QuestMarkerQuestIdSC

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of PipboyMapData::UpdateQuestTargetFunctor::operator(): its capture in its order and kind, and its call operator)
class lambda_c0c602dd18c66440fed55adf833614e5
{
public:
    PipboyMapData::UpdateQuestTargetFunctor* __this;

    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData) const;
};

// src: PC_PDB_2019 0x140c287e0
BSContainer::ForEachResult lambda_c0c602dd18c66440fed55adf833614e5::operator()(TESQuestTarget::REF_DATA* apData) const
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > objectRefr = MapMarker::GetTrackingRef(apData->GetReference(true), &apData->_TeleportPath, __this->eScope, true);
    TESObjectREFR* pRefr = 0;  // Q14: receives GetSmartPointer result before binding spobjectRefr
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(objectRefr, reinterpret_cast<NiPointer<TESObjectREFR>&>(pRefr));
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spobjectRefr(pRefr);
    if (!pRefr)
        return BSContainer::Continue;

    TESBoundObject* pObjectReference = pRefr->data.pObjectReference;
    PipboyObject* pQuestMarker = 0;
    __this->rQuestMarkerMap.GetAt(objectRefr, pQuestMarker);
    bool bSharedMarker = __this->rActiveMarkerHandles.GetIsElement(objectRefr);

    if (!pQuestMarker)
    {
        PipboyObject& rquestMarker = __this->rQuestMarkers.CreateElement<PipboyObject>();
        pQuestMarker = &rquestMarker;
        PipboyObject* pStoredMarker = &rquestMarker;
        const PipboyThrottleSettings<float>& rPositionSettings = __this->eScope == MapMarker::MS_LOCAL ? __this->LocalPositionThrottleSettings : __this->WorldPositionThrottleSettings;
        rquestMarker.CreateMember<BSStringT<char, -1, DynamicMemoryManagementPol> >(PipboyMapData_MarkerNameKeySC, BSStringT<char, -1, DynamicMemoryManagementPol>());
        {
            PipboyThrottleManager& rManager = __this->rThrottleManager;
            rquestMarker.AddMember(PipboyMapData_MarkerPositionXKeySC, new PipboyPrimitiveThrottledValue<float>(rManager, 0.0f, &rquestMarker, rPositionSettings));
        }
        {
            PipboyThrottleManager& rManager = __this->rThrottleManager;
            rquestMarker.AddMember(PipboyMapData_MarkerPositionYKeySC, new PipboyPrimitiveThrottledValue<float>(rManager, 0.0f, &rquestMarker, rPositionSettings));
        }
        {
            const PipboyThrottleSettings<unsigned char>& rHeightSettings = __this->HeightThrottleSettings;
            PipboyThrottleManager& rManager = __this->rThrottleManager;
            rquestMarker.AddMember(PipboyMapData_MarkerHeightStateKeySC, new PipboyPrimitiveThrottledValue<unsigned char>(rManager, 0, &rquestMarker, rHeightSettings));
        }
        {
            const PipboyThrottleSettings<bool>& rSharedSettings = __this->SharedFlagThrottleSettings;
            PipboyThrottleManager& rManager = __this->rThrottleManager;
            rquestMarker.AddMember(PipboyMapData_QuestMarkerSharedFlagSC, new PipboyPrimitiveThrottledValue<bool>(rManager, bSharedMarker, &rquestMarker, rSharedSettings));
        }
        {
            bool bOnDoor = pObjectReference && pObjectReference->cFormType == 0x20;
            rquestMarker.AddMember(PipboyMapData_QuestMarkerOnDoorFlagSC, new PipboyPrimitiveValue<bool>(bOnDoor, &rquestMarker));
        }
        PipboyArray& rQuestIds = rquestMarker.CreateMember<PipboyArray>(PipboyMapData_QuestMarkerQuestIdSC);
        rQuestIds.CreateElement<unsigned int>(__this->rObjective.QOwner()->GetFormID());
        __this->rQuestMarkerMap.SetAt(objectRefr, pStoredMarker);
    }
    else
    {
        PipboyArray* pQuestIds = pQuestMarker->GetMember<PipboyArray>(PipboyMapData_QuestMarkerQuestIdSC);
        if (pQuestIds)
        {
            unsigned int uiQuestId = __this->rObjective.QOwner()->GetFormID();
            bool bFound = false;
            for (unsigned int i = 0; i < pQuestIds->GetSize(); ++i)
            {
                if (uiQuestId == static_cast<PipboyPrimitiveValue<unsigned int>*>(pQuestIds->Elements[i])->Value)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
                pQuestIds->CreateElement<unsigned int>(uiQuestId);
        }
    }

    float fHeightReference = __this->fHeightReference;
    PipboyMapData::UpdateQuestTargetMarker(*pQuestMarker, __this->rObjective, objectRefr, bSharedMarker, __this->eScope, fHeightReference);
    __this->rActiveMarkerHandles.AddElementUnique(objectRefr);
    return BSContainer::Continue;
}
