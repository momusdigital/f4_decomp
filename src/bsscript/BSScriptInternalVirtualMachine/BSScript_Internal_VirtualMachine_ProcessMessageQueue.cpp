#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSStorage.h"
#include "BSTEventSink.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142740040 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

class BSFixedString;
namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    enum ForEachResult;
}
namespace BSScript
{
    class Array;
    class BoundScript;
    class ErrorLogger;
    class ICachedErrorMessage;
    class IClientVM;
    class IComplexType;
    class IFunction;
    struct IHandleReaderWriter;
    struct ILoader;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class IProfilePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class IStackCallbackSaveInterface;
    class ITypeLinkedCallback;
    class IVMDebugInterface;
    struct IVMObjectBindInterface;
    class IVMSaveLoadInterface;
    class IVirtualMachine;
    struct LogEvent;
    class Object;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    class Stack;
    class StackFrame;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;
    class TypeInfo;
    class Variable;
}

namespace BSScript { namespace Internal
{
    class CodeTasklet;
    struct FunctionMessage;
    class IFuncCallQuery;
    class ReadableStringTable;
    class ReadableTypeTable;
    class VirtualMachine;
    class WritableStringTable;
    class WritableTypeTable;
}}

template <class TStored> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class TStored, class TAllocator, int CHUNK> class BSTObjectArena;
template <class TLookup> struct BSTScatterTableDefaultHashPolicy;
template <class TLookup, class TStored> class BSTScrapHashMap;
template <class TStored, template <class> class THashPolicy> class BSTSet;
template <class TFunction> class BSTThreadScrapFunction;
namespace BSJobs
{
    class JobList;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

// etMemContextS (src: PDB 1.10.155): the thread-local memory context at TLS offset 0x9c0, which the
// shared map does not name here
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (AutoMemContext: saving and restoring the thread's memory context, with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the
// dereference, GetPtr and the comparisons with a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members, the default constructor and the destructor): a private stand-in
// because the shared header declares the layout only
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (the destructor, the constructors, virtual slot 1, methods operator=, the size, 0x8)
namespace BSScript
{
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const BSScript::ICachedErrorMessage&);
        ICachedErrorMessage();
        BSScript::ICachedErrorMessage& operator=(const BSScript::ICachedErrorMessage&);

        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString&) const = 0;
    };
}

// src: PDB 1.10.155 (the class template declared; the specialization for the message pointer, from its instance:
// base, the constructor with its parameter, virtual slot 1, the members at their offsets, the size, 0x18;
// the constructor parameter name is ours)
namespace BSScript { namespace Internal
{
    template <class T> class CachedErrorMessageImpl;

    template <>
    class CachedErrorMessageImpl<const char*> : public ICachedErrorMessage
    {
    public:
        CachedErrorMessageImpl(const char* aMessage) : Message(aMessage) {}

        virtual void GetErrorMsg(BSFixedString& arMessage) const;

        const char* Message;
        mutable BSFixedString sCachedValue;
    };
}}

// src: PDB 1.10.155 (base, members at their offsets, the destructor, the constructor with its parameter,
// virtual slots 1 to 2, PostCachedError with its parameters, the size, 0xa0, gaps named by their offset)
namespace BSScript
{
    class ErrorLogger : public BSTEventSource<BSScript::LogEvent>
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

        ErrorLogger(const char* asLogName);

        virtual ~ErrorLogger();
        virtual void PostErrorImpl(const BSScript::ICachedErrorMessage&, BSScript::ErrorLogger::Severity) = 0;
        virtual void ResetImpl();

        const BSFixedString sLogName;
        BSSpinLock DataLock;
        unsigned char unknown070[0x30];

    private:
        friend class BSScript::Internal::VirtualMachine;

        void PostCachedError(const BSScript::ICachedErrorMessage& aErrorFunctor, const char* aFilename, unsigned int aLineNumber, BSScript::ErrorLogger::Severity aSeverity);
        void PostCachedError(const BSScript::ICachedErrorMessage& aErrorFunctor, const char* aFilename, BSScript::ErrorLogger::Severity aSeverity);
        void PostCachedError(const BSScript::ICachedErrorMessage& aErrorFunctor, BSScript::ErrorLogger::Severity aeSeverity);
    };
}

