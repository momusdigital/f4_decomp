#include "f4_common.h"
#include "MemoryManager.h"
#include "BSExtraData.h"
#include <intrin.h>
#include <new>
#include "shared/BSIntToType.h"
#include "types/BSFixedStringCS.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the lambda's call operator and its name)
// src: PDB 1.10.155 (class, member, method, enumerator and template argument names, bases and layouts of the
// stand-in types; template parameter and typedef names are ours; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the CRC generation function and its parameters)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


// src: PDB 1.10.155 (function templates CRC: the four-byte and eight-byte forms and the one that picks it by size)
namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        return GenerateCRC(uiCRC, *&aData, aInitialValue), uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        return GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue), uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference
// and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    BSTSmartPointer(T* apPtr);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* getPtr() const;
    T* operator->() const { return pPtr; }
    T& operator*() const;

    T* pPtr;
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage;

namespace BSStringPool { class Entry; }


// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x8); a
// private stand-in, because the shared header declares no members
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& aRhs);
    BSFixedString(const BSFixedStringCS& aRhs);
    BSFixedString(const BSFixedString& aRhs);
    BSFixedString(const char* apString);
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class ExtraAnimSounds::SoundData: base BSIntrusiveRefCounted, its members; the size, 0x18)

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key and the value)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage and the link)
template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    BSTScatterTableDefaultKVStorage<TLookup, TStored> KV;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the members, FindEntry and its parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* FindEntry(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->KV.Key.pData == arKey.pData)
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

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the base over the kernel, GetAt and its parameters, the
// member pTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        unsigned int uiHash = this->Hash(arKey);
        const EntryType* pEntry = this->FindEntry(pTable, uiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound) arOut = pEntry->KV.Value;
        return bFound;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base over the table base)
template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage<TLookup, TStored>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and its parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arOut) const
    {
        return TTraits::TableType::GetAt(arKey, arOut);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: the base)
template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class ExtraAnimSounds: base; the size, 0x48)
class ExtraAnimSounds : public BSExtraData
{
public:
    class SoundData : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString NodeName;
        unsigned int DescriptorID;
    };

    BSTHashMap<BSFixedString, BSTSmartPointer<SoundData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> SoundsMap;  // 18
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is ExtraAnimSounds::CompareImpl.
// src: PDB 1.10.155 (class ExtraAnimSounds::CompareImpl::__l6::<lambda_59bfd90966fc8829193a9dc59d492910>: its captures
// in their order)
class lambda_59bfd90966fc8829193a9dc59d492910
{
public:
    bool& bdifferent;
    const ExtraAnimSounds*& pcomp;

    lambda_59bfd90966fc8829193a9dc59d492910(bool& abDifferent, const ExtraAnimSounds*& apComp) : bdifferent(abDifferent), pcomp(apComp) {}

    BSContainer::ForEachResult operator()(const BSFixedString& aKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& aspMyData) const;
};

// src: PDB 1.10.155 (the call operator of this closure)
BSContainer::ForEachResult lambda_59bfd90966fc8829193a9dc59d492910::operator()(const BSFixedString& aKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& aspMyData) const
{
    BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount> spOtherData;
    bdifferent = !(pcomp->SoundsMap.GetAt(aKey, spOtherData) && aspMyData->NodeName.pData == spOtherData->NodeName.pData &&
                   aspMyData->DescriptorID == spOtherData->DescriptorID);

    return bdifferent ? BSContainer::Stop : BSContainer::Continue;
}
