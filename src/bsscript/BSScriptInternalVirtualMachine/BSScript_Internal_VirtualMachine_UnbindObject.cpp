#define BSSPINLOCK_INLINE_LOCK
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

void* BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* apThis, unsigned int auiFlags);

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// Q14: the thread's memory context, saved and restored by a scope object
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }
    ~MemoryContextScope()
    {
        etMemContextS = uiPrevious;
    }
    uint32_t uiPrevious;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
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
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (apPtr) apPtr->IncRef(); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { if (arPtr.pPtr) arPtr.pPtr->IncRef(); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);

    // Q14: the smart pointer's assignment body, written out where the game inlines it
    __forceinline const BSTSmartPointer& AssignInline(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            if (apPtr) apPtr->IncRef();
            pPtr = apPtr;
            if (pOldPtr && pOldPtr->DecRef() == 0)
                delete pOldPtr;
        }
        return *this;
    }

    bool operator==(const BSTSmartPointer& arRhs) const { return pPtr == arRhs.pPtr; }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(unsigned int auiIndex, unsigned int auiCount);
    unsigned int Add(const T& arItem);

    unsigned int size() const { return BSTArrayBase::size; }
    T* data() { return reinterpret_cast<T*>(Allocator::QBuffer()); }
    const T* data() const { return reinterpret_cast<const T*>(Allocator::QBuffer()); }
    T& operator[](unsigned int auiIndex) { return data()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return data()[auiIndex]; }

    // Q14: linear search and add, the bodies the game inlines
    unsigned int Find(const T& arItem) const
    {
        unsigned int uiFound = 0xFFFFFFFF;
        const unsigned int uiSize = size();
        for (unsigned int i = 0; i < uiSize && uiFound == 0xFFFFFFFF; ++i)
        {
            if ((*this)[i] == arItem)
                uiFound = i;
        }
        return uiFound;
    }

    unsigned int AddUnique(const T& arItem)
    {
        unsigned int uiIndex = Find(arItem);
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = AddInline(arItem);
        return uiIndex;
    }

    unsigned int AddInline(const T& arItem)
    {
        unsigned int uiIdx = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIdx != 0xFFFFFFFF)
        {
            new (&(*this)[uiIdx]) T(arItem);
        }
        return uiIdx;
    }
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue)
        : Key(aKey), Value(aValue) {}

    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : protected TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext) {}

    const TLookup& QKey() const { return this->Key; }
    TLookup& QKey() { return this->Key; }
    const TStored& QValue() const { return this->Value; }
    TStored& QValue() { return this->Value; }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    struct AlwaysMatchFunctor
    {
        bool operator()(const ValueType&) const { return true; }
    };

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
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

    // src: PC_PDB_2019 0x14274f210
    // @f4-second-body 0x14274f210
    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor)
    {
        bool bRemoved = false;
        if (apTable)
        {
            EntryType* pEntry = apTable + HashToIndex(auiHashValue);
            if (pEntry->pNext)
            {
                EntryType* pPrev = 0;
                do
                {
                    if (pEntry->QKey() == arKey && arFunctor(pEntry->QValue()))
                    {
                        bRemoved = true;
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator)
                        {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                            pEntry->~EntryType();
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            pEntry->~EntryType();
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    }
                    else
                    {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

    EntryType* GetNewEntry(EntryType* apTable)
    {
        EntryType* pFound = 0;
        if (uiFree)
        {
            do
            {
                --uiLastFree;
                uiLastFree &= uiSize - 1;
                EntryType* pEntry = apTable + uiLastFree;
                if (!pEntry->pNext)
                    pFound = pEntry;
            } while (!pFound);
            --uiFree;
        }
        return pFound;
    }

    template <class TFunctor>
    __forceinline bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        unsigned int uiMask = uiSize - 1;
        EntryType* pBucket = apTable + (auiHashValue & uiMask);
        if (!pBucket->pNext)
        {
            new (pBucket) EntryType(aKey, aValue, pTerminator);
            --uiFree;
            return true;
        }

        EntryType* pCurr = pBucket;
        do
        {
            if (pCurr->QKey() == aKey)
            {
                arPreviousValueHandler(pCurr->QValue());
                pCurr->QValue().AssignInline(aValue);
                return true;
            }
            pCurr = pCurr->pNext;
        } while (pCurr != pTerminator);

        EntryType* pFree = GetNewEntry(apTable);
        if (!pFree)
            return false;

        EntryType* pHome = apTable + HashToIndex(Hash(pBucket->QKey()));
        if (pBucket == pHome)
        {
            new (pFree) EntryType(aKey, aValue, pBucket->pNext);
            pBucket->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;

            memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
            pPrev->pNext = pFree;

            new (pBucket) EntryType(aKey, aValue, pTerminator);
        }
        return true;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor functor;
        return SetAtImpl(aKey, aValue, functor);
    }

    bool RemoveAtImpl(const KeyType& aKey)
    {
        unsigned int uiHash = Hash(aKey);
        typename KernelType::AlwaysMatchFunctor functor;
        return KernelType::ConditionalRemoveAt(pTable, uiHash, aKey, functor);
    }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                         TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return GetAtImpl(aKey, aValue); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }
    bool RemoveAt(const KeyType& aKey) { return RemoveAtImpl(aKey); }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BSScript
{
    class ErrorLogger;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    struct StatsEvent;

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
    };

    class Object
    {
        friend class Internal::VirtualMachine;

        void SetHandle(unsigned __int64 auiHandle);

    public:
        unsigned __int64 GetHandle() const;
        void IncRef();
        unsigned int DecRef();
        ~Object();

        const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& GetTypeInfo() const
        {
            return spType;
        }

        uint8_t pad00[8];
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual void vfn1() = 0;
        virtual void vfn2() = 0;
        virtual void vfn3() = 0;
        virtual void vfn4() = 0;
        virtual void vfn5() = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
    };
}

template <class TSmartPointer, int FlagCount>
class BSTPointerAndFlags
{
public:
    BSTPointerAndFlags() : uiPtrAndFlagsStorage(0) {}
    BSTPointerAndFlags(const BSTPointerAndFlags& arOther)
    {
        new (&uiPtrAndFlagsStorage) TSmartPointer(arOther.QRawPtr());
        uiPtrAndFlagsStorage = arOther.uiPtrAndFlagsStorage;
    }
    // Q14: in-place destruction and assignment of the tagged pointer
    __forceinline void DestroyInline()
    {
        uiPtrAndFlagsStorage &= ~static_cast<unsigned __int64>(1);
        reinterpret_cast<TSmartPointer*>(&uiPtrAndFlagsStorage)->~TSmartPointer();
    }

    BSTPointerAndFlags& operator=(const BSTPointerAndFlags& arOther)
    {
        unsigned __int64 uiNew = arOther.uiPtrAndFlagsStorage;
        uiPtrAndFlagsStorage &= ~static_cast<unsigned __int64>(1);
        *reinterpret_cast<TSmartPointer*>(&uiPtrAndFlagsStorage) = reinterpret_cast<BSScript::Object*>(uiNew & ~static_cast<unsigned __int64>(1));
        uiPtrAndFlagsStorage = uiNew;
        return *this;
    }

    __forceinline BSTPointerAndFlags& AssignInline(const BSTPointerAndFlags& arOther)
    {
        unsigned __int64 uiNew = arOther.uiPtrAndFlagsStorage;
        uiPtrAndFlagsStorage &= ~static_cast<unsigned __int64>(1);
        reinterpret_cast<TSmartPointer*>(&uiPtrAndFlagsStorage)->AssignInline(reinterpret_cast<BSScript::Object*>(uiNew & ~static_cast<unsigned __int64>(1)));
        uiPtrAndFlagsStorage = uiNew;
        return *this;
    }

    BSScript::Object* QRawPtr() const
    {
        return reinterpret_cast<BSScript::Object*>(uiPtrAndFlagsStorage & ~static_cast<unsigned __int64>(1));
    }

    unsigned __int64 uiPtrAndFlagsStorage;
};

namespace BSScript
{
    namespace Internal
    {
        class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>
        {
        public:
            AttachedScript() : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>() {}
            AttachedScript(const AttachedScript& arOther) : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>(arOther) {}

            Object* QPtr() const { return QRawPtr(); }
        };
    }
}

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    BSTSmallSharedArray(const BSTSmallSharedArray& arOther)
        : uiSize(arOther.uiSize)
    {
        if (arOther.uiSize == 1)
        {
            new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        }
        else
        {
            pExternalStorage = arOther.pExternalStorage;
        }
    }
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            BSScript_Internal_AttachedScript_scalar_deleting_dtor(reinterpret_cast<T*>(InternalStorage), 0);
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
            {
                *reinterpret_cast<T*>(InternalStorage) = *reinterpret_cast<const T*>(arOther.InternalStorage);
            }
            else
            {
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
            }
        }
        else
        {
            if (uiSize == 1)
            {
                BSScript_Internal_AttachedScript_scalar_deleting_dtor(reinterpret_cast<T*>(InternalStorage), 0);
            }
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    // Q14: the shared small array's assignment, written out where the game inlines it
    __forceinline BSTSmallSharedArray& AssignInline(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
            {
                reinterpret_cast<T*>(InternalStorage)->AssignInline(*reinterpret_cast<const T*>(arOther.InternalStorage));
            }
            else
            {
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
            }
        }
        else
        {
            if (uiSize == 1)
            {
                reinterpret_cast<T*>(InternalStorage)->DestroyInline();
            }
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    void RemoveFast(unsigned int auiIndex);

    const T& operator[](unsigned int aiIndex) const { return QPtr()[aiIndex]; }
    unsigned int QSize() const { return uiSize; }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }

    unsigned int uiSize;
    // src: PC_PDB_2019 BSTSmallSharedArray<BSScript::Internal::AttachedScript> +0x08
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

template <class T>
class BSTEventSource
{
public:
    uint8_t pad00[0x58];
};

namespace BSScript
{
    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
        virtual void UnbindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arspObject) = 0;
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        class VirtualMachine
            : public IVirtualMachine
            , public IVMObjectBindInterface
            , public IVMSaveLoadInterface
            , public IVMDebugInterface
            , private BSTEventSource<StatsEvent>
        {
        public:
            struct QueuedUnbindRefs
            {
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spObject;
                unsigned int uiRefCount;
            };

            virtual ~VirtualMachine();
            virtual void UnbindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arspObject);

            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            uint8_t padA0[0x20];
            BSSpinLock kTypeInfoLock;
            uint8_t padC8[0x160];
            BSTArray<BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kTypesToUnload;
            uint8_t pad240[0xBDF8 - 0x240];
            BSSpinLock kAttachedScriptsLock;
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
            uint8_t padBE30[0x10];
            BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedScripts;
            uint8_t padBE58[0xBF90 - 0xBE58];
            BSSpinLock kQueuedUnbindLock;
            BSTArray<QueuedUnbindRefs, BSTArrayHeapAllocator> kQueuedUnbinds;
        };
    }
}

