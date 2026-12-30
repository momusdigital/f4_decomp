#include <new>
// src: PC_PDB_2019 0x140533770
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include "types/ScrapHeap.h"

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(0)
    {
        if (arspOther.pPtr) {
            T* p = arspOther.pPtr;
            const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(p))->IncRef();
            pPtr = p;
        }
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(p))->DecRef() == 0)
            p->DeleteThis(1);
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};


namespace BSContainer {
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class FuncBase
{
public:
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void DeleteThis(bool abDealloc);
};

extern const void* const std_Func_impl_vftable_lambda_de5fa4cf[];

namespace BSScript {
class IFunction;
class Object;
class ObjectTypeInfo;
}

struct ForEachBoundLambda
{
    BSFixedString* pFunctionName;
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>* pspFunction;
    bool* pbFoundMultiple;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* pspObject;

    __forceinline ForEachBoundLambda(BSFixedString& aFunctionName,
                                     BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& aspFunction,
                                     bool& abMultiple,
                                     BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspObject)
        : pFunctionName(&aFunctionName), pspFunction(&aspFunction), pbFoundMultiple(&abMultiple), pspObject(&aspObject)
    {
    }
};

struct __declspec(novtable) ForEachBoundLambdaHead
{
    __forceinline ForEachBoundLambdaHead(const void* const* apVtable) : pVtable(apVtable) {}
    const void* const* pVtable;
};

struct __declspec(novtable) ForEachBoundLambdaImpl : public ForEachBoundLambdaHead
{
    __forceinline ForEachBoundLambdaImpl(const void* const* apVtable, const ForEachBoundLambda& aLambda)
        : ForEachBoundLambdaHead(apVtable), kLambda(aLambda) {}
    ForEachBoundLambda kLambda;
};

class BSTThreadScrapFunctionStub
{
public:
    __forceinline BSTThreadScrapFunctionStub(const ForEachBoundLambda& aLambda)
    {
        void* pMem = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(0x30, 8);
        ForEachBoundLambdaImpl* pObj;
        if (pMem) {
            pObj = static_cast<ForEachBoundLambdaImpl*>(pMem); const void* const** apVt[1] = { &pObj->pVtable }; *apVt[0] = std_Func_impl_vftable_lambda_de5fa4cf; pObj->kLambda = aLambda;
        } else {
            pObj = 0;
        }
        pImpl = reinterpret_cast<FuncBase*>(pObj);
    }

    __forceinline ~BSTThreadScrapFunctionStub()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<FuncBase*>(storage));
    }

    unsigned char storage[0x18];
    FuncBase* pImpl;
};

namespace BSScript {

struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 ahHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiTypeID) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class IComplexType : public BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    enum RawType { RT_NONE = 0 };
    virtual RawType GetRawType() const = 0;
};

class ObjectTypeInfo : public IComplexType
{
public:
    bool GetStaticFunction(const BSFixedString& asName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc, bool abCheckValid) const;

    uint8_t _Do_call[0x48];
};

class Object
{
public:
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;
    uint8_t unknown02C[0x4];
};

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual bool GetScriptObjectType(unsigned int auiTypeID, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspObjectTypeInfo) = 0;
    virtual bool GetScriptObjectType(const BSFixedString& arScriptName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspObjectTypeInfo) = 0;
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void ForEachBoundObject(unsigned __int64 ahHandle, const BSTThreadScrapFunctionStub& arFunctor) = 0;
    virtual bool FindBoundObject(unsigned __int64 ahHandle, const char* apScriptName, bool abToLoad, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arspObject, bool abFailOnMissing) const = 0;
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
};

} // namespace BSScript

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Global_function_call_must_have_a_script[];
extern const char str_Script_s_does_not_contain_a_global_funct[];
extern const char str_Found_multiple_scripts_containing_functi[];
extern const char str_No_script_attached_to_object_contains_a[];
extern const char str_Function_s_not_found_on_script_s_attache[];

bool GetFunctionFromPapyrusObject(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObjType,
                   const BSFixedString& asFunction,
                   BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& arpFunction)
{
    const BSScript::ObjectTypeInfo* pInfo = apObjType.pPtr;
    unsigned int uiLimit = asFunction.QLength();
    while (pInfo) {
        for (unsigned int i = 0; i < uiLimit; ++i) {
            if (pInfo->GetStaticFunction(asFunction, arpFunction, (i & 1) != 0) && arpFunction.GetPtr() != 0)
                return true;
            if (pInfo->GetStaticFunction(asFunction, arpFunction, (i & 2) != 0) && arpFunction.GetPtr() != 0)
                return true;
            if (pInfo->GetStaticFunction(asFunction, arpFunction, (i & 4) != 0) && arpFunction.GetPtr() != 0)
                return true;
        }
        pInfo = pInfo->GetRawType() ? pInfo : 0;
    }
    return false;
}

struct Z0 { ~Z0() {} };

// src: PC_PDB_2019 0x140533770
bool PapyrusStringToFunction(const unsigned __int64 aTargetCObj, const char* const apScriptAndFunctionName, BSScript::IVirtualMachine& arVM,
                   BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arspObject,
                   BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& arspFunction)
{
    bool bResult = false;
    BSFixedString scriptName;
    BSFixedString functionName;

    scriptName = BSShaderDataEmptyPath();
    functionName << apScriptAndFunctionName;

    const char* separator = strchr(apScriptAndFunctionName, '.');
    if (separator) {
        unsigned int length = static_cast<unsigned int>(strlen(apScriptAndFunctionName)) + 1;
        MemoryManager::AutoScrapBuffer buffer(length, 8);
        char* copy = static_cast<char*>(buffer.pPtr);
        strcpy_s(copy, length, apScriptAndFunctionName);
        copy[separator - apScriptAndFunctionName] = '\0';
        scriptName << copy;
        functionName << separator + 1;
    }

    if (aTargetCObj == arVM.GetObjectHandlePolicy().EmptyHandle()) {
        if (scriptName.QLength() == 0) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Global_function_call_must_have_a_script);
        } else {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> sptype;
            if (arVM.GetScriptObjectType(scriptName, sptype) && sptype.GetPtr() != 0) {
                if (sptype->GetStaticFunction(functionName, arspFunction, true) && arspFunction.GetPtr() != 0) {
                    bResult = true;
                } else {
                    bResult = false;
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Script_s_does_not_contain_a_global_funct, scriptName.QString(), functionName.QString());
                }
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Unknown script %s", scriptName.QString());
            }
        }
    } else if (scriptName.QLength() == 0 && (Z0(), true)) {
        bool foundMultiple = false;
        arVM.ForEachBoundObject(aTargetCObj, BSTThreadScrapFunctionStub(ForEachBoundLambda(functionName, arspFunction, foundMultiple, arspObject)));
        if (foundMultiple) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Found_multiple_scripts_containing_functi, functionName.QString());
        } else if (arspObject.GetPtr() == 0) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_script_attached_to_object_contains_a, functionName.QString());
        } else {
            bResult = true;
        }
    } else {
        const char* pScript = scriptName.QString();
        if (arVM.FindBoundObject(aTargetCObj, pScript, true, arspObject, false) && arspObject.GetPtr() != 0) {
            BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ptype(arspObject->pType);
            if (GetFunctionFromPapyrusObject(ptype, functionName, arspFunction) && arspFunction.GetPtr() != 0) {
                bResult = true;
            } else {
                bResult = false;
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Function_s_not_found_on_script_s_attache, functionName.QString(), scriptName.QString());
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No script named %s is attached to the object", scriptName.QString());
        }
    }
    return bResult;
}
