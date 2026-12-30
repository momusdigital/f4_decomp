// Functions of game/script/bindings/BGSBGSLocationBindings in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/BSIntToType.h"
#include "shared/ScriptNativeFunctionBase.h"
#include "shared/ScriptObjectTypeInfo.h"
#include "shared/ScriptObjectTypePtr.h"
#include "shared/ScriptParameter.h"
#include "shared/ScriptTypeInfo.h"
#include "shared/ScriptVirtualMachine.h"
#include "shared/VMRefHandle.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "shared/TESObjectWEAP.h"
#include "Actor.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSLocation.h"
#include "types/ScrapHeap.h"
#include "types/BGSListForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSBaseAlias.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSMessage.h"
#include "types/BGSOutfit.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x1413aa6c0  game/script/bindings/BGSBGSLocationBindings.cpp:43
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_mem_Location_GetAllLinkedLocations {
#define BSTARRAY_SPECIAL_MEMBERS

// The allocator block of an array, cleared on construction.
template <class Allocator> class BSTArrayAllocatorBlock : public Allocator
{
public:
    BSTArrayAllocatorBlock()
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
    }
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public BSTArrayAllocatorBlock<Allocator>, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = this->data + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};


// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation
{
public:
    static void CollectLinkedLocations(const BGSLocation& arLocation, const BGSKeyword& arKeyword, BSScrapArray<BGSLocation*>& arLocations);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }

    void Swap(Variable& arOther)
    {
        TypeInfo kType(arOther.varType);
        arOther.varType = varType;
        varType = kType;
        void* pValue = arOther.value.p;
        arOther.value.p = value.p;
        value.p = pValue;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kNew;
        kNew.varType = arType;
        Swap(kNew);
        kNew.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 0x1413aa6c0
BSScript::ArrayWrapper<BGSLocation*> mem_Location_GetAllLinkedLocations(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf, BGSKeyword* arg1)
{
    BSScript::ArrayWrapper<BGSLocation*> kResult(*apVM);
    if (!apSelf)
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot find links to None Location"), auiStackID, BSScript::ErrorLogger::kError);
    }
    else if (!arg1)
    {
        apVM->PostErrorToLogger("Cannot find links with None Keyword", auiStackID, BSScript::ErrorLogger::kError);
    }
    else
    {
        BSScrapArray<BGSLocation*> linklocA(16);
        BGSLocation::CollectLinkedLocations(*apSelf, *arg1, linklocA);
        kResult.ReplaceArray(linklocA, *apVM);
    }
    return kResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_Location_GetAllLinkedLocations
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1413aa900  game/script/bindings/BGSBGSLocationBindings.cpp:84
namespace ns_GameScript_mem_Location_GetRefTypeDeadCount {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript


struct SpecialRefMetaData
{
    enum FLAG
    {
        kDead = 0
    };
};


extern const char str_Cannot_get_a_count_from_a_None_location[];

// GameScript::`anonymous namespace'::mem_Location_GetRefTypeDeadCount
// src: PC_PDB_2019 0x1413aa900
unsigned int GameScript_mem_Location_GetRefTypeDeadCount(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf, BGSLocationRefType* arg1)
{
    unsigned int uiResult = 0;
    if (arg1)
    {
        uiResult = apSelf->GetRefTypeFlagValueCount(arg1, SpecialRefMetaData::kDead, true, 0, true);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Cannot_get_a_count_from_a_None_location), auiStackID, BSScript::Severity_Error);
    }
    return uiResult;
}
}   // namespace ns_GameScript_mem_Location_GetRefTypeDeadCount

// @f4 0x1413aa9c0  game/script/bindings/BGSBGSLocationBindings.cpp:101
namespace ns_GameScript_mem_Location_HasCommonParent {
// src: PC_PDB_2019 0x1413aa9c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class BGSLocation;
struct SpecialRefMetaData;
class TBO_InstanceData;
class TESFullName;
class TESObjectREFR;
template <class T0> class BSScrapArray;
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;
template <class T0, class T1> struct BSTTuple;
template <int I0, int I1> class BSUntypedPointerHandle;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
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
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash; its parameter name is ours)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue; the game
// keeps the destructor out of line, so the text declares it where the PDB lists none)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }
    void Set(const TLookupKey& aKey, const TMappedValue& aValue) { Key = aKey; Value = aValue; }
