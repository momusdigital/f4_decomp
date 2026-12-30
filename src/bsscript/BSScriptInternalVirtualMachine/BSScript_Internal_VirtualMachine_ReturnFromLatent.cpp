#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "shared/BSStorage.h"
#include "BSTEventSink.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

int BSsprintf(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x142736f10 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names; layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

extern const char str_Received_a_latent_return_for_stack_u_but[];
extern const char str_error_Received_a_latent_return_for_stack[];

// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerators)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12,
    MC_VM_OBJECT = 0x14,
    MC_VM_TYPES = 0x15
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (unsigned int)memContext;
    }

    void Leave() { etMemContextS = (unsigned int)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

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

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& aRhs) const { return pPtr == aRhs.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x141b107a0, 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its size)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(const unsigned int& auiKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
    return uiCRC;
}

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TKVStorage<TLookup, TStored>::Key; }
    const TStored& QValue() const { return TKVStorage<TLookup, TStored>::Value; }

    BSTScatterTableEntry* pNext;
};


template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, const StoredType& aValue,
               TFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        EntryType* pBucket = apTable + HashToIndex(auiHashValue);
        if (pBucket->pNext)
        {
            EntryType* pCur = pBucket;
            do
            {
                if (pCur->QKey() == aKey)
                {
                    pCur->Value = aValue;
                    return true;
                }
                pCur = pCur->pNext;
            } while (pCur && pCur != pTerminator);

            if (uiFree == 0)
                return false;

            unsigned int uiIdx = uiLastFree;
            while (apTable[uiIdx].pNext)
            {
                if (uiIdx == 0)
                    uiIdx = uiSize;
                --uiIdx;
            }
            uiLastFree = uiIdx;
            EntryType* pFree = apTable + uiIdx;

            unsigned int uiBucketHash = Hash(pBucket->QKey());
            EntryType* pOwner = apTable + HashToIndex(uiBucketHash);
            if (pOwner == pBucket)
            {
                new (&pFree->Key) LookupType(aKey);
                new (&pFree->Value) StoredType(aValue);
                pFree->pNext = pBucket->pNext;
                pBucket->pNext = pFree;
            }
            else
            {
                while (pOwner->pNext != pBucket)
                    pOwner = pOwner->pNext;
                new (&pFree->Key) LookupType(pBucket->Key);
                new (&pFree->Value) StoredType(pBucket->Value);
                pFree->pNext = pBucket->pNext;
                pOwner->pNext = pFree;
                pBucket->Key = aKey;
                pBucket->Value = aValue;
                pBucket->pNext = pTerminator;
            }
        }
        else
        {
            new (&pBucket->Key) LookupType(aKey);
            new (&pBucket->Value) StoredType(aValue);
            pBucket->pNext = pTerminator;
        }
        --uiFree;
        (void)arPreviousValueHandler;
        return true;
    }

    struct AlwaysMatchFunctor
    {
    };

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    template <class TValue>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, TValue& aValue) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(auiHashValue);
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
        bool bFound = (pFound != 0);
        if (bFound) aValue = pFound->QValue();
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, Rehash and the GetAt / SetAt wrappers)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
    void Rehash();

