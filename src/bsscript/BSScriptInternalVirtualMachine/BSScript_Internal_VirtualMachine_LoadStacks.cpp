#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSIntToType.h"
#include "BSTEventSink.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// enumeration MEM_CONTEXT: the enumerator used here
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

// Current thread-local memory context.
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// class AutoMemContext, member, the constructor, Enter and Leave
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        Enter(aeMemContext, abOverridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT aeMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = aeMemContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// member, the constructors, the destructor and the assignments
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

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef T PointerTargetType;
    typedef RefCountPolicy<T> PolicyType;

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!() const { return pPtr == 0; }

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

    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInitialValue);

    // function templates CRC: the four-byte dispatch, and the dispatch itself
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, static_cast<unsigned int>(aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// Q14: the scatter table's default hash policy (BSTScatterTableDefaultHashPolicy in the game; the shared VM header
// declares that name as a plain struct, so the template carries this name here)
template <class TKey>
struct BSTDefaultHashPolicy
{
    unsigned int Hash(const TKey& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class T>
struct BSTScatterTableHeapAllocator
{
    static void Deallocate(void* apMemory) { operator delete(apMemory); }
};

// class template BSTScatterTableEntry
template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    const TKey& QKey() const { return key; }
    TValue& QValue() { return value; }

    TKey key;
    TValue value;
    BSTScatterTableEntry* pNext;
};

// class template BSTScatterTableTraits, the size, 0x1
template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int I>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TStorage StorageType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
};

// class template BSTScatterTableKernel, bases, members and NoOpFunctor; the size, 0x18
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// BSTScatterTableBase: bases, table pointer, iterator, and KillTable (size 0x28).
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef TTraits TraitsType;

    template <class TTraits2>
    friend class BSTHashMapBase;

    void Clear() { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, false); }

    class iterator
    {
    public:
        iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        iterator& operator=(const iterator& other) {pEntry = other.pEntry; pEnd = other.pEnd; return *this;}
        void SkipEmpty()
        {
            while (pEntry < pEnd && !pEntry->pNext)
                ++pEntry;
        }

        static void Advance(EntryType*& rpEntry, EntryType* apEnd)
        {
            do
            {
                ++rpEntry;
            } while (rpEntry < apEnd && !rpEntry->pNext);
        }
        iterator& operator++() { Advance(pEntry, pEnd); return *this; }

        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        EntryType& operator*() const { return *pEntry; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // Q14: lookup by key over the scatter-table probe sequence
    bool GetAt(const KeyType& aKey, ValueType& arValue) const
    {
        EntryType* pFound = FindEntry(aKey);
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    // Q14: removal at an iterator over the scatter-table chain
    iterator erase(iterator arIter)
    {
        EntryType* pEntry = arIter.pEntry;
        EntryType* pResult = pEntry;
        if (pEntry)
        {
            EntryType* pNext = pEntry->pNext;
            if (pNext)
            {
                EntryType* pFree;
                if (pNext == this->pTerminator)
                {
                    UnlinkFromChain(pEntry);
                    pFree = pEntry;
                    pResult = pEntry + 1;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    pFree = pNext;
                    if (pNext < pEntry)
                        pResult = pEntry + 1;
                }
                FreeEntry(pFree);
            }
            // Q14: loop-control flag preserves the unrotated skip-empty loop form
            bool bGo = true;
            while (bGo && pResult < arIter.pEnd)
            {
                if (!pResult->pNext)
                    ++pResult;
                else
                    bGo = false;
            }
        }
        return iterator(pResult, arIter.pEnd);
    }

    void UnlinkFromChain(EntryType* apEntry)
    {
        EntryType* pPrevious = pTable + (this->Hash(apEntry->key) & (this->uiSize - 1));
        if (pPrevious != apEntry)
        {
            while (pPrevious->pNext != apEntry)
                pPrevious = pPrevious->pNext;
            pPrevious->pNext = this->pTerminator;
        }
    }

    void FreeEntry(EntryType* apEntry)
    {
        typename ValueType::PointerTargetType* pPtr = apEntry->value.pPtr;
        apEntry->pNext = 0;
        ValueType::PolicyType::Release(pPtr);
        ++this->uiFree;
    }
    EntryType* FindEntry(const KeyType& aKey) const
    {
        unsigned int uiHash = this->Hash(aKey);
        EntryType* pFound = 0;
        if (pTable)
        {
            EntryType* pEntry = pTable + (uiHash & (this->uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    iterator begin()
    {
        EntryType* pEntry = 0;
        EntryType* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiSize;
            // Q14: loop-control flag preserves the unrotated skip-empty loop form
            bool bGo = true;
            while (bGo && pEntry < pEnd)
            {
                if (!pEntry->pNext)
                    ++pEntry;
                else
                    bGo = false;
            }
        }
        return iterator(pEntry, pEnd);
    }

    iterator end()
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return iterator(pEnd, pEnd);
    }

private:
    template <class TFunctor>
    void KillTable(TFunctor& arFunctor, bool abDestroyTable)
    {
        if (pTable)
        {
            EntryType* pEntry = pTable;
            unsigned int uiCount = this->uiSize;
            while (uiCount != 0)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    arFunctor(pEntry->QKey(), pEntry->QValue());
                    typename ValueType::PointerTargetType* pPtr = pEntry->QValue().pPtr;
                    pEntry->pNext = 0;
                    ValueType::PolicyType::Release(pPtr);
                }
                ++pEntry;
            }
            if (abDestroyTable)
            {
                TTraits::AllocatorType::Deallocate(pTable);
                pTable = 0;
                this->uiSize = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiLastFree = this->uiFree = this->uiSize;
    }

    EntryType* pTable;
};

// class template BSTScatterTable, the base
template <class TKey, class TValue, class TStorage, template <class> class THashPolicy, template <class> class TAllocator, int I>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TKey, TValue, TStorage, THashPolicy<TKey>, TAllocator<BSTScatterTableEntry<TKey, TValue, TStorage> >, I> >
{
};

// class template BSTDefaultScatterTable, the base
template <class TKey, class TValue>
class BSTDefaultScatterTable
    : public BSTScatterTable<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// class template BSTHashMapTraits, the size, 0x1
template <class TKey, class TValue, class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable TableType;
};

// class template BSTHashMapBase, bases, Clear and the iterators; the size, 0x30
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;

    void Clear() { TableType::Clear(); }

    typedef typename BSTScatterTableBase<typename TableType::TraitsType>::iterator iterator;
    iterator begin() { return TableType::begin(); }
    iterator end() { return TableType::end(); }

    // Q14: forwarders to the table's lookup and removal
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& arValue) const { return TableType::GetAt(aKey, arValue); }
    iterator erase(iterator arIter) { return TableType::erase(arIter); }
};

// class template BSTHashMap, the base
template <class TKey, class TValue, class TTable = BSTDefaultScatterTable<TKey, TValue> >
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, TTable> >
{
};

template <class T> class BSTSmallSharedArray;
namespace BSScript { namespace Internal { class AttachedScript; class EventRelay; } }


namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
        kSeekBegin = 0
    };

    struct StreamBuffer;
}

