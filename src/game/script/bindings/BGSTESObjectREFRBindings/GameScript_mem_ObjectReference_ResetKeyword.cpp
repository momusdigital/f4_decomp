// ObjectReference script binding (BGSTESObjectREFRBindings.cpp); std::function and the functors are stand-ins.
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "types/ScrapHeap.h"


class BGSKeyword;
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
	BGSKeyword* pKeyword;
	const void* pItem;
};

// std::_Func_impl<_Callable_obj<(args lambda)>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&>::`vftable'
extern const void* const std_Func_impl_vftable_lambda_2836ae45[];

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

	FuncImpl(ArgsClosure& arVal, const Myalty& arAx = Myalty()) : pVtbl(std_Func_impl_vftable_lambda_2836ae45), kCallee(arVal), kMyal(arAx) {}

	const void* const* pVtbl;
	CallableObj kCallee;
	Myalty kMyal;
};

class ScrapFunction
{
public:
	template <class Alloc>
	ScrapFunction(ArgsClosure aFunc, const Alloc& aAx)
	{
		Reset_alloc(aFunc, aAx);
	}
	~ScrapFunction()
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
			pImpl = 0;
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


enum EXTRA_FLAGS_ENUM { EXTRA_FLAGS_NONE = 0 };

class ExtraDataList
{
public:
	void RemoveKeywordOverride(const BGSKeyword& arKeyword);
	void SetOwnership(TESForm* apOwner, bool abValue);
	void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
};

namespace BGSInventoryItem
{
	class StackDataCompareFunctor
	{
	public:
		const void* pVtbl;
	};

	class StackDataWriteFunctor
	{
	public:
		StackDataWriteFunctor() : bFlag0(1), bFlag1(0) {}
		const void* pVtbl;
		unsigned char bFlag0;
		unsigned char bFlag1;
	};
}

class TESObjectREFR
{
public:
	virtual void v00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void v05();
	virtual void v06();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int auiFlags);
	void PostKeywordsModified();
	void FindAndWriteStackDataForInventoryItem(BGSInventoryItem::StackDataCompareFunctor& arCompare, BGSInventoryItem::StackDataWriteFunctor& arWrite, bool abValue);

	char pad08[0xf8];
	ExtraDataList* pExtra;
};

namespace Workshop
{
	bool IsWorkshopActi(const TESObjectREFR& arRef);
	void CopyLinkedContainerContents(TESObjectREFR& arRef);
}

// The script argument: a placed reference, or an item inside a container
struct ItemRef
{
	TESObjectREFR* pRef;
	TESObjectREFR* pContainer;
	unsigned short usUniqueID;
};

extern const void* const GameScript_UniqueIDCompareFunctor_vftable_2[];   // UniqueIDCompareFunctor::`vftable'
extern const void* const GameScript_WriteStackWrapper_vftable[];   // WriteStackWrapper::`vftable'

struct LocalUniqueIDCompareFunctor : BGSInventoryItem::StackDataCompareFunctor
{
	LocalUniqueIDCompareFunctor(unsigned short ausID)
	{
		pVtbl = GameScript_UniqueIDCompareFunctor_vftable_2;
		usID = ausID;
	}
	unsigned short usID;
};

struct WriteStackBase : BGSInventoryItem::StackDataWriteFunctor
{
	WriteStackBase() { pVtbl = GameScript_WriteStackWrapper_vftable; }
};

struct LocalWriteStackWrapper : WriteStackBase
{
	LocalWriteStackWrapper(ArgsClosure aFunc) : kFunc(aFunc, BSTThreadScrapSTLAllocator<void>()) { bFlag0 = 1; bFlag1 = 0; }
	ScrapFunction kFunc;
};

namespace BSScript
{
	class ICachedErrorMessage
	{
	public:
		ICachedErrorMessage();
		virtual ~ICachedErrorMessage();
	};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];   // CachedErrorMessageImpl<lambda>::`vftable'

struct __declspec(novtable) ErrorMessageBase : BSScript::ICachedErrorMessage
{
	ErrorMessageBase() { *reinterpret_cast<const void**>(this) = BSScript_Internal_CachedErrorMessageImpl_char_vftable; }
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
	virtual void DispatchStaticCall();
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
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	void* pData;
};

struct __declspec(novtable) ErrorMessage : ErrorMessageBase
{
	ErrorMessage(const char* apText) : pText(apText) {}
	const char* pText;
	BSFixedString sMessage;
};

// src: PC_PDB_2019 0x14140dce0
void GameScript_mem_ObjectReference_ResetKeyword(IVirtualMachine& apVM, unsigned int auiStackID, ItemRef& apSelf, BGSKeyword* arg1)
{
	if (arg1)
	{
		if (apSelf.pRef)
		{
			apSelf.pRef->pExtra->RemoveKeywordOverride(*arg1);
			if (apSelf.pRef)
				apSelf.pRef->PostKeywordsModified();
		}
		else
		{
			TESObjectREFR* pContainer = apSelf.pContainer;
			LocalUniqueIDCompareFunctor kCompare(apSelf.usUniqueID);
			ArgsClosure kArgs = { arg1, &apSelf };
			LocalWriteStackWrapper kWrite(kArgs);
			pContainer->FindAndWriteStackDataForInventoryItem(kCompare, kWrite, false);
		}
	}
	else
	{
		ErrorMessage kError("Cannot reset a None keyword");
		apVM.PostError(kError, auiStackID, 2);
	}
}
