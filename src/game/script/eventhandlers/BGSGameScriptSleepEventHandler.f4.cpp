// Functions of game/script/eventhandlers/BGSGameScriptSleepEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <utility>
#include "TESObjectREFR.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"
#include "types/TESSleepStartEvent.h"

// @f4 0x141353d80  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:103
namespace ns_GameScript_SleepEventHandler_ProcessEvent_TESSleepStartEvent {
// src: PC_PDB_2019 0x141353e70
// GameScript::SleepEventHandler::ProcessEvent (Game/Script/EventHandlers/BGSGameScriptSleepEventHandler.cpp): sends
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
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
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
struct SleepStartArgumentsFunctor
{
    const TESSleepStartEvent* pEvent;
    void* pHandler;
};

extern const void* std_Func_impl_vftable_lambda_ea9bd934;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    SleepStartArgumentsFunctor object;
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
struct SleepStartArgumentsFuncImpl : FuncImplBase
{
    SleepStartArgumentsFuncImpl(const SleepStartArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl>())
        : FuncImplBase(&std_Func_impl_vftable_lambda_ea9bd934), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl> allocator;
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

    BSTThreadScrapFunction(const SleepStartArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<SleepStartArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        SleepStartArgumentsFuncImpl* ptr = ::new (pWhere) SleepStartArgumentsFuncImpl(func);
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

    struct TESSleepStopEvent;

    // src: PC_PDB_2019 (layout: two sinks, then the singleton base at +0x10)
    class SleepEventHandler : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent& arEvt, BSTEventSource<TESSleepStartEvent>*);

        void* pSingletonBase;                                       // 10
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;            // 18
        Internal::BroadcastEventManager EventManager;               // 20
    };
}

extern BSFixedString sOnPlayerSleepStartEventC;   // the script event's name

BSEventNotifyControl GameScript::SleepEventHandler::ProcessEvent(const TESSleepStartEvent& arEvt, BSTEventSource<TESSleepStartEvent>*)
{
    SleepStartArgumentsFunctor functor = { &arEvt, this };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    EventManager.Broadcast(*spVM, sOnPlayerSleepStartEventC, argFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_GameScript_SleepEventHandler_ProcessEvent_TESSleepStartEvent

// @f4 0x141353e70  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:124
namespace ns_GameScript_SleepEventHandler_ProcessEvent_TESSleepStopEvent {
// src: PC_PDB_2019 0x141353e70
// GameScript::SleepEventHandler::ProcessEvent (Game/Script/EventHandlers/BGSGameScriptSleepEventHandler.cpp): sends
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
struct TESSleepStopEvent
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
struct SleepStopArgumentsFunctor
{
    const TESSleepStopEvent* pEvent;
    void* pHandler;
};

extern const void* std_Func_impl_vftable_lambda_54a6f70c;   // the _Func_impl vtable of that lambda

// std::_Callable_base / _Callable_obj: hold the stored functor.
struct CallableBase
{
    template <class T> CallableBase(T&& aVal) : object(aVal) {}
    SleepStopArgumentsFunctor object;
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
struct SleepStopArgumentsFuncImpl : FuncImplBase
{
    SleepStopArgumentsFuncImpl(const SleepStopArgumentsFunctor& func,
        const BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl>& al = BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl>())
        : FuncImplBase(&std_Func_impl_vftable_lambda_54a6f70c), callee(func), allocator(al)
    {
    }

    Callable callee;
    BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl> allocator;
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

    BSTThreadScrapFunction(const SleepStopArgumentsFunctor& func)
    {
        BSTThreadScrapSTLAllocator<SleepStopArgumentsFuncImpl> al;
        void* pWhere = al.allocate(1);
        SleepStopArgumentsFuncImpl* ptr = ::new (pWhere) SleepStopArgumentsFuncImpl(func);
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
    class SleepEventHandler : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent& arEvt, BSTEventSource<TESSleepStopEvent>*);

        void* pSingletonBase;                                       // 10
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;            // 18
        Internal::BroadcastEventManager EventManager;               // 20
    };
}

extern BSFixedString sOnPlayerSleepStopEventC;   // the script event's name

BSEventNotifyControl GameScript::SleepEventHandler::ProcessEvent(const TESSleepStopEvent& arEvt, BSTEventSource<TESSleepStopEvent>*)
{
    SleepStopArgumentsFunctor functor = { &arEvt, this };
    BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> argFunctor(functor);
    EventManager.Broadcast(*spVM, sOnPlayerSleepStopEventC, argFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_GameScript_SleepEventHandler_ProcessEvent_TESSleepStopEvent

// @f4 0x141354200  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:126
namespace ns_BGSGameScriptSleepEventHandler_lambda_54a6f70c_operator_call {

namespace BSScript {

class TypeInfo {
public:
	enum RawType {
		kNone = 0,
		kObject = 1,
		kString = 2,
		kInt = 3,
		kFloat = 4,
		kBool = 5
	};

	TypeInfo() {}
	TypeInfo(RawType aeType) : uiData(0) { eRaw = aeType; }
	RawType GetRawType() const;

	union {
		uint64_t uiData;
		RawType eRaw;
	};
};

class Variable {
public:
	Variable() {}
	~Variable() { Cleanup(); }

	void SetBool(bool abValue)
	{
		kType = TypeInfo(TypeInfo::kBool);
		uiValue = 0;
		if (kType.GetRawType() == TypeInfo::kBool)
			uiValue = abValue ? 1 : 0;
	}

	void Swap(Variable& arOther)
	{
		std::swap(kType, arOther.kType);
		std::swap(uiValue, arOther.uiValue);
	}

	void Cleanup();

	TypeInfo kType;
	uint64_t uiValue;
};


}


void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(BSScript::Variable& arVar, TESObjectREFR* apValue, const void* apVM);

template <class T, class A>
class BSTArray {
public:
	bool SetSize(unsigned int auiSize);
	void* pAllocator;
	T* pData;
	uint32_t uiCapacity;
	uint32_t uiPad14;
	uint32_t uiSize;
};

struct SleepEvent {
	bool bInterrupted;
	TESObjectREFR* pRef;
};

struct SleepHandlerData {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	const void* pVM;
};

struct SleepLambda {
	const SleepEvent* pEvent;
	const SleepHandlerData* pData;

	bool BGSGameScriptSleepEventHandler_lambda_54a6f70c_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

// src: PC_PDB_2019 0x141354200
bool SleepLambda::BGSGameScriptSleepEventHandler_lambda_54a6f70c_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
	arArgs.SetSize(2);
	{
		BSScript::Variable kVar;
		kVar.SetBool(pEvent->bInterrupted);
		kVar.Swap(arArgs.pData[0]);
	}
	{
		BSScript::Variable kVar;
		BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(kVar, pEvent->pRef, pData->pVM);
		kVar.Swap(arArgs.pData[1]);
	}
	return true;
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_54a6f70c_operator_call
