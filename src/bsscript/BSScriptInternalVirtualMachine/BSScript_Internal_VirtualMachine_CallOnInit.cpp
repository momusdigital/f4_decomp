#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSTArray_inst.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSIntrusiveRefCounted.h"

// The scrap array calls its base constructor and destructor separately. The heap array uses a single converting constructor.
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);

extern BSFixedString sOnInitEventNameC;
extern BSFixedString sEmptyStateNameC_BSScriptInternalVirtualMachine;
extern const char str_error_Unable_to_call_member_function_OnI[];
extern __declspec(thread) unsigned etMemContextS;

struct BSMemoryContextScope {
    unsigned previous;
    explicit BSMemoryContextScope(unsigned auiContext) : previous(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = previous; }
};
template <class T, template <class> class P = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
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
    // Walking to the parent replaces the pointer before taking the new reference.
    BSTSmartPointer &operator=(T *np) {
        if (np != ptr) {
            T *old = ptr;
            ptr = np;
            if (np)
                np->IncRef();
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    BSTSmartPointer &operator=(const BSTSmartPointer &r) {
        if (r.ptr != ptr) {
            T *np = r.ptr;
            T *old = ptr;
            if (np)
                np->IncRef();
            ptr = np;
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

template <class T> class BSScrapArray;

namespace BSScript {

class Variable;
class ObjectTypeInfo;

// The type starts with a full clear followed by a write to its low 32 bits.
static inline void SetType(TypeInfo &type, unsigned raw) {
    type.uData = 0;
    reinterpret_cast<unsigned &>(type.uData) = raw;
}

class Variable {
  public:
    TypeInfo VarType;
    size_t uiValue;
    Variable() {
        SetType(VarType, 0);
        uiValue = 0;
    }
    Variable(const Variable &arOther) {
        SetType(VarType, 0);
        uiValue = 0;
        Assign(arOther);
    }
    ~Variable() { Cleanup(); }

  private:
    void Assign(const Variable &arOther);
    void Cleanup();
};

// The converting constructor takes a scrap array by reference.
class VariableHeapArray : public BSTArray<Variable, BSTArrayHeapAllocator> {
  public:
    explicit VariableHeapArray(const BSScrapArray<Variable> &);
};

} // namespace BSScript

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    __forceinline ~BSScrapArray() {
        if (data) {
            T *p = static_cast<T *>(data);
            if (size)
                for (size_t n = size; n != 0; --n, ++p)
                    p->~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript {

// The converting constructor receives the destination first and the scrap array by reference.
extern void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(VariableHeapArray *self, const BSScrapArray<Variable> &arOther);

inline VariableHeapArray::VariableHeapArray(const BSScrapArray<Variable> &arOther) {
    BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(this, arOther);
}

class IFunction : public BSIntrusiveRefCounted {
  public:
    virtual ~IFunction();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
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
};

class IComplexType : public BSIntrusiveRefCounted {
  public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class ObjectTypeInfo : public IComplexType {
  public:
    virtual ~ObjectTypeInfo();
    virtual TypeInfo::RawType GetRawType() const;
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    bool GetStateFunction(const BSFixedString &asStateName, const BSFixedString &asFunctionName,
                          BSTSmartPointer<IFunction> &apFunc, bool abCheckValid) const;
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
    enum StackType { Normal, PropertyInit, Init };
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    ~Stack();
    // The final stack release calls the memory manager directly.
    static __forceinline void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted {
  public:
    virtual ~IStackCallbackFunctor();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
};

template <class T> struct TypeTraits;
template <> struct TypeTraits<BSTSmartPointer<Object>> {
    static Variable CreateVarFromValue(const BSTSmartPointer<Object> &akValue, IVirtualMachine &arVM);
};

namespace Internal {

// Construction writes only the derived vtable.
class __declspec(novtable) IFuncCallQuery : public BSIntrusiveRefCounted {
  public:
    enum CallType { kMethod = 0, kStatic = 1 };
    virtual ~IFuncCallQuery();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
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
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};

class VirtualMachine;
// CreateStack writes one owned pointer. Its caller tests the cached pointer but reads the output slot for deletion.
extern void BSScript_Internal_VirtualMachine_CreateStack(VirtualMachine *self, Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor> &akCallback,
                          const BSTSmartPointer<Object> &akObjToUnbind, Stack *&arNewStack);

class VirtualMachine : public IVirtualMachine {
  public:
    // The other interfaces and fields precede the logger at 0x80.
    char pad[0x80 - 0x10];
    ErrorLogger &rkErrorLogger;

    bool GetMethod(const BSTSmartPointer<ObjectTypeInfo> &apObjType, const BSFixedString &asMethodName,
                   const BSFixedString &asState, BSTSmartPointer<ObjectTypeInfo> &apFoundObjType,
                   BSTSmartPointer<IFunction> &apMethod) const;
    bool QueueFunctionCall(Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &akQuery);

  private:
    void CallOnInit(const BSTSmartPointer<Object> &apSelf);
    void CleanUpStack(Stack *apStack);
};

// src: PC_PDB_2019 0x142742870
void VirtualMachine::CallOnInit(const BSTSmartPointer<Object> &apSelf) {
    BSTSmartPointer<ObjectTypeInfo> pobjType;
    BSTSmartPointer<ObjectTypeInfo> pobjTemp;
    BSTSmartPointer<IFunction> pfuncTemp;
    pobjType = apSelf.ptr->pType;
    const BSFixedString &state = apSelf.ptr->sCurrentState;
    bool bFound;
    {
        BSTSmartPointer<ObjectTypeInfo> pcurrent(pobjType);
        bFound = false;
        while (pcurrent.ptr && !bFound) {
            pcurrent.ptr->GetStateFunction(state, sOnInitEventNameC, pfuncTemp, true);
            if (pfuncTemp.ptr) {
                pobjTemp = pcurrent;
                bFound = true;
            } else {
                pcurrent = pcurrent.ptr->pParentTypeInfo.ptr;
            }
        }
        if (!bFound && sEmptyStateNameC_BSScriptInternalVirtualMachine.pData != state.pData)
            bFound = GetMethod(pobjType, sOnInitEventNameC, sEmptyStateNameC_BSScriptInternalVirtualMachine, pobjTemp, pfuncTemp);
    }
    if (bFound && pfuncTemp.ptr && !pfuncTemp.ptr->IsEmpty()) {
        BSMemoryContextScope context(0x12);
        BSScrapArray<Variable> akArgs;
        Variable kvarSelf = TypeTraits<BSTSmartPointer<Object>>::CreateVarFromValue(apSelf, *this);
        RawFuncCallQuery *prawQueryInfo =
            new RawFuncCallQuery(IFuncCallQuery::kMethod, pobjType, sOnInitEventNameC, kvarSelf, akArgs);
        BSTSmartPointer<IFuncCallQuery> spQuery(prawQueryInfo);
        Stack *newStack = 0;
        BSScript_Internal_VirtualMachine_CreateStack(this, Stack::Init, BSTSmartPointer<IStackCallbackFunctor>(), BSTSmartPointer<Object>(), newStack);
        // Queue and cleanup share the cached stack. Final destruction reads the owning slot after the decrement.
        struct PendingStack {
            Stack *stack;

            void Release(Stack *const &owner) const {
                if (stack && stack->DecRef() == 0) {
                    Stack *released = owner;
                    released->~Stack();
                    Stack::operator delete(released);
                }
            }
        };
        PendingStack pstack = {newStack};
        if (!pstack.stack || !QueueFunctionCall(pstack.stack, spQuery)) {
            char swarningText[1024];
            BSsprintf(swarningText, sizeof(swarningText), str_error_Unable_to_call_member_function_OnI, pobjType.ptr->sName.QString());
            ErrorLogger &logger = rkErrorLogger;
            // The temporary message dies before the failed stack is cleaned up.
            logger.PostCachedError(CachedErrorMessageImpl<char *>(swarningText), ErrorLogger::ERR_ERROR);
            CleanUpStack(pstack.stack);
        }
        pstack.Release(newStack);
    } else {
        apSelf.ptr->bInitialized = 1;
    }
}

} // namespace Internal
} // namespace BSScript