// src: PC_PDB_2019 0x1427388f0
void BSScript::Internal::VirtualMachine::UnbindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arspObject)
{
    if (!arspObject)
        return;

    MemoryContextScope kMemContext(22);

    bool bShouldUnbind = true;
    {
        BSAutoLock<BSSpinLock> kLock(kQueuedUnbindLock);
        bool bFound = false;
        for (unsigned int i = 0; i < kQueuedUnbinds.size() && !bFound; ++i)
        {
            bFound = (kQueuedUnbinds[i].spObject == arspObject);
            if (bFound)
            {
                bShouldUnbind = (--kQueuedUnbinds[i].uiRefCount == 0);
                if (bShouldUnbind)
                {
                    kQueuedUnbinds.Remove(i, 1);
                }
            }
        }
    }

    if (!bShouldUnbind)
        return;

    {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spTypeInfo;
        if (arspObject->spType) spTypeInfo.AssignInline(arspObject->spType.GetPtr());
        BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
        kTypesToUnload.AddUnique(spTypeInfo);
    }

    unsigned __int64 hcurrentHandle = arspObject->GetHandle();
    const unsigned __int64& hEmptyHandle = rkHandlePolicy.EmptyHandle();
    if (hcurrentHandle == hEmptyHandle)
        return;

    BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
    BSTSmallSharedArray<AttachedScript> kscriptList;
    if (kAttachedScripts.GetAt(hcurrentHandle, kscriptList))
    {
        bool bFound = false;
        for (unsigned int i = 0; i < kscriptList.QSize() && !bFound; )
        {
            if (arspObject.GetPtr() == kscriptList[i].QPtr())
            {
                bFound = true;
                kscriptList.RemoveFast(i);
            }
            else
            {
                ++i;
            }
        }

        if (kscriptList.QSize() == 0)
        {
            kAttachedScripts.RemoveAt(hcurrentHandle);
        }
        else
        {
            kAttachedScripts.SetAt(hcurrentHandle, kscriptList);
        }
    }

    arspObject->SetHandle(hEmptyHandle);
    kDetachedScripts.Add(arspObject);
}