private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    void Construct(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
    {
        TStorage<TLookup, TStored>::Set(aKey, aValue);
        pNext = apNext;
    }
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator; the 8-byte storage is sized so the entries pointer lands at its offset in the table)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    unsigned char unknown000[0x8];
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// The scatter tables' shared empty terminator entry, kept at this address (no map name; the PDB's QTerminatorAddr returns it).
extern unsigned int BSTScatterTableKernel_deadbeef_BGSLocation_bool;

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the hash-policy base, the nested functor, the constructor,
// HashToIndex, HashToEntry and GetAt; SetAt is declared only, where the game's copy is; the single base puts the
// terminator and entries offsets where the game's stores put them)
template <class TTraits>
class BSTScatterTableKernel : public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_BGSLocation_bool))
    {
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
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

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, ResolveImpl forms SetAtImpl, QContainsKeyImpl and
// QSizeImpl, the table; Rehash and the destructor are declared only, where the game's copies are; the Entries,
// Capacity, FreeCount and Sentinel accessors and the Insert and Find forms are ours, built over those members)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    ~BSTScatterTableBase();

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            Rehash();
        }
        return true;
    }

    bool QContainsKeyImpl(const KeyType& aKey) const
    {
        return this->GetAt(pTable, this->Hash(aKey), aKey) != 0;
    }

    unsigned int QSizeImpl() const { return uiSize - uiFree; }

public:
    EntryType* Entries() const { return pTable; }
    unsigned int Capacity() const { return uiSize; }
    unsigned int FreeCount() const { return uiFree; }
    EntryType* Sentinel() const { return pTerminator; }

    void Insert(EntryType* apEntries, const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        if (!this->SetAt(apEntries, auiHashValue, aKey, aValue, aPreviousValueHandler))
        {
            do
            {
                Rehash();
            } while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler));
        }
    }

    EntryType* Find(EntryType* apEntries, unsigned int auiCapacity, EntryType* apSentinel, const KeyType& aKey) const
    {
        unsigned int auiHashValue = this->Hash(aKey);
        EntryType* pFound = 0;
        if (apEntries)
        {
            EntryType* pEntry = &apEntries[auiHashValue & (auiCapacity - 1)];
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
                } while (pEntry && pEntry != apSentinel);
            }
        }
        return pFound;
    }

private:
    void Rehash();

protected:
    EntryType* pTable;
};

// @f4-second-body 0x1413abef0
template <class TTraits>
template <class TPrevFunc>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey,
    const ValueType& aValue, TPrevFunc& arPreviousValueHandler)
{
    if (!apTable)
        return false;
    EntryType* pEntry = HashToEntry(apTable, auiHashValue);
    if (!pEntry->pNext)
    {
        pEntry->Construct(aKey, aValue, pTerminator);
        --uiFree;
        return true;
    }
    EntryType* pCurrent = pEntry;
    do
    {
        if (pCurrent->QKey() == aKey)
        {
            pCurrent->Construct(aKey, aValue, pCurrent->pNext);
            return true;
        }
        pCurrent = pCurrent->pNext;
    } while (pCurrent != pTerminator);
    if (!uiFree)
        return false;
    EntryType* pFree = 0;
    do
    {
        uiLastFree = (uiLastFree - 1) & (uiSize - 1);
        if (!apTable[uiLastFree].pNext)
            pFree = &apTable[uiLastFree];
    } while (!pFree);
    --uiFree;
    EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
    if (pHome == pEntry)
    {
        pFree->Construct(aKey, aValue, pEntry->pNext);
        pEntry->pNext = pFree;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        *pFree = *pEntry;
        pHome->pNext = pFree;
        pEntry->Construct(aKey, aValue, pTerminator);
    }
    return true;
}