// src: PDB 1.10.155 (the class template, the destructor, the constructors, the copy assignment, the static
// member and the union's gap at their offsets, the size, 0x8)
namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType;

        TypeInfo(BSScript::StructTypeInfo* apStructTypeInfo, bool abIsArray);
        TypeInfo(const BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructTypeInfo, bool abIsArray);
        TypeInfo(BSScript::ObjectTypeInfo* apObjTypeInfo, bool abIsArray);
        TypeInfo(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjTypeInfo, bool abIsArray);
        TypeInfo(BSScript::TypeInfo::RawType aeRawType);
        TypeInfo(const BSScript::TypeInfo& arOther, bool abIsArray);
        TypeInfo(const BSScript::TypeInfo& arOther);
        TypeInfo();
        BSScript::TypeInfo& operator=(const BSScript::TypeInfo& arOther);

        static const unsigned __int64 uiComplexTypeIsArrayFlagC;

        // uData, the union of eRawType and pComplexTypeInfo (src: PDB 1.10.155): never read here, so a gap at its offset and size
        unsigned char unknown000[0x8];
    };
}

// src: PDB 1.10.155 (class, the members, the destructor, the constructors, the copy assignment, the size, 0x10)
namespace BSScript
{
    class Variable
    {
    public:
        Variable(BSScript::Variable&& arOther);
        Variable(const BSScript::Variable& arOther);
        Variable(const BSScript::TypeInfo& arType);
        Variable();
        ~Variable();
        BSScript::Variable& operator=(const BSScript::Variable& arOther);

        BSScript::TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, parameter names, the members at
// their offsets, the size, 0xa8, gaps named by their offset)
namespace BSScript
{
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum FreezeState;
        enum StackType;
        enum State;

        Stack(const BSScript::Stack&);
        Stack(BSScript::IMemoryPagePolicy& arkPagePolicy, BSScript::IProfilePolicy* apProfilePolicy, unsigned int auiStackID, BSScript::Stack::StackType aeStackType, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind);
        ~Stack();
        BSScript::Stack& operator=(const BSScript::Stack&);

        BSScript::IMemoryPagePolicy& rkPolicy;
        BSScript::IProfilePolicy* pProfilePolicy;
        unsigned char unknown018[0x40];
        unsigned int uiFrames;
        BSScript::StackFrame* pTop;
        BSScript::Stack::State eState;
        BSScript::Stack::FreezeState eFreezeState;
        BSScript::Variable kReturnValue;
        unsigned int uiStackID;
        BSScript::Stack::StackType eStackType;
        BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> pOwningTasklet;
        BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> kCallback;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> kObjToUnbind;
        BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> kNextStack;
    };
}

// src: PDB 1.10.155 (base, the destructor, virtual slot 1, the size, 0x10)
namespace BSScript { namespace Internal
{
    class IFuncCallQuery : public BSIntrusiveRefCounted
    {
    public:
        enum CallType;

        virtual ~IFuncCallQuery();
        virtual bool GetFunctionCallInfo(BSScript::Internal::IFuncCallQuery::CallType&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSFixedString&, BSScript::Variable&, BSScrapArray<BSScript::Variable>&) const = 0;
    };
}}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and QSizeImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
protected:
    unsigned int QSizeImpl() const { return uiSize - uiFree; }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and QSize)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct, the enumeration and its enumerators, the constructors with their parameters, the
// members at their offsets, the size, 0x18)
namespace BSScript { namespace Internal
{
    struct FunctionMessage
    {
        enum Type
        {
            MSG_INVALID = 0,
            MSG_CALL = 1,
            MSG_RETURN = 2,
            MSG_MAX = 3
        };

        FunctionMessage(BSScript::Internal::FunctionMessage::Type aeType, BSScript::Stack* apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& apQuery);
        FunctionMessage(BSScript::Internal::FunctionMessage::Type aeType, BSScript::Stack* apStack);
        FunctionMessage() : eType(MSG_INVALID), pStack(), pFuncQuery() {}