// src: PC_PDB_2019 (class BSStorage: the base, the stream buffer members; the size, 0x20); the table's first six slots
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiBytes, unsigned char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiBytes, const unsigned char* apBuffer);

    // Q14: typed read helper over BSStorage::Read
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        // Q14: 8-byte aligned temporary buffer matching BSStorage::ReadValue stack layout across callers
        __declspec(align(8)) T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }

    uint32_t unk0c;
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);




// Q14: object arena layout and inline paths; destructor is at 0x1416f8520
template <class T, class TAllocator, unsigned int N>
class BSTObjectArena : public TAllocator
{
public:
    struct Page
    {
        T kValues[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(const iterator& src) : pValue(src.pValue), pPage(src.pPage) {}
        iterator(T* apValue, Page* apPage) : pValue(apValue), pPage(apPage) {}

        iterator& operator++()
        {
            ++pValue;
            if (pValue >= reinterpret_cast<T*>(&pPage->pNext))
            {
                pPage = pPage->pNext;
                if (pPage)
                    pValue = pPage->kValues;
            }
            return *this;
        }

        bool operator!=(const iterator& arOther) const { return pValue != arOther.pValue; }
        T& operator*() const { return *pValue; }

    private:
        T* pValue;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    iterator begin() { return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead); }