// @f4-second-body 0x1413aeb50
template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    unsigned int uiOldSize = this->uiSize;
    EntryType* pOld = pTable;
    unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    EntryType* pNew = static_cast<EntryType*>(MemoryManager::Instance().Allocate(uiNewSize * sizeof(EntryType), 0, false));
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    pTable = pNew;
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    if (pOld)
    {
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor kFunctor;
        for (unsigned int i = 0; i < uiOldSize; ++i)
        {
            if (pOld[i].pNext)
                this->SetAt(pTable, this->Hash(pOld[i].QKey()), pOld[i].QKey(), pOld[i].QValue(), kFunctor);
        }
        MemoryManager::Instance().Deallocate(pOld, false);
    }
}

// @f4-second-body 0x1413acdc0
template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    if (pTable)
    {
        EntryType* pEntry = pTable;
        for (unsigned int i = this->uiSize; i; --i, ++pEntry)
        {
            if (pEntry->pNext)
                pEntry->pNext = 0;
        }
        MemoryManager::Instance().Deallocate(pTable, false);
        pTable = 0;
        this->uiSize = 0;
        this->uiFree = 0;
    }
    this->uiLastFree = 0;
}

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, SetAt, QContainsKey and QSize; the Entries, Capacity,
// FreeCount, Sentinel, Insert and Find forwarders are ours)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return TTraits::TableType::SetAtImpl(aKey, aValue);
    }

    bool QContainsKey(const typename TTraits::KeyType& aKey) const
    {
        return TTraits::TableType::QContainsKeyImpl(aKey);
    }

    unsigned int QSize() const { return TTraits::TableType::QSizeImpl(); }

    typename TTraits::TableType::EntryType* Entries() const { return TTraits::TableType::Entries(); }
    unsigned int Capacity() const { return TTraits::TableType::Capacity(); }
    unsigned int FreeCount() const { return TTraits::TableType::FreeCount(); }
    typename TTraits::TableType::EntryType* Sentinel() const { return TTraits::TableType::Sentinel(); }

    void Insert(typename TTraits::TableType::EntryType* apEntries, const typename TTraits::KeyType& aKey,
        const typename TTraits::ValueType& aValue)
    {
        TTraits::TableType::Insert(apEntries, aKey, aValue);
    }

    typename TTraits::TableType::EntryType* Find(typename TTraits::TableType::EntryType* apEntries,
        unsigned int auiCapacity, typename TTraits::TableType::EntryType* apSentinel,
        const typename TTraits::KeyType& aKey) const
    {
        return TTraits::TableType::Find(apEntries, auiCapacity, apSentinel, aKey);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (base, virtual slots 7 to 8 (overload groups in descending slot order), the overrides declared, static members, the size, 0x10, gaps named by their offset)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned char unknown008[0x8];
};


// src: PDB 1.10.155 (bases, the constructor, methods FindLocationWithKeyword, parameter names, the members used, at their offsets, static members, the size, 0x140, gaps named by their offset)
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
public:
    struct EnableParentData;

    BGSLocation();

    BGSLocation* FindLocationWithKeyword(const BGSKeyword* arg2);

    static const unsigned int uiTypeID;
    static BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> PluginLocData;
    static BSTHashMap<unsigned int, BGSLocation::EnableParentData, BSTDefaultScatterTable> EnableParentMap;
    static BSTHashMap<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> LocLinkMap;
    static BSTHashMap<unsigned int, bool, BSTDefaultScatterTable> InitDisableMap;
    static BSTHashMap<unsigned int, SpecialRefMetaData, BSTDefaultScatterTable> MetaDataMap;

    BGSLocation* pParentLoc;
    unsigned char unknown058[0xe8];
};


namespace BSContainer
{
    enum ForEachResult;
}
namespace BSJobs
{
    class JobList;
}
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <class T0> class BSTThreadScrapFunction;
namespace BSScript
{
    class Array;
    class BoundScript;
    class ErrorLogger;
    class ICachedErrorMessage;
    class IFunction;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class ITypeLinkedCallback;
    class IVirtualMachine;
    struct LogEvent;
    class Object;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;
    class TypeInfo;
    class Variable;
}
template <class T0, class T1, int I2> class BSTObjectArena;
template <class T0, template <class> class T1> class BSTSet;

