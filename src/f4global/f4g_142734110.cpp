#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "BSSpinLock.h"

#include "MemoryManager.h"
#include <intrin.h>
#include <new>

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

__forceinline void LockSpinLockInline(BSSpinLock& arLock)
{
    unsigned int uiThreadID = GetCurrentThreadId();
    if (arLock.owningThread == uiThreadID)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(const_cast<uint32_t*>(&arLock.lockCount)));
    }
    else
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&arLock.lockCount)), 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        arLock.owningThread = uiThreadID;
        _mm_mfence();
    }
}

struct BSAutoLockInline
{
    explicit BSAutoLockInline(BSSpinLock& arLock) : rLock(arLock) { LockSpinLockInline(rLock); }
    ~BSAutoLockInline() { rLock.Unlock(); }
    BSSpinLock& rLock;
};

void* FUN_142761180(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142734110 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

extern unsigned int DAT_1438bec98;

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (member, the default constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }

    class Object
    {
        friend class Internal::VirtualMachine;

        void SetHandle(unsigned __int64 auiHandle);
        void ClearRefVariables();

    public:
        void IncRef();
        unsigned int DecRef();
        ~Object();
    };
} // namespace BSScript


// src: PC_PDB_2019 0x141334e10 (the pointer assignment); src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr)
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

// src: PDB 1.10.155 (class, member, the constructors, the destructor, GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(RefCountPolicy<T>::Acquire(apPtr)) {}
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(RefCountPolicy<T>::Acquire(arPtr.pPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            RefCountPolicy<T>::Acquire(arRhs.pPtr);
            T* pOldPtr = pPtr;
            pPtr = arRhs.pPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};
// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

// src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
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

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : protected TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor, HashToIndex, GetAt and SetAt)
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

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(ValueType& arValue) : rValue(arValue) {}

        ValueType& rValue;
    };

    // src: PDB 1.10.155 (static member NoOpFunctor with its parameters)
    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&DAT_1438bec98))
    {
    }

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

    template <class TFunctor>
    __declspec(noalias) bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    template <class TFunctor>
    __declspec(noalias) bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl, SetAtImpl, ClearImpl, Rehash, KillTable and the destructor)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor functor;
        return SetAtImpl(aKey, aValue, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(KernelType::NoOpFunctor, abFreeMemory); }

    ~BSTScatterTableBase() { ClearImpl(true); }

private:
    void Rehash();

    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

public:
    bool ConditionalRemoveAt(const KeyType& aKey, ValueType& aValue)
    {
        unsigned int uiHash = Hash(aKey);
        typename KernelType::AlwaysMatchExtractValueFunctor functor(aValue);
        return KernelType::ConditionalRemoveAt(pTable, uiHash, aKey, functor);
    }

    template <class TFunctor>
    __declspec(noalias) bool SetAt(const KeyType& aKey, const ValueType& aValue, TFunctor& arFunctor)
    {
        return SetAtImpl(aKey, aValue, arFunctor);
    }

    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return GetAtImpl(aKey, aValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }

    bool ConditionalRemoveAt(const KeyType& aKey, ValueType& aValue) { return TableType::ConditionalRemoveAt(aKey, aValue); }

    template <class TFunctor>
    __declspec(noalias) bool SetAt(const KeyType& aKey, const ValueType& aValue, TFunctor& arFunctor)
    {
        return TableType::SetAt(aKey, aValue, arFunctor);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class, member, the constructors, the destructor, QPtr, QFlag)
template <class TSmartPointer, int FlagCount>
class BSTPointerAndFlags
{
public:
    BSTPointerAndFlags() : uiPtrAndFlagsStorage(0) {}
    BSTPointerAndFlags(TSmartPointer* apPtr) : uiPtrAndFlagsStorage(reinterpret_cast<unsigned __int64>(apPtr)) {}
    BSTPointerAndFlags(const TSmartPointer& arPtr) : uiPtrAndFlagsStorage(reinterpret_cast<unsigned __int64>(arPtr.pPtr)) {}
    BSTPointerAndFlags(const BSTPointerAndFlags& arOther) : uiPtrAndFlagsStorage(arOther.uiPtrAndFlagsStorage) {}
    ~BSTPointerAndFlags();

    bool QFlag(unsigned int aiFlag) const { return (uiPtrAndFlagsStorage & (static_cast<unsigned __int64>(1) << aiFlag)) != 0; }

    unsigned __int64 uiPtrAndFlagsStorage;
};

// src: PDB 1.10.155 (class BSScript::Internal::AttachedScript, size 0x8; member QPtr through the base)
namespace BSScript
{
namespace Internal
{
class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>
{
public:
    AttachedScript() : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>() {}
    AttachedScript(Object* apObject, bool abLoadedFromDisk) : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>(BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>(apObject)) { SetLoadedFromDisk(abLoadedFromDisk); }
    AttachedScript(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arPtr, bool abLoadedFromDisk) : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>(arPtr) { SetLoadedFromDisk(abLoadedFromDisk); }
    AttachedScript(const AttachedScript& arOther) : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>(arOther) {}

