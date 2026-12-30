// Functions of game/script/bindings/BGSEnchantmentItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x1413bf410  game/script/bindings/BGSEnchantmentItemBindings.cpp:27
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	__forceinline static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer;
	}
	void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

// Files the thread's allocations under one memory context until the scope ends.
struct ScopedMemoryContext
{
	explicit ScopedMemoryContext(uint32_t auiContext)
	{
		uiPrevious = etMemContextS;
		etMemContextS = auiContext;
	}
	~ScopedMemoryContext() throw() { etMemContextS = uiPrevious; }

	uint32_t uiPrevious;
};

// Restores the thread's memory context when the scope ends.
struct MemoryContextRestore
{
	MemoryContextRestore() : uiPrevious(etMemContextS) {}
	~MemoryContextRestore() throw() { etMemContextS = uiPrevious; }

	uint32_t uiPrevious;
};

class EnchantmentItem;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }

	T* pPtr;
};

namespace BSScript
{
	class IFunction
	{
	public:
		virtual ~IFunction();
	};

	class IVirtualMachine
	{
	public:
		virtual void V00();
		virtual void V01();
		virtual void V02();
		virtual void V03();
		virtual void V04();
		virtual void V05();
		virtual void V06();
		virtual void V07();
		virtual void V08();
		virtual void V09();
		virtual void V10();
		virtual void V11();
		virtual void V12();
		virtual void V13();
		virtual void V14();
		virtual void V15();
		virtual void V16();
		virtual void V17();
		virtual void V18();
		virtual void V19();
		virtual void V20();
		virtual void V21();
		virtual void V22();
		virtual void V23();
		virtual void V24();
		virtual void V25();
		virtual void V26();
		virtual void BindNativeMethod(IFunction* apFunction);
	};

	class TypeInfo
	{
	public:
		enum RawType
		{
			kBool = 5
		};

		TypeInfo() : uiData(0) {}
		TypeInfo(const TypeInfo& arOther) : uiData(arOther.uiData) {}
		TypeInfo& operator=(const TypeInfo& arOther)
		{
			uiData = arOther.uiData;
			return *this;
		}
		void SetRawType(RawType aeType) { eRawType = aeType; }

		union
		{
			RawType eRawType;
			unsigned __int64 uiData;
		};
	};

	namespace NF_util
	{
		class NativeFunctionBase : public IFunction
		{
		public:
			virtual ~NativeFunctionBase();

			static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
			static void operator delete(void*) {}

		protected:
			NativeFunctionBase(const char* apName, const char* apClassName, bool abIsStatic, unsigned int auiNumParams) throw();

		public:
			char pad08[0x28 - 0x8];
			TypeInfo ReturnType;
			char pad30[0x50 - 0x30];
		};
	}

	template <class Base, class R> class NativeFunction0 : public NF_util::NativeFunctionBase
	{
	public:
		typedef R (*Callback)(Base*);

		NativeFunction0(const char* apName, const char* apClassName, Callback apCallback) throw()
			: NativeFunctionBase(apName, apClassName, false, 0)
		{
			TypeInfo kType;
			kType.SetRawType(TypeInfo::kBool);
			pCallback = apCallback;
			MemoryContextRestore restore;
			ReturnType = kType;
		}
		virtual ~NativeFunction0();

		Callback pCallback;
	};
}

namespace GameScript
{
	extern "C" bool GameScript_BindEnchantmentItemToScript_mem_Enchantment_IsHostile_Enchantment_IsHostile(EnchantmentItem* apThis); // EnchantmentItem.IsHostile

	// src: PC_PDB_2019 0x1413a4f60 (Game/Script/Bindings/BGSEnchantmentItemBindings.cpp)
	void BindEnchantmentItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
	{
		ScopedMemoryContext context(0x17);
		apVM->BindNativeMethod(new BSScript::NativeFunction0<EnchantmentItem, bool>("IsHostile", "Enchantment", GameScript_BindEnchantmentItemToScript_mem_Enchantment_IsHostile_Enchantment_IsHostile));
	}
}
