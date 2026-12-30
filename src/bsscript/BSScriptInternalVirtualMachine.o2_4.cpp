// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <functional>
#include <intrin.h>
#include "BSTEventSink.h"
#include "BSTEventSource.h"

// @f4 0x142736470  bsscript/BSScriptInternalVirtualMachine.cpp:3794
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_VirtualMachine_DispatchStaticCall {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void* AllocateDefaultAlignedBytes(size_t size);

void BSFixedString_ctor(BSFixedString* string);
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString& source);
void BSFixedString_dtor(BSFixedString* string);

enum MEM_CONTEXT { kScriptDispatch = 18 };

extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    const MEM_CONTEXT previousContext;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object && object->DecRef() == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Policy::Acquire(pPtr);
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Policy::Acquire(other.pPtr);
    }

    ~BSTSmartPointer() { Policy::Release(pPtr); }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    template <class U, class OtherAllocator>
    BSTArray(const BSTArray<U, OtherAllocator>& other);

    ~BSTArray()
    {
        T* elements = static_cast<T*>(this->data);
        if (elements) {
            if (this->size != 0) {
                size_t remaining = this->size;
                do {
                    elements->~T();
                    ++elements;
                } while (--remaining != 0);
            }

            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class Signature>
class BSTThreadScrapFunction : public std::function<Signature> {};

namespace BSScript {

class Variable {
    union TypeInfo {
        uint64_t bits;
        unsigned int rawType;

        TypeInfo() : bits(0) { rawType = 0; }
    };

public:
    Variable() : value(0) {}
    Variable(const Variable& other) : value(0) { Assign(other); }
    ~Variable() { Cleanup(); }
    static const Variable& QNoneValue();

private:
    void Assign(const Variable& other);
    void Cleanup();

    TypeInfo type;
    uint64_t value;
};

} // namespace BSScript

class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&references); }
    unsigned int DecRef() { return _InterlockedDecrement(&references); }

protected:
    BSIntrusiveRefCounted() : references(0) {}

private:
    long references;
};

namespace BSScript {

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual unsigned int GetReturnType() const = 0;
    virtual unsigned int GetParamCount() const = 0;
    virtual void GetParam(unsigned int, BSFixedString&) const = 0;
    virtual unsigned int GetStackFrameSize() const = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;
    virtual bool GetIsEmpty() const = 0;
};

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    bool GetStaticFunction(const BSFixedString& name, BSTSmartPointer<IFunction>& function, bool searchParents) const;
};

class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

class Stack : public BSIntrusiveRefCounted {
public:
    enum StackType { kNormal };

    ~Stack();
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IStackCallbackFunctor();
    virtual void OnDispatch() = 0;
    virtual void OnDispatchFailed() = 0;
    virtual bool CanSave() const = 0;
    virtual bool Save() const = 0;
    virtual void operator()(Variable result) = 0;
};

class ICachedErrorMessage;
struct CachedErrorMessageVTable;
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message);

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

protected:
    const CachedErrorMessageVTable* messageVTable;
};

namespace Internal { class VirtualMachine; }

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };

private:
    friend class Internal::VirtualMachine;
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    enum CallType { kMember, kStatic };

    virtual ~IFuncCallQuery();
    virtual bool GetFunction() const = 0;

};

class RawFuncCallQuery : public IFuncCallQuery {
    struct FunctionName {
        explicit FunctionName(const BSFixedString& source) { BSFixedString_ctor_2(&value, source); }
        ~FunctionName() { BSFixedString_dtor(&value); }
        BSFixedString value;
    };

public:
    RawFuncCallQuery(CallType type, const BSTSmartPointer<ObjectTypeInfo>& objectType,
        const BSFixedString& functionName, const Variable& self, const BSScrapArray<Variable>& arguments)
        : callType(type), objectType(objectType), name(functionName), self(self), arguments(arguments)
    {}

    ~RawFuncCallQuery();
    bool GetFunction() const;

    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

private:
    CallType callType;
    BSTSmartPointer<ObjectTypeInfo> objectType;
    FunctionName name;
    Variable self;
    BSTArray<Variable> arguments;
};