    void SetLoadedFromDisk(bool abLoadedFromDisk) { uiPtrAndFlagsStorage = abLoadedFromDisk ? (uiPtrAndFlagsStorage | 1) : (uiPtrAndFlagsStorage & ~static_cast<unsigned __int64>(1)); }
    bool QLoadedFromDisk() const { return QFlag(0); }
    Object* QPtr() const { return reinterpret_cast<Object*>(uiPtrAndFlagsStorage & ~static_cast<unsigned __int64>(1)); }
};
}
}


// src: PDB 1.10.155 (class template BSTSmallSharedArray, size 0x10; members and operators)
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) FUN_142761180(reinterpret_cast<T*>(InternalStorage), 0);
    }
    const T& operator[](unsigned int aiIndex) const { return QPtr()[aiIndex]; }
    unsigned int QSize() const { return uiSize; }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }
    void Clear();

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

// src: PDB 1.10.155 (class template BSScrapArray over its array base)
template <class T>
class BSScrapArray;


namespace BSScript
{
    class Array;
    class BoundScript;
    class ErrorLogger;
    class IClientVM;
    class ICachedErrorMessage;
    class IFunction;
    struct ILoader;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class IProfilePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class IStackCallbackSaveInterface;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class Stack;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;
    class TypeInfo;
    class Variable;

    namespace Internal
    {
        class EventRelay;
    }
}

namespace BSContainer
{
    enum ForEachResult;
}

namespace BSJobs
{
    class JobList;
}

template <class TLookup> struct BSTScatterTableDefaultHashPolicy;
template <class T, template <class> class THashPolicy> class BSTSet;
template <class T, class TAllocator, int I2> class BSTObjectArena;
struct BSTObjectArenaScrapAlloc;
template <class TKey, class TValue> class BSTScrapHashMap;
template <class T> class BSTThreadScrapFunction;

namespace BSScript
{
    // src: PDB 1.10.155 (class ObjectBindPolicy: the member at 0x98 in VirtualMachine and virtual slots 0 to 2)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiHandle) = 0;
        virtual void ObjectNoLongerNeeded(unsigned __int64 auiHandle) = 0;
    };

    // src: PDB 1.10.155 (class TypeInfo and its nested enumeration RawType)
    class TypeInfo
    {
    public:
        enum RawType;
    };

    // src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 32 in the PDB's order (overload groups in descending slot order))
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(ILoader*) = 0;
        virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, Variable>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const TypeInfo&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl(Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
    };

    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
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
        // src: PDB 1.10.155 (base, the nested target list, the member at 0x8; the size, 0x38)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            class TargetList;

            BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;
        };

        // src: PDB 1.10.155 (bases, the members at their offsets; the size, 0xc080)
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface, private BSTEventSource<StatsEvent>
        {
        public:
            virtual ~VirtualMachine();
            virtual void MoveBoundObjects(unsigned __int64 auiSourceHandle, unsigned __int64 auiDestHandle);

            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            uint8_t unknown009c[0xbdf8 - 0xa0];
            BSSpinLock kAttachedScriptsLock;
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
            uint8_t unknownbe30[0xbfb0 - 0xbe30];
            BSSpinLock kEventRelayLock;
            BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;
        };
    }
}

// src: PC_PDB_2019 0x142734110
void BSScript::Internal::VirtualMachine::MoveBoundObjects(unsigned __int64 auiSourceHandle, unsigned __int64 auiDestHandle)
{
    if (auiSourceHandle == auiDestHandle)
        return;

    unsigned __int64 uiDest = auiDestHandle;
    {
        BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
        BSTSmallSharedArray<AttachedScript> ksrcAttached;
        if (kAttachedScripts.ConditionalRemoveAt(auiSourceHandle, ksrcAttached))
        {
            for (unsigned int uiIndex = 0; uiIndex < ksrcAttached.QSize(); ++uiIndex)
            {
                Object* pObj = ksrcAttached[uiIndex].QPtr();
                if (pObj)
                    pObj->SetHandle(auiDestHandle);
            }

            BSTSmallSharedArray<AttachedScript> kdstAttached;
            kAttachedScripts.SetAt(auiDestHandle, ksrcAttached, kdstAttached);
            for (unsigned int uiIndex = 0; uiIndex < kdstAttached.QSize(); ++uiIndex)
            {
                Object* pObj = kdstAttached[uiIndex].QPtr();
                if (pObj)
                    pObj->ClearRefVariables();
            }
            kdstAttached.Clear();
        }
        else
        {
            BSTSmallSharedArray<AttachedScript> kdstAttached;
            if (kAttachedScripts.ConditionalRemoveAt(auiDestHandle, kdstAttached))
            {
                for (unsigned int uiIndex = 0; uiIndex < kdstAttached.QSize(); ++uiIndex)
                {
                    Object* pObj = kdstAttached[uiIndex].QPtr();
                    if (pObj)
                        pObj->ClearRefVariables();
                }
                kdstAttached.Clear();
            }
            rkObjectBindPolicy.ObjectNoLongerNeeded(uiDest);
        }
    }

    {
        BSAutoLockInline lock(kEventRelayLock);
        BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> prelay;
        if (kEventRelays.ConditionalRemoveAt(auiSourceHandle, prelay) && prelay)
            kEventRelays.SetAt(auiDestHandle, prelay);
    }
}
