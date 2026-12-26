// <lambda_ec6ecb629c93fc27821aca8c19ff1dfa>::operator() (BGSGameScriptLOSEventHandler.cpp): sends OnGainLOS /
// OnLostLOS to apObject with DispatchMethodCall(apObject, name, BSTThreadScrapFunction(args lambda), spCallback).
// No exception frame in the game, so it builds without /EHsc.
// The 4-byte zero in the r8 home slot is the destruction flag of a conditional temporary: VS2012 std::function::_Do_alloc's
// small-buffer branch (dead here) default-constructs the allocator inside a placement new, and
// BSTThreadScrapSTLAllocator has a user-declared destructor. The flag's tests fold away; its entry store stays.
// The _Func_impl vftable of a real lambda cannot bind (lambda hash), so std::function / _Func_impl / _Callable_obj
// are written out as stand-ins that follow VS2012's <functional> step by step; the impl's vptr is DAT_142d90848.
// The closure sits inside a _Callable_obj-like wrapper with a forwarding constructor (a plain member copy
// schedules the vptr store after the first capture store). Uses __assume(apPtr != 0) in Release (allowed; drops
// the null test MSVC adds before delete) and __forceinline on Release.
// The event name is picked as *(abHasLOS ? &gain : &lost) inside the call: the lvalue ternary (abHasLOS ? gain : lost)
// schedules &spCallback ahead of it (rdx/rax swap in the call setup).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 (class ScrapHeap; Allocate 0x141b13f70)
class ScrapHeap
{
public:
	void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
};

template <class T>
class BSScrapArray;

namespace BSScript
{
	class Object;
	class Variable;

	// IStackCallbackFunctor: vtable, then a BSIntrusiveRefCounted count at +0x08
	class IStackCallbackFunctor
	{
	public:
		virtual ~IStackCallbackFunctor();
		unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
		unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

		volatile unsigned int uiRefCount;
	};
}

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};
}

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
		{
			__assume(apPtr != 0);
			delete apPtr;
		}
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	T* pPtr;
};

class ObjectPtr_1413325e0
{
public:
	void* pPtr;
};

// BSTThreadScrapSTLAllocator<T>: STL allocator over the thread scrap heap. Its user-declared destructor matters:
// VS2012 std::function's _Do_alloc default-constructs one as a conditional temporary (the placement-new argument
// in the small-buffer branch), and that temporary's destruction flag is the 4-byte zero at +0x07.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
	typedef T value_type;
	typedef T* pointer;
	typedef unsigned __int64 size_type;
	template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };
	BSTThreadScrapSTLAllocator() {}
	template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
	~BSTThreadScrapSTLAllocator() {}
	pointer allocate(size_type n) { return static_cast<pointer>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8)); }
	void deallocate(pointer p, size_type);
};

// VS2012 std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>: the slots std::function calls
class FuncBase_1413325e0
{
public:
	virtual FuncBase_1413325e0* _Copy(void* apWhere) = 0;
	virtual FuncBase_1413325e0* _Move(void* apWhere) = 0;
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
	virtual const void* _Target_type() const = 0;
	virtual void _Delete_this(bool abDeallocate) = 0;
};

// The argument lambda's captures (copied from the event lambda: +0x08, +0x00, +0x10)
struct ArgsClosure_1413325e0
{
	void* pCapture0;
	void* pCapture1;
	void* pCapture2;
};

// std::_Func_impl<_Callable_obj<lambda_5016f41b4f1d50c8770fe9bb9903028b>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const DAT_142d90848[];

// std::_Callable_obj<lambda> (VS2012): the wrapped closure, built by a forwarding constructor
struct CallableObj_1413325e0
{
	template <class T> CallableObj_1413325e0(T&& aVal) : kObject(static_cast<T&&>(aVal)) {}
	ArgsClosure_1413325e0 kObject;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, ...> (vptr, callee, allocator)
struct FuncImpl_1413325e0
{
	typedef BSTThreadScrapSTLAllocator<FuncImpl_1413325e0> Myalty;