// src: PDB 1.10.155 (classes BSScript::ErrorLogger and BSScript::TypeInfo, nested enumerations)
namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };
    };
}

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 61 (overload groups in descending slot order), parameter names, the size, 0x10)
namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(BSScript::ILoader*) = 0;
        virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const BSScript::TypeInfo&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(BSScript::IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (BSScript::Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const BSScript::Variable&) = 0;
        virtual BSScript::ErrorLogger& GetErrorLogger() const = 0;
        virtual const BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const BSScript::ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual BSScript::ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage& aErrorFunctor, BSScript::ErrorLogger::Severity aSeverity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage& aErrorFunctor, unsigned int aStackID, BSScript::ErrorLogger::Severity aSeverity) const = 0;
    };
}

// src: PDB 1.10.155 (class, the constructors, the destructor, virtual slot 1, the size, 0x8)
namespace BSScript
{
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const BSScript::ICachedErrorMessage& arOther);
        ICachedErrorMessage();
        BSScript::ICachedErrorMessage& operator=(const BSScript::ICachedErrorMessage& arOther);

        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
    };
}

// src: PDB 1.10.155 (class template, from its instance for const char *; base, the constructor, the
// virtual override and the members at their offsets, the size, 0x18; the constructor's parameter is ours)
namespace BSScript { namespace Internal
{
    template <class T>
    class CachedErrorMessageImpl : public BSScript::ICachedErrorMessage
    {
    public:
        CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}

        virtual void GetErrorMsg(BSFixedString& arMsg) const;

        T Message;
        BSFixedString sCachedValue;
    };
}}

// src: PC_PDB_2019 0x1413aa9c0
namespace GameScript
{
    namespace
    {
        bool mem_Location_HasCommonParent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf,
            BGSLocation* arg1, BGSKeyword* arg2)
        {
            bool bResult = false;
            if (arg1)
            {
                BSTHashMap<BGSLocation*, bool, BSTDefaultScatterTable> kotherParents;
                BGSLocation* pcurParent = arg1->pParentLoc;
                while (pcurParent)
                {
                    pcurParent = pcurParent->FindLocationWithKeyword(arg2);
                    if (!pcurParent)
                        break;
                    kotherParents.SetAt(pcurParent, false);
                    pcurParent = pcurParent->pParentLoc;
                }
                if (kotherParents.QSize())
                {
                    pcurParent = apSelf->pParentLoc;
                    while (pcurParent && !bResult)
                    {
                        pcurParent = pcurParent->FindLocationWithKeyword(arg2);
                        if (!pcurParent)
                            break;
                        bResult = kotherParents.QContainsKey(pcurParent);
                        pcurParent = pcurParent->pParentLoc;
                    }
                }
            }
            else
            {
                apVM->PostCachedErrorToLogger(
                    BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check location against a None location"),
                    auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
            return bResult;
        }
    }
}
}   // namespace ns_GameScript_mem_Location_HasCommonParent

// @f4 0x1413aac00  game/script/bindings/BGSBGSLocationBindings.cpp:148
namespace ns_GameScript_mem_Location_IsChild {
class BSFixedString;
void BSFixedString_ctor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString() throw() { BSFixedString_ctor(this); }
    ~BSFixedString() throw();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message) throw();

namespace BSScript {

// An error message that is only put into words when somebody asks for it.  src: RTTI
// Its own constructor and destructor are out of line in the game; here each is the one call.
class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage() throw() { BSScript_ICachedErrorMessage_ctor(this); }
    ~ICachedErrorMessage() throw() { BSScript_ICachedErrorMessage_dtor(this); }

    virtual void GetErrorMessage(BSFixedString& message) const throw() = 0;
};

namespace Internal {

// The message kept as given, with the string made from it on demand.  src: RTTI
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T message) throw() : message(message) {}

    virtual void GetErrorMessage(BSFixedString& message) const throw();

    T message;
    BSFixedString cached;
};

} // namespace Internal

} // namespace BSScript

// "Cannot check location against a None location"
extern const char str_Cannot_check_location_against_a_None_loc[];

