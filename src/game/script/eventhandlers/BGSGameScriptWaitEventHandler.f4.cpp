// Functions of game/script/eventhandlers/BGSGameScriptWaitEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "types/ScrapHeap.h"
#include "types/TESSleepStartEvent.h"

// @f4 0x14147fa60  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:103
namespace ns_GameScript_WaitEventHandler_ProcessEvent_TESWaitStartEvent {
// src: PC_PDB_2019 0x141353e70
// GameScript::WaitEventHandler::ProcessEvent (Game/Script/EventHandlers/BGSGameScriptWaitEventHandler.cpp): sends
// the sleep-stop event to every script registered for it, with a functor that fills in the event's arguments.


// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return static_cast<T*>(MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};


// src: PC_PDB_2019
struct TESWaitStartEvent
{
    bool bInterrupted;   // 00
};


// src: PC_PDB_2019
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


struct TESWaitStartEvent;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class Variable;
    class IVirtualMachine;

    // src: PC_PDB_2019 (reference counted callback; the count is at +8)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        volatile long uiRefCount;   // 08
    };
}

template <class T> class BSScrapArray;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// The functor the event handler passes along: it captures the event and the handler.  src: RTTI (lambda_54a6f70c...)
struct WaitStopArgumentsFunctor
{
    const TESWaitStartEvent* pEvent;
    void* pHandler;
};

extern const void* std_Func_impl_vftable_lambda_4d6e63e2;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    WaitStopArgumentsFunctor object;
};
struct Callable : CallableBase
{
    template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
};

// std::_Func_base: the implementation's vtable.
struct FuncImplBase
{
    FuncImplBase(const void* apVtable) : vftable(apVtable) {}

    const void* vftable;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>
struct WaitStopArgumentsFuncImpl : FuncImplBase
{
    WaitStopArgumentsFuncImpl(const WaitStopArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl>())
        : FuncImplBase(&std_Func_impl_vftable_lambda_4d6e63e2), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl> allocator;
};

// std::function over the thread scrap heap.  src: PC_PDB_2019
template <class Sig>
class BSTThreadScrapFunction
{
public:
    struct Impl
    {
        virtual void* Copy(void* apWhere) const = 0;
        virtual void* Move(void* apWhere) = 0;
        virtual bool Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
        virtual const void* Target_type() const = 0;
        virtual void Delete_this(bool abDeallocate) = 0;
    };

    BSTThreadScrapFunction(const WaitStopArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        WaitStopArgumentsFuncImpl* ptr = ::new (pWhere) WaitStopArgumentsFuncImpl(func);
        pImpl = reinterpret_cast<Impl*>(ptr);
    }
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
    }

    void* space[3];   // small-object storage
    Impl* pImpl;      // 18
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgFunctor,
                const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const;

            void* pData;
        };
    }

    struct TESWaitStopEvent;

    // src: PC_PDB_2019 (layout: two sinks, then the singleton base at +0x10)
    class WaitEventHandler : public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent& arEvt, BSTEventSource<TESWaitStartEvent>*);

        void* pSingletonBase;                                       // 10
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;            // 18
        Internal::BroadcastEventManager EventManager;               // 20
    };
}

extern BSFixedString sOnPlayerWaitStartEventC;   // the script event's name

BSEventNotifyControl GameScript::WaitEventHandler::ProcessEvent(const TESWaitStartEvent& arEvt, BSTEventSource<TESWaitStartEvent>*)
{
    WaitStopArgumentsFunctor functor = { &arEvt, this };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    EventManager.Broadcast(*spVM, sOnPlayerWaitStartEventC, argFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_GameScript_WaitEventHandler_ProcessEvent_TESWaitStartEvent

// @f4 0x14147fb50  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:122
namespace ns_GameScript_WaitEventHandler_ProcessEvent_TESWaitStopEvent {
// src: PC_PDB_2019 0x141353e70
// GameScript::WaitEventHandler::ProcessEvent (Game/Script/EventHandlers/BGSGameScriptWaitEventHandler.cpp): sends
// the sleep-stop event to every script registered for it, with a functor that fills in the event's arguments.


// src: PC_PDB_2019 (MemoryManager, only what the scrap allocator uses)
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    template <class T> friend struct BSTThreadScrapSTLAllocator;
};

extern unsigned int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// src: RTTI (BSTThreadScrapSTLAllocator<T>: STL allocator over the thread's scrap heap)
template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return static_cast<T*>(MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Allocate(count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};


// src: PC_PDB_2019
struct TESWaitStopEvent
{
    bool bInterrupted;   // 00
};


// src: PC_PDB_2019
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (BSTEventSink<Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class Variable;
    class IVirtualMachine;

    // src: PC_PDB_2019 (reference counted callback; the count is at +8)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        volatile long uiRefCount;   // 08
    };
}

template <class T> class BSScrapArray;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// The functor the event handler passes along: it captures the event and the handler.  src: RTTI (lambda_54a6f70c...)
struct WaitStopArgumentsFunctor
{
    const TESWaitStopEvent* pEvent;
    void* pHandler;
};

extern const void* std_Func_impl_vftable_lambda_4c3a9600;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    WaitStopArgumentsFunctor object;
};
struct Callable : CallableBase
{
    template <class T> Callable(T&& aVal) : CallableBase(aVal) {}
};

// std::_Func_base: the implementation's vtable.
struct FuncImplBase
{
    FuncImplBase(const void* apVtable) : vftable(apVtable) {}

    const void* vftable;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>
struct WaitStopArgumentsFuncImpl : FuncImplBase
{
    WaitStopArgumentsFuncImpl(const WaitStopArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl>())
        : FuncImplBase(&std_Func_impl_vftable_lambda_4c3a9600), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl> allocator;
};

// std::function over the thread scrap heap.  src: PC_PDB_2019
template <class Sig>
class BSTThreadScrapFunction
{
public:
    struct Impl
    {
        virtual void* Copy(void* apWhere) const = 0;
        virtual void* Move(void* apWhere) = 0;
        virtual bool Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
        virtual const void* Target_type() const = 0;
        virtual void Delete_this(bool abDeallocate) = 0;
    };

    BSTThreadScrapFunction(const WaitStopArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<WaitStopArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        WaitStopArgumentsFuncImpl* ptr = ::new (pWhere) WaitStopArgumentsFuncImpl(func);
        pImpl = reinterpret_cast<Impl*>(ptr);
    }
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Delete_this(pImpl != reinterpret_cast<Impl*>(this));
    }

    void* space[3];   // small-object storage
    Impl* pImpl;      // 18
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgFunctor,
                const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const;

            void* pData;
        };
    }

    // src: PC_PDB_2019 (layout: two sinks, then the singleton base at +0x10)
    class WaitEventHandler : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESWaitStopEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent& arEvt, BSTEventSource<TESWaitStopEvent>*);

        void* pSingletonBase;                                       // 10
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;            // 18
        Internal::BroadcastEventManager EventManager;               // 20
    };
}