        BSScript::Internal::FunctionMessage::Type eType;
        BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> pStack;
        BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
    };
}}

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
        virtual bool GetChildStructTypes(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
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
        virtual bool GetVariableValue(const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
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
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, BSScript::ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, unsigned int, BSScript::ErrorLogger::Severity) const = 0;
    };
}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 10 (overload groups in descending slot order), parameter names, the size, 0x8)
namespace BSScript
{
    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
        virtual unsigned __int64 GetBoundHandle(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool TypeCanBeBound(const BSFixedString&, unsigned __int64) = 0;
        virtual void BindObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned __int64, bool) = 0;
        virtual void HandleLoadedBinding(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned __int64, bool) = 0;
        virtual void RemoveAllBoundObjects(unsigned __int64) = 0;
        virtual void RemoveAllDiskLoadedBoundObjects(unsigned __int64) = 0;
        virtual void HandleCObjectDeletion(unsigned __int64) = 0;
        virtual void UnbindObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool InitObjectProperties(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, unsigned int, bool) = 0;
    };
}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 25 (overload groups in descending slot order), parameter names, the size, 0x8)
namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage&, const BSScript::IHandleReaderWriter&, bool) = 0;
        virtual bool LoadGame(const BSStorage&, const BSScript::IHandleReaderWriter&, bool&, bool&) = 0;
        virtual void MarkSaveInvalid(BSStorage&) = 0;
        virtual unsigned short GetSaveGameVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
        virtual unsigned __int64 GetSaveHandleForObject(const BSScript::Object*) const = 0;
        virtual void SetSaveHandleForObject(const BSScript::Object*, unsigned __int64) = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, const BSScript::TypeInfo&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForStruct(const BSScript::Struct*) const = 0;
        virtual void SetSaveHandleForStruct(const BSScript::Struct*, unsigned __int64) = 0;
        virtual bool GetObjectBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual unsigned __int64 GetSaveHandleForArray(const BSScript::Array*) const = 0;
        virtual void SetSaveHandleForArray(const BSScript::Array*, unsigned __int64) = 0;
        virtual bool GetArrayBySaveHandle(unsigned __int64, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetStackByID(unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual BSScript::Internal::WritableStringTable& GetWritableStringTable() = 0;
        virtual const BSScript::Internal::WritableStringTable& GetWritableStringTable() const = 0;
        virtual const BSScript::Internal::ReadableStringTable& GetReadableStringTable() const = 0;
        virtual BSScript::Internal::WritableTypeTable& GetWritableTypeTable() = 0;
        virtual const BSScript::Internal::WritableTypeTable& GetWritableTypeTable() const = 0;
        virtual const BSScript::Internal::ReadableTypeTable& GetReadableTypeTable() const = 0;
        virtual bool CreateEmptyTasklet(BSScript::Stack*, BSTSmartPointer<BSScript::Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount>&) = 0;
    };
}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 5 (overload groups in descending slot order), parameter names, the size, 0x8)
namespace BSScript
{
    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
        virtual void DumpRunningStacksToLog() = 0;
        virtual void DumpStackFrameToLog(unsigned int, unsigned int, bool) = 0;
        virtual void GetStackFrame(unsigned int, unsigned int, bool, BSFixedString&) = 0;
        virtual void DumpPersistenceInformationToLog(const char*, unsigned __int64) const = 0;
        virtual void DumpEventRelayInformationToLog(const char*, unsigned __int64, const BSFixedString&) const = 0;
    };
}

// src: PDB 1.10.155 (the class; the members, ProcessMessageQueue, PopNextFunctionMessage, AttemptFunctionCall and
// AttemptFunctionReturn with their parameters, the enumeration and its enumerators, the size, 0xc080, gaps named
// by their offset)
namespace BSScript { namespace Internal
{
    class VirtualMachine : public BSScript::IVirtualMachine, public BSScript::IVMObjectBindInterface, public BSScript::IVMSaveLoadInterface, public BSScript::IVMDebugInterface, private BSTEventSource<BSScript::StatsEvent>
    {
    public:
        enum FunctionCallStatus
        {
            FCS_READYONSTACK = 0,
            FCS_RETURNED = 1,
            FCS_QUEUED = 2
        };

        VirtualMachine(const BSScript::Internal::VirtualMachine&);
        VirtualMachine(BSScript::ErrorLogger& arkErrorLogger, BSScript::IMemoryPagePolicy& arkMemoryPagePolicy, BSScript::IObjectHandlePolicy& arkHandlePolicy, BSScript::ObjectBindPolicy& arkObjectBindPolicy, BSScript::IClientVM& arkClientVM, BSScript::IStackCallbackSaveInterface& arkStackCallbackSaveInterface, BSScript::IProfilePolicy* apProfilePolicy, BSScript::ISavePatcherInterface& arkSavePatcherInterface);
        BSScript::Internal::VirtualMachine& operator=(const BSScript::Internal::VirtualMachine&);