    iterator end()
    {
        T* pEnd = pCurrAddPos;
        if (pCurr && pEnd >= reinterpret_cast<T*>(&pCurr->pNext) && pCurr->pNext)
            pEnd = pCurr->pNext->kValues;
        return iterator(pEnd, 0);
    }

    unsigned int Find(T aValue)
    {
        unsigned int iIndex = 0;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (*kIter == aValue)
                return iIndex;
            ++iIndex;
        }
        return 0xFFFFFFFFu;
    }

    void Add(const T& aValue)
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<T*>(&pCurr->pNext))
        {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
            {
                pCurr = 0;
            }
            pCurrAddPos = pCurr->kValues;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        T* pSlot = pCurrAddPos;
        ++uiSize;
        ++pCurrAddPos;
        if (pSlot)
            new (pSlot) T(aValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int uiSize;
};
namespace BSScript
{
    class ErrorLogger;
    class IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    class IClientVM;
    class IStackCallbackSaveInterface;
    class IProfilePolicy;
    class ISavePatcherInterface;
    class ObjectTypeInfo;
    class StructTypeInfo;
    struct StatsEvent;
    class IVMSaveLoadInterface;
    namespace Internal { class VirtualMachine; class CodeTasklet; }

    // the object class, its reference count members, destructor and ClearRefVariables
    class Object
    {
    public:
        void IncRef();
        unsigned int DecRef();
        ~Object();

    private:
        friend class Internal::VirtualMachine;
        void ClearRefVariables();
        void UnlockForRunning(class Stack* apStack);
    };

    // class Variable, AsObjectReference and Cleanup; the size, 0x10
    class Variable
    {
    public:
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

    private:
        friend class Internal::VirtualMachine;
        void Cleanup();

    public:

        uint64_t varType;
        uint64_t value;
    };

    // class StackFrame: the previous frame and the self variable
    class StackFrame
    {
    public:
        uint64_t unk00;
        StackFrame* pPrevious;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        Variable kSelf;
    };

    // class Stack, the base, the destructor, PopFrame, the top frame and the next stack; the size, 0xa8
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        ~Stack();
        bool LoadStack(const BSStorage& akStorage, IVMSaveLoadInterface& arSaveLoad, IVirtualMachine& arVM, const IStackCallbackSaveInterface& arCallbacks, bool& arbDataValid);
        bool PopFrame();
        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

        uint32_t unk04;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        unsigned int uiFrames;
        uint32_t unk5c;
        StackFrame* pTop;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        unsigned int uiStackID;
        uint32_t unk84;
        BSTSmartPointer<Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> spOwningTasklet;
        uint64_t unk90;
        uint64_t unk98;
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
    };

    // class Struct, the base, ClearRefVariables and the destructor
    class Struct : public BSIntrusiveRefCounted
    {
    public:
        ~Struct();

    private:
        friend class Internal::VirtualMachine;
        void ClearRefVariables();

    public:
        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    };

    // class Array, the base, ClearRefVariables and the destructor
    class Array : public BSIntrusiveRefCounted
    {
    public:
        ~Array();

    private:
        friend class Internal::VirtualMachine;
        void ClearRefVariables();

    public:
        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    };

    namespace Internal
    {
        class CodeTasklet;
        class EventRelay;

        // the function-call query interface and its reference count
        class IFuncCallQuery
        {
        public:
            virtual ~IFuncCallQuery();

            unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
            unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

            unsigned int uiRefCount;
        };

        // struct FunctionMessage, members and the constructor; the size, 0x18
        struct FunctionMessage
        {
            FunctionMessage() : eType(0) {}

            uint32_t eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> spFuncQuery;
        };

        // struct SuspendedStack, members; the size, 0x10
        struct SuspendedStack
        {
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> spFuncCallQuery;
        };

        // AttachedScript: object smart pointer with a flag in its low bit.
        class AttachedScript : public BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>
        {
        public:
            typedef BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> BaseType;

            AttachedScript(const AttachedScript& arOther) : BaseType(arOther.QObject())
            {
                QRaw() = arOther.QRaw();
            }

            AttachedScript& operator=(const AttachedScript& arOther)
            {
                uint64_t uiOther = arOther.QRaw();
                ClearFlag();
                BaseType::operator=(reinterpret_cast<Object*>(uiOther & ~static_cast<uint64_t>(1)));
                QRaw() = uiOther;
                return *this;
            }

            ~AttachedScript() { ClearFlag(); }

            void ClearFlag() { QRaw() &= ~static_cast<uint64_t>(1); }
            uint64_t& QRaw() { return reinterpret_cast<uint64_t&>(pPtr); }
            const uint64_t& QRaw() const { return reinterpret_cast<const uint64_t&>(pPtr); }
            Object* QObject() const { return reinterpret_cast<Object*>(QRaw() & ~static_cast<uint64_t>(1)); }
        };
    }
}