// The script machine; slot 60 reports an error on a stack.
class IVirtualMachine {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual void Slot21() throw();
    virtual void Slot22() throw();
    virtual void Slot23() throw();
    virtual void Slot24() throw();
    virtual void Slot25() throw();
    virtual void Slot26() throw();
    virtual void Slot27() throw();
    virtual void Slot28() throw();
    virtual void Slot29() throw();
    virtual void Slot30() throw();
    virtual void Slot31() throw();
    virtual void Slot32() throw();
    virtual void Slot33() throw();
    virtual void Slot34() throw();
    virtual void Slot35() throw();
    virtual void Slot36() throw();
    virtual void Slot37() throw();
    virtual void Slot38() throw();
    virtual void Slot39() throw();
    virtual void Slot40() throw();
    virtual void Slot41() throw();
    virtual void Slot42() throw();
    virtual void Slot43() throw();
    virtual void Slot44() throw();
    virtual void Slot45() throw();
    virtual void Slot46() throw();
    virtual void Slot47() throw();
    virtual void Slot48() throw();
    virtual void Slot49() throw();
    virtual void Slot50() throw();
    virtual void Slot51() throw();
    virtual void Slot52() throw();
    virtual void Slot53() throw();
    virtual void Slot54() throw();
    virtual void Slot55() throw();
    virtual void Slot56() throw();
    virtual void Slot57() throw();
    virtual void Slot58() throw();
    virtual void Slot59() throw();
    virtual void TraceStack(const BSScript::ICachedErrorMessage& message, uint32_t stackId, uint32_t severity) throw();
};

// A location inside another location.
struct BGSLocation {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pKeywordsA;
    uint64_t unk48;
    BGSLocation* parent;
};

// Script function: whether the location is one of the other location's parents; reports an error for a missing one.
// src: STRING "Cannot check location against a None location" (reasoned name)
bool GameScript_mem_Location_IsChild(IVirtualMachine* apVM, uint32_t auiStackID, BGSLocation* apSelf, BGSLocation* arg1)
{
    bool result = false;
    if (arg1) {
        do {
            arg1 = arg1->parent;
            if (arg1 == apSelf) {
                result = true;
            }
        } while (arg1 && !result);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message(str_Cannot_check_location_against_a_None_loc);
        apVM->TraceStack(message, auiStackID, 2);
    }
    return result;
}
}   // namespace ns_GameScript_mem_Location_IsChild

// @f4 0x1413aad90  game/script/bindings/BGSBGSLocationBindings.cpp:192
namespace ns_GameScript_mem_Location_RemoveLinkedLocation {
// The engine's interned string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};



namespace BSScript {

namespace ErrorLogger {
enum Severity { Severity_Info, Severity_Warning, Severity_Error, Severity_Fatal };
}

// An error message whose text is built only when the logger needs it.  src: PC_PDB_2019
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aValue) : Value(aValue) {}

    T Value;                         // 08
    mutable BSFixedString Message;   // 10
};

}

// src: PC_PDB_2019 (PostCachedErrorToLogger is the 61st virtual function)
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40();
    virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45();
    virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

    template <class T>
    void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

    uint64_t unk08;
};

}

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413aad90
void mem_Location_RemoveLinkedLocation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf, BGSLocation* arg1, BGSKeyword* arg2)
{
    if (!arg1 || !apSelf) {
        apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot unlink from None Location"), auiStackID, BSScript::ErrorLogger::Severity_Error);
    } else if (!arg2) {
        apVM->PostErrorToLogger("Cannot unlink locations with None Keyword", auiStackID, BSScript::ErrorLogger::Severity_Error);
    } else {
        BGSLocation::RemoveLocationLink(*apSelf, *arg1, *arg2);
    }
}

}

void (*const RemoveLinkedLocationBinding)(BSScript::IVirtualMachine*, unsigned int, BGSLocation*, BGSLocation*, BGSKeyword*) = mem_Location_RemoveLinkedLocation;

}
}   // namespace ns_GameScript_mem_Location_RemoveLinkedLocation

// @f4 0x1413abc70  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_40_uint {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_40_uint

// @f4 0x1413abd00  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_46_uint {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_46_uint

