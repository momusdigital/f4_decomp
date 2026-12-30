#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <intrin.h>

inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// The small array keeps N elements in place before it moves to the heap.
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace BSScript
{
    class IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    namespace Internal
    {
        class CodeTasklet;
    }

    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo() { uiRawType = 0; eRawType = kNone; }

        union
        {
            RawType eRawType;
            uint64_t uiRawType;
        };
    };

    class Variable
    {
    public:
        Variable(const Variable& aOther) : uiValue(0) { Assign(aOther); }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Assign(const Variable& aOther);
    };

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28(Variable akValue);
    };

    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual void UnknownVirtual38();
        virtual void UnknownVirtual40(const BSTSmartPointer<Object>& akObject);
    };

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum State
        {
        };

        void SetState(State aeState, IVMObjectBindInterface& akVMBindInterface);


        enum FreezeState
        {
        };

        enum StackType
        {
        };

        struct MemoryPageData
        {
            uint64_t uiUnknown00;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
        };

        IMemoryPagePolicy& rkPolicy;
        IProfilePolicy* pProfilePolicy;
        BSTSmallArray<MemoryPageData, 3> kPages;
        unsigned int uiFrames;
        StackFrame* pTop;
        State eState;
        FreezeState eFreezeState;
        Variable kReturnValue;
        unsigned int uiStackID;
        StackType eStackType;
        BSTSmartPointer<Internal::CodeTasklet> pOwningTasklet;
        BSTSmartPointer<IStackCallbackFunctor> kCallback;
        BSTSmartPointer<Object> kObjToUnbind;
        BSTSmartPointer<Stack> kNextStack;
    };
}

// src: PC_PDB_2019 0x142703f00
void BSScript::Stack::SetState(State aeState, IVMObjectBindInterface& akVMBindInterface)
{
    eState = aeState;
    if (aeState == 1)
    {
        if (kCallback)
        {
            kCallback->UnknownVirtual28(kReturnValue);
            kCallback = 0;
        }
        if (kObjToUnbind)
        {
            akVMBindInterface.UnknownVirtual40(kObjToUnbind);
            kObjToUnbind = 0;
        }
    }
}