// BSTSmallSharedArray: count plus inline element or shared buffer (size 0x10).
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray(const BSTSmallSharedArray& arOther) : uiSize(0)
    {
        if (arOther.uiSize == 1)
            new (&QLocal()) T(arOther.QLocal());
        else
            pBuffer = arOther.pBuffer;
        uiSize = arOther.uiSize;
    }

    void Clear();

    uint32_t QSize() const { return uiSize; }
    T& operator[](uint32_t auiIndex) { return (uiSize > 1 ? pBuffer : &QLocal())[auiIndex]; }


    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                QLocal() = arOther.QLocal();
            else
                new (&QLocal()) T(arOther.QLocal());
        }
        else
        {
            if (uiSize == 1)
                QLocal().~T();
            pBuffer = arOther.pBuffer;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            QLocal().~T();
    }

    T& QLocal() { return *&uiLocalStorage; }
    const T& QLocal() const { return *&uiLocalStorage; }

    uint32_t uiSize;
    union
    {
        T* pBuffer;
        uint64_t uiLocalStorage;
    };
};

namespace BSScript
{
    namespace Internal
    {
        // the message queue interface and its common lock: Pop is the fourth slot
        template <class T>
        class BSTMessageQueue
        {
        public:
            virtual ~BSTMessageQueue();
            virtual bool Push(const T& arMessage);
            virtual bool TryPush(const T& arMessage);
            virtual bool Pop(T& arMessage);
            virtual bool TryPop(T& arMessage);
        };

        template <class T>
        class BSTCommonMessageQueue : public BSTMessageQueue<T>
        {
        public:
            BSSpinLock kLock;
        };

        template <class T>
        struct BSTFreeListElem
        {
            T kElement;
            BSTFreeListElem* pNext;
        };

        template <class T>
        class BSTFreeList
        {
        public:
            virtual ~BSTFreeList();

            BSSpinLock kLock;
            BSTFreeListElem<T>* pFree;
        };

        template <class T, unsigned int N>
        class BSTStaticFreeList : public BSTFreeList<T>
        {
        public:
            BSTFreeListElem<T> kElements[N];
        };

        template <class T>
        class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
        {
        public:
            BSTFreeList<T>* pFreeList;
            BSTFreeListElem<T>* pHead;
            BSTFreeListElem<T>** ppTail;
        };

        template <class T, unsigned int N>
        class BSTCommonStaticMessageQueue : public BSTCommonMessageQueue<T>
        {
        public:
            T kQueueBuffer[462];
            uint32_t uiNumEntries;
            uint32_t uiPushIndex;
            uint32_t uiPopIndex;
            uint32_t uiPad;
        };