// @f4 0x1413abd90  bsscript/bsscriptarraywrapper.h:94
namespace ns_BSScript_ArrayWrapper_BGSLocation_ReplaceArray_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1413abd90



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuf, unsigned int* apState);
public:
    char mgrStorage[0x480];

    void Deallocate(void* apMem, bool abAligned);
    static MemoryManager& GetSingleton();
};

extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
}

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

namespace BSScript {

class ObjectTypeInfo;
class IVirtualMachine;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kFloatArray = 14,
        kVarArray = 16
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(RawType aType, bool abIsArray)
    {
        TypeInfo base(aType);
        uData = base.uData;
        if (abIsArray)
            uData.eRawType = static_cast<RawType>(aType + 10);
    }
};

class Array;

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat_Fast(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        value.raw = conv.u;
    }

    void FromArray(const BSTSmartPointer<Array>& aspArray);

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();

    static void operator delete(void* apPtr)
    {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual bool CreateArray(const TypeInfo& arType, uint32_t auiSize, BSTSmartPointer<Array>& aspOutArray) = 0;
};

} // namespace BSScript

BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings(BGSLocation*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocationRefType(BGSLocationRefType*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);

namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable CreateVarFromValue(Variable aVal, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable CreateVarFromValue(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat_Fast(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSLocation*> {
    static __forceinline Variable CreateVarFromValue(BGSLocation* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings(apVal, arVM); }
};

template <>
struct TypeTraits<BGSLocationRefType*> {
    static __forceinline Variable CreateVarFromValue(BGSLocationRefType* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_BGSLocationRefType(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static __forceinline Variable CreateVarFromValue(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <class T>
struct ArrayTypeHelper;

template <>
struct ArrayTypeHelper<Variable> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kVar, true);
    }
};

template <>
struct ArrayTypeHelper<float> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kFloat, true);
    }
};

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arsNewArray, IVirtualMachine& arVM)
    {
        kArrayVar = Variable(QTypeInfo(arVM));
        uint32_t uiCount = arsNewArray.size;
        if (uiCount != 0) {
            BSTSmartPointer<Array> pnewArray;
            if (arVM.CreateArray(QTypeInfo(arVM), uiCount, pnewArray) && pnewArray.get()) {
                for (uint32_t i = 0; i < arsNewArray.size; ++i) {
                    pnewArray->ElementsA[i] = TypeTraits<T>::CreateVarFromValue(arsNewArray[i], arVM);
                }
                kArrayVar.FromArray(pnewArray);
            }
        }
    }
};

template void ArrayWrapper<BGSLocation*>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<BGSLocation*, BSScrapArrayAllocator>&, IVirtualMachine&);

} // namespace BSScript
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_ReplaceArray_BSScrapArrayAllocator

// @f4 0x1413ac390  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_BGSLocationRefType {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction1_vftable_BGSLocation;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VBGSLocation@@IPEAVBGSLocationRefType@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x5.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_ctor_BGSLocationRefType(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_ctor_BGSLocationRefType(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_vftable_BGSLocation;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x5);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_BGSLocationRefType

// @f4 0x1413ac490  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_vftable;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VBGSLocation@@MPEAVBGSKeyword@@);
// returns raw type 4 (Float), the parameter is an object of form type 0x4.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(4, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x4);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor

