// Functions of game/script/bindings/BGSBGSMusicTypeBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>
#include "shared/PapyrusVariable.h"

// @f4 0x1413b11e0  game/script/bindings/BGSBGSMusicTypeBindings.cpp:25
namespace ns_GameScript_mem_MusicType_Add {
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;
void TESAudio_ScriptedMusicState_Add(void*, void*, void*);

void GameScript_mem_MusicType_Add(void* apVM, void* auiStackID, void* apSelf)
{
    TESAudio_ScriptedMusicState_Add(BSTSingletonSDMBase_pinstanceS_TESAudio, apSelf, apSelf);
}
}   // namespace ns_GameScript_mem_MusicType_Add

// @f4 0x1413b1200  game/script/bindings/BGSBGSMusicTypeBindings.cpp:36
namespace ns_GameScript_mem_MusicType_Remove {
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;
void TESAudio_ScriptedMusicState_Remove(void*, void*, void*);

void GameScript_mem_MusicType_Remove(void* apVM, void* auiStackID, void* apSelf)
{
    TESAudio_ScriptedMusicState_Remove(BSTSingletonSDMBase_pinstanceS_TESAudio, apSelf, apSelf);
}
}   // namespace ns_GameScript_mem_MusicType_Remove

// @f4 0x1413b1220  game/script/bindings/BGSBGSMusicTypeBindings.cpp:46
// src: STRING "MusicType" (the script object type name it passes); reasoned name. It forwards the type id 0x71 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSMusicTypeTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x71, "MusicType");
}

// @f4 0x1413b13d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSMusicType_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSMusicType_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_BGSMusicType_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSMusicType_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSMusicType_void_ctor

// @f4 0x1413b1460
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSMusicType_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1413b14c0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSMusicType {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSMusicType_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSMusicType_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSMusicType

// @f4 0x1413b15a0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSMusicType_ExtractFromVariable {
class BGSMusicType;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
	T* pPtr;
};

namespace BSScript {
	class Object {
	public:
		unsigned __int64 GetHandle() const;
	};

	class TypeInfo {
	public:
		enum RawType { RT_NONE, RT_OBJECT };
		RawType GetRawType() const;
		unsigned __int64 uData;
	};

	class Variable {
	public:
		const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
		bool IsObject() const { return VarType.GetRawType() == TypeInfo::RT_OBJECT; }
		TypeInfo VarType;
		unsigned __int64 uiValue;
	};

	class IObjectHandlePolicy {
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const;
		virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const;   // slot 2? see below
		virtual bool IsHandleLoaded(unsigned __int64 aHandle) const;
		virtual void* Unused4();
		virtual void* Unused5();
		virtual void* Unused6();
		virtual void* Unused7();
		virtual void* Unused8();
		virtual void* Unused9();
		virtual void* Unused10();
		virtual void* Unused11();
		virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 aHandle) const;
	};

	class IVirtualMachine;

	template <class T>
	struct TypeTraits;

	template <>
	struct TypeTraits<BGSMusicType*> {
		static BGSMusicType* ExtractFromVariable(const Variable& akVar, IVirtualMachine& arVM);
	};
}

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

namespace BSScript {
	// src: PC_PDB_2019 0x1413b15a0
	BGSMusicType* TypeTraits<BGSMusicType*>::ExtractFromVariable(const Variable& akVar, IVirtualMachine& arVM)
	{
		BGSMusicType* result = 0;
		bool ok = akVar.IsObject();
		if (ok) {
			Object* obj = akVar.AsObjectReference().pPtr;
			ok = obj && BSScript_Object_pHandlePolicy->HandleIsType(0x71, obj->GetHandle());
		}
		if (ok) {
			Object* obj = akVar.AsObjectReference().pPtr;
			if (obj) {
				unsigned __int64 handle = obj->GetHandle();
				if (BSScript_Object_pHandlePolicy->IsHandleLoaded(handle))
					result = (BGSMusicType*)BSScript_Object_pHandlePolicy->GetObjectForHandle(0x71, handle);
			}
		}
		return result;
	}
}
}   // namespace ns_BSScript_TypeTraits_BGSMusicType_ExtractFromVariable

// @f4 0x1413b1660  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSMusicType_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413b1670  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSMusicType_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSMusicType_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b1680  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSMusicType_void_MarshallAndDispatch {
class BGSMusicType;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSMusicType(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSMusicType, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSMusicType(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSMusicType, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSMusicType_void_MarshallAndDispatch

// @f4 0x1413b16e0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSMusicType_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x71, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSMusicType_TypeMatches

// @f4 0x142ad7500  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSMusicTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSMusicTypeBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings

// @f4 0x142ad7530  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSMusicTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSMusicTypeBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings

// @f4 0x142ad7560  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSMusicTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSMusicTypeBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings

// @f4 0x142ad7590  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSMusicTypeBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSMusicTypeBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings

// @f4 0x142ad75c0  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings);
}

// @f4 0x142bf8c20
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSMusicTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSMusicTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMusicTypeBindings

// @f4 0x142bf8c30
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSMusicTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSMusicTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMusicTypeBindings

// @f4 0x142bf8c40
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSMusicTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSMusicTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMusicTypeBindings

// @f4 0x142bf8c50
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSMusicTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSMusicTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSMusicTypeBindings

// @f4 0x142bf8c60
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMusicTypeBindings
