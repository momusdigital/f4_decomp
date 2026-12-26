// GameScript::BasicEventHandler::ProcessEvent: sends the event to the player; std::function is written out as stand-ins.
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

template <class F>
class BSTThreadScrapFunction;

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

class ObjectPtr_14145a790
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
class FuncBase_14145a790
{
public:
	virtual FuncBase_14145a790* _Copy(void* apWhere) = 0;
	virtual FuncBase_14145a790* _Move(void* apWhere) = 0;
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
	virtual const void* _Target_type() const = 0;
	virtual void _Delete_this(bool abDeallocate) = 0;
};

// The argument lambda's captures (copied from the event lambda: +0x08, +0x00, +0x10)
struct ArgsClosure_14145a790
{
	const void* pCapture0;
	void* pCapture1;
};

// std::_Func_impl<_Callable_obj<(args lambda)>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const DAT_142db5178[];

// std::_Callable_obj<lambda> (VS2012): the wrapped closure, built by a forwarding constructor
struct CallableObj_14145a790
{
	template <class T> CallableObj_14145a790(T&& aVal) : kObject(static_cast<T&&>(aVal)) {}
	ArgsClosure_14145a790 kObject;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, ...> (vptr, callee, allocator)
struct FuncImpl_14145a790
{
	typedef BSTThreadScrapSTLAllocator<FuncImpl_14145a790> Myalty;

	FuncImpl_14145a790(ArgsClosure_14145a790& arVal, const Myalty& arAx = Myalty()) : pVtbl(DAT_142db5178), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj_14145a790 kCallee;
	Myalty kMyal;
};

// BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>: std::function (VS2012) over the thread scrap heap
template <>
class BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>
{
public:
	template <class Alloc>
	BSTThreadScrapFunction(ArgsClosure_14145a790 aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~BSTThreadScrapFunction()
	{
		Tidy();
	}

private:
	template <class Alloc>
	void Reset_alloc(ArgsClosure_14145a790& aVal, Alloc aAx)
	{
		Do_alloc(aVal, aAx);
	}
	template <class Alloc>
	void Do_alloc(ArgsClosure_14145a790& aVal, Alloc aAx)
	{
		void* pVptr = 0;
		FuncImpl_14145a790* pPtr = 0;
		if (sizeof (FuncImpl_14145a790) <= sizeof (kSpace))
		{
			pVptr = &kSpace;
			pPtr = ::new (pVptr) FuncImpl_14145a790(aVal);
		}
		else
		{
			typename Alloc::template rebind<FuncImpl_14145a790>::other kAl = aAx;
			pVptr = kAl.allocate(1);
			pPtr = ::new (pVptr) FuncImpl_14145a790(aVal, kAl);
		}
		pImpl = reinterpret_cast<FuncBase_14145a790*>(pPtr);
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
	FuncBase_14145a790* pImpl;
};

// The filter argument, left empty here
template <>
class BSTThreadScrapFunction<bool (const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)>
{
public:
	BSTThreadScrapFunction() : pImpl(0) {}
	~BSTThreadScrapFunction()
	{
		if (pImpl != 0)
			pImpl->_Delete_this((void*)pImpl != (void*)&kSpace);
	}

private:
	union Space
	{
		double dAlign;
		char cPad[0x18];
	} kSpace;
	FuncBase_14145a790* pImpl;
};

class GameVM
{
public:
	void SendEventToObjectAndRelated(unsigned __int64 auiHandle, const BSFixedString& asEvent,
		const BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>& arArgs,
		const BSTThreadScrapFunction<bool (const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)>& arFilter,
		const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const;
};

class HandlePolicy_14145a790
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);
};

struct Form_14145a790
{
	char pad00[0x1a];
	unsigned char ucFormType;
	unsigned int GetFormType() const { return ucFormType; }
};

extern BSFixedString DAT_145adf340;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct MemoryContextScope_14145a790
{
	MemoryContextScope_14145a790(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
	~MemoryContextScope_14145a790() { DAT_146a8c9c0 = uiPrevious; }
	unsigned int uiPrevious;
};

struct Event_14145a790
{
	Form_14145a790* pForm;
};

struct HandlerBase_14145a790
{
	virtual void v00();
	char pad08[0xa0];
};

struct EventSink_14145a790
{
	virtual int FUN_14145a790(const Event_14145a790* apEvent, void* apSource) = 0;
};

struct Handler_14145a790 : HandlerBase_14145a790, EventSink_14145a790
{
	virtual int FUN_14145a790(const Event_14145a790* apEvent, void* apSource);

	char pad40[0x148];
	GameVM* pGameVM;
	char pad200[0x8];
	HandlePolicy_14145a790* pPolicy;
};

// src: PC_PDB_2019 0x14145a790
int Handler_14145a790::FUN_14145a790(const Event_14145a790* apEvent, void*)
{
	MemoryContextScope_14145a790 kContext(0x12);
	unsigned __int64 uiHandle = pPolicy->GetHandleForObject(apEvent->pForm->GetFormType(), apEvent->pForm);
	BSTThreadScrapFunction<bool (const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
	ArgsClosure_14145a790 kArgs = { apEvent, static_cast<HandlerBase_14145a790*>(this) };
	BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> kFunc(kArgs, BSTThreadScrapSTLAllocator<void>());
	BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback;
	pGameVM->SendEventToObjectAndRelated(uiHandle, DAT_145adf340, kFunc, kFilter, spCallback);
	return 0;
}