        // class LinkerProcessor; the size, 0xa0
        class LinkerProcessor
        {
        public:
            uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
            uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
        };
    }


    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
    };

    // the save/load interface: DropAllRunningData is its eighth slot
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(void* apStorage, void* apHandleReaderWriter, bool abQuickSave) = 0;
        virtual bool LoadGame(void* apStorage, void* apHandleReaderWriter, bool& arbDataValid) = 0;
        virtual void MarkSaveInvalid(void* apStorage) = 0;
        virtual unsigned short GetSaveGameVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        // class, bases, members; the size, 0xc080
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface,
                               public IVMDebugInterface, private BSTEventSource<StatsEvent>
        {
        public:
            // struct PendingLatentReturn: the stack id and the return value
            struct PendingLatentReturn
            {
                ~PendingLatentReturn() { kReturnValue.Cleanup(); }

                uint32_t uiStackID;
                Variable kReturnValue;
            };

            struct QueuedUnbindRefs
            {
                uint64_t uiHandle;
                uint64_t unk08;
            };

            virtual ~VirtualMachine();
            virtual bool SaveGame(void* apStorage, void* apHandleReaderWriter, bool abQuickSave);
            virtual bool LoadGame(void* apStorage, void* apHandleReaderWriter, bool& arbDataValid);
            virtual void MarkSaveInvalid(void* apStorage);
            virtual unsigned short GetSaveGameVersion() const;
            virtual void CleanupSave();
            virtual void CleanupLoad();
            virtual void DropAllRunningData();

        private:
            bool LoadStacks(const BSStorage& akStorage, unsigned int auiStackCount, bool& arbDataValid);

        public:

            ErrorLogger& rkErrorLogger;                                   // 80
            IMemoryPagePolicy& rkMemoryPagePolicy;                        // 88
            IObjectHandlePolicy& rkHandlePolicy;                          // 90
            ObjectBindPolicy& rkObjectBindPolicy;                         // 98
            IClientVM& rkClientVM;                                        // a0
            IStackCallbackSaveInterface& rkStackCallbackSaveInterface;    // a8
            IProfilePolicy* pProfilePolicy;                               // b0
            ISavePatcherInterface& rkSavePatcherInterface;                // b8
            BSSpinLock kTypeInfoLock;                                     // c0
            LinkerProcessor kLinker;                                      // c8
            BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > kObjectTypeMap;   // 168
            BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > kStructTypeMap;   // 198
            BSTHashMap<unsigned int, BSFixedString*> kTypeIDToObjectType;   // 1c8
            BSTHashMap<BSFixedString*, unsigned int> kObjectTypeToTypeID;   // 1f8
            BSTArray<BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kTypesToUnload;   // 228
            BSSpinLock kFuncQueueLock;                                    // 240
            BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;        // 248
            BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;       // 8260
            BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;   // 8288
            BSTArray<CodeTasklet*, BSTArrayHeapAllocator> VMTaskA;        // 82a0
            unsigned int uiWaitingFunctionMessages;                       // 82b8
            bool bOverstressed;                                           // 82bc
            bool bInitialized;                                            // 82bd
            uint64_t unk82c0, unk82c8, unk82d0, unk82d8, unk82e0, unk82e8, unk82f0, unk82f8;
            BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue1;   // 8300
            BSTCommonStaticMessageQueue<SuspendedStack, 128> kSuspendQueue2;   // a000
            BSTArray<SuspendedStack, BSTArrayHeapAllocator> kOverflowSuspendArray1;   // bd00
            BSTArray<SuspendedStack, BSTArrayHeapAllocator> kOverflowSuspendArray2;   // bd18
            BSSpinLock kSuspendQueueLock;                                 // bd30
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;   // bd38
            BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToResumeOverflow;   // bd40
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;   // bd48
            BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToSuspendOverflow;   // bd50
            BSSpinLock kRunningStacksLock;                                // bd58
            BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > kAllRunningStacks;   // bd60
            BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > kWaitingLatentReturns;   // bd90
            unsigned int uiNextStackID;                                   // bdc0
            BSSpinLock kFrozenStacksLock;                                 // bdc4
            BSTArray<std::unique_ptr<PendingLatentReturn>, BSTArrayHeapAllocator> PendingLatentReturns;   // bdd0
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kFrozenStacksListHead;   // bde8
            unsigned int uiFrozenStackCount;                              // bdf0
            unsigned int eFreezeState;                                    // bdf4
            BSSpinLock kAttachedScriptsLock;                              // bdf8
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;   // be00
            unsigned int uiNextObjectToClean;                             // be30
            unsigned __int64 NextAttachedObjToClean;                      // be38
            BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedScripts;   // be40
            BSSpinLock StructsLock;                                       // be58
            unsigned int uiNextStructToClean;                             // be60
            BSTArray<BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AllStructs;   // be68
            BSSpinLock kArraysLock;                                       // be80
            unsigned int uiNextArrayToClean;                              // be88
            BSTArray<BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kArrays;   // be90
            BSSpinLock kObjectResetLock;                                  // bea8
            BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kObjectsAwaitingReset;   // beb0
            BSSpinLock LoadTableLock;                                     // bec8
            BSTHashMap<unsigned __int64, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> > LoadTable;   // bed0
            BSTHashMap<unsigned __int64, unsigned __int64> LoadHandlesTable;   // bf00
            BSTHashMap<unsigned __int64, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> > StructLoadTable;   // bf30
            BSTHashMap<unsigned __int64, unsigned __int64> ArrayLoadTable;   // bf60
            BSSpinLock kQueuedUnbindLock;                                 // bf90
            BSTArray<QueuedUnbindRefs, BSTArrayHeapAllocator> kQueuedUnbinds;   // bf98
            BSSpinLock kEventRelayLock;                                   // bfb0
            BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> > kEventRelays;   // bfb8
        };
    }
}

