#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

extern __declspec(thread) unsigned etMemContextS;
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;
extern void atexit_BSScript_Variable_QNoneValue_noneVar();
extern const char str_Unable_to_resume_function_missing_taskle[];

class BSMemoryContextScope {
    unsigned previous;

  public:
    BSMemoryContextScope(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~BSMemoryContextScope() { etMemContextS = previous; }
};

template <class T, template <class> class Policy> class BSTSmartPointer {
  public:
    T *pPtr;
};
namespace BSScript {
namespace Internal {
class VirtualMachine;
}
class Stack;
class ObjectTypeInfo : public BSIntrusiveRefCounted {
  public:
    virtual ~ObjectTypeInfo();
};
}
template <> class BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSScript::ObjectTypeInfo *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    void RetainInitialType(BSScript::ObjectTypeInfo *type) {
        if (type) {
            pPtr = type;
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
        }
    }
    ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(reinterpret_cast<long *>(&pPtr->uiRefCount)))
            delete pPtr;
    }
};
namespace BSScript {
class Object {
  public:
    bool FinishPropertyInit() {
        if (uiRemainingPropsToInit)
            --uiRemainingPropsToInit;
        return !uiRemainingPropsToInit;
    }
    bool IsInitialized() const { return bInitialized != 0; }
    unsigned bConstructed : 1;
    unsigned bInitialized : 1;
    unsigned bValid : 1;
    unsigned uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;

