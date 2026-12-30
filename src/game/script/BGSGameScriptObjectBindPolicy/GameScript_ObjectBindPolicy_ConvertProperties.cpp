// src: PC_PDB_2019 0x14131d7d0
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/ScrapHeap.h"

// Converts a merged bound script's saved property values into script variables for a game object.

// The current thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerator used here)
enum MEM_CONTEXT {
    MC_VM_OBJECT = 0x14
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (uint32_t)memContext;
    }
    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }
    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};


namespace BSContainer {
// src: PC_PDB_2019 (enum name)
enum ForEachResult {
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class TSwapValue>
void SwapValue(TSwapValue& a, TSwapValue& b)
{
    TSwapValue tmp = a;
    a = b;
    b = tmp;
}

// The scatter table's empty-chain sentinel.
extern char BSTScatterTableKernel_deadbeef_SimpleValue;


// src: PC_PDB_2019 (class name)
template <class THashKey>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019 (class name)
template <class TEntryKey, class TEntryValue, class TEntryStorage>
struct BSTScatterTableEntry {
    TEntryKey key;
    TEntryValue value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class TAllocatorEntry>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()) {}

    ScrapHeap* pThreadScrapHeap;
};

// src: PC_PDB_2019 (class name)
template <class TTraitsKey, class TTraitsValue, class TTraitsStorage, class TTraitsHash, class TTraitsAllocator, unsigned int uSlots>
struct BSTScatterTableTraits {
    typedef TTraitsKey key_type;
    typedef TTraitsValue mapped_type;
    typedef TTraitsAllocator allocator_type;
    typedef BSTScatterTableEntry<TTraitsKey, TTraitsValue, TTraitsStorage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class TKernelTraits>
class BSTScatterTableKernel {
public:
    typedef typename TKernelTraits::key_type key_type;
    typedef typename TKernelTraits::mapped_type mapped_type;
    typedef typename TKernelTraits::entry_type entry_type;

    static void NoOpFunctor(const key_type& aKey, mapped_type& aValue);

    uint32_t unknown000;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pTerminator;

protected:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((entry_type*)&BSTScatterTableKernel_deadbeef_SimpleValue) {}
    BSTScatterTableKernel(int) {}
};

// src: PC_PDB_2019 (class name)
template <class TBaseTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TBaseTraits> {
public:
    typedef typename TBaseTraits::entry_type entry_type;

    // the helper's name is ours: an empty slot below the end
    static bool IsUnoccupied(const entry_type* apEntry, const entry_type* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // The condition in an inline call keeps the game's top-tested loop.
    static entry_type* GetOccupied(entry_type* apEntry, const entry_type* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct iterator {
        iterator(entry_type* apEntry, entry_type* apEnd) : pCur(apEntry), pEnd(apEnd) {}
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }

        entry_type* pCur;
        entry_type* pEnd;
    };

    iterator begin() const
    {
        entry_type* pEntry = 0;
        entry_type* pEnd = 0;
        if (pTable) {
            pEntry = pTable;
            pEnd = pTable + this->uiSize;
            pEntry = GetOccupied(pEntry, pEnd);
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const
    {
        entry_type* pEnd = pTable ? pTable + this->uiSize : 0;
        return iterator(pEnd, pEnd);
    }

    void Swap(BSTScatterTableBase& aRhs)
    {
        SwapValue(aRhs.uiSize, this->uiSize);
        SwapValue(aRhs.uiFree, this->uiFree);
        SwapValue(aRhs.uiLastFree, this->uiLastFree);
        SwapValue(aRhs.pTerminator, this->pTerminator);
        SwapValue(aRhs.pTable, pTable);
    }

    __forceinline void Clear() // the game inlines the clear at its use; without the marker it stays a call and the body is 105 bytes shorter
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            for (uint32_t uiCount = this->uiSize; uiCount;) {
                --uiCount;
                if (pEntry->pNext) {
                    BSTScatterTableKernel<TBaseTraits>::NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->value.~mapped_type();
                    pEntry->key.~BSFixedString();
                }
                ++pEntry;
            }
            kAllocator.pThreadScrapHeap->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

    typename TBaseTraits::allocator_type kAllocator;
    entry_type* pTable;

protected:
    BSTScatterTableBase() : pTable(0) {}
    BSTScatterTableBase(unsigned int auiCount);
    ~BSTScatterTableBase();
};

// src: PDB 1.10.155 (the traits word in front of the table)
// The word in front of the table.
struct BSTScatterTableHeader {
    void* unknown000;
};

// src: PC_PDB_2019 (class name)
template <class TMapKey, class TMapValue>
class BSTScrapHashMap : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                  BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
        base_type;

    BSTScrapHashMap() {}
    explicit BSTScrapHashMap(unsigned int auiCount) : base_type(auiCount) {}
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (class name)
template <class TPointerTarget, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr) {
            _InterlockedIncrement((long*)&aRhs.pPtr->uiRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        TPointerTarget* pObject = pPtr;
        if (pObject && _InterlockedDecrement((long*)&pObject->uiRefCount) == 0) {
            delete pObject;
        }
    }
    operator TPointerTarget*() const { return pPtr; }

    TPointerTarget* pPtr;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (class name)
class Variable {
public:
    ~Variable() { Cleanup(); }

private:
    void Cleanup();

    uint64_t unknown000;
    uint64_t uiValue;
};

// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    // src: PC_PDB_2019 (class name)
    class SimpleValue {
    public:
        uint64_t unknown000;
        __int64 data[2];
    };
};

// src: PC_PDB_2019 (class name)
class MergedBoundScript {
public:
    const BSFixedString& GetType() const;
    void GetProperties(BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue>& arProperties) const;
    unsigned int GetPropertyCount() const;

    BSTSmartPointer<BoundScript> pkChildScript;
    BSTSmartPointer<BoundScript> pkParentScript;
};

class ILoader;
class ITypeLinkedCallback;

// src: PC_PDB_2019 (class name, the virtual slots in slot order up to the one used here)
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader(ILoader*) = 0;
    virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void SetOverstressed(bool) = 0;
    virtual bool IsCompletelyFrozen() const = 0;
    virtual bool RegisterObjectType(unsigned int, const char*) = 0;
    virtual bool GetScriptObjectType(const BSFixedString& aName, BSTSmartPointer<ObjectTypeInfo>& arpType) = 0;
};

class IVMObjectBindInterface;

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
};
}

namespace GameScript {
// src: PC_PDB_2019 (class name)
// Converts one saved property value into a script variable (the functor's call operator is GameScript_ConvertPropertyFunctor_operator_call).
namespace {
struct ConvertPropertyFunctor {
    ConvertPropertyFunctor(unsigned __int64 ahCObjHandle, const BSTSmartPointer<BSScript::ObjectTypeInfo>& apObjType, BSScript::IVirtualMachine& arVM,
                           BSScript::IVMObjectBindInterface* apBindInterface, BSTScrapHashMap<BSFixedString, BSScript::Variable>& arTargetMap, bool abConstOnly)
        : hCObjHandle(ahCObjHandle), pObjType(apObjType), rVM(arVM), pBindInterface(apBindInterface), rTargetMap(arTargetMap), uiNonConvertedProperties(0), bConstOnly(abConstOnly)
    {
    }