extern const CachedErrorMessageVTable BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_vftable;

struct StaticCallErrorFormatter {
    const BSFixedString& functionName;
    const BSFixedString& objectName;
};

template <class Formatter>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const Formatter& format, const CachedErrorMessageVTable& table)
    {
        messageVTable = &table;
        formatter = &format;
        BSFixedString_ctor(&message);
    }

    ~CachedErrorMessageImpl() { BSFixedString_dtor(&message); }

private:
    const Formatter* formatter;
    BSFixedString message;
};

} // namespace Internal

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback() = 0;
    virtual void TraceStack() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void SetOverstressed(bool) = 0;
    virtual bool RegisterObjectType(unsigned int, const char*) = 0;
    virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo>&) = 0;
    virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo>&) = 0;
};

class IVMObjectBindInterface { public: virtual ~IVMObjectBindInterface(); };
class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
class IVMDebugInterface { public: virtual ~IVMDebugInterface(); };
struct StatsEvent;

} // namespace BSScript



namespace BSScript {
namespace Internal {

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface,
    public IVMSaveLoadInterface, public IVMDebugInterface, public BSTEventSource<StatsEvent> {
public:
    virtual bool DispatchStaticCall(const BSFixedString& aObjName, const BSFixedString& aFuncName,
        const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& aArguments,
        const BSTSmartPointer<IStackCallbackFunctor>& aspCallback) throw();

    bool QueueFunctionCall(Stack* stack, const BSTSmartPointer<IFuncCallQuery>& query);

private:
    __declspec(noalias) void CreateStack(Stack::StackType type, const BSTSmartPointer<IStackCallbackFunctor>& callback,
        const BSTSmartPointer<Object>& self, BSTSmartPointer<Stack>& stack);
    void CleanUpStack(Stack* stack);

    ErrorLogger& rkErrorLogger;
};

// src: PC_PDB_2019 0x142736470
bool VirtualMachine::DispatchStaticCall(const BSFixedString& aObjName, const BSFixedString& aFuncName,
    const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& aArguments,
    const BSTSmartPointer<IStackCallbackFunctor>& aspCallback) throw()
{
    bool dispatched = false;
    BSTSmartPointer<ObjectTypeInfo> spobjectType;

    if (aspCallback.get())
        aspCallback->OnDispatch();

    if (GetScriptObjectType(aObjName, spobjectType)) {
        AutoMemContext allocationContext(kScriptDispatch);
        BSTSmartPointer<IFunction> spfuncTemp;

        if (spobjectType->GetStaticFunction(aFuncName, spfuncTemp, true) && spfuncTemp.get()) {
            if (spfuncTemp->GetIsEmpty()) {
                if (aspCallback.get())
                    (*aspCallback.get())(Variable::QNoneValue());

                dispatched = true;
            } else {
                BSScrapArray<Variable> functionArguments;
                if (aArguments(functionArguments)) {
                    Variable selfNone;
                    BSTSmartPointer<IFuncCallQuery> sprawFuncQuery(
                        new RawFuncCallQuery(IFuncCallQuery::kStatic, spobjectType, aFuncName, selfNone, functionArguments));
                    BSTSmartPointer<Stack> spstack;
                    CreateStack(Stack::kNormal, aspCallback, BSTSmartPointer<Object>(), spstack);

                    if (spstack.get() && QueueFunctionCall(spstack.get(), sprawFuncQuery)) {
                        dispatched = true;
                    } else {
                        {
                            dispatched = false;
                            const StaticCallErrorFormatter names = {aFuncName, aObjName};
                            ErrorLogger& logger = rkErrorLogger;
                            CachedErrorMessageImpl<StaticCallErrorFormatter> error(names, BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_vftable);
                            logger.PostCachedError(error, ErrorLogger::kError);
                        }
                        CleanUpStack(spstack.get());
                    }
                }
            }
        }
    }

    if (!dispatched && aspCallback.get())
        aspCallback->OnDispatchFailed();

    return dispatched;
}

} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_DispatchStaticCall
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
