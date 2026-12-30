#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <functional>
#include <intrin.h>
#include <new>

extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
// The array copy takes the heap destination first and the scrap source second.
extern void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(void *self, const void *aOther);
// Cached error message table for the closure that captures the name and type.
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_vftable;

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned auiContext) : previous(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContext() { etMemContextS = previous; }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template<class> class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    explicit BSTSmartPointer(T *p) : ptr(p) {
        if (p)
            p->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
        if (r.ptr)
            r.ptr->IncRef();
    }
    BSTSmartPointer &operator=(const BSTSmartPointer &r) {
        if (ptr != r.ptr) {
            T *old = ptr;
            T *next = r.ptr;
            if (next)
                next->IncRef();
            ptr = next;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    __forceinline ~BSTSmartPointer() {
        T *p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
};

template <class F>
class BSTThreadScrapFunction : public std::function<F> {};

template <class T> class BSScrapArray;

namespace BSScript {

class Variable;
class ObjectTypeInfo;

class Variable {
public:
    TypeInfo VarType;
    size_t uiValue;
    Variable() : VarType(), uiValue(0) {}
    Variable(const Variable &arOther) {
        VarType.uData = 0;
        // The low word holds the raw type even when the full handle is empty.
        *reinterpret_cast<TypeInfo::RawType*>(&VarType.uData) = TypeInfo::RawType(0);
        uiValue = 0;
        Assign(arOther);
    }
    ~Variable() { Cleanup(); }
    static const Variable &QNoneValue();

private:
    void Assign(const Variable &arOther);
    void Cleanup();
};

class VariableHeapArray {
public:
    explicit VariableHeapArray(const BSScrapArray<Variable> &);
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

}  // namespace BSScript

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    __forceinline ~BSScrapArray() {
        if (data) {
            T *p = static_cast<T *>(data);
            if (size) {
                size_t remaining = size;
                do {
                    p->~T();
                    ++p;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript {

inline VariableHeapArray::VariableHeapArray(const BSScrapArray<Variable> &arOther) { BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(this, &arOther); }

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetIsEmpty() const;
};

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
};

class Object {
public:
    unsigned bConstructed : 1;
    unsigned bInitialized : 1;
    unsigned bValid : 1;
    unsigned uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo> pType;
    BSFixedString sCurrentState;
    void IncRef();
    unsigned DecRef();
    ~Object();
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};

class Stack : public BSIntrusiveRefCounted {
public:
    enum StackType { kDefault = 0 };
    ~Stack();
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IStackCallbackFunctor();
    // Slots 1 and 2 bracket failed calls. Slot 5 takes the result.
    virtual void OnStart();
    virtual void OnFailure();
    virtual void Slot3();
    virtual void Slot4();
    virtual void operator()(Variable aResult);
};

template <class T> struct TypeTraits;
template <> struct TypeTraits<BSTSmartPointer<Object> > {
    static Variable CreateVarFromValue(const BSTSmartPointer<Object> &akValue, IVirtualMachine &arVM);
};

class IVMObjectBindInterface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void UnbindObject(const BSTSmartPointer<Object> &aspObject);
};

namespace Internal {

class __declspec(novtable) LambdaVtable : public ICachedErrorMessage {
public:
    __forceinline LambdaVtable() { *reinterpret_cast<const void **>(this) = &BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_vftable; }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public LambdaVtable {
public:
    const T &fn;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const T &arFunctor) : fn(arFunctor) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class __declspec(novtable) IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    enum CallType { kMethod = 0, kStatic = 1 };
    virtual ~IFuncCallQuery();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    IFuncCallQuery() { uiRefCount = 0; }
};

class RawFuncCallQuery : public IFuncCallQuery {
public:
    CallType eCallType;
    BSTSmartPointer<ObjectTypeInfo> spObjectType;
    BSFixedString sFuncName;
    Variable kSelf;
    VariableHeapArray kArguments;
    __forceinline RawFuncCallQuery(CallType aeCallType, const BSTSmartPointer<ObjectTypeInfo> &aspObjectType,
                                   const BSFixedString &asFuncName, const Variable &akSelf,
                                   const BSScrapArray<Variable> &akArguments)
        : eCallType(aeCallType), spObjectType(aspObjectType), sFuncName(asFuncName), kSelf(akSelf),
          kArguments(akArguments) {}
    virtual ~RawFuncCallQuery();
};

struct ErrorClosure {
    const BSFixedString &aFuncName;
    const BSTSmartPointer<ObjectTypeInfo> &spobjType;
};

typedef BSTThreadScrapFunction<bool(BSScrapArray<Variable> &)> Arguments;

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
public:
    char pad[0x80 - 0x18];
    ErrorLogger &rkErrorLogger;

    bool GetMethod(const BSTSmartPointer<ObjectTypeInfo> &apObjType, const BSFixedString &asMethodName,
                   const BSFixedString &asState, BSTSmartPointer<ObjectTypeInfo> &apFoundObjType,
                   BSTSmartPointer<IFunction> &apMethod) const;
    bool QueueFunctionCall(Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &akQuery);

private:
    bool DispatchMethodCallImpl(const BSTSmartPointer<Object> &aspSelf, const BSFixedString &aFuncName,
                                const Arguments &aArguments,
                                const BSTSmartPointer<IStackCallbackFunctor> &aspCallback, bool aUnbindSelfAfterCall);
    void CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor> &akCallback,
                     const BSTSmartPointer<Object> &akObjToUnbind, BSTSmartPointer<Stack> &arNewStack);
    void CleanUpStack(Stack *apStack);
};

// src: PC_PDB_2019 0x142743640
bool VirtualMachine::DispatchMethodCallImpl(const BSTSmartPointer<Object> &aspSelf, const BSFixedString &aFuncName,
                                            const Arguments &aArguments,
                                            const BSTSmartPointer<IStackCallbackFunctor> &aspCallback,
                                            bool aUnbindSelfAfterCall) {
    bool bSuccess = false;
    if (aspCallback.ptr)
        aspCallback.ptr->OnStart();
    if (aspSelf.ptr) {
        BSTSmartPointer<ObjectTypeInfo> spobjType;
        spobjType = aspSelf.ptr->pType;
        BSTSmartPointer<ObjectTypeInfo> spobjTypeTemp;
        BSTSmartPointer<IFunction> spfuncTemp;
        if (GetMethod(spobjType, aFuncName, aspSelf.ptr->sCurrentState, spobjTypeTemp, spfuncTemp) &&
            spfuncTemp.ptr) {
            if (spfuncTemp.ptr->GetIsEmpty()) {
                if (IStackCallbackFunctor *pcallback = aspCallback.ptr)
                    (*pcallback)(Variable(Variable::QNoneValue()));
                if (aUnbindSelfAfterCall)
                    UnbindObject(aspSelf);
                bSuccess = true;
            } else {
                MemoryContext context(0x12);
                BSScrapArray<Variable> functionArguments;
                if (aArguments(functionArguments)) {
                    Variable spself = TypeTraits<BSTSmartPointer<Object> >::CreateVarFromValue(aspSelf, *this);
                    BSTSmartPointer<IFuncCallQuery> sprawFuncQuery(new RawFuncCallQuery(
                        IFuncCallQuery::kMethod, spobjType, aFuncName, spself, functionArguments));
                    BSTSmartPointer<Stack> spstack;
                    {
                        BSTSmartPointer<Stack> result;
                        CreateStack(Stack::kDefault, aspCallback,
                                    aUnbindSelfAfterCall ? aspSelf : BSTSmartPointer<Object>(), result);
                        std::swap(spstack.ptr, result.ptr);
                    }
                    Stack *&pstack = spstack.ptr;
                    if (pstack && QueueFunctionCall(pstack, sprawFuncQuery)) {
                        bSuccess = true;
                    } else {
                        ErrorClosure closure = {aFuncName, spobjType};
                        bSuccess = false;
                        ErrorLogger &logger = rkErrorLogger;
                        logger.PostCachedError(CachedErrorMessageImpl<ErrorClosure>(closure), ErrorLogger::ERR_ERROR);
                        CleanUpStack(pstack);
                    }
                }
            }
        }
    }
    if (!bSuccess) {
        if (aspCallback.ptr)
            aspCallback.ptr->OnFailure();
        if (aUnbindSelfAfterCall)
            UnbindObject(aspSelf);
    }
    return bSuccess;
}

}  // namespace Internal
}  // namespace BSScript
