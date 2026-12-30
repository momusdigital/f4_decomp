// latentST_Utility_CallGlobalFunction (BGSUtilityBindings.cpp); std::function is written out as stand-ins.
#include "f4_common.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& arOther);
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
extern const void* const std_Func_impl_vftable_lambda_ac92e720[];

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

	FuncImpl(ArgsClosure& arVal, const Myalty& arAx = Myalty()) : pVtbl(std_Func_impl_vftable_lambda_ac92e720), kCallee(arVal), kMyal(arAx) {}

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

class GameVM
{
public:
	void CallGlobalFunctionLatent(const BSFixedString& asScript, const BSFixedString& asFunction,
		const BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>& arArgs, unsigned int auiStackID);
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct VarHolder
{
	~VarHolder();
};

// src: PC_PDB_2019 0x141451930
bool GameScript_latentST_Utility_CallGlobalFunction(void* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1, const BSFixedString& arg2, BSScript::Variable arg3)
{
	BSFixedString scriptName(arg1);
	BSFixedString functionName(arg2);
	ArgsClosure kArgs = { &arg3, apVM };
	BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> kFunc(kArgs, BSTThreadScrapSTLAllocator<void>());
	BSTSingletonSDMBase_pinstanceS_GameVM->CallGlobalFunctionLatent(scriptName, functionName, kFunc, auiStackID);
	return true;
}
