#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x1400030d0: the engine's global new over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_VM_TYPES = 0x15
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code. The
// thread's present context is etMemContextS in the PDB: the shared Setting header declares it as a thread-local word
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, its member and QString; the kit's BSFixedString.h is flag-only and
// declares no member, so this private stand-in carries the PDB's)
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

// BSFixedString::QEmptyString in the 1.10.155 PDB (src: PC_PDB_2019 for the name BSShaderDataEmptyPath, the shared map's name for
// it): the function and its function-local static `empty` bind under that name
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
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

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr, the constructors, the destructor, the
// assignments and the dereference, with their parameters)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefCountPolicy<T>::Acquire(apObject); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        if (apRhs != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor and Clear with its body as
// the template defines it, and its parameter)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

namespace BSScript
{
    class IFunction;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Stack;
    class StackFrame;

    class ErrorLogger;

    namespace Internal
    {
        class VirtualMachine;
    }

    class IComplexType;

    // src: PDB 1.10.155 (class TypeInfo, its enumeration; the size, 0x8, the union at 0 left as a gap)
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

        unsigned char unknown000[0x8];
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual slots; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class IFunction, its base, virtual slots and the size, 0x10)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        enum CallResult;
        enum FunctionType;

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual TypeInfo GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam(unsigned int, BSFixedString&, TypeInfo&) const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual FunctionType GetFunctionType() const = 0;
        virtual unsigned int GetUserFlags() const = 0;
        virtual const BSFixedString& GetDocString() const = 0;
        virtual void InsertLocals(StackFrame&) const = 0;
        virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>&, ErrorLogger&,
                                Internal::VirtualMachine&, bool) const = 0;
        virtual const BSFixedString& GetSourceFilename() const = 0;
        virtual bool TranslateIPToLineNumber(unsigned int, unsigned int&) const = 0;
        virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString&) const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool) = 0;
    };

    class StackFrame;

    // src: PDB 1.10.155 (class Variable, its members and destructor, and its private Cleanup; the size, 0x10)
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Cleanup();
    };

    // src: PDB 1.10.155 (class PropertyGroupInfo, its base, members and destructor; the size, 0x38)
    class PropertyGroupInfo : public BSIntrusiveRefCounted
    {
    public:
        ~PropertyGroupInfo() {}

        BSFixedString sGroupName;
        BSFixedString sDocString;
        unsigned int uiUserFlags;
        BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
    };

    // src: PDB 1.10.155 (class PropertyTypeInfo, its nested enumeration and members; the size, 0x40)
    class PropertyTypeInfo
    {
    public:
        enum Permissions
        {
            NONE = 0,
            READ_ONLY = 1,
            WRITE_ONLY = 2,
            READ_WRITE = 3
        };

        ~PropertyTypeInfo() {}

        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        Permissions ePermissions;
        uint8_t unknown01c[4];
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members, the nested structs and enumeration, the methods
    // QValid, QLinked, the Q accessors and Clear; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        enum ParentTraversalOrder
        {
            PARENTS_FIRST = 0,
            THIS_TYPE_ONLY = 1,
            PARENTS_LAST = 2
        };

        // src: PDB 1.10.155 (class UserFlagInfo, its member and destructor; the size, 0x8)
        class UserFlagInfo
        {
        public:
            ~UserFlagInfo()
            {
                // the low bit of uiData is the set-on-object flag (QSetOnObject), the rest is the name's pooled string: clear the flag, then release the string
                uiData &= ~1ULL;
                reinterpret_cast<BSFixedString*>(this)->~BSFixedString();
            }

            unsigned __int64 uiData;
        };

        // src: PDB 1.10.155 (struct VariableInfo, its members; the size, 0x18)
        struct VariableInfo
        {
            ~VariableInfo() {}

            BSFixedString name;
            TypeInfo type;
            bool isConst;
            uint8_t unknown011[7];
        };

        // src: PDB 1.10.155 (struct InitialValueInfo, its members; the size, 0x18)
        struct InitialValueInfo
        {
            ~InitialValueInfo() {}

            unsigned int uiVariableIndex;
            uint8_t unknown004[4];
            Variable initialValue;
        };

        // src: PDB 1.10.155 (struct PropertyInfo, its members; the size, 0x48)
        struct PropertyInfo
        {
            ~PropertyInfo() {}

            BSFixedString name;
            PropertyTypeInfo info;
        };

        // src: PDB 1.10.155 (struct NamedStateInfo, its members; the size, 0x10)
        struct NamedStateInfo
        {
            ~NamedStateInfo() {}

            const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QMemberFunctions() const
            {
                return reinterpret_cast<const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                    this + uiMemberFunctionOffset);
            }

            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QMemberFunctions()
            {
                return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                    reinterpret_cast<char*>(this) + uiMemberFunctionOffset);
            }

            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
        };

        // src: PDB 1.10.155 (struct UnlinkedNativeFunction, its members and constructor; the size, 0x10)
        struct UnlinkedNativeFunction
        {
            UnlinkedNativeFunction(UnlinkedNativeFunction* apNext, IFunction* apFunc) : pNext(apNext), spFunc(apFunc) {}

            UnlinkedNativeFunction* pNext;
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> spFunc;
        };

        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool QLinked() const { return eLinkedValid == LINKED_VALID; }
        bool QValid() const { return eLinkedValid == LINKED_INVALID || eLinkedValid == LINKED_VALID; }

        void Clear(bool abForReload);

        UserFlagInfo* QUserFlags()
        {
            return reinterpret_cast<UserFlagInfo*>(pData);
        }
        const UserFlagInfo* QUserFlags() const;

        VariableInfo* QVariables()
        {
            return reinterpret_cast<VariableInfo*>(reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo));
        }
        const VariableInfo* QVariables() const;

        InitialValueInfo* QInitialValues()
        {
            return reinterpret_cast<InitialValueInfo*>(reinterpret_cast<char*>(pData) +
                                                       uiUserFlagCount * sizeof(UserFlagInfo) +
                                                       uiVariableCount * sizeof(VariableInfo));
        }
        const InitialValueInfo* QInitialValues() const;

        PropertyInfo* QProperties()
        {
            return reinterpret_cast<PropertyInfo*>(reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                                                   uiVariableCount * sizeof(VariableInfo) +
                                                   uiInitialValueCount * sizeof(InitialValueInfo));
        }
        const PropertyInfo* QProperties() const;

        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QStaticFunctions()
        {
            return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                uiPropertyCount * sizeof(PropertyInfo));
        }
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QStaticFunctions() const;

        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QEmptyStateMemberFunctions()
        {
            return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                uiPropertyCount * sizeof(PropertyInfo) +
                uiStaticFunctionCount * sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>));
        }
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QEmptyStateMemberFunctions() const;

        NamedStateInfo* QNamedStates()
        {
            return reinterpret_cast<NamedStateInfo*>(reinterpret_cast<char*>(pData) +
                                                     uiUserFlagCount * sizeof(UserFlagInfo) +
                                                     uiVariableCount * sizeof(VariableInfo) +
                                                     uiInitialValueCount * sizeof(InitialValueInfo) +
                                                     uiPropertyCount * sizeof(PropertyInfo) +
                                                     uiStaticFunctionCount *
                                                         sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                                                     uiEmptyStateMemberFunctionCount *
                                                         sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>));
        }
        const NamedStateInfo* QNamedStates() const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

