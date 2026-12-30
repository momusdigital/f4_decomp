// Functions of bsscript/BSScriptUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"

// @f4 0x14270e710  bsscript/BSScriptUtilities.cpp:406
namespace ns_BSScript_Internal_WritableStringTable_AddToStringTable {
// BSScript::Internal::WritableStringTable::AddToStringTable (0x14270e710): gives a string an index in the table the
// first time it is written.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

// A string placed in the arena; built through the engine's BSFixedString copy constructor.
class ArenaString : public BSFixedString
{
public:
    explicit ArenaString(const BSFixedString& arString) { BSFixedString_ctor_2(arString); }

    void BSFixedString_ctor_2(const BSFixedString& arString);    // BSFixedString::BSFixedString(const BSFixedString&)
};


namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable;
    }
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
private:
    friend class BSScript::Internal::WritableStringTable;

    void* Reserve();

public:
    char cPad00[0x38];
    unsigned int uiSize;    // 38
};

namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString);

        private:
            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& GetStringTable();
            BSTScrapHashMap<BSFixedString, unsigned int>& GetReferenceMap();

            void* spStringTable;            // 00
            void* spStrReferenceMap;        // 08
            const void* pStringIndex;       // 10
        };
    }
}

// src: PC_PDB_2019 0x14270e710
void BSScript::Internal::WritableStringTable::AddToStringTable(const BSFixedString& aString)
{
    const BSFixedString* const& rpString = &aString;
    BSTScrapHashMap<BSFixedString, unsigned int>& kMap = GetReferenceMap();
    if (!kMap.QContainsKey(*rpString))
    {
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& kTable = GetStringTable();
        unsigned int stringIndex = kTable.uiSize;
        new (kTable.Reserve()) ArenaString(*rpString);
        kMap.SetAt(*rpString, stringIndex);
    }
}
}   // namespace ns_BSScript_Internal_WritableStringTable_AddToStringTable

// @f4 0x142715290
namespace ns_BSTScatterTableDefaultKVStorage_dtor_ReadableTypeTable {
// src: PC_PDB_2019 0x142715290
// ~BSTScatterTableDefaultKVStorage<BSFixedString, BSTSmartPointer<SaveTypeInfo>>: releases the value's type info
// (freeing it from the scrap heap when the last reference goes) and then the key string.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};



void BSTArrayBase_dtor(BSTArrayBase* apArray);  // BSTArrayBase::~BSTArrayBase

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static __forceinline void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            apObject->~T();
            T::operator delete(apObject);
        }
    }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
namespace Internal
{
namespace ReadableTypeTable
{
class SaveTypeInfo
{
public:
    static void operator delete(void* apMem)
    {
        ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMem) - 1;
        (*ppHeap)->Deallocate(ppHeap);
    }

    volatile long iRefCount;
    BSFixedString kName;
    BSScrapArray<uint32_t> kMembers;
};
}
}
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    K Key;
    V Value;
};

typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> SaveTypeInfoPtr;

template <>
BSTScatterTableDefaultKVStorage<BSFixedString, SaveTypeInfoPtr>::~BSTScatterTableDefaultKVStorage()
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_ReadableTypeTable

// @f4 0x142715460  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_ReadableTypeTable {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};



template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer();

    T* pObject;
};

template <class T, class Policy>
BSTSmartPointer<T, Policy>::~BSTSmartPointer()
{
    T* pTemp = pObject;
    if (pTemp)
    {
        if (pTemp->DecRef() == 0)
            delete pTemp;
    }
}

namespace BSScript {
namespace Internal {

class ReadableTypeTable
{
public:
    class SaveTypeInfo
    {
    public:
        unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

        void operator delete(void* apMem)
        {
            ScrapHeap** ppHeap = static_cast<ScrapHeap**>(apMem) - 1;
            (*ppHeap)->Deallocate(ppHeap);
        }

        volatile long uiRefCount;
        BSFixedString ParentType;
        BSScrapArray<void*> Variables;
    };
};

}
}

// src: PC_PDB_2019 0x142715460
template class BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount>;
}   // namespace ns_BSTSmartPointer_dtor_ReadableTypeTable