        BSScript::Internal::VirtualMachine::FunctionCallStatus AttemptFunctionCall(BSScript::Stack* apStack, const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& apQuery, bool abInScriptTasklet);
        bool AttemptFunctionReturn(BSScript::Stack* apStack, bool abPopFrame, bool abInScriptTasklet);

        static const unsigned int uiVMFunctionMsgMaxC;
        static const unsigned int uiVMSuspendStackMaxC;

        BSScript::ErrorLogger& rkErrorLogger;   // 80
        unsigned char unknown088[0x1b8];
        BSSpinLock kFuncQueueLock;              // 240
        unsigned char unknown248[0x8070];
        unsigned int uiWaitingFunctionMessages; // 82b8
        unsigned char unknown82bc[0x3a9c];
        BSSpinLock kRunningStacksLock;          // bd58
        BSTHashMap<unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kAllRunningStacks;   // bd60
        unsigned char unknownbd90[0x2f0];

    private:
        void ProcessMessageQueue(float afTimeBudget, unsigned int& aruiRunningStacksCount, unsigned int& aruiWaitingFunctionMessagesCount);
        bool PopNextFunctionMessage(BSScript::Internal::FunctionMessage& arkMessage);
    };
}}

// src: PDB 1.10.155 (class; static GetTimer and the static frequency)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 iStartTime;
    __int64 iTargetTime;
    static float fFrequencyMS;
    static float fFrequencyMSRecip;
};

// the timer frequency (BSPrecisionTimer::fFrequencyMS, src: PDB 1.10.155), which the shared map does not name
extern float BSPrecisionTimer_fFrequencyMS;

// src: PC_PDB_2019 0x1400244d0
void BSSpinLock::Lock(const char*)
{
    const unsigned int uiThreadId = GetCurrentThreadId();
    if (owningThread == uiThreadId)
    {
        _InterlockedIncrement((long*)&lockCount);
        return;
    }

    BSSafeSleep sleeper;
    while (_InterlockedCompareExchange((long*)&lockCount, 1, 0) != 0)
        sleeper.Sleep();

    owningThread = uiThreadId;
    _mm_mfence();
}

// src: PC_PDB_2019 0x142740040
void BSScript::Internal::VirtualMachine::ProcessMessageQueue(float afTimeBudget, unsigned int& aruiRunningStacksCount, unsigned int& aruiWaitingFunctionMessagesCount)
{
    AutoMemContext memContext(MC_VM_SYSTEM, false, __FILE__, __LINE__);
    const __int64 iStartTime = BSPrecisionTimer::GetTimer();
    const __int64 iBudgetTime = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTimeBudget);

    {
        BSAutoLock<BSSpinLock> autoLock(kRunningStacksLock);
        aruiRunningStacksCount = kAllRunningStacks.QSize();
    }

    BSScript::Internal::FunctionMessage kmsg;
    bool bHasFunctionMessage;

    {
        BSAutoLock<BSSpinLock> autoLock(kFuncQueueLock);
        aruiWaitingFunctionMessagesCount = uiWaitingFunctionMessages;
        bHasFunctionMessage = PopNextFunctionMessage(kmsg);
    }

    while (bHasFunctionMessage)
    {
        switch (kmsg.eType)
        {
        case BSScript::Internal::FunctionMessage::MSG_CALL:
            AttemptFunctionCall(kmsg.pStack.GetPtr(), kmsg.pFuncQuery, false);
            break;
        case BSScript::Internal::FunctionMessage::MSG_RETURN:
            AttemptFunctionReturn(kmsg.pStack.GetPtr(), true, false);
            break;
        default:
            BSScript::ErrorLogger& rErrorLogger = rkErrorLogger; // Q14: reference to the error logger, kept for the bytes (the PDB lists no such local; calling through the member directly makes the target DIFFER)
            rErrorLogger.PostCachedError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Internal Error: Unknown function message"), BSScript::ErrorLogger::ERR_ERROR);
            break;
        }

        bHasFunctionMessage = BSPrecisionTimer::GetTimer() - iStartTime <= iBudgetTime;
        if (bHasFunctionMessage)
        {
            BSAutoLock<BSSpinLock> autoLock(kFuncQueueLock);
            bHasFunctionMessage = PopNextFunctionMessage(kmsg);
        }
    }
}