// src: PC_PDB_2019 0x142748e60
bool BSScript::Internal::VirtualMachine::LoadStacks(const BSStorage& akStorage, unsigned int auiStackCount, bool& arbDataValid)
{
    bool bResult = true;
    AutoMemContext autoMemContext(MC_VM_SYSTEM, true, __FILE__, __LINE__);
    unsigned int uiStackID = 0;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack;
    bool bAllStacksValid = true;
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> kinvalidStacks;

    for (unsigned int uiStack = 0; uiStack < auiStackCount && bResult; ++uiStack)
    {
        bResult = akStorage.ReadValue(uiStackID) == BSStorageDefs::kSuccess;
        if (bResult)
        {
            if (kAllRunningStacks.GetAt(uiStackID, spStack) && spStack)
            {
                bool bstackValid = true;
                // Q14: the save/load interface passed through a pointer conversion (null-tested, as in the game)
                bResult = spStack->LoadStack(akStorage, *this, *this, rkStackCallbackSaveInterface, bstackValid);
                if (!bResult || !bstackValid)
                {
                    char serrorText[1024];
                    BSsprintf(serrorText, sizeof(serrorText), "Unable to load stack %u from save game", uiStackID);
                    PostCachedErrorToLogger(CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
                    bAllStacksValid = false;
                    kinvalidStacks.Add(uiStackID);
                }
            }
            else
            {
                char serrorText[1024];
                BSsprintf(serrorText, sizeof(serrorText), "Stack %u not found on load", uiStackID);
                PostCachedErrorToLogger(CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
                bAllStacksValid = false;
            }
        }
        else
        {
            PostCachedErrorToLogger(CachedErrorMessageImpl<const char*>("Unable to load stack ID from save game"), ErrorLogger::ERR_ERROR);
        }
    }
    if (!bResult || !bAllStacksValid)
    {
        BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> >::iterator kcurStack = kAllRunningStacks.begin();
        while (kcurStack != kAllRunningStacks.end())
        {
            if (kcurStack.pEntry)
                spStack = kcurStack->value;
            if ((!spStack->spOwningTasklet && spStack->uiFrames > 0) || kinvalidStacks.Find(spStack->uiStackID) != 0xFFFFFFFFu)
            {
                StackFrame* pFrame = spStack->pTop;
                while (pFrame)
                {
                    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spObject = pFrame->kSelf.AsObjectReference();
                    if (spObject)
                        spObject->UnlockForRunning(spStack.get());
                    pFrame = pFrame->pPrevious;
                    spStack->PopFrame();
                }
                kcurStack = kAllRunningStacks.erase(kcurStack);
                spStack = 0;
            }
            else
            {
                ++kcurStack;
            }
        }
    }

    arbDataValid = arbDataValid && bAllStacksValid;
    return bResult;
}