// @f4 0x142715670
namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_dtor {
// src: PC_PDB_2019 0x142715670
// BSScript::Internal::ReadableTypeTable::SaveTypeInfo::~SaveTypeInfo() (BSScript/BSScriptUtilities.cpp): frees the
// variable index list, then the parent type name.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable)
class ReadableTypeTable
{
public:
    // src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable::SaveTypeInfo)
    class SaveTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        ~SaveTypeInfo();

        BSFixedString asParentType;                   // 08
        BSScrapArray<unsigned int> VariableIndicies;  // 10
    };
};

ReadableTypeTable::SaveTypeInfo::~SaveTypeInfo()
{
}

}   // namespace Internal
}   // namespace BSScript
}   // namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_dtor

// @f4 0x1427159f0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_ReadableTypeTable {
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T> class BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase arrayBase;
public:
    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        BSTArrayBase_dtor(&arrayBase);
    }
};

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

struct BSIntrusiveRefCounted {
    long refCount;
};

namespace BSScript {
namespace Internal {
class ReadableTypeTable {
public:
    class SaveTypeInfo : public BSIntrusiveRefCounted {
        BSFixedString asParentType;
        BSScrapArray<unsigned> VariableIndicies;
    public:
        static void operator delete(void* object) {
            ScrapHeap** header = static_cast<ScrapHeap**>(object) - 1;
            (*header)->Deallocate(header);
        }
    };
};
}
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};
typedef BSTSmartPointer<BSScript::Internal::ReadableTypeTable::SaveTypeInfo, BSTSmartPointerIntrusiveRefCount> TypeInfoPointer;

template<>
// src: PC_PDB_2019 0x1427159f0
const TypeInfoPointer& TypeInfoPointer::operator=(const TypeInfoPointer& aRhs) {
    BSScript::Internal::ReadableTypeTable::SaveTypeInfo* next = aRhs.pPtr;
    BSScript::Internal::ReadableTypeTable::SaveTypeInfo* old = pPtr;
    if (next != old) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        pPtr = next;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ReadableTypeTable

// @f4 0x142716430
namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_scalar_deleting_dtor {
struct BSFixedString
{
    void* data;
    ~BSFixedString();
};

struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* data;
};

struct ScrapHeader
{
    void* heap;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSScrapArray
{
    BSScrapArrayAllocator allocator;
    uint64_t unk10;
    BSTArrayBase base;

    ~BSScrapArray()
    {
        if (allocator.data != 0)
        {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct SaveTypeInfo
{
    uint64_t unk00;
    BSFixedString parentType;
    BSScrapArray variables;

    void operator delete(void* p)
    {
        if (p)
        {
            ScrapHeader* header = reinterpret_cast<ScrapHeader*>(p) - 1;
            ScrapHeap_Deallocate(header->heap, header);
        }
    }
};

// src: PC_PDB_2019 0x142716430
void* BSScript_Internal_ReadableTypeTable_SaveTypeInfo_scalar_deleting_dtor(SaveTypeInfo* object, uint32_t flags)
{
    object->~SaveTypeInfo();
    if (flags & 1)
        SaveTypeInfo::operator delete(object);
    return object;
}
}   // namespace ns_BSScript_Internal_ReadableTypeTable_SaveTypeInfo_scalar_deleting_dtor

// @f4 0x1427174d0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_ReadableTypeTable {
// src: PC_PDB_2019 0x1427174d0
// static void BSTSmartPointerIntrusiveRefCount<BSScript::Internal::ReadableTypeTable::SaveTypeInfo>::Release(SaveTypeInfo*)
// (BSScript/BSScriptUtilities.cpp): drops a reference; the last one destroys the type info and returns it to the scrap
// heap it came from.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
};

namespace BSScript {
namespace Internal {

// src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable)
class ReadableTypeTable
{
public:
    // src: PC_PDB_2019 (BSScript::Internal::ReadableTypeTable::SaveTypeInfo)
    class SaveTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        // Allocated from a scrap heap; the heap is recorded just before the object.
        static void operator delete(void* apMemory)
        {
            ScrapHeap** pBlock = (ScrapHeap**)apMemory - 1;
            (*pBlock)->Deallocate(pBlock);
        }

        BSFixedString asParentType;                   // 08
        BSScrapArray<unsigned int> VariableIndicies;  // 10
    };
};

}   // namespace Internal
}   // namespace BSScript

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template struct BSTSmartPointerIntrusiveRefCount<BSScript::Internal::ReadableTypeTable::SaveTypeInfo>;
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_ReadableTypeTable