	FuncImpl_1413325e0(ArgsClosure_1413325e0& arVal, const Myalty& arAx = Myalty()) : pVtbl(DAT_142d90848), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj_1413325e0 kCallee;
	Myalty kMyal;
};

// BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>: std::function (VS2012) over the thread scrap heap
class ScrapFunction_1413325e0
{
public:
	template <class Alloc>
	ScrapFunction_1413325e0(ArgsClosure_1413325e0 aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~ScrapFunction_1413325e0()
	{
		Tidy();
	}

private:
	template <class Alloc>
	void Reset_alloc(ArgsClosure_1413325e0& aVal, Alloc aAx)
	{
		Do_alloc(aVal, aAx);
	}
	template <class Alloc>
	void Do_alloc(ArgsClosure_1413325e0& aVal, Alloc aAx)
	{
		void* pVptr = 0;
		FuncImpl_1413325e0* pPtr = 0;
		if (sizeof (FuncImpl_1413325e0) <= sizeof (kSpace))
		{
			pVptr = &kSpace;
			pPtr = ::new (pVptr) FuncImpl_1413325e0(aVal);
		}
		else
		{
			typename Alloc::template rebind<FuncImpl_1413325e0>::other kAl = aAx;
			pVptr = kAl.allocate(1);
			pPtr = ::new (pVptr) FuncImpl_1413325e0(aVal, kAl);
		}
		pImpl = reinterpret_cast<FuncBase_1413325e0*>(pPtr);
	}
	void Tidy()
	{
		if (pImpl != 0)
		{
			pImpl->_Delete_this(!Local());
			pImpl = 0;
		}
	}
	bool Local() const
	{
		return (void*)pImpl == (void*)&kSpace;
	}

	union Space
	{
		double dAlign;
		char cPad[0x18];
	} kSpace;
	FuncBase_1413325e0* pImpl;
};

namespace BSScript
{
	class IVirtualMachine
	{
	public:
		virtual void v00();
		virtual void v01();
		virtual void v02();
		virtual void v03();
		virtual void v04();
		virtual void v05();
		virtual void v06();
		virtual void v07();
		virtual void v08();
		virtual void v09();
		virtual void v0a();
		virtual void v0b();
		virtual void v0c();
		virtual void v0d();
		virtual void v0e();
		virtual void v0f();
		virtual void v10();
		virtual void v11();
		virtual void v12();
		virtual void v13();
		virtual void v14();
		virtual void v15();
		virtual void v16();
		virtual void v17();
		virtual void v18();
		virtual void v19();
		virtual void v1a();
		virtual void v1b();
		virtual void v1c();
		virtual void v1d();
		virtual void v1e();
		virtual void v1f();
		virtual void v20();
		virtual void v21();
		virtual void v22();
		virtual void v23();
		virtual void v24();
		virtual void v25();
		virtual void v26();
		virtual void v27();
		virtual void v28();
		virtual void v29();
		virtual void v2a();
		virtual void v2b();
		virtual void v2c();
		virtual bool DispatchMethodCall(const ObjectPtr_1413325e0& apSelf, const BSFixedString& asFuncName, const ScrapFunction_1413325e0& akArguments,
			const BSTSmartPointer<IStackCallbackFunctor>& aspCallback) = 0;   // 0x168
	};
}

extern BSFixedString DAT_145adce40;   // sOnGainLOSEvent
extern BSFixedString DAT_145adce48;   // sOnLostLOSEvent

// The owner the event lambda captures: its virtual machine at +0x10
struct EventOwner_1413325e0
{
	void* pUnk00;
	void* pUnk08;
	BSScript::IVirtualMachine* pVM;
};

// The event lambda's captures
struct EventClosure_1413325e0
{
	EventOwner_1413325e0* pOwner;

	void FUN_1413325e0(const ObjectPtr_1413325e0& apObject, bool abHasLOS, void* apSource, void* apTarget) const;
};

// src: PC_PDB_2019 0x1413325e0
void EventClosure_1413325e0::FUN_1413325e0(const ObjectPtr_1413325e0& apObject, bool abHasLOS, void* apSource, void* apTarget) const
{
	ArgsClosure_1413325e0 kArgs = { &apSource, (void*)this, &apTarget };
	ScrapFunction_1413325e0 kFunc(kArgs, BSTThreadScrapSTLAllocator<void>());
	BSScript::IVirtualMachine* pVM = pOwner->pVM;
	BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback;
	pVM->DispatchMethodCall(apObject, *(abHasLOS ? &DAT_145adce40 : &DAT_145adce48), kFunc, spCallback);
}
