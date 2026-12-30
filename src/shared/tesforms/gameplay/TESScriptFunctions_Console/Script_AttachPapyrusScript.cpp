#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"

#include <functional>
#include <intrin.h>
#include <memory>
#include <type_traits>
#include "types/ScrapHeap.h"

// src: PDB 1.10.155. Intrusive ownership calls the pointed-to object's reference-count operations.
template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }

    static bool Release(T* object)
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0;
    }
};

// src: PDB 1.10.155. The intrusive pointer to a Papyrus object uses its own reference count.
namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();
        void IncRef();

        static void operator delete(void* object)
        {
            MemoryManager::Instance().Deallocate(object, false);
        }
    };

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
    };
}

template<>
struct BSTSmartPointerIntrusiveRefCount<BSScript::Object>
{
    static void Acquire(BSScript::Object* object) { object->IncRef(); }
    static bool Release(BSScript::Object* object) { return object->DecRef() == 0; }
};

// src: PDB 1.10.155. Smart pointer layout and intrusive reference-count policy.
template<class T, template<class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(0)
    {
        if (other.pPtr)
        {
            pPtr = other.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }

    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && RefCountPolicy<T>::Release(object))
            delete object;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    // src: PDB 1.10.155. Handle policy slots through GetHandleForObject.
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int type, unsigned __int64 handle) const = 0;
        virtual bool GetHandleType(unsigned __int64 handle, unsigned int& type) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 handle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 handle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 handle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int type, const void* object) const = 0;
    };

    // src: PC_PDB_2019 0x1426e3bc0
    class ObjectBindPolicy
    {
    public:
        void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& object,
                        unsigned __int64 handle);
    };

    // src: PC_PDB_2019 0x1426fcec0
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arguments);
}


// src: PDB 1.10.155. The callable stores an allocator for the thread's scrap heap.
template<class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T>
{
public:
    template<class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template<class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}

    T* allocate(size_t count)
    {
        return static_cast<T*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(
            count * sizeof(T), __alignof(T)));
    }

    void deallocate(T* memory, size_t)
    {
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(memory);
    }
};

// src: PDB 1.10.155. A function whose out-of-line callable storage uses the scrap allocator.
template<class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction(F* function)
        : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), function)
    {
    }
};

// src: PDB 1.10.155 for GameVM and pImpl.
class GameVM
{
public:
    std::aligned_storage<0xb0, 8>::type stateBeforeImplementation;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pImpl;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PC_PDB_2019 0x141262e90
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: PC_PDB_2019 0x1404e37d0 and 0x140528220
class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool AttachPapyrusScript(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset) throw();
};

// src: PC_PDB_2019 0x140528220
bool Script::AttachPapyrusScript(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                 ScriptLocals* apScriptLocals, float&, unsigned int& auiOffset) throw()
{
    bool attached = false;
    char papyrusScriptName[512];
    char papyrusFunctionName[512];
    papyrusScriptName[0] = '\0';
    papyrusFunctionName[0] = '\0';

    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                        apScript, apScriptLocals, papyrusScriptName, papyrusFunctionName))
    {
        if (apRefObject && papyrusScriptName[0])
        {
            BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> vm(BSTSingletonSDMBase_pinstanceS_GameVM->pImpl);
            BSScript::IObjectHandlePolicy& handlePolicy = vm->GetObjectHandlePolicy();
            BSScript::ObjectBindPolicy& bindPolicy = vm->GetObjectBindPolicy();
            unsigned __int64 handle = handlePolicy.GetHandleForObject(apRefObject->cFormType, apRefObject);

            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spobject;
            if (apRefObject ? vm->CreateObject(BSFixedString(papyrusScriptName), spobject) : false)
            {
                bindPolicy.BindObject(spobject, handle);
                if (papyrusFunctionName[0])
                {
                    bool dispatched;
                    {
                        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> arguments(
                            BSScript::ZeroFunctionArguments);
                        BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> callback;
                        dispatched = vm->DispatchMethodCall(spobject, BSFixedString(papyrusFunctionName),
                                                            arguments, callback);
                    }
                    if (dispatched)
                        attached = true;
                    else
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not make function call");
                }
                else
                    attached = true;
            }
            else
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not create papyrus object");
        }
        else
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No reference selected");
    }
    else
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not parse parameters");

    return attached;
}