// @f4 0x1413ac590  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_BGSLocation_ArrayWrapper {
// src: PC_PDB_2019 0x1413ac590

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<BGSLocation, ArrayWrapper<BGSLocation*>, BGSKeyword*>::NativeFunction1(
    const char*,
    const char*,
    ArrayWrapper<BGSLocation*> (*)(IVirtualMachine*, uint32_t, BGSLocation*, BGSKeyword*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_ctor_BGSLocation_ArrayWrapper

// @f4 0x1413ac730  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_vftable;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VBGSLocation@@_NPEAV1@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x6b.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x6b);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor

// @f4 0x1413ac830  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_vftable;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VBGSLocation@@_NPEAVBGSLocationRefType@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x5.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x5);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor

// @f4 0x1413ac930  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor {
// src: PC_PDB_2019 0x1413ac930

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<BGSLocation, void, BGSLocation*, BGSKeyword*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, BGSLocation*, BGSLocation*, BGSKeyword*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor

// @f4 0x1413acac0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_ctor {
// src: PC_PDB_2019 0x1413acac0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<BGSLocation, void, BGSKeyword*, float>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, BGSLocation*, BGSKeyword*, float),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_ctor

// @f4 0x1413acbe0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor {
// src: PC_PDB_2019 0x1413acbe0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<BGSLocation, bool, BGSLocation*, BGSKeyword*>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, BGSLocation*, BGSLocation*, BGSKeyword*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor

// @f4 0x1413ad430  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSLocationRefType_0 {
// src: PC_PDB_2019 0x1413ad430



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<BGSLocation, unsigned int, BGSLocationRefType *>::StubHandler<unsigned int, BGSLocationRefType *, false, NativeFunction1<BGSLocation, unsigned int, BGSLocationRefType *>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, BGSLocation*, BGSLocationRefType *), BGSLocationRefType *, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSLocationRefType_0

// @f4 0x1413ad4f0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSKeyword {
// src: PC_PDB_2019 0x1413ad4f0



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<BGSLocation, float, BGSKeyword *>::StubHandler<float, BGSKeyword *, false, NativeFunction1<BGSLocation, float, BGSKeyword *>::DummyStruct>::CallStub(Variable&, float (*)(IVirtualMachine*, unsigned int, BGSLocation*, BGSKeyword *), BGSKeyword *, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSKeyword

// @f4 0x1413ad5c0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_ArrayWrapper {
// src: PC_PDB_2019 0x1413ad5c0



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<BGSLocation, BSScript::ArrayWrapper<BGSLocation * >, BGSKeyword *>::StubHandler<BSScript::ArrayWrapper<BGSLocation * >, BGSKeyword *, false, NativeFunction1<BGSLocation, BSScript::ArrayWrapper<BGSLocation * >, BGSKeyword *>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<BGSLocation * > (*)(IVirtualMachine*, unsigned int, BGSLocation*, BGSKeyword *), BGSKeyword *, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_ArrayWrapper

// @f4 0x1413ae9a0  bsscript/bsscriptarraywrapper.h:63
namespace ns_BSScript_ArrayWrapper_BGSLocation_QTypeInfo {
struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* p;
};

class BGSLocation { public: enum { kTypeID = 0x6B }; };

namespace BSScript {

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kNoneArray = 10,
        kObjectArray = 11,
        kVarArray = 17,
        kFirstComplexType = 0x12,
        kArrayOffset = kNoneArray
    };

    // Either a RawType or a pointer to the ObjectTypeInfo of a script type (low bit set for an array of it).
    union {
        uintptr_t uiRawType;
        RawType eRawType;
    };

    TypeInfo() : uiRawType(0) {}
    explicit TypeInfo(RawType eType)
    {
        uiRawType = 0;
        eRawType = eType;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);

    static bool IsSimpleArray(uint32_t uiType) { return uiType - kObjectArray <= kVarArray - kObjectArray; }
    bool IsComplex() const { return (uint32_t)uiRawType >= kFirstComplexType; }
    bool IsArray() const
    {
        const RawType eType = static_cast<RawType>(uiRawType);
        return (eType >= kObjectArray && eType <= kVarArray) || (IsComplex() && (uiRawType & 1));
    }

    void SetArray()
    {
        if (IsArray())
            return;
        if (IsComplex())
            uiRawType |= 1;
        else
            eRawType = static_cast<RawType>(IsSimpleArray((uint32_t)uiRawType) ? (uint32_t)uiRawType
                                                                                : (uint32_t)uiRawType + kArrayOffset);
    }
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

__forceinline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x1413ae9a0
template <>
TypeInfo ArrayWrapper<BGSLocation*>::QTypeInfo(IVirtualMachine& arVM)
{
    const TypeInfo kElement = GetTypeIDFromFormTypeID(BGSLocation::kTypeID, &arVM);
    TypeInfo kType(kElement);
    kType.SetArray();
    return kType;
}

}  // namespace BSScript
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_QTypeInfo