// src: PC_PDB_2019 0x1426f4a20
void ObjectTypeInfo::Clear(bool abForReload)
{
    AutoMemContext memContext(MC_VM_TYPES, false, __FILE__, __LINE__);

    if (QValid())
    {
        UnlinkedNativeFunction* pUnlinkedFunctions = 0;

        for (UserFlagInfo* pUserFlag = QUserFlags(), *pEndUserFlags = pUserFlag + uiUserFlagCount; pUserFlag < pEndUserFlags; ++pUserFlag)
            pUserFlag->~UserFlagInfo();

        for (VariableInfo* pVariable = QVariables(), *pEndVariables = pVariable + uiVariableCount; pVariable < pEndVariables; ++pVariable)
            pVariable->~VariableInfo();

        for (InitialValueInfo* pInitialValue = QInitialValues(), *pEndInitialValues = pInitialValue + uiInitialValueCount; pInitialValue < pEndInitialValues; ++pInitialValue)
            pInitialValue->~InitialValueInfo();

        for (PropertyInfo* pProperty = QProperties(), *pEndProperties = pProperty + uiPropertyCount; pProperty < pEndProperties; ++pProperty)
            pProperty->~PropertyInfo();

        for (BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* pStaticFunction = QStaticFunctions(),
             *pEndStaticFunctions = pStaticFunction + uiStaticFunctionCount;
             pStaticFunction < pEndStaticFunctions; ++pStaticFunction)
        {
            if (abForReload && pStaticFunction->GetPtr()->GetIsNative())
                pUnlinkedFunctions = new UnlinkedNativeFunction(pUnlinkedFunctions, pStaticFunction->GetPtr());
            pStaticFunction->~BSTSmartPointer();
        }

        for (BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* pEmptyStateMemberFunction =
                 QEmptyStateMemberFunctions(),
             *pEndEmptyStateMemberFunctions = pEmptyStateMemberFunction + uiEmptyStateMemberFunctionCount;
             pEmptyStateMemberFunction < pEndEmptyStateMemberFunctions; ++pEmptyStateMemberFunction)
        {
            if (abForReload && pEmptyStateMemberFunction->GetPtr()->GetIsNative())
                pUnlinkedFunctions = new UnlinkedNativeFunction(pUnlinkedFunctions, pEmptyStateMemberFunction->GetPtr());
            pEmptyStateMemberFunction->~BSTSmartPointer();
        }

        for (NamedStateInfo* pNamedState = QNamedStates(),
             *pEndNamedStates = pNamedState + uiNamedStateCount;
             pNamedState < pEndNamedStates; ++pNamedState)
        {
            for (BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* pMemberFunction =
                     pNamedState->QMemberFunctions(),
                 *pEndMemberFunctions = pMemberFunction + pNamedState->uiMemberFunctionCount;
                 pMemberFunction < pEndMemberFunctions; ++pMemberFunction)
            {
                if (abForReload && pMemberFunction->GetPtr()->GetIsNative())
                    pUnlinkedFunctions = new UnlinkedNativeFunction(pUnlinkedFunctions, pMemberFunction->GetPtr());
                pMemberFunction->~BSTSmartPointer();
            }
            pNamedState->~NamedStateInfo();
        }

        void* pAllocatedData = pData; // Q14: a copy of pData for the Deallocate call, kept for the bytes (the PDB lists no such local; Deallocate(pData, false) written straight makes the target DIFFER)
        MemoryManager::Instance().Deallocate(pAllocatedData, false);
        pData = pUnlinkedFunctions;
    }
    else if (!abForReload)
    {
        UnlinkedNativeFunction* pUnlinkedFunction = reinterpret_cast<UnlinkedNativeFunction*>(pData);
        while (pUnlinkedFunction)
        {
            UnlinkedNativeFunction* pNext = pUnlinkedFunction->pNext;
            delete pUnlinkedFunction;
            pUnlinkedFunction = pNext;
        }
        pData = 0;
    }

    sDocString = BSShaderDataEmptyPath();
    eLinkedValid = NOT_LINKED;
    uiUserFlagCount = 0;
    uiVariableCount = 0;
    uiVariableUserFlagCount = 0;
    uiInitialValueCount = 0;
    uiPropertyCount = 0;
    uiStaticFunctionCount = 0;
    uiEmptyStateMemberFunctionCount = 0;
    uiNamedStateCount = 0;
    uiInitialState = 0;
    kPropertyGroups.Clear(true);

    if (!abForReload)
    {
        sName = BSShaderDataEmptyPath();
        pParentTypeInfo = 0;
    }
}
}
