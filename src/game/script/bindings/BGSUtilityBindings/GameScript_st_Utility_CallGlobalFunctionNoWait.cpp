// st_Utility_CallGlobalFunctionNoWait (BGSUtilityBindings.cpp); std::function is written out as stand-ins.
#include "f4_common.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	void* pData;
};
#include <intrin.h>
#include <new>


template <class T> class BSScrapArray;
namespace BSScript { class Variable; }
// BSTThreadScrapSTLAllocator<T>: STL allocator over the thread scrap heap. Its user-declared destructor matters:
// VS2012 std::function's _Do_alloc default-constructs one as a conditional temporary (the placement-new argument
// in the small-buffer branch), and that temporary's destruction flag is the 4-byte zero at +0x07.
namespace BSScript
{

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
class FuncBase
{
public:
	virtual FuncBase* _Copy(void* apWhere) = 0;
	virtual FuncBase* _Move(void* apWhere) = 0;
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs) = 0;
	virtual const void* _Target_type() const = 0;
	virtual void _Delete_this(bool abDeallocate) = 0;
};

// The argument lambda's captures (copied from the event lambda: +0x08, +0x00, +0x10)
struct ArgsClosure
{
	void* pArgs;
	void* pVM;
};

// std::_Func_impl<_Callable_obj<(args lambda)>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const std_Func_impl_vftable_lambda_322960b9[];

// std::_Callable_obj<lambda> (VS2012): the wrapped closure, built by a forwarding constructor
struct CallableObj
{
	template <class T> CallableObj(T&& aVal) : kObject(static_cast<T&&>(aVal)) {}
	ArgsClosure kObject;
};

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, ...> (vptr, callee, allocator)
struct FuncImpl
{
	typedef BSTThreadScrapSTLAllocator<FuncImpl> Myalty;

	FuncImpl(ArgsClosure& arVal, const Myalty& arAx = Myalty()) : pVtbl(std_Func_impl_vftable_lambda_322960b9), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj kCallee;
	Myalty kMyal;
};

template <class F> class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>
{
public:
	template <class Alloc>
	BSTThreadScrapFunction(ArgsClosure aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~BSTThreadScrapFunction()
	{
		Tidy();
	}

private:
	template <class Alloc>
	void Reset_alloc(ArgsClosure& aVal, Alloc aAx)
	{
		Do_alloc(aVal, aAx);
	}
	template <class Alloc>
	void Do_alloc(ArgsClosure& aVal, Alloc aAx)
	{
		void* pVptr = 0;
		FuncImpl* pPtr = 0;
		if (sizeof (FuncImpl) <= sizeof (kSpace))
		{
			pVptr = &kSpace;
			pPtr = ::new (pVptr) FuncImpl(aVal);
		}
		else
		{
			typename Alloc::template rebind<FuncImpl>::other kAl = aAx;
			pVptr = kAl.allocate(1);
			pPtr = ::new (pVptr) FuncImpl(aVal, kAl);
		}
		pImpl = reinterpret_cast<FuncBase*>(pPtr);
	}
	void Tidy()
	{
		if (pImpl != 0)
		{
			pImpl->_Delete_this(!Local());
		}
	}
	bool Local() const
	{
		return pImpl == (void*)&kSpace;
	}

	union Space
	{
		double dAlign;
		char cPad[0x18];
	} kSpace;
	FuncBase* pImpl;
};

namespace BSScript
{
	class Variable
	{
	public:
		~Variable() { Cleanup(); }
	private:
		void Cleanup();
		unsigned __int64 uiType;
		unsigned __int64 uiValue;
	};
}

namespace BSScript
{
	class ICachedErrorMessage
	{
	public:
		ICachedErrorMessage();
		virtual ~ICachedErrorMessage();
	};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable[];   // CachedErrorMessageImpl<lambda>::`vftable'

struct __declspec(novtable) ErrorMessageBase : BSScript::ICachedErrorMessage
{
	ErrorMessageBase() { *reinterpret_cast<const void**>(this) = BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable; }
};

struct ErrorText
{
	const BSFixedString* pScript;
	const BSFixedString* pFunction;
};

struct __declspec(novtable) ErrorMessage : ErrorMessageBase
{
	ErrorMessage(const ErrorText& arText) : pText(&arText) {}
	const ErrorText* pText;
	BSFixedString sMessage;
};

class IVirtualMachine
{
public:
	virtual void v00();
	virtual void SetLoader();
	virtual void SetLinkedCallback();
	virtual void Update();
	virtual void UpdateTasklets();
	virtual void SetOverstressed();
	virtual void IsCompletelyFrozen();
	virtual void RegisterObjectType();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void GetTypeIDForScriptObject();
	virtual void GetScriptObjectsWithATypeID();
	virtual void GetParentNativeType();
	virtual void TypeIsValid();
	virtual void ReloadType();
	virtual void TasksToJobs();
	virtual void CalculateFullReloadList();
	virtual void GetScriptStructType();
	virtual void GetScriptStructTypeNoLoad();
	virtual void GetChildStructTypes();
	virtual void v16();
	virtual void v17();
	virtual void CreateStruct();
	virtual void v19();
	virtual void v1a();
	virtual void BindNativeMethod();
	virtual void v1c();
	virtual void v1d();
	virtual void ForEachBoundObject();
	virtual void FindBoundObject();
	virtual void MoveBoundObjects();
	virtual void ResetAllBoundObjects();
	virtual void CastObject();
	virtual void SetPropertyValue();
	virtual void GetPropertyValue();
	virtual void v25();
	virtual void v26();
	virtual void HandleImplementsEvent();
	virtual void AddEventRelay();
	virtual void RemoveEventRelay();
	virtual void RemoveAllEventRelays();
	virtual void SendEvent();
	virtual bool DispatchStaticCall(const BSFixedString& asScript, const BSFixedString& asFunction,
		const BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>& arArgs,
		const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback);
	virtual void v2d();
	virtual void v2e();
	virtual void DispatchUnboundMethodCall();
	virtual void IsWaitingOnLatent();
	virtual void ReturnFromLatent();
	virtual void GetErrorLogger();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void GetSavePatcherInterface();
	virtual void RegisterForLogEvent();
	virtual void UnregisterForLogEvent();
	virtual void RegisterForStatsEvent();
	virtual void UnregisterForStatsEvent();
	virtual void PostError(const BSScript::ICachedErrorMessage& arMessage, unsigned int auiStackID, int aiSeverity);
};

// src: PC_PDB_2019 0x141451a80
void GameScript_st_Utility_CallGlobalFunctionNoWait(IVirtualMachine& apVM, unsigned int auiStackID, void*, const BSFixedString& arg1, const BSFixedString& arg2, BSScript::Variable aArgs)
{
	bool bResult;
	{
		ArgsClosure kArgs = { &aArgs, &apVM };
		BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> kFunc(kArgs, BSTThreadScrapSTLAllocator<void>());
		BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback;
		bResult = apVM.DispatchStaticCall(arg1, arg2, kFunc, spCallback);
	}
	if (!bResult)
	{
		ErrorText kText = { &arg1, &arg2 };
		ErrorMessage kError(kText);
		apVM.PostError(kError, auiStackID, 2);
	}
}