public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAtImpl(const LookupType& arKey, StoredType& arOut) const
    {
        return KernelType::GetAt(pTable, Hash(arKey), arKey, arOut);
    }

    __forceinline bool SetAtImpl(const LookupType& arKey, const StoredType& arValue)
    {
        unsigned int uiHash = Hash(arKey);
        typename KernelType::NoOpPreviousValueFunctor functor;
        while (!KernelType::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    bool RemoveAtImpl(const LookupType& arKey)
    {
        unsigned int uiHash = Hash(arKey);
        typename KernelType::AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(this, pTable, uiHash, arKey, functor);
    }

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

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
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

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        return GetAtImpl(arKey, arOut);
    }

    __forceinline bool SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        return SetAtImpl(arKey, arValue);
    }

    bool RemoveAt(const KeyType& arKey)
    {
        return RemoveAtImpl(arKey);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T> class BSScrapArray;

namespace BSScript
{
    class Array;
    class IComplexType;
    class IFunction;
    class ISavePatcherInterface;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    class Stack;
    class Struct;
    class StructTypeInfo;
    class Variable;
    struct IVMObjectBindInterface;
    struct LogEvent;
    struct IHandleReaderWriter;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ITypeLinkedCallback;
    class BoundScript;
    struct StatsEvent;

    // src: PDB 1.10.155 (the constructors, the destructor and virtual slot 1)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();

        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const T& arFunctor) : Functor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const T& Functor;
            BSFixedString sCachedValue;
        };

        // src: PDB 1.10.155 (base public ICachedErrorMessage, members Message and sCachedValue at their offsets, the size, 0x18)
        template <>
        class CachedErrorMessageImpl<char*> : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const char* aMessage) : Message(aMessage) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const char* Message;
            BSFixedString sCachedValue;
        };
    }

    // src: PDB 1.10.155 (enumeration Severity: the values)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING,
            ERR_ERROR,
            ERR_FATAL,
            ERR_COUNT
        };

        template <class T>
        void PostError(const T& aFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<T>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& aErrorFunctor, Severity aeSeverity);
    };

    void FormatError(Stack* apStack, const char* asText, ErrorLogger::Severity aeSeverity, char* apOut, unsigned int auiStringSize);

    namespace Internal
    {
        class VirtualMachine;
    }

    // src: PDB 1.10.155 (the size, 0x30, members)
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

    private:
        unsigned int bConstructed : 1;
        unsigned int bInitialized : 1;
        unsigned int bValid : 1;
        unsigned int uiRemainingPropsToInit : 29;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
    };

    // src: PDB 1.10.155 (enumeration RawType: the values; member uData)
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
            TYPE_MAX = 8
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = NONE;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (members VarType and uiValue, the size, 0x10)
    class Variable
    {
    public:
        Variable(const Variable& arOther) : uiValue(0) { Assign(arOther); }
        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

        static const Variable& QNoneValue();
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

    private:
        void Assign(const Variable& arOther);

    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (member, the nested enumeration State, the size, 0xa8)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum State
        {
            STATE_RUNNING = 0,
            STATE_FINISHED,
            STATE_WAITING_ON_MEMORY,
            STATE_WAITING_ON_LATENT_FUNCTION
        };

        ~Stack();
        void SetState(State aeState, IVMObjectBindInterface& akVMBindInterface);

        class StackFrame* QTopFrame() { return pTop; }

        uint8_t unknown004[0x5c];
        StackFrame* pTop;
        State eState;
        uint8_t unknown06c[0x4];
        Variable kReturnValue;
        uint8_t unknown080[0x28];
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x40)
    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pOwningObjectType;
        unsigned int uiIP;
        uint8_t unknown024[0x4];
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
        uint8_t unknown03d[0x3];
    };

    // src: PDB 1.10.155 (struct, the virtual destructor)
    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
    };

    // src: PDB 1.10.155 (class, the virtual destructor)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    // src: PDB 1.10.155 (class, the virtual destructor)
    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    // src: PDB 1.10.155 (base, virtual slots up to ReturnFromLatent)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arRetValue) = 0;
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (members uiStackID and kReturnValue, the size, 0x18)
        struct PendingLatentReturn
        {
            PendingLatentReturn(unsigned int auiStackID, const Variable& arValue) : uiStackID(auiStackID), kReturnValue(arValue) {}

            unsigned int uiStackID;
            Variable kReturnValue;
        };

        // src: PDB 1.10.155 (bases, members at their offsets; the size, 0xc080)
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface,
                               public IVMDebugInterface
        {
        public:
            enum FreezeState
            {
                FS_NONE = 0
            };

            virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arRetValue);
            bool AttemptFunctionReturn(Stack* apStack, bool abFromLatent, bool abFromOtherStack);

        private:
            uint8_t unknown028[0x58];

        public:
            ErrorLogger& rkErrorLogger;
        private:
            uint8_t unknown088[0xbd58 - 0x88];
        public:
            BSSpinLock kRunningStacksLock;
            BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > > kAllRunningStacks;
            BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > > kWaitingLatentReturns;
            unsigned int uiNextStackID;
            BSSpinLock kFrozenStacksLock;
            BSTArray<PendingLatentReturn*> PendingLatentReturns;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kFrozenStacksListHead;
            unsigned int uiFrozenStackCount;
            FreezeState eFreezeState;
        };
    }
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >, 8> >
    StackTableKernel;
