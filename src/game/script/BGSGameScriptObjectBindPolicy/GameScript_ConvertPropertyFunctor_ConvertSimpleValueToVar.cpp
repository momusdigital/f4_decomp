#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <utility>
#include "shared/BSTArrayIteratorBase.h"
#include "BSTEventSink.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

extern "C" void BSScript_ICachedErrorMessage_ctor(void*);
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);
extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
extern "C" const void* BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;


// src: PC_PDB_2019 0x14131f870 (function name, parameters and locals)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts and virtual slots of the stand-in types;
// unknown members are named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the intrusive ref-count policy template, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr, the constructors, the destructor, the
// assignment and the dereference)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNewPtr = arOther.pPtr;
        T* pOldPtr = pPtr;
        if (pNewPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

#include "BSTArray_inst.h"


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            T* pElement = static_cast<T*>(this->QBuffer());
            if (this->size != 0)
            {
                for (size_t uiCount = this->size; uiCount != 0; --uiCount)
                {
                    pElement->~T();
                    ++pElement;
                }
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t QSize() const { return this->size; }

    class iterator : public BSTArrayIteratorBase
    {
    public:
        iterator(T* apCurrent) : pCurrent(apCurrent) {}

        T& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        T* pCurrent;
    };

    iterator begin() { return iterator(!QSize() ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(!QSize() ? 0 : static_cast<T*>(this->QBuffer()) + QSize()); }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            eResult = arFunctor(*kIter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (struct template, its members Key and Value)
template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    TKey Key;       // 0x0
    TValue Value;   // 0x8
};

// src: PDB 1.10.155 (struct template entry: the key/value storage base and pNext)
template <class TKey, class TValue, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TKey, TValue>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
};


// src: PDB 1.10.155 (class template scrap allocator: its heap member, the size, 0x8, and the constructor)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()) {}

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template traits; the typedef names are ours)
template <class TKey, class TValue, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TKVStorage> EntryType;
};

// The scatter tables' shared empty terminator entry (deadbeef in the PDB).
extern unsigned __int64 BSTScatterTableKernel_deadbeef_SimpleValue;

// src: PDB 1.10.155 (class template kernel: the traits and hash policy bases, the counters and pTerminator)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_SimpleValue))
    {
    }

    unsigned int uiSize;       // 0x4
    unsigned int uiFree;       // 0x8
    unsigned int uiLastFree;   // 0xc
    EntryType* pTerminator;    // 0x10
};

// src: PDB 1.10.155 (class template table base: the kernel and allocator bases, pTable, the destructor and the
// member template ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    ~BSTScatterTableBase();

public:
    class const_iterator
    {
    public:
        const_iterator() : pEntry(0), pEnd(0) {}
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        static inline bool IsEmpty(const EntryType* apEntry, const EntryType* apEnd)
        {
            return apEntry < apEnd && !apEntry->pNext;
        }

        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (IsEmpty(pEntry, pEnd));
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    const_iterator begin() const
    {
        EntryType* pFirst = 0;
        EntryType* pBound = 0;
        if (pTable)
        {
            pFirst = pTable;
            pBound = pTable + this->uiSize;
            while (const_iterator::IsEmpty(pFirst, pBound))
                ++pFirst;
        }
        return const_iterator(pFirst, pBound);
    }
    const_iterator end() const
    {
        EntryType* pEndPtr = pTable ? pTable + this->uiSize : 0;
        return const_iterator(pEndPtr, pEndPtr);
    }

    template <class TFunctor>
    void ForEachImpl(TFunctor& arFunctor) const
    {
        const_iterator kIter = begin();
        const_iterator kEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (kIter != kEnd && eResult == BSContainer::Continue)
        {
            eResult = arFunctor(kIter->Key, kIter->Value);
            ++kIter;
        }
    }
    EntryType* pTable;   // 0x20
};

// src: PDB 1.10.155 (class template default scrap scatter table over the traits with the scrap allocator)
template <class TKey, class TValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TKey>,
                                                      BSTScatterTableScrapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TKey, class TValue, class TTableType>
struct BSTHashMapTraits
{
    typedef TTableType TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the traits base and the table base, ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const { this->ForEachImpl(arFunctor); }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap over the default scrap scatter table)
template <class TKey, class TValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable<TKey, TValue> > >
{
};