    BSContainer::ForEachResult GameScript_ConvertPropertyFunctor_operator_call(const BSFixedString& aName, const BSScript::BoundScript::SimpleValue& aValue);

    unsigned __int64 hCObjHandle;
    BSTSmartPointer<BSScript::ObjectTypeInfo> pObjType;
    BSScript::IVirtualMachine& rVM;
    BSScript::IVMObjectBindInterface* pBindInterface;
    BSTScrapHashMap<BSFixedString, BSScript::Variable>& rTargetMap;
    unsigned int uiNonConvertedProperties;
    const bool bConstOnly;
};
}

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
protected:
    virtual void ConvertProperties(unsigned __int64 auiCObjTarget, const BSScript::MergedBoundScript& akMergedScript, bool abConstOnly,
                                   BSTScrapHashMap<BSFixedString, BSScript::Variable>& arkProperties, unsigned int& aruiNonConvertedProperties) const;
};

// src: PC_PDB_2019 0x14131d7d0
void ObjectBindPolicy::ConvertProperties(unsigned __int64 auiCObjTarget, const BSScript::MergedBoundScript& akMergedScript, bool abConstOnly,
                                         BSTScrapHashMap<BSFixedString, BSScript::Variable>& arkProperties, unsigned int& aruiNonConvertedProperties) const
{
    AutoMemContext kContext(MC_VM_OBJECT, true, "", 0);
    BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType;
    if ((akMergedScript.pkChildScript || akMergedScript.pkParentScript) && pVM->GetScriptObjectType(akMergedScript.GetType(), pobjType) && pobjType) {
        BSTScrapHashMap<BSFixedString, BSScript::Variable> tempProperties(akMergedScript.GetPropertyCount());
        BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> kmergedProperties;
        akMergedScript.GetProperties(kmergedProperties);
        ConvertPropertyFunctor kfunctor(auiCObjTarget, pobjType, *pVM, pBindInterface, tempProperties, abConstOnly);
        BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue>::iterator kIter = kmergedProperties.begin();
        BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue>::iterator kEnd = kmergedProperties.end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; kIter != kEnd && eResult == BSContainer::Continue; ++kIter) {
            eResult = kfunctor.GameScript_ConvertPropertyFunctor_operator_call(kIter.pCur->key, kIter.pCur->value);
        }
        arkProperties.Swap(tempProperties);
        aruiNonConvertedProperties = kfunctor.uiNonConvertedProperties;
    } else {
        arkProperties.Clear();
        aruiNonConvertedProperties = 0;
    }
}
}