typedef StackTableKernel::EntryType StackTableEntry;

// src: PC_PDB_2019 0x14274f120 (BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>)
inline bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2(StackTableKernel* apKernel, StackTableKernel::EntryType* apTable, unsigned int auiHashValue,
                          const unsigned int& aKey, StackTableKernel::AlwaysMatchFunctor& arFunctor)
{
    bool bRemoved = false;
    if (apTable)
    {
        StackTableKernel::EntryType* pEntry = apTable + (auiHashValue & (apKernel->uiSize - 1));
        if (pEntry->pNext)
        {
            StackTableKernel::EntryType* pPrevious = 0;
            while (!(pEntry->QKey() == aKey))
            {
                pPrevious = pEntry;
                pEntry = pEntry->pNext;
                if (pEntry == apKernel->pTerminator)
                    return false;
            }
            bRemoved = true;
            StackTableKernel::EntryType* pNext = pEntry->pNext;
            if (pNext == apKernel->pTerminator)
            {
                if (pPrevious)
                    pPrevious->pNext = apKernel->pTerminator;
                pEntry->~StackTableEntry();
            }
            else
            {
                pEntry->~StackTableEntry();
                memcpy(pEntry, pNext, sizeof(StackTableKernel::EntryType));
                pNext->pNext = 0;
            }
            ++apKernel->uiFree;
        }
    }
    (void)arFunctor;
    return bRemoved;
}

// src: PC_PDB_2019 0x142736f10
void BSScript::Internal::VirtualMachine::ReturnFromLatent(unsigned int auiStackID, const Variable& arRetValue)
{
    bool bReturnNow = true;
    {
        BSAutoLock<BSSpinLock> lock(kFrozenStacksLock);
        if (eFreezeState != FS_NONE)
        {
            AutoMemContext memContext(MC_VM_SYSTEM, true, "", 0);
            bReturnNow = false;
            PendingLatentReturns.Add(new PendingLatentReturn(auiStackID, arRetValue));
        }
    }

    if (bReturnNow)
    {
        BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kstack;
        if (kAllRunningStacks.GetAt(auiStackID, kstack))
        {
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kwaitingStack;
            if (kWaitingLatentReturns.GetAt(auiStackID, kwaitingStack))
            {
                kWaitingLatentReturns.RemoveAt(auiStackID);
                StackFrame* pTop = kstack->QTopFrame();
                StackFrame* pPrevious = pTop->pPreviousFrame;
                if (pPrevious)
                {
                    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spTopSelf = pTop->kSelf.AsObjectReference();
                    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spPreviousSelf = pPrevious->kSelf.AsObjectReference();
                    if (spTopSelf && spPreviousSelf && spTopSelf == spPreviousSelf)
                        pTop->kSelf = Variable::QNoneValue();
                }
                kstack->SetState(Stack::STATE_RUNNING, *this);
                kstack->kReturnValue = arRetValue;
                AttemptFunctionReturn(kstack, true, false);
            }
            else
            {
                AutoMemContext memContext(MC_VM_SYSTEM, true, "", 0);
                char serrorText[1024];
                BSsprintf(serrorText, 1024, str_Received_a_latent_return_for_stack_u_but, auiStackID);
                char stext[1024];
                FormatError(kstack, serrorText, ErrorLogger::ERR_ERROR, stext, 1024);
                rkErrorLogger.PostError<char*>(stext, ErrorLogger::ERR_ERROR);
            }
        }
        else
        {
            AutoMemContext memContext(MC_VM_SYSTEM, true, "", 0);
            char serrorText[1024];
            BSsprintf(serrorText, 1024, str_error_Received_a_latent_return_for_stack, auiStackID);
            rkErrorLogger.PostError<char*>(serrorText, ErrorLogger::ERR_ERROR);
        }
    }
}
