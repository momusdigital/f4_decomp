#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "shared/BSStorage.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
// Q14: throw() keeps this TU in the game's no-exception frame (callees known not to throw).
__forceinline void* operator new(size_t aSize) throw()
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
// Q14: throw() exception specification, as above.
__forceinline void operator delete(void* apPtr) throw()
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141377ff0 (function name, parameter names, no locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, ...) are ours; bytes no
// member names are gaps named by their offset)

struct CallbackLock
{
    CallbackLock() throw() : owningThread(0), lockCount(0) {}

    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    __forceinline unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    __forceinline unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};


namespace BSScript
{
    class Variable;

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor() throw();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable aValue) = 0;
        virtual bool CanSave() const;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine() throw();
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    enum SeekMode;
}


template <class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static __forceinline T0* Acquire(T0* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static __forceinline void Release(T0* apPtr) throw()
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs) : pPtr(aRhs.pPtr) { T1<T0>::Acquire(pPtr); }
    BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { T1<T0>::Acquire(pPtr); }
    ~BSTSmartPointer() throw() { T1<T0>::Release(pPtr); }

    __forceinline const BSTSmartPointer<T0, T1>& operator=(T0* apRhs)
    {
        T0* pOldPtr = pPtr;
        T1<T0>::Acquire(apRhs);
        if (pOldPtr != apRhs)
            pPtr = apRhs;
        T1<T0>::Release(pOldPtr);
        return *this;
    }

    T0* pPtr;
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        enum RawType
        {
            kRawType_None = 0
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; uData.eRawType = kRawType_None; }

        union
        {
            RawType eRawType;
            void* pComplexTypeInfo;
        } uData;
    };

    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() throw();
    };
}

namespace
{
    enum StackCallbackType
    {
        NO_CALLBACK = 0,
        EVENT_CALLBACK = 1,
        LATENT_CALLBACK = 2,
        MAX_CALLBACK = 3
    };

    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() throw() : DataLock(CallbackLock()), WaitingCalls(0), ValueToReturn() {}

        virtual void CallQueued();
        virtual void CallCanceled();
        virtual void StartMultiDispatch();
        virtual void EndMultiDispatch();
        virtual void operator()(BSScript::Variable aValue);
        virtual bool CanSave() const;
        virtual StackCallbackType GetCallbackType() const = 0;
        virtual bool HasCallback() const = 0;
        virtual bool SaveImpl(BSStorage& aStorage) const = 0;
        virtual bool LoadImpl(const BSStorage& aStorage) = 0;
        virtual void CallImpl(const BSScript::Variable& aValue) = 0;

        static bool LoadAndCreate(const BSStorage& aStorage, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arspCallback);

        CallbackLock DataLock;
        unsigned int WaitingCalls;
        BSScript::Variable ValueToReturn;
    };

    class EventCallbackAdapter : public BaseCallbackAdapter
    {
    public:
        EventCallbackAdapter() throw();

        virtual StackCallbackType GetCallbackType() const;
        virtual bool HasCallback() const;
        virtual bool SaveImpl(BSStorage& aStorage) const;
        virtual bool LoadImpl(const BSStorage& aStorage);
        virtual void CallImpl(const BSScript::Variable& aValue);

        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spCallback;
    };

    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback() throw();

        virtual StackCallbackType GetCallbackType() const;
        virtual bool HasCallback() const;
        virtual bool SaveImpl(BSStorage& aStorage) const;
        virtual bool LoadImpl(const BSStorage& aStorage);
        virtual void CallImpl(const BSScript::Variable& aValue);

        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
        unsigned int StackID;
        bool ReturnAValue;
    };
}

__forceinline EventCallbackAdapter::EventCallbackAdapter() throw() : BaseCallbackAdapter(), spCallback() {}

// src: PC_PDB_2019 0x141377ff0
bool BaseCallbackAdapter::LoadAndCreate(const BSStorage& aStorage, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arspCallback)
{
    bool bResult;
    unsigned char eCallbackType;
    BaseCallbackAdapter* pCallback = 0;

    if (aStorage.Read(1, &eCallbackType) == BSStorageDefs::NONE && eCallbackType < MAX_CALLBACK)
    {
        bResult = true;
        switch (eCallbackType)
        {
        case NO_CALLBACK:
            goto done;
        case EVENT_CALLBACK:
        {
            void* memory = operator new(sizeof(EventCallbackAdapter));
            if (memory)
                pCallback = new(memory) EventCallbackAdapter();
            break;
        }
        case LATENT_CALLBACK:
        {
            BaseCallbackAdapter* pLatentCallback = new LatentCallback();
            if (!pLatentCallback)
                goto done;
            pCallback = pLatentCallback;
            break;
        }
        default:
            bResult = false;
            goto done;
        }
        if (pCallback)
        {
            unsigned int uiWaitingCalls;
            if (pCallback->LoadImpl(aStorage) && aStorage.Read(4, reinterpret_cast<unsigned char*>(&uiWaitingCalls)) == BSStorageDefs::NONE)
            {
                pCallback->WaitingCalls = uiWaitingCalls;
                bResult = true;
                BSTSmartPointerIntrusiveRefCount<BSScript::IStackCallbackFunctor>::Acquire(pCallback);
                BaseCallbackAdapter* pOldCallback = static_cast<BaseCallbackAdapter*>(arspCallback.pPtr);
                if (pOldCallback != pCallback)
                {
                    arspCallback.pPtr = pCallback;
                    pCallback = pOldCallback;
                }
                BSTSmartPointerIntrusiveRefCount<BSScript::IStackCallbackFunctor>::Release(pCallback);
            }
            else
            {
                bResult = false;
                delete pCallback;
            }
        }
    }
    else
    {
        bResult = false;
    }
done:
    return bResult;
}