  private:
    friend class Internal::VirtualMachine;
    bool TryLockForRunning(Stack *);
    void UnlockForRunning(Stack *);
};
typedef BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
class Variable {
  public:
    union {
        TypeInfo VarType;
        TypeInfo::RawType rawType;
    };
    unsigned __int64 uiValue;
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
class StackFrame {
  public:
    Stack &rkParent;
    StackFrame *pPreviousFrame;
    void *pOwningFunction;
    ObjectTypeInfo *pOwningObjectType;
    unsigned uiIP;
    Variable kSelf;
};
struct IVMObjectBindInterface {
    virtual ~IVMObjectBindInterface();
};
namespace Internal {
class IFuncCallQuery : public BSIntrusiveRefCounted {
  public:
    virtual ~IFuncCallQuery();
};
class CodeTasklet {
  public:
    char taskContext[0x28];
    unsigned eResumeReason;
};
}
class Stack : public BSIntrusiveRefCounted {
  public:
    ~Stack();
    static void operator delete(void *memory) { MemoryManager::Instance().Deallocate(memory, false); }
    char pageState[0x54];
    unsigned uiFrames;
    StackFrame *pTop;
    enum State {
        Running,
        Finished,
        WaitingOnMemory,
        WaitingOnLatentFunction,
        WaitingForCall,
        WaitingForReturn,
        WaitingForReturnNoPop
    };
    State eState;
    unsigned eFreezeState;
    Variable kReturnValue;
    unsigned uiStackID;
    enum StackType { Normal, PropertyInit, Init } eStackType;
    Internal::CodeTasklet *pOwningTasklet;
    void SetState(State, IVMObjectBindInterface &);
    StackFrame *GetTopFrame() const { return pTop; }
    bool PopFrame();
};
void FormatError(Stack *, const char *, ErrorLogger::Severity, char *, unsigned);
namespace Internal {
template <> class CachedErrorMessageImpl<char *> : public ICachedErrorMessage {
    char *Message;
    BSFixedString sCachedValue;

  public:
    explicit CachedErrorMessageImpl(char *text) : Message(text) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
}
template <> class BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> {
    BSScript::Internal::IFuncCallQuery *pPtr;

  public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer() {
        BSScript::Internal::IFuncCallQuery *old = pPtr;
        if (old && !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
            delete old;
    }
};
namespace BSScript {
namespace Internal {
typedef BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> QueryPtr;
struct StackRef {
    Stack *pPtr;
    StackRef(Stack *stack) : pPtr(stack) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    StackRef(const StackRef &other) : pPtr(other.pPtr) {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
    }
    ~StackRef() {
        Stack *old = pPtr;
        if (old && !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
            delete old;
    }
};
struct SuspendedStack {
    StackRef pStack;
    QueryPtr pFuncCallQuery;
    SuspendedStack(Stack *stack, const QueryPtr &query) : pStack(stack), pFuncCallQuery(query) {}
};
class SuspendQueue {
  public:
    virtual ~SuspendQueue();
    virtual bool Push(const SuspendedStack &);
};
typedef BSTArray<SuspendedStack, BSTArrayHeapAllocator> Overflow;
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
  public:
    char policies[0x68];
    ErrorLogger &rkErrorLogger;
    char stackStorage[0xbd30 - 0x88];
    BSSpinLock kSuspendQueueLock;
    SuspendQueue *pStacksToResume;
    Overflow *pStacksToResumeOverflow;
    SuspendQueue *pStacksToSuspend;
    Overflow *pStacksToSuspendOverflow;

  public:
    bool QueueReturn(Stack *);

  private:
    void CleanUpStack(Stack *);
    void CallOnInit(const ObjectPtr &);

  public:
    void PushTask(CodeTasklet *);
    bool AttemptFunctionReturn(Stack *, bool, bool);
};

static inline void AppendSuspendedStack(Overflow *overflow, const SuspendedStack &item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(overflow);
    unsigned index = overflow->AddUninitialized(allocator, overflow->capacity, sizeof(SuspendedStack));
    new (static_cast<SuspendedStack *>(overflow->data) + index) SuspendedStack(item);
}

// The first argument is the machine that owns the suspend queue.
// @f4-second-body 0x142741d00
bool BSScript_Internal_VirtualMachine_SuspendStack(VirtualMachine *self, Stack *apStack, const QueryPtr &apQuery) {
    BSMemoryContextScope memoryContext(0x12);
    BSAutoLock<BSSpinLock> lock(self->kSuspendQueueLock);
    bool result = self->pStacksToSuspend->Push(SuspendedStack(apStack, apQuery));
    if (!result) {
        AppendSuspendedStack(self->pStacksToSuspendOverflow, SuspendedStack(apStack, apQuery));
        result = true;
    }
    return result;
}

// src: PC_PDB_2019 0x14273f680
bool VirtualMachine::AttemptFunctionReturn(Stack *apStack, bool abPopFrame, bool abInScriptTasklet) {
    BSMemoryContextScope memoryContext(0x12);
    StackFrame *current = abPopFrame ? apStack->GetTopFrame() : 0;
    Variable kself(current ? current->kSelf : EmptyVariable());
    const ObjectPtr &oldObject = kself.AsObjectReference();
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> type;
    if (oldObject.pPtr)
        type.RetainInitialType(oldObject.pPtr->pType.pPtr);
    StackFrame *parent = abPopFrame && current ? current->pPreviousFrame : apStack->pTop;
    Variable kprevSelf;
    if (parent)
        kprevSelf.Assign(parent->kSelf);
    const ObjectPtr &parentObject = kprevSelf.AsObjectReference();
    if (parentObject.pPtr && !parentObject.pPtr->IsInitialized() &&
        apStack->eStackType != Stack::PropertyInit && apStack->eStackType != Stack::Init) {
        if (!abInScriptTasklet) {
            if (BSScript_Internal_VirtualMachine_SuspendStack(this, apStack, QueryPtr())) {
                if (abPopFrame)
                    apStack->SetState(Stack::WaitingForReturn, *this);
                else
                    apStack->SetState(Stack::WaitingForReturnNoPop, *this);
            } else {
                // Both suspension failures clear the return value before queuing it.
                goto failReturn;
            }
        } else {
            QueueReturn(apStack);
            return false;
        }
        return false;
    }
    if (parentObject.pPtr != oldObject.pPtr) {
        if (oldObject.pPtr)
            oldObject.pPtr->UnlockForRunning(apStack);
        if (parentObject.pPtr && !parentObject.pPtr->TryLockForRunning(apStack)) {
            if (!abInScriptTasklet) {
                if (BSScript_Internal_VirtualMachine_SuspendStack(this, apStack, QueryPtr())) {
                    if (abPopFrame)
                        apStack->SetState(Stack::WaitingForReturn, *this);
                    else
                        apStack->SetState(Stack::WaitingForReturnNoPop, *this);
                } else {
                    // Both suspension failures clear the return value before queuing it.
                    goto failReturn;
                }
            } else {
                QueueReturn(apStack);
                return false;
            }
            return false;
        }
    }
    if (abPopFrame)
        apStack->PopFrame();
    if (!apStack->uiFrames) {
        apStack->SetState(Stack::Finished, *this);
        Stack::StackType stackType = apStack->eStackType;
        CleanUpStack(apStack);
        if (oldObject.pPtr) {
            if (stackType == Stack::PropertyInit && oldObject.pPtr->uiRemainingPropsToInit > 0) {
                if (oldObject.pPtr->FinishPropertyInit())
                    CallOnInit(oldObject);
            } else if (stackType == Stack::Init) {
                oldObject.pPtr->bInitialized = true;
            }
        }
    } else if (apStack->pOwningTasklet) {
        if (abInScriptTasklet)
            return true;
        else {
            CodeTasklet *tasklet = apStack->pOwningTasklet;
            tasklet->eResumeReason = 3;
            PushTask(tasklet);
        }
    } else {
        char serrorString[1024];
        FormatError(apStack, str_Unable_to_resume_function_missing_taskle, ErrorLogger::ERR_ERROR, serrorString, sizeof(serrorString));
        ErrorLogger &logger = rkErrorLogger;
        logger.PostCachedError(CachedErrorMessageImpl<char *>(serrorString), ErrorLogger::ERR_ERROR);
        // Without a tasklet the pending return has to be queued with an empty value.
        goto failReturn;
    }
    return false;
failReturn:
    apStack->kReturnValue.Assign(EmptyVariable());
    QueueReturn(apStack);
    return false;
}
}
}
