#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include "BSTEventSink.h"
#include "types/BSTObjectArenaScrapAlloc.h"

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

// src: PC_PDB_2019 0x14054bd20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names of the stand-in types)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members and the methods used)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apText);
    ~BSFixedString();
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
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (members, the constructors, the destructor and the accessors)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { TPolicy::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { TPolicy::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { TPolicy::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            TPolicy::Release(pPtr);
            pPtr = arOther.pPtr;
            TPolicy::Acquire(pPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace BSContainer
{
    // src: PDB 1.10.155 (enumerators and values)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class PropertyTypeInfo;
    class TypeInfo;
    class Variable;

    // src: PDB 1.10.155 (the enumeration and its values)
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

        TypeInfo();
        TypeInfo(RawType aeRawType);

        RawType GetRawType() const;
        __forceinline RawType GetRawTypeInline() const;
        IComplexType* QComplexTypePtr() const;
        bool QIsArrayType() const;

        static bool IsArrayType(RawType aeType)
        {
            return aeType >= ARRAY_OBJECT && aeType <= ARRAY_STRUCT;
        }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (base, the destructor, virtual slots 0 and 1, the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    class Object;

    inline TypeInfo::TypeInfo() { uData.pComplexTypeInfo = 0; }

    inline TypeInfo::TypeInfo(RawType aeRawType) { uData.pComplexTypeInfo = 0; uData.eRawType = aeRawType; }

    __forceinline TypeInfo::RawType TypeInfo::GetRawTypeInline() const
    {
        if (static_cast<unsigned int>(uData.eRawType) < ARRAY_TYPE_MAX)
            return uData.eRawType;
        IComplexType* pComplex = QComplexTypePtr();
        unsigned int bArray = QIsArrayType() ? 1 : 0;
        return static_cast<RawType>(pComplex->GetRawType() + (bArray ? ARRAY_TYPE_START : 0));
    }

    inline IComplexType* TypeInfo::QComplexTypePtr() const
    {
        if (static_cast<unsigned int>(uData.eRawType) < ARRAY_TYPE_MAX)
            return 0;
        if (QIsArrayType())
            return reinterpret_cast<IComplexType*>(reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & ~1ULL);
        return uData.pComplexTypeInfo;
    }

    inline bool TypeInfo::QIsArrayType() const
    {
        return IsArrayType(uData.eRawType) || (static_cast<unsigned int>(uData.eRawType) >= ARRAY_TYPE_MAX && (reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & 1) != 0);
    }

    // src: PDB 1.10.155 (members at their offsets, the destructor, IncRef and DecRef, the size, 0x30)
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        unsigned char unknown000[0x8];
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
        unsigned int unknown02C;
    };

    // src: PDB 1.10.155 (base, the methods used, the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool HasProperty(const BSFixedString& arName, bool abRecurse) const;
        PropertyTypeInfo GetProperty(const BSFixedString& arName, bool abRecurse) const;

        unsigned char unknown010[0x48];
    };

    // src: PDB 1.10.155 (base, the destructor)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
    };

    class IStackCallbackFunctor;

    // src: PDB 1.10.155 (base, the destructor, the size, 0x10)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
    };

    // src: PDB 1.10.155 (members at their offsets, the methods used, the size, 0x10)
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
        ~Variable() { Cleanup(); }

        const TypeInfo& QType() const { return VarType; }
        __forceinline void FromInt(int aiValue)
        {
            if (QType().GetRawType() == TypeInfo::INT)
                uiValue = static_cast<unsigned int>(aiValue);
        }
        __forceinline void FromFloat(float afValue)
        {
            if (QType().GetRawType() == TypeInfo::FLOAT)
                uiValue = *reinterpret_cast<unsigned int*>(&afValue);
        }
        __forceinline void FromBool(bool abValue)
        {
            if (QType().GetRawType() == TypeInfo::BOOL)
                uiValue = abValue ? 1 : 0;
        }
        void FromString(const BSFixedString& arValue);
        void Cleanup();

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (the nested enumeration and its values)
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

        PropertyTypeInfo();

        TypeInfo QType() const { return kType; }

        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        Permissions ePermissions;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    class IVirtualMachine;
}

namespace BSScript
{
    class Array;
    class ILoader;
    class ITypeLinkedCallback;
    class BoundScript;
    class ErrorLogger;
    class ICachedErrorMessage;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class ObjectBindPolicy;
    class Struct;
    class StructTypeInfo;
    struct LogEvent;
    struct StatsEvent;
}

template <class T0> struct BSTScatterTableDefaultHashPolicy;
template <class T0> class BSScrapArray;
template <class T0, class T1, int I2> class BSTObjectArena;
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSet;
template <class T0> class BSTThreadScrapFunction;

namespace BSJobs
{
    class JobList;
}

// src: PDB 1.10.155 (base, the destructor, virtual slots 0 to 35, the size, 0x10)
namespace BSScript
{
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
        virtual bool GetChildStructTypes(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, Variable>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const TypeInfo&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl (Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const Variable&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
    };
}

namespace
{

    template <class T>
    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        const T& arVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback);

    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        const BSFixedString& arVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::STRING);
        var.FromString(arVal);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        int aiVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::INT);
        var.FromInt(aiVal);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    __forceinline void PackAndSet(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        float afVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::FLOAT);
        var.FromFloat(afVal);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    __forceinline void PackAndSetDouble(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        double adVal,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::FLOAT);
        var.FromFloat(static_cast<float>(adVal));
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }
    __forceinline void PackAndSetBool(
        BSScript::IVirtualMachine* apVM,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arObj,
        const BSFixedString& arName,
        int aiCmp,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback)
    {
        BSScript::Variable var(BSScript::TypeInfo::BOOL);
        var.FromBool(aiCmp != 0);
        const char* pName = arName.QString();
        apVM->SetPropertyValue(arObj, pName, var, arCallback);
    }

    // src: PDB 1.10.155 (members at their offsets, the size, 0x18)
    class SetPapyrusVarFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BSScript::Object* apObj) const;

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;
        BSFixedString strVar;
        const char* pValue;
    };

    // src: PC_PDB_2019 0x14054bd20
    BSContainer::ForEachResult SetPapyrusVarFunctor::operator()(BSScript::Object* apObj) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pCurrentObj(apObj);
        BSScript::ObjectTypeInfo* pRawType = apObj->pType.GetPtr();
        if (pRawType)
        {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pTypeInfo(pRawType);
            const BSFixedString& rVar = strVar;
            if (pTypeInfo->HasProperty(rVar, true))
            {
                BSScript::PropertyTypeInfo proptypeinfo = pTypeInfo->GetProperty(rVar, true);
                result = BSContainer::Stop;
                switch (proptypeinfo.kType.GetRawTypeInline())
                {
                case BSScript::TypeInfo::STRING:
                    PackAndSet(pvm.GetPtr(), pCurrentObj, rVar, BSFixedString(pValue), BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
                    break;
                case BSScript::TypeInfo::INT:
                    PackAndSet(pvm.GetPtr(), pCurrentObj, rVar, atoi(pValue), BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
                    break;
                case BSScript::TypeInfo::FLOAT:
                    {
                        BSScript::IVirtualMachine* pVM = pvm.GetPtr();
                        BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCb;
                        float fValue = static_cast<float>(atof(pValue));
                        BSScript::Variable var(BSScript::TypeInfo::FLOAT);
                        var.FromFloat(fValue);
                        const char* pName = rVar.QString();
                        pVM->SetPropertyValue(pCurrentObj, pName, var, pCb);
                    }
                    break;
                case BSScript::TypeInfo::BOOL:
                    PackAndSetBool(pvm.GetPtr(), pCurrentObj, rVar, _stricmp("false", pValue), BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
                    break;
                }
            }
        }
        return result;
    }
}