template <class T0, template <class> class T1> class BSTSet;
template <class T0, class T1, unsigned int T2> class BSTObjectArena;
template <class T0> class BSTThreadScrapFunction;
namespace BSJobs { class JobList; }

namespace BSScript
{
    struct ILoader;
    class ITypeLinkedCallback;
    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class IFunction;
    class BoundScript;
    class IStackCallbackFunctor;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    class ISavePatcherInterface;
    struct LogEvent;
    struct StatsEvent;

    // src: PDB 1.10.155 (class, the raw type enumeration, the constructors with their parameters, the assignment,
    // GetRawType, GetObjectTypeInfo and GetStructTypeInfo, which the game calls out of line); a private stand-in for
    // the kit's member-less TypeInfo.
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

        TypeInfo(RawType aeRawType)
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = aeRawType;
        }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType, bool abIsArray);
        TypeInfo(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& apType, bool abIsArray);

        RawType GetRawType() const;
        ObjectTypeInfo* GetObjectTypeInfo() const;
        StructTypeInfo* GetStructTypeInfo() const;

        static bool IsArrayType(RawType aeType) { return aeType >= ARRAY_OBJECT && aeType <= ARRAY_STRUCT; }

    private:
        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (base, the virtual destructor and virtual slot 1; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo: its base and its name at 0x10)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        virtual ~ObjectTypeInfo();

        BSFixedString sName;   // 0x10
    };

    // src: PDB 1.10.155 (class StructTypeInfo: its base and its name at 0x10)
    class StructTypeInfo : public IComplexType
    {
    public:
        virtual ~StructTypeInfo();

        BSFixedString sName;   // 0x10
    };

    // src: PDB 1.10.155 (class Object: the destructor and DecRef, which the game calls out of line)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        unsigned int uiRefCount;   // 0x0
    };

    // src: PDB 1.10.155 (class Array: its base and the destructor, which the game calls out of line)
    class Array : public BSIntrusiveRefCounted
    {
    public:
        ~Array();
    };

    // src: PDB 1.10.155 (class Struct: its base, the destructor, which the game calls out of line, and its type)
    class Struct : public BSIntrusiveRefCounted
    {
    public:
        ~Struct();

        unsigned int unk04;   // 0x4
        unsigned __int64 unk08;   // 0x8
        BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;   // 0x10
    };

    // src: PDB 1.10.155 (members, the constructor from a type, the destructor, the move assignment, FromInt,
    // FromFloat, FromBool and Swap, with the bodies of the game's own copies); Cleanup and the other From members the
    // game calls out of line, so they are declared only.
    class Variable
    {
    public:
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { Cleanup(); }

        Variable& operator=(Variable&& arOther)
        {
            Swap(arOther);
            return *this;
        }

        void FromInt(int aiValue)
        {
            if (VarType.GetRawType() == TypeInfo::INT)
                uiValue = static_cast<unsigned int>(aiValue);
        }
        void FromFloat(float afValue)
        {
            if (VarType.GetRawType() == TypeInfo::FLOAT)
            {
                unsigned int uiBits;
                memcpy(&uiBits, &afValue, sizeof(uiBits));
                uiValue = uiBits;
            }
        }
        void FromBool(bool abValue)
        {
            if (VarType.GetRawType() == TypeInfo::BOOL)
                uiValue = abValue ? 1 : 0;
        }
        void FromString(const BSFixedString& asValue);
        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObject);
        void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& apStruct);
        void FromArray(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& apArray);

        TypeInfo VarType;            // 0x0
        unsigned __int64 uiValue;    // 0x8

    private:
        void Cleanup();
        void Swap(Variable& arOther)
        {
            std::swap(arOther.VarType, VarType);
            std::swap(arOther.uiValue, uiValue);
        }
    };

    // src: PDB 1.10.155 (class BoundScript and its nested SimpleValue: the bit fields, the data, the destructor and
    // the As members, which the game calls out of line)
    class BoundScript
    {
    public:
        enum DiffType
        {
        };

        class SimpleValue
        {
        public:
            ~SimpleValue();

            void AsObjectHandle(unsigned __int64& aruiHandle) const;
            void AsInt(int& ariValue) const;
            void AsFloat(float& arfValue) const;
            void AsString(BSFixedString& arsValue) const;
            void AsBool(bool& arbValue) const;
            void AsArray(BSScrapArray<SimpleValue>& arValues) const;
            void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValues) const;

            unsigned int eType : 16;        // 0x0
            unsigned int eDiffType : 16;    // 0x0 bit 16
            __int64 data[2];                // 0x8
        };
    };

    // src: PDB 1.10.155 (class ObjectBindPolicy: BindObject, which the game calls out of line)
    class ObjectBindPolicy
    {
    public:
        void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aHandle);
    };

    // src: PDB 1.10.155 (the destructor, virtual slots 1 to 15, the size, 0x8)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int, unsigned __int64) const = 0;
        virtual bool GetHandleType(unsigned __int64, unsigned int&) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int, const void*) const = 0;
        virtual bool HasParent(unsigned __int64) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64) const = 0;
        virtual void* GetObjectForHandle(unsigned int, unsigned __int64) const = 0;
        virtual void PersistHandle(unsigned __int64) = 0;
        virtual void ReleaseHandle(unsigned __int64) = 0;
        virtual void ConvertHandleToString(unsigned __int64, BSFixedString&) const = 0;
    };

    namespace Internal
    {
        struct ICachedErrorMessageBase
        {
            ICachedErrorMessageBase(const void* apVtable)
            {
                ::BSScript_ICachedErrorMessage_ctor(this);
                vptr = apVtable;
            }
            ~ICachedErrorMessageBase()
            {
                ::BSScript_ICachedErrorMessage_dtor(this);
            }
            const void* vptr;
        };

        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessageBase
        {
        public:
            CachedErrorMessageImpl(const T& aFunctor)
                : ICachedErrorMessageBase(T::Vtable()), Functor(aFunctor)
            {
            }

            const ICachedErrorMessage& AsBase() const
            {
                return *reinterpret_cast<const ICachedErrorMessage*>(this);
            }

            const T& Functor;             // 0x8
            BSFixedString sCachedValue;   // 0x10
        };
    }
}

