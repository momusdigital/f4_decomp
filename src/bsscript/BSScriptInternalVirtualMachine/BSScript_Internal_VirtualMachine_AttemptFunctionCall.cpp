#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

extern __declspec(thread) unsigned etMemContextS;
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;
extern void atexit_BSScript_Variable_QNoneValue_noneVar();

class BSMemoryContextScope {
    unsigned previous;

  public:
    BSMemoryContextScope(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~BSMemoryContextScope() { etMemContextS = previous; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    ~BSScrapArray() {
        T *items = static_cast<T *>(this->QBuffer());
        if (items) {
            const unsigned count = this->size;
            for (unsigned i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSScript {
class Stack;
class StackFrame;
namespace Internal {
class IFuncCallQuery;
}
}
template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static unsigned DecRef(T *ptr) {
        return _InterlockedExchangeAdd(reinterpret_cast<long *>(&ptr->uiRefCount), -1) - 1;
    }
};
template <class T, template <class> class Policy> class BSTSmartPointer {
  public:
    T *pPtr;
    T *operator->() const { return pPtr; }
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T *ptr) : pPtr(ptr) {
        if (ptr)
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
    }
    __forceinline ~BSTSmartPointer() {
        T *ptr = pPtr;
        if (ptr) {
            if (!Policy<T>::DecRef(ptr))
                delete ptr;
        }
    }
};

template <> class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSScript::Object *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
    __forceinline ~BSTSmartPointer();
};

namespace BSScript {
typedef BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> TypePtr;
typedef BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> FunctionPtr;
typedef BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> StackPtr;
typedef BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> QueryPtr;

class IFunction : public BSIntrusiveRefCounted {
  public:
    enum CallResult { Completed, InProgress, Suspended, Retry, Failed };
    virtual ~IFunction();
    virtual const BSFixedString &GetName() const = 0;
    virtual const BSFixedString &GetObjectTypeName() const = 0;
    virtual const BSFixedString &GetStateName() const = 0;
    virtual TypeInfo GetReturnType() const = 0;
    virtual unsigned GetParamCount() const = 0;
    virtual void GetParam(unsigned, BSFixedString &, TypeInfo &) const = 0;
    virtual unsigned GetStackFrameSize() const = 0;
    virtual bool IsNative() const = 0;
    virtual bool IsStatic() const = 0;
    virtual bool IsEmpty() const = 0;
    virtual unsigned GetFunctionType() const = 0;
    virtual unsigned GetUserFlags() const = 0;
    virtual const BSFixedString &GetDocString() const = 0;
    virtual void InsertLocals(StackFrame &) const = 0;
    virtual CallResult Call(const StackPtr &, ErrorLogger &, Internal::VirtualMachine &, bool) const = 0;
    virtual const BSFixedString &GetSourceFilename() const = 0;
    virtual bool TranslateIPToLineNumber(unsigned, unsigned &) const = 0;
    virtual bool GetVarNameForStackIndex(unsigned, BSFixedString &) const = 0;
    virtual bool CanBeCalledFromTasklets() const = 0;
};

class IComplexType : public BSIntrusiveRefCounted {
  public:
    virtual ~IComplexType();
};
class ObjectTypeInfo : public IComplexType {
  public:
    virtual ~ObjectTypeInfo();
    bool GetStaticFunction(const BSFixedString &, FunctionPtr &, bool) const;
};
class Object {
  public:
    unsigned bConstructed : 1;
    unsigned bInitialized : 1;
    unsigned bValid : 1;
    unsigned uiRemainingPropsToInit : 29;
    bool IsConstructed() const { return bConstructed != 0; }
    bool IsValid() const { return bValid != 0; }
    bool IsInitialized() const { return bInitialized != 0; }
    TypePtr pType;
    BSFixedString sCurrentState;
    unsigned DecRef();
    ~Object();
    void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }

  private:
    friend class Internal::VirtualMachine;
    bool TryLockForRunning(Stack *);
    void UnlockForRunning(Stack *);
};
}
inline BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer() {
    BSScript::Object *obj = pPtr;
    if (obj && !obj->DecRef())
        delete obj;
}

namespace BSScript {
class Variable {
  public:
    union {
        TypeInfo VarType;
        TypeInfo::RawType rawType;
    };
    uint64_t uiValue;
    Variable() {
        VarType.uData = 0;
        rawType = static_cast<TypeInfo::RawType>(0);
        uiValue = 0;
    }
    ~Variable() { Cleanup(); }
    Variable(const Variable &other) {
        VarType.uData = 0;
        uiValue = 0;
        rawType = static_cast<TypeInfo::RawType>(0);
        Assign(other);
    }

  private:
    friend class Internal::VirtualMachine;
    void Cleanup();
    void Assign(const Variable &);

  public:
    const ObjectPtr &AsObjectReference() const;
    void FromObject(const ObjectPtr &, const TypePtr &);
};
class PropertyTypeInfo {
  public:
    BSFixedString sParentObjName, sPropertyName;
    TypeInfo kType;
    unsigned ePermissions;
    FunctionPtr kGetFunction, kSetFunction;
    unsigned uiAutoVarIndex, uiUserFlags;
    BSFixedString sDocString;
    PropertyTypeInfo();
    void GetGetFunction(FunctionPtr &) const;
    void GetSetFunction(FunctionPtr &) const;
};

class StackFrame {
  public:
    Stack &rkParent;
    StackFrame *pPreviousFrame;
    FunctionPtr pOwningFunction;
    TypePtr pOwningObjectType;
    unsigned uiIP;
    Variable kSelf;
    unsigned uiSize;
    bool bInstructionsValid;
};
struct IVMSaveLoadInterface {
    virtual ~IVMSaveLoadInterface();
};
struct IVMDebugInterface {
    virtual ~IVMDebugInterface();
};
struct IVMObjectBindInterface {
    virtual ~IVMObjectBindInterface();
};
struct IMemoryPagePolicy {
    virtual ~IMemoryPagePolicy();
    virtual unsigned GetPageSize() const = 0;
    virtual unsigned GetMaxStackDepth() const = 0;
};
namespace Internal {
class IFuncCallQuery : public BSIntrusiveRefCounted {
  public:
    enum CallType { Method, Static, PropertyGet, PropertySet };
    virtual ~IFuncCallQuery();
    virtual bool GetFunctionCallInfo(CallType &, TypePtr &, BSFixedString &, Variable &,
                                     BSScrapArray<Variable> &) const = 0;
};
}
class Stack : public BSIntrusiveRefCounted {
  public:
    IMemoryPagePolicy &rkPolicy;
    class IProfilePolicy *pProfilePolicy;
    struct MemoryPageData {
        struct MemoryPage *pPage;
        unsigned uiAvailableMemoryInBytes;
    };
    BSTArray<MemoryPageData, BSTSmallArrayHeapAllocator<48>> kPages;
    unsigned uiFrames;
    unsigned GetFrameCount() const { return uiFrames; }
    StackFrame *pTop;
    enum State {
        Running,
        Finished,
        WaitingOnMemory,
        WaitingOnLatentFunction,
        WaitingForCall,
        WaitingForReturn,
        WaitingForReturnNoPop,
        WaitingOnRetry,
        RetryCall
    };
    State eState;
    unsigned eFreezeState;
    Variable kReturnValue;
    unsigned uiStackID;
    enum StackType { Normal, PropertyInit, Init } eStackType;
    enum PushResult { Pushed, PushFailed, OutOfMemory };
    void SetState(State, IVMObjectBindInterface &);
    bool PopFrame();
    PushResult PushFrame(const FunctionPtr &, const TypePtr &, const Variable &, const BSScrapArray<Variable> &);
    ~Stack();
    void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
}
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
namespace BSScript {
static inline const Variable &EmptyVariable() {
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        unsigned initialized = BSScript_Variable_QNoneValue_local_static_guard | 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        BSScript_Variable_QNoneValue_local_static_guard = initialized;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}
namespace Internal {
// The signature check takes the function by reference and updates the argument array.
extern bool ValidateSignatureAndFixupNones(const FunctionPtr &, BSScrapArray<Variable> &, char *, unsigned);
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_vftable;
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_vftable;
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_vftable, *BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_vftable;

struct StackError {
    Stack *&stack;
};
struct ObjectError {
    const TypePtr &type;
    const BSFixedString &name;
    Stack *&stack;
};
struct InstanceError {
    const BSFixedString &name;
    Stack *&stack;
};
struct LookupError {
    const BSFixedString &name;
    const TypePtr &type;
    Stack *&stack;
};
struct AccessorError {
    IFuncCallQuery::CallType &call;
    const BSFixedString &name;
    const TypePtr &type;
    Stack *&stack;
};
struct SignatureError {
    Stack *&stack;
    const char (&errors)[1024];
};

// Each formatter reads the captured references in its own order.
template <class T> class __declspec(novtable) CachedErrorMessageImpl : public ICachedErrorMessage {
    const T &Message;
    BSFixedString sCachedValue;
    // The formatter table replaces the base table before the cached string is constructed.
    const T &Bind(const void **table, const T &args) {
        *reinterpret_cast<const void ***>(this) = table;
        return args;
    }

  public:
    CachedErrorMessageImpl(const void **table, const T &args) : Message(Bind(table, args)) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       public BSTEventSource<StatsEvent> {
    ErrorLogger &rkErrorLogger;
    IMemoryPagePolicy &rkMemoryPagePolicy;
    bool SuspendStack(Stack *, const QueryPtr &);

  public:
    bool QueueFunctionCall(Stack *, const QueryPtr &);
    bool AttemptFunctionReturn(Stack *, bool, bool);
    bool GetProperty(const TypePtr &, const char *, TypePtr &, PropertyTypeInfo &) const;
    bool GetMethod(const TypePtr &, const BSFixedString &, const BSFixedString &, TypePtr &, FunctionPtr &) const;
    enum FunctionCallStatus { Running, Returned, Waiting };
    FunctionCallStatus AttemptFunctionCall(Stack *, const QueryPtr &, bool);
};

// src: PC_PDB_2019 0x14273e810
VirtualMachine::FunctionCallStatus VirtualMachine::AttemptFunctionCall(Stack *apStack, const QueryPtr &apQuery,
                                                                       bool abInScriptTasklet) {
    BSMemoryContextScope memoryContext(0x12);
    bool proceed = true;
    bool fail = false;
    bool unlockOnError = false;
    FunctionCallStatus status = Waiting;
    IFuncCallQuery::CallType ecallType = IFuncCallQuery::Method;
    TypePtr pobjType;
    BSFixedString sfuncName;
    Variable kself;
    ObjectPtr pself;
    BSScrapArray<Variable> kargs;
    if (!apStack || !apQuery.pPtr ||
        !apQuery.pPtr->GetFunctionCallInfo(ecallType, pobjType, sfuncName, kself, kargs)) {
        {
            StackError context = {apStack};
            ErrorLogger &logger = rkErrorLogger;
            CachedErrorMessageImpl<StackError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_vftable, context);
            logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
        }
        fail = true;
        proceed = false;
    } else if (apStack->GetFrameCount() >= rkMemoryPagePolicy.GetMaxStackDepth()) {
        {
            StackError context = {apStack};
            ErrorLogger &logger = rkErrorLogger;
            CachedErrorMessageImpl<StackError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_vftable, context);
            logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
        }
        fail = true;
        proceed = false;
    } else {
        pself = kself.AsObjectReference();
        if (pself.pPtr) {
            if (!pself.pPtr->IsValid()) {
                {
                    ObjectError context = {pobjType, sfuncName, apStack};
                    ErrorLogger &logger = rkErrorLogger;
                    CachedErrorMessageImpl<ObjectError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_vftable, context);
                    logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                }
                fail = true;
                proceed = false;
            } else if (!pself.pPtr->IsConstructed() ||
                       (!pself.pPtr->IsInitialized() && apStack->eStackType != Stack::PropertyInit &&
                        apStack->eStackType != Stack::Init)) {
                if (apStack->pTop) {
                    Variable kprevSelf;
                    kprevSelf.Assign(apStack->pTop->kSelf);
                    Object *previous = kprevSelf.AsObjectReference().pPtr;
                    if (previous)
                        previous->UnlockForRunning(apStack);
                }
                if (abInScriptTasklet)
                    QueueFunctionCall(apStack, apQuery);
                else if (SuspendStack(apStack, apQuery))
                    apStack->SetState(Stack::WaitingForCall, *this);
                else
                    fail = true;
                proceed = false;
            }
        } else if (ecallType != IFuncCallQuery::Static) {
            {
                InstanceError context = {sfuncName, apStack};
                ErrorLogger &logger = rkErrorLogger;
                CachedErrorMessageImpl<InstanceError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_vftable, context);
                logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
            }
            fail = true;
            proceed = false;
        }
    }

    if (proceed) {
        bool locked;
        // Release the previous receiver before resolving a member on the new one.
        {
            StackFrame *frame = apStack->pTop;
            Variable kprevSelf;
            if (frame)
                kprevSelf.Assign(frame->kSelf);
            Object *previous = kprevSelf.AsObjectReference().pPtr;
            Stack *stack = apStack;
            locked = false;
            if (pself.pPtr != previous) {
                if (previous)
                    previous->UnlockForRunning(stack);
                if (pself.pPtr) {
                    if (pself.pPtr->TryLockForRunning(stack))
                        locked = true;
                    else {
                        if (abInScriptTasklet)
                            QueueFunctionCall(apStack, apQuery);
                        else if (SuspendStack(apStack, apQuery))
                            apStack->SetState(Stack::WaitingForCall, *this);
                        else
                            fail = true;
                        proceed = false;
                    }
                }
            }
        }

        if (proceed) {
            FunctionPtr pfunc;
            switch (ecallType) {
            case IFuncCallQuery::Method: {
                TypePtr pfuncOwningType;
                if (GetMethod(pobjType, sfuncName, pself.pPtr->sCurrentState, pfuncOwningType, pfunc))
                    kself.FromObject(pself, pfuncOwningType);
                else {
                    {
                        LookupError context = {sfuncName, pobjType, apStack};
                        ErrorLogger &logger = rkErrorLogger;
                        CachedErrorMessageImpl<LookupError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_vftable, context);
                        logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                    }
                    proceed = false;
                    fail = true;
                }
                break;
            }
            case IFuncCallQuery::Static:
                pobjType.pPtr->GetStaticFunction(sfuncName, pfunc, true);
                if (!pfunc.pPtr) {
                    {
                        LookupError context = {sfuncName, pobjType, apStack};
                        ErrorLogger &logger = rkErrorLogger;
                        CachedErrorMessageImpl<LookupError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_vftable, context);
                        logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                    }
                    proceed = false;
                    fail = true;
                }
                break;
            case IFuncCallQuery::PropertyGet:
            case IFuncCallQuery::PropertySet: {
                TypePtr ppropOwningType;
                PropertyTypeInfo kpropInfo;
                const char *name = sfuncName.QString();
                if (GetProperty(pobjType, name, ppropOwningType, kpropInfo)) {
                    kself.FromObject(pself, ppropOwningType);
                    if (ecallType == IFuncCallQuery::PropertyGet)
                        kpropInfo.GetGetFunction(pfunc);
                    else
                        kpropInfo.GetSetFunction(pfunc);
                    if (!pfunc.pPtr) {
                        {
                            AccessorError context = {ecallType, sfuncName, pobjType, apStack};
                            ErrorLogger &logger = rkErrorLogger;
                            CachedErrorMessageImpl<AccessorError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_vftable, context);
                            logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                        }
                        proceed = false;
                        fail = true;
                    }
                } else {
                    {
                        LookupError context = {sfuncName, pobjType, apStack};
                        ErrorLogger &logger = rkErrorLogger;
                        CachedErrorMessageImpl<LookupError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_vftable, context);
                        logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                    }
                    proceed = false;
                    fail = true;
                }
                break;
            }
            }
            if (proceed) {
                if (abInScriptTasklet && !pfunc.pPtr->CanBeCalledFromTasklets()) {
                    QueueFunctionCall(apStack, apQuery);
                    if (locked && pself.pPtr)
                        pself.pPtr->UnlockForRunning(apStack);
                } else {
                    char serrors[1024];
                    if (ValidateSignatureAndFixupNones(pfunc, kargs, serrors, sizeof(serrors))) {
                        if (*serrors) {
                            {
                                SignatureError context = {apStack, serrors};
                                ErrorLogger &logger = rkErrorLogger;
                                CachedErrorMessageImpl<SignatureError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_vftable, context);
                                logger.PostCachedError(message, ErrorLogger::ERR_WARNING);
                            }
                        }
                        Stack::PushResult pushed = apStack->PushFrame(pfunc, pobjType, kself, kargs);
                        if (pushed == Stack::OutOfMemory) {
                            if (SuspendStack(apStack, apQuery)) {
                                apStack->SetState(Stack::WaitingOnMemory, *this);
                                if (locked && pself.pPtr)
                                    pself.pPtr->UnlockForRunning(apStack);
                            } else
                                fail = true;
                        } else if (pushed == Stack::PushFailed) {
                            {
                                ObjectError context = {pobjType, sfuncName, apStack};
                                ErrorLogger &logger = rkErrorLogger;
                                CachedErrorMessageImpl<ObjectError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_vftable, context);
                                logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                            }
                            fail = true;
                        } else {
                            IFunction::CallResult result =
                                pfunc->Call(StackPtr(apStack), rkErrorLogger, *this, abInScriptTasklet);
                            if (result == IFunction::Retry) {
                                apStack->PopFrame();
                                if (locked && pself.pPtr)
                                    pself.pPtr->UnlockForRunning(apStack);
                                if (SuspendStack(apStack, apQuery))
                                    apStack->SetState(Stack::RetryCall, *this);
                                else {
                                    {
                                        ObjectError context = {pobjType, sfuncName, apStack};
                                        ErrorLogger &logger = rkErrorLogger;
                                        CachedErrorMessageImpl<ObjectError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_vftable, context);
                                        logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                                    }
                                    fail = true;
                                }
                            } else if (result == IFunction::Failed) {
                                apStack->PopFrame();
                                fail = true;
                            } else if (result == IFunction::Completed) {
                                if (AttemptFunctionReturn(apStack, true, abInScriptTasklet))
                                    status = Returned;
                            } else {
                                status = result == IFunction::InProgress ? Running : Waiting;
                            }
                        }
                    } else {
                        {
                            SignatureError context = {apStack, serrors};
                            ErrorLogger &logger = rkErrorLogger;
                            CachedErrorMessageImpl<SignatureError> message(&BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_vftable, context);
                            logger.PostCachedError(message, ErrorLogger::ERR_ERROR);
                        }
                        fail = true;
                    }
                }
            }
        }
        // A failed call releases only a lock acquired for this receiver.
        unlockOnError = locked;
    }
    if (fail && apStack) {
        if (unlockOnError && pself.pPtr)
            pself.pPtr->UnlockForRunning(apStack);
        apStack->kReturnValue.Assign(EmptyVariable());
        status = AttemptFunctionReturn(apStack, false, abInScriptTasklet) ? Returned : Waiting;
    }
    return status;
}
}
}
