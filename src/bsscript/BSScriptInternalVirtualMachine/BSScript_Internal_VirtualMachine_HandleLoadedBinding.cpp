#include "f4_common.h"
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"

void* BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* apThis, unsigned int auiFlags);

// src: PC_PDB_2019 0x1400030d0: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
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

    public:
        unsigned __int64 GetHandle() const;
        void IncRef();
        unsigned int DecRef();
        ~Object();
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (apPtr) apPtr->IncRef(); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    __forceinline void DestroyInline()
    {
        T* p = pPtr;
        if (p && p->DecRef() == 0)
            delete p;
    }

    const BSTSmartPointer& operator=(T* apPtr);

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

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookup& aKey, const TStored& aValue) : Key(aKey), Value(aValue) {}

    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TKVStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }

    const TLookup& QKey() const { return this->Key; }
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
        void operator()(const ValueType&) {}
    };

    struct AlwaysMatchFunctor
    {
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

    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor);

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
    {
        return SetAtInline(apTable, auiHashValue, aKey, aValue, arPreviousValueHandler);
    }

    template <class TFunctor>
    __forceinline bool SetAtInline(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValueHandler)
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

        unsigned int uiCurFree = uiFree;
        EntryType* pFree = 0;
        if (uiCurFree == 0)
            return false;

        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* pCandidate = apTable + uiLastFree;
            if (!pCandidate->pNext)
                pFree = pCandidate;
        } while (!pFree);

        uiFree = uiCurFree - 1;

        EntryType* pHome = apTable + HashToIndex(this->Hash(pBucket->QKey()));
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
        const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    template <class TFunctor>
    __forceinline bool SetAtImplInline(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        while (!KernelType::SetAtInline(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    bool RemoveAtImpl(const KeyType& aKey)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename KernelType::AlwaysMatchFunctor functor;
        return KernelType::ConditionalRemoveAt(pTable, uiHash, aKey, functor);
    }

private:
    __declspec(noalias) void Rehash();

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

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool RemoveAt(const KeyType& aKey) { return this->RemoveAtImpl(aKey); }
    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImpl(aKey, aValue, functor);
    }
    __forceinline bool SetAtInline(const KeyType& aKey, const ValueType& aValue)
    {
        typename TableType::KernelType::NoOpPreviousValueFunctor functor;
        return this->SetAtImplInline(aKey, aValue, functor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

template <class TSmartPointer, int FlagCount>
class BSTPointerAndFlags
{
public:
    BSTPointerAndFlags() : uiPtrAndFlagsStorage(0) {}
    BSTPointerAndFlags(const TSmartPointer& arPtr, bool abFlag)
    {
BSScript::Object* p = arPtr.pPtr;
        uiPtrAndFlagsStorage = reinterpret_cast<unsigned __int64>(p);
        if (p)
        {
            p->IncRef();
            p = reinterpret_cast<BSScript::Object*>(uiPtrAndFlagsStorage);
        }
        uiPtrAndFlagsStorage = (reinterpret_cast<unsigned __int64>(p) & ~static_cast<unsigned __int64>(1)) | static_cast<unsigned __int64>(abFlag);
    }
    BSTPointerAndFlags(const BSTPointerAndFlags& arOther)
    {
        new (&uiPtrAndFlagsStorage) TSmartPointer(arOther.QRawPtr());
        uiPtrAndFlagsStorage = arOther.uiPtrAndFlagsStorage;
    }
    __forceinline void DestroyInline()
    {
        uiPtrAndFlagsStorage &= ~static_cast<unsigned __int64>(1);
        reinterpret_cast<TSmartPointer*>(&uiPtrAndFlagsStorage)->DestroyInline();
    }
    ~BSTPointerAndFlags()
    {
        uiPtrAndFlagsStorage &= ~static_cast<unsigned __int64>(1);
        reinterpret_cast<TSmartPointer*>(&uiPtrAndFlagsStorage)->DestroyInline();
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

    BSScript::Object* QRawPtr() const { return reinterpret_cast<BSScript::Object*>(uiPtrAndFlagsStorage & ~static_cast<unsigned __int64>(1)); }

    unsigned __int64 uiPtrAndFlagsStorage;
};

namespace BSScript
{
    namespace Internal
    {
        class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>
        {
        public:
            AttachedScript(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arPtr, bool abLoadedFromDisk)
                : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>(arPtr, abLoadedFromDisk)
            {
            }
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
    BSTSmallSharedArray(const BSTSmallSharedArray& arOther) : uiSize(arOther.uiSize)
    {
        if (arOther.uiSize == 1)
            new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        else
            pExternalStorage = arOther.pExternalStorage;
    }
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(InternalStorage)->DestroyInline();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                *reinterpret_cast<T*>(InternalStorage) = *reinterpret_cast<const T*>(arOther.InternalStorage);
            else
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        }
        else
        {
            if (uiSize == 1)
                BSScript_Internal_AttachedScript_scalar_deleting_dtor(reinterpret_cast<T*>(InternalStorage), 0);
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    __forceinline BSTSmallSharedArray& AssignInline(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                reinterpret_cast<T*>(InternalStorage)->AssignInline(*reinterpret_cast<const T*>(arOther.InternalStorage));
            else
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        }
        else
        {
            if (uiSize == 1)
                reinterpret_cast<T*>(InternalStorage)->DestroyInline();
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    void RemoveFast(unsigned int auiIndex);
    template <class TInit>
    void Add(const TInit& arItemInitializer);

    const T& operator[](unsigned int aiIndex) const { return QPtr()[aiIndex]; }
    unsigned int QSize() const { return uiSize; }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

namespace BSScript
{
    class ErrorLogger;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    struct StatsEvent;

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        unsigned int uiRefCount;
    };

    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
        virtual unsigned __int64 GetBoundHandle(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual void TypeCanBeBound(void) = 0;
        virtual void BindObject(void) = 0;
        virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk) = 0;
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
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface, private BSTEventSource<StatsEvent>
        {
        public:
            virtual ~VirtualMachine();
            virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk);

            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            uint8_t unknown00a0[0xbdf8 - 0xa0];
            BSSpinLock kAttachedScriptsLock;
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
        };
    }
}

// src: PC_PDB_2019 0x142737a00
void BSScript::Internal::VirtualMachine::HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, unsigned __int64 auiCObjHandle, bool abLoadedFromDisk)
{
    if (apObj)
    {
        MemoryContextScope scope(0x16);
        BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);

        BSTSmallSharedArray<AttachedScript> koldAttachedScriptList;
        if (kAttachedScripts.GetAt(apObj->GetHandle(), koldAttachedScriptList))
        {
            bool bFound = false;
            for (unsigned int uiIndex = 0; !bFound && uiIndex < koldAttachedScriptList.QSize(); ++uiIndex)
            {
                if (apObj.pPtr == koldAttachedScriptList[uiIndex].QPtr())
                {
                    bFound = true;
                    koldAttachedScriptList.RemoveFast(uiIndex);
                    if (koldAttachedScriptList.QSize() == 0)
                        kAttachedScripts.RemoveAt(apObj->GetHandle());
                    else
                        kAttachedScripts.SetAtInline(apObj->GetHandle(), koldAttachedScriptList);
                }
            }
        }

        BSTSmallSharedArray<AttachedScript> knewAttachedScriptList;
        kAttachedScripts.GetAt(auiCObjHandle, knewAttachedScriptList);
        knewAttachedScriptList.Add(AttachedScript(apObj, abLoadedFromDisk));
        kAttachedScripts.SetAt(auiCObjHandle, knewAttachedScriptList);
        apObj->SetHandle(auiCObjHandle);
    }
}