extern BSFixedString sOnPlayerWaitStopEventC;   // the script event's name

BSEventNotifyControl GameScript::WaitEventHandler::ProcessEvent(const TESWaitStopEvent& arEvt, BSTEventSource<TESWaitStopEvent>*)
{
    WaitStopArgumentsFunctor functor = { &arEvt, this };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    EventManager.Broadcast(*spVM, sOnPlayerWaitStopEventC, argFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_GameScript_WaitEventHandler_ProcessEvent_TESWaitStopEvent

// @f4 0x14147fd60  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:105
namespace ns_BGSGameScriptWaitEventHandler_lambda_4d6e63e2_operator_call {
namespace BSScript
{
class TypeInfo
{
public:
    enum RawType
    {
        kNoneType = 0,
        kFloat = 4
    };

    RawType GetRawType() const;

    uint64_t uiBits;
};

class Variable
{
public:
    Variable() {}
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo tmpType = varType;
        varType = arOther.varType;
        arOther.varType = tmpType;
        uint64_t tmpValue = value.ul;
        value.ul = arOther.value.ul;
        arOther.value.ul = tmpValue;
    }

    void SetFloat(float afValue)
    {
        TypeInfo type;
        type.uiBits = 0;
        *(uint32_t*)&type.uiBits = TypeInfo::kFloat;
        varType = type;
        value.ul = 0;
        Value data;
        data.f = afValue;
        if (varType.GetRawType() == TypeInfo::kFloat)
            value.ul = data.ui;
    }

private:
    union Value
    {
        uint64_t ul;
        uint32_t ui;
        float f;
    };

    void Cleanup();

    TypeInfo varType;
    Value value;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }

    uint32_t size;
};

struct WaitPosition
{
    float x;
    float y;
};

// <lambda_4d6e63e22afb2d37e36510106c6a6393>::operator() in BGSGameScriptWaitEventHandler.cpp
struct WaitEventArgsFunctor
{
    bool BGSGameScriptWaitEventHandler_lambda_4d6e63e2_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const WaitPosition& rPosition;
};

bool WaitEventArgsFunctor::BGSGameScriptWaitEventHandler_lambda_4d6e63e2_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    arArgs.SetSize(2);
    {
        BSScript::Variable var;
        var.SetFloat(rPosition.x);
        var.Swap(arArgs[0]);
    }
    {
        BSScript::Variable var;
        var.SetFloat(rPosition.y);
        var.Swap(arArgs[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_4d6e63e2_operator_call

// @f4 0x14147fea0  game/script/eventhandlers/BGSGameScriptWaitEventHandler.cpp:124
namespace ns_BGSGameScriptWaitEventHandler_lambda_4c3a9600_operator_call {
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t i) { return ((T*)this->pBuffer)[i]; }
};

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019
class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    TypeInfo() : data(0) {}
    TypeInfo(RawType aType) : data(0) { rawType = aType; }

    RawType GetRawType() const;

    union {
        RawType rawType;
        uint64_t data;
    };
};

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    Variable(const TypeInfo& aType) : varType(aType), value(0) {}
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            value = abValue != 0;
    }

    void Swap(Variable& arOther)
    {
        TypeInfo t = arOther.varType; arOther.varType = varType; varType = t;
        uint64_t v = arOther.value; arOther.value = value; value = v;
    }

private:
    void Cleanup();

public:
    TypeInfo varType;
    uint64_t value;
};

}

// Closure of the lambda in BGSGameScriptWaitEventHandler.cpp that packs a bool into the event's arguments.
// src: PC_PDB_2019 0x14147fea0
struct WaitEventPackLambda {
    const bool& rbValue;

    bool BGSGameScriptWaitEventHandler_lambda_4c3a9600_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

bool WaitEventPackLambda::BGSGameScriptWaitEventHandler_lambda_4c3a9600_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    arArgs.SetSize(1);
    bool bValue = rbValue;
    BSScript::Variable var = BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kBool));
    var.SetBool(bValue);
    arArgs[0].Swap(var);
    return true;
}
}   // namespace ns_BGSGameScriptWaitEventHandler_lambda_4c3a9600_operator_call