// src: kit include BSScript_IVirtualMachine.h (the 62 virtual slots of the game's table), a private copy over the TypeInfo stand-in above
namespace BSScript
{
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();   // slot 0 (+0x0), VirtualMachine 0x1427616f0
        virtual void SetLoader(ILoader*) = 0;   // slot 1 (+0x8), VirtualMachine 0x1427316d0
        virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;   // slot 2 (+0x10), VirtualMachine 0x142731750
        virtual void Update(float) = 0;   // slot 3 (+0x18), VirtualMachine 0x1427317c0
        virtual void UpdateTasklets(float) = 0;   // slot 4 (+0x20), VirtualMachine 0x142731ec0
        virtual void SetOverstressed(bool) = 0;   // slot 5 (+0x28), VirtualMachine 0x142732080
        virtual bool IsCompletelyFrozen() const = 0;   // slot 6 (+0x30), VirtualMachine 0x142732090
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;   // slot 7 (+0x38), VirtualMachine 0x142732100
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 9 (+0x48), VirtualMachine 0x1427323a0
        virtual bool GetScriptObjectType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 8 (+0x40), VirtualMachine 0x1427324d0
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;   // slot 11 (+0x58), VirtualMachine 0x142732580
        virtual bool GetScriptObjectTypeNoLoad(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;   // slot 10 (+0x50), VirtualMachine 0x142732790
        virtual bool GetTypeIDForScriptObject(BSFixedString const&, unsigned int&) const = 0;   // slot 12 (+0x60), VirtualMachine 0x1427328b0
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;   // slot 13 (+0x68), VirtualMachine 0x142732970
        virtual bool GetParentNativeType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 14 (+0x70), VirtualMachine 0x142732a90
        virtual bool TypeIsValid(BSFixedString const&) = 0;   // slot 15 (+0x78), VirtualMachine 0x142732c90
        virtual bool ReloadType(const char*) = 0;   // slot 16 (+0x80), VirtualMachine 0x142732cf0
        virtual void TasksToJobs(BSJobs::JobList&) = 0;   // slot 17 (+0x88), VirtualMachine 0x14273faf0
        virtual void CalculateFullReloadList(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;   // slot 18 (+0x90), VirtualMachine 0x142732ea0
        virtual bool GetScriptStructType(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 19 (+0x98), VirtualMachine 0x142733050
        virtual bool GetScriptStructTypeNoLoad(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;   // slot 20 (+0xa0), VirtualMachine 0x142733100
        virtual bool GetChildStructTypes(BSFixedString const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;   // slot 21 (+0xa8), VirtualMachine 0x142733220
        virtual bool CreateObject(BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 23 (+0xb8), VirtualMachine 0x1427333b0
        virtual bool CreateObject(BSFixedString const&, BSTScrapHashMap<BSFixedString, Variable> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 22 (+0xb0), VirtualMachine 0x142733410
        virtual bool CreateStruct(BSFixedString const&, BSTSmartPointer<Struct, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 24 (+0xc0), VirtualMachine 0x1427334b0
        virtual bool CreateArray(TypeInfo::RawType, BSFixedString const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 26 (+0xd0), VirtualMachine 0x142733670
        virtual bool CreateArray(TypeInfo const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 25 (+0xc8), VirtualMachine 0x1427337e0
        virtual bool BindNativeMethod(IFunction*) = 0;   // slot 27 (+0xd8), VirtualMachine 0x1427338a0
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;   // slot 29 (+0xe8), VirtualMachine 0x142733b00
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;   // slot 28 (+0xe0), VirtualMachine 0x142733b30
        virtual void ForEachBoundObject(unsigned __int64, BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(Object*)> const&) = 0;   // slot 30 (+0xf0), VirtualMachine 0x142733eb0
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;   // slot 31 (+0xf8), VirtualMachine 0x142734060
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;   // slot 32 (+0x100), VirtualMachine 0x142734110
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;   // slot 33 (+0x108), VirtualMachine 0x142734530
        virtual bool CastObject(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;   // slot 34 (+0x110), VirtualMachine 0x142734770
        virtual bool SetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, Variable const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 35 (+0x118), VirtualMachine 0x142734970
        virtual bool GetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 36 (+0x120), VirtualMachine 0x142735000
        virtual bool GetVariableValue(unsigned __int64, BSFixedString const&, unsigned int, Variable&) const = 0;   // slot 38 (+0x130), VirtualMachine 0x142735430
        virtual bool GetVariableValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, unsigned int, Variable&) const = 0;   // slot 37 (+0x128), VirtualMachine 0x142735570
        virtual bool HandleImplementsEvent(unsigned __int64, BSFixedString const&) const = 0;   // slot 39 (+0x138), VirtualMachine 0x142735650
        virtual bool AddEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 40 (+0x140), VirtualMachine 0x142735830
        virtual void RemoveEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 41 (+0x148), VirtualMachine 0x142735af0
        virtual void RemoveAllEventRelays(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 42 (+0x150), VirtualMachine 0x142735cb0
        virtual void SendEvent(unsigned __int64, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 43 (+0x158), VirtualMachine 0x142735d50
        virtual bool DispatchStaticCall(BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 44 (+0x160), VirtualMachine 0x142736470
        virtual bool DispatchMethodCall(unsigned __int64, BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 46 (+0x170), VirtualMachine 0x142736840
        virtual bool DispatchMethodCall(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 45 (+0x168), VirtualMachine 0x1427369a0
        virtual bool DispatchUnboundMethodCall(unsigned __int64, BSTSmartPointer<BoundScript, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;   // slot 47 (+0x178), VirtualMachine 0x1427369d0
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;   // slot 48 (+0x180), VirtualMachine 0x142736de0
        virtual void ReturnFromLatent(unsigned int, Variable const&) = 0;   // slot 49 (+0x188), VirtualMachine 0x142736f10
        virtual ErrorLogger& GetErrorLogger() = 0;   // slot 50 (+0x190), VirtualMachine 0x142737530; returns VirtualMachine's rkErrorLogger (+0x80). Not in the 2019 PDB: the name is ours
        virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;   // slot 52 (+0x1a0), VirtualMachine 0x142737540
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;   // slot 51 (+0x198), VirtualMachine 0x142737550
        virtual const ObjectBindPolicy& GetObjectBindPolicy() const = 0;   // slot 54 (+0x1b0), VirtualMachine 0x142737560
        virtual ObjectBindPolicy& GetObjectBindPolicy() = 0;   // slot 53 (+0x1a8), VirtualMachine 0x142737570
        virtual ISavePatcherInterface& GetSavePatcherInterface() = 0;   // slot 55 (+0x1b8), VirtualMachine 0x142737580
        virtual void RegisterForLogEvent(BSTEventSink<LogEvent>*) = 0;   // slot 56 (+0x1c0), VirtualMachine 0x142737590
        virtual void UnregisterForLogEvent(BSTEventSink<LogEvent>*) = 0;   // slot 57 (+0x1c8), VirtualMachine 0x1427375f0
        virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;   // slot 58 (+0x1d0), VirtualMachine 0x142737650
        virtual void UnregisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;   // slot 59 (+0x1d8), VirtualMachine 0x1427376a0
        virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;   // slot 61 (+0x1e8), VirtualMachine 0x14273fbe0
        virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;   // slot 60 (+0x1e0), VirtualMachine 0x14273fc70
    };
}

// src: PC_PDB_2019 0x140003270 (the conversion, inline in the game's code; its kept copy is one call to QString)
// Q14: defined here because the kit header declares it out of line; inline, the name's QString call comes before the VM's vtable load, as in the game.
inline BSFixedString::operator const char*() const { return QString(); }

namespace GameScript
{
    namespace
    {
        // The object-type check the bind policy offers (the functor's member at 0x18); only the slot this function
        // calls is named.
        class IHandleTypeCheck
        {
        public:
            virtual ~IHandleTypeCheck();
            virtual void unk08();
            virtual bool HandleIsType(const BSFixedString& asTypeName, unsigned __int64 aHandle) const = 0;
        };

        class ConvertPropertyFunctor;

        // The lambdas of ConvertSimpleValueToVar, written out as the closures the compiler generates (their
        // captures, in order).
        class lambda_8381241688a84f917e957d5c9204a167
        {
        public:
            lambda_8381241688a84f917e957d5c9204a167(ConvertPropertyFunctor* apThis, const char*& asElementErrorName, const BSFixedString& asPropName)
                : __this(apThis), asElementErrorName(asElementErrorName), asPropName(asPropName)
            {
            }

            void operator()(BSFixedString& arMessage) const;
            static const void* Vtable() { return &::BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable; }

            ConvertPropertyFunctor* __this;
            const char*& asElementErrorName;
            const BSFixedString& asPropName;
        };

        class lambda_ba40e40a40d2895650e1b615719542b0
        {
        public:
            lambda_ba40e40a40d2895650e1b615719542b0(ConvertPropertyFunctor* apThis, const char*& asElementErrorName, const BSFixedString& asPropName)
                : __this(apThis), asElementErrorName(asElementErrorName), asPropName(asPropName)
            {
            }

            void operator()(BSFixedString& arMessage) const;
            static const void* Vtable() { return &::BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable; }

            ConvertPropertyFunctor* __this;
            const char*& asElementErrorName;
            const BSFixedString& asPropName;
        };

        class lambda_172af002300d2a96541d1e913078d1a7
        {
        public:
            lambda_172af002300d2a96541d1e913078d1a7(ConvertPropertyFunctor* apThis, const char*& asElementErrorName, const BSFixedString& asPropName)
                : __this(apThis), asElementErrorName(asElementErrorName), asPropName(asPropName)
            {
            }

            void operator()(BSFixedString& arMessage) const;
            static const void* Vtable() { return &::BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable; }

            ConvertPropertyFunctor* __this;
            const char*& asElementErrorName;
            const BSFixedString& asPropName;
        };

        class lambda_033381a3e53eabbac9a4c55b3f82524d
        {
        public:
            lambda_033381a3e53eabbac9a4c55b3f82524d(BSScript::IObjectHandlePolicy& arHandlePolicy, ConvertPropertyFunctor* apThis,
                                                    const char*& asElementErrorName, const BSFixedString& asPropName,
                                                    BSFixedString& sdestObjTypeName)
                : rHandlePolicy(arHandlePolicy), __this(apThis), asElementErrorName(asElementErrorName), asPropName(asPropName),
                  sdestObjTypeName(sdestObjTypeName)
            {
            }

            void operator()(BSFixedString& arMessage) const;
            static const void* Vtable() { return &::BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable; }

            BSScript::IObjectHandlePolicy& rHandlePolicy;
            ConvertPropertyFunctor* __this;
            const char*& asElementErrorName;
            const BSFixedString& asPropName;
            BSFixedString& sdestObjTypeName;
        };

        class lambda_d261d8e3cad3a65f4d97016a06523df4
        {
        public:
            lambda_d261d8e3cad3a65f4d97016a06523df4(BSScript::IObjectHandlePolicy& arHandlePolicy, unsigned __int64& hobjHandle,
                                                    ConvertPropertyFunctor* apThis, const char*& asElementErrorName,
                                                    const BSFixedString& asPropName)
                : rHandlePolicy(arHandlePolicy), hobjHandle(hobjHandle), __this(apThis), asElementErrorName(asElementErrorName),
                  asPropName(asPropName)
            {
            }

            void operator()(BSFixedString& arMessage) const;
            static const void* Vtable() { return &::BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable; }

            BSScript::IObjectHandlePolicy& rHandlePolicy;
            unsigned __int64& hobjHandle;
            ConvertPropertyFunctor* __this;
            const char*& asElementErrorName;
            const BSFixedString& asPropName;
        };

        class lambda_cf21a7415e2878270ec9d59d793ad883
        {
        public:
            lambda_cf21a7415e2878270ec9d59d793ad883(ConvertPropertyFunctor* apThis, const char*& asElementErrorName, const BSFixedString& asPropName,
                                                    BSTSmartPointer<BSScript::StructTypeInfo>& pstructType)
                : __this(apThis), asElementErrorName(asElementErrorName), asPropName(asPropName), pstructType(pstructType)
            {
            }

            void operator()(BSFixedString& arMessage) const;
            static const void* Vtable() { return &::BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable; }

            ConvertPropertyFunctor* __this;
            const char*& asElementErrorName;
            const BSFixedString& asPropName;
            BSTSmartPointer<BSScript::StructTypeInfo>& pstructType;
        };

        // The array element lambda: its captures in order; its call operator is the game's 0x141320500.
        class lambda_db77b26963b319c5bbc31ae3cbf1c8d3
        {
        public:
            lambda_db77b26963b319c5bbc31ae3cbf1c8d3(const BSScript::TypeInfo& aDestType, bool& bretVal, ConvertPropertyFunctor* apThis,
                                                    const BSFixedString& asPropName, BSTSmartPointer<BSScript::Array>& pnewArray,
                                                    unsigned int& uicurDest)
                : aDestType(aDestType), bretVal(bretVal), __this(apThis), asPropName(asPropName), pnewArray(pnewArray), uicurDest(uicurDest)
            {
            }

            BSContainer::ForEachResult operator()(const BSScript::BoundScript::SimpleValue& aValue) const;

            const BSScript::TypeInfo& aDestType;
            bool& bretVal;
            ConvertPropertyFunctor* __this;
            const BSFixedString& asPropName;
            BSTSmartPointer<BSScript::Array>& pnewArray;
            unsigned int& uicurDest;
        };

        // The struct member lambda: its captures in order; its call operator is the game's 0x141320a90.
        class lambda_6431ab121f50d37dcf41edb9deea62fc
        {
        public:
            lambda_6431ab121f50d37dcf41edb9deea62fc(BSTSmartPointer<BSScript::StructTypeInfo>& pstructType, bool& bretVal, ConvertPropertyFunctor* apThis,
                                                    const BSFixedString& asPropName, BSTSmartPointer<BSScript::Struct>& pnewStruct,
                                                    const char*& asElementErrorName)
                : pstructType(pstructType), bretVal(bretVal), __this(apThis), asPropName(asPropName), pnewStruct(pnewStruct),
                  asElementErrorName(asElementErrorName)
            {
            }

            BSContainer::ForEachResult operator()(const BSFixedString& asName, const BSScript::BoundScript::SimpleValue& aValue) const;

            BSTSmartPointer<BSScript::StructTypeInfo>& pstructType;
            bool& bretVal;
            ConvertPropertyFunctor* __this;
            const BSFixedString& asPropName;
            BSTSmartPointer<BSScript::Struct>& pnewStruct;
            const char*& asElementErrorName;
        };

        // src: PDB 1.10.155 (class ConvertPropertyFunctor: ConvertSimpleValueToVar, private, and the members it uses)
        class ConvertPropertyFunctor
        {
        private:
            bool ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue& aValue, const BSScript::TypeInfo& aDestType,
                                         const BSFixedString& asPropName, const char* asElementErrorName, BSScript::Variable& arOutVar);

            // Q14: the error post of every branch as one static member template taking the VM, so the VM pointer is read before the closure and message are built, as in the game.
            template <class T>
            static void PostError(const BSScript::IVirtualMachine& arVM, const T& aFunctor)
            {
                BSScript::Internal::CachedErrorMessageImpl<T> kMessage(aFunctor);
                arVM.PostCachedErrorToLogger(kMessage.AsBase(), BSScript::ErrorLogger::ERR_ERROR);
            }

        public:
            unsigned __int64 unk00;            // 0x0
            unsigned __int64 unk08;            // 0x8
            BSScript::IVirtualMachine* pVM;    // 0x10
            IHandleTypeCheck* pTypeCheck;      // 0x18
        };
    }
}

// The array lambda's call operator (0x141320500), with the closure first.
BSContainer::ForEachResult BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call(const GameScript::lambda_db77b26963b319c5bbc31ae3cbf1c8d3* apClosure,
                                         const BSScript::BoundScript::SimpleValue& aValue);
// The struct lambda's call operator (0x141320a90), with the closure first.
BSContainer::ForEachResult BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(const GameScript::lambda_6431ab121f50d37dcf41edb9deea62fc* apClosure, const BSFixedString& asName,
                                         const BSScript::BoundScript::SimpleValue& aValue);

namespace GameScript
{
    namespace
    {
        inline BSContainer::ForEachResult lambda_db77b26963b319c5bbc31ae3cbf1c8d3::operator()(const BSScript::BoundScript::SimpleValue& aValue) const
        {
            // Q14: the call operator is the game's out-of-line copy.
            return BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call(this, aValue);
        }

        inline BSContainer::ForEachResult lambda_6431ab121f50d37dcf41edb9deea62fc::operator()(
            const BSFixedString& asName, const BSScript::BoundScript::SimpleValue& aValue) const
        {
            // Q14: the call operator is the game's out-of-line copy.
            return BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(this, asName, aValue);
        }

        // src: PC_PDB_2019 0x14131f870
        bool ConvertPropertyFunctor::ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue& aValue, const BSScript::TypeInfo& aDestType,
                                                             const BSFixedString& asPropName, const char* asElementErrorName,
                                                             BSScript::Variable& arOutVar)
        {
            bool bretVal = true;
            const BSScript::TypeInfo::RawType eValueType = static_cast<BSScript::TypeInfo::RawType>(aValue.eType);
            if (aDestType.GetRawType() == eValueType)
            {

                if (BSScript::TypeInfo::IsArrayType(static_cast<BSScript::TypeInfo::RawType>(aValue.eType)))
                {
                    BSScrapArray<BSScript::BoundScript::SimpleValue> elementValuesA;
                    aValue.AsArray(elementValuesA);
                    BSTSmartPointer<BSScript::Array> pnewArray;
                    if (pVM->CreateArray(aDestType, elementValuesA.QSize(), pnewArray))
                    {
                        unsigned int uicurDest = 0;
                        lambda_db77b26963b319c5bbc31ae3cbf1c8d3 kFunctor(aDestType, bretVal, this, asPropName, pnewArray, uicurDest);
                        elementValuesA.ForEach(kFunctor);
                        if (bretVal)
                        {
                            arOutVar = BSScript::Variable(aDestType);
                            arOutVar.FromArray(pnewArray);
                        }
                    }
                    else
                    {
                        bretVal = false;
                        PostError(*pVM, lambda_ba40e40a40d2895650e1b615719542b0(this, asElementErrorName, asPropName));
                    }
                }
                else
                {
                    switch (static_cast<BSScript::TypeInfo::RawType>(aValue.eType))
                    {
                    case BSScript::TypeInfo::INT:
                    {
                        int ival;
                        aValue.AsInt(ival);
                        BSScript::Variable kVar((BSScript::TypeInfo(BSScript::TypeInfo::INT)));
                        kVar.FromInt(ival);
                        arOutVar = std::move(kVar);
                        break;
                    }
                    case BSScript::TypeInfo::FLOAT:
                    {
                        float fval;
                        aValue.AsFloat(fval);
                        BSScript::Variable kVar((BSScript::TypeInfo(BSScript::TypeInfo::FLOAT)));
                        kVar.FromFloat(fval);
                        arOutVar = std::move(kVar);
                        break;
                    }
                    case BSScript::TypeInfo::STRING:
                    {
                        BSFixedString sval;
                        aValue.AsString(sval);
                        BSScript::Variable kVar((BSScript::TypeInfo(BSScript::TypeInfo::STRING)));
                        kVar.FromString(sval);
                        arOutVar = std::move(kVar);
                        break;
                    }
                    case BSScript::TypeInfo::BOOL:
                    {
                        bool bval;
                        aValue.AsBool(bval);
                        BSScript::Variable kVar((BSScript::TypeInfo(BSScript::TypeInfo::BOOL)));
                        kVar.FromBool(bval);
                        arOutVar = std::move(kVar);
                        break;
                    }
                    case BSScript::TypeInfo::VAR:
                        bretVal = false;
                        PostError(*pVM, lambda_172af002300d2a96541d1e913078d1a7(this, asElementErrorName, asPropName));
                        break;
                    case BSScript::TypeInfo::OBJECT:
                    {
                        BSScript::IObjectHandlePolicy& rHandlePolicy = pVM->GetObjectHandlePolicy();
                        unsigned __int64 hobjHandle = rHandlePolicy.EmptyHandle();
                        aValue.AsObjectHandle(hobjHandle);
                        BSTSmartPointer<BSScript::ObjectTypeInfo> pdestObjType(aDestType.GetObjectTypeInfo());
                        BSFixedString sdestObjTypeName(pdestObjType->sName);
                        if (hobjHandle != rHandlePolicy.EmptyHandle())
                        {
                            BSTSmartPointer<BSScript::Object> pobj;
                            pVM->FindBoundObject(hobjHandle, sdestObjTypeName, false, pobj, false);
                            if (!pobj)
                            {
                                unsigned int uitypeID = 0;
                                if (pVM->GetTypeIDForScriptObject(sdestObjTypeName, uitypeID) &&
                                    pTypeCheck->HandleIsType(sdestObjTypeName, hobjHandle))
                                {
                                    if (pVM->CreateObject(sdestObjTypeName, pobj))
                                    {
                                        pVM->GetObjectBindPolicy().BindObject(pobj, hobjHandle);
                                    }
                                    else
                                    {
                                        bretVal = false;
                                        PostError(*pVM, lambda_033381a3e53eabbac9a4c55b3f82524d(rHandlePolicy, this, asElementErrorName, asPropName,
                                                                                          sdestObjTypeName));
                                    }
                                }
                                else
                                {
                                    bretVal = false;
                                    PostError(*pVM, lambda_d261d8e3cad3a65f4d97016a06523df4(rHandlePolicy, hobjHandle, this, asElementErrorName, asPropName));
                                }
                            }
                            if (pobj)
                            {
                                arOutVar = BSScript::Variable(BSScript::TypeInfo(pdestObjType, false));
                                arOutVar.FromObject(pobj);
                            }
                        }
                        else
                        {
                            arOutVar = BSScript::Variable(BSScript::TypeInfo(pdestObjType, false));
                        }
                        break;
                    }
                    case BSScript::TypeInfo::STRUCT:
                    {
                        BSTScrapHashMap<BSFixedString, BSScript::BoundScript::SimpleValue> structElements;
                        aValue.AsStruct(structElements);
                        BSTSmartPointer<BSScript::StructTypeInfo> pstructType(aDestType.GetStructTypeInfo());
                        BSTSmartPointer<BSScript::Struct> pnewStruct;
                        if (pVM->CreateStruct(pstructType->sName, pnewStruct))
                        {
                            lambda_6431ab121f50d37dcf41edb9deea62fc kFunctor(pstructType, bretVal, this, asPropName, pnewStruct, asElementErrorName);
                            structElements.ForEach(kFunctor);
                            if (bretVal)
                            {
                                BSScript::TypeInfo kStructType(BSScript::TypeInfo::STRUCT);
                                if (pnewStruct)
                                {
                                    BSTSmartPointer<BSScript::StructTypeInfo> pType;
                                    pType = pnewStruct->spType;
                                    kStructType = BSScript::TypeInfo(pType, false);
                                }
                                BSScript::Variable kVar(kStructType);
                                kVar.FromStruct(pnewStruct);
                                arOutVar = std::move(kVar);
                            }
                        }
                        else
                        {
                            bretVal = false;
                            PostError(*pVM, lambda_cf21a7415e2878270ec9d59d793ad883(this, asElementErrorName, asPropName, pstructType));
                        }
                        break;
                    }
                    }
                }
            }
            else
            {
                PostError(*pVM, lambda_8381241688a84f917e957d5c9204a167(this, asElementErrorName, asPropName));
                bretVal = false;
            }
            return bretVal;
        }
    }
}

