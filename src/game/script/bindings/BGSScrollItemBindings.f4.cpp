// Functions of game/script/bindings/BGSScrollItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/ScriptNativeFunctionBase.h"
#include "shared/ScriptObjectTypeInfo.h"
#include "shared/ScriptObjectTypePtr.h"
#include "shared/ScriptParameter.h"
#include "shared/ScriptTypeInfo.h"
#include "shared/ScriptVirtualMachine.h"

// @f4 0x1413e5ea0  game/script/bindings/BGSScrollItemBindings.cpp:182
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void GameScript_latentMem_Scroll_Cast();
void* BSScript_NativeFunction2_ctor_ScrollItem(void* obj, const char* fnName, const char* clsName, void (*cb)(), void* vmHolder);
extern void* BSScript_NativeLatentFunction2_vftable_ScrollItem[];
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t lo;
    };
    explicit TypeInfo(uint32_t kind) : raw(0) { lo = kind; }
};

struct ParamEntry {
    uint64_t name;
    TypeInfo type;
};

struct NativeFn {
    void* vtbl;
    uint8_t pad08[0x20];
    TypeInfo retType;
    ParamEntry* params;
    uint8_t pad38[0x0a];
    uint8_t isLatent;
    uint8_t pad43[0x0d];
    void (*callback)();
};

struct IVirtualMachine {
    virtual void Pad0() = 0; virtual void Pad1() = 0; virtual void Pad2() = 0; virtual void Pad3() = 0;
    virtual void Pad4() = 0; virtual void Pad5() = 0; virtual void Pad6() = 0; virtual void Pad7() = 0;
    virtual void Pad8() = 0; virtual void Pad9() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void RegisterFunction(NativeFn* fn) = 0;
    virtual void Pad28() = 0;
    virtual void SetFunctionFlag(const char* clsName, const char* fnName, bool flag) = 0;
};

struct VMHolder {
    IVirtualMachine* vm;
};

// Registers ScrollItem native functions with the Papyrus virtual machine.
// src: PC_PDB_2019 0x1413e5ea0
void BindScrollItemToScript(VMHolder* holder) {
    AutoTag guard(0x17);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NativeFn* obj0 = reinterpret_cast<NativeFn*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (obj0) {
        BSScript_NativeFunction2_ctor_ScrollItem(obj0, "Cast", "Scroll", &GameScript_latentMem_Scroll_Cast, holder);
        obj0->vtbl = BSScript_NativeLatentFunction2_vftable_ScrollItem;
        obj0->retType = TypeInfo(0);
        obj0->isLatent = 1;
    } else {
        obj0 = 0;
    }
    holder->vm->RegisterFunction(obj0);
    holder->vm->SetFunctionFlag("Scroll", "Cast", true);
}

// @f4 0x1413e6370  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_ScrollItem {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction2_vftable_ScrollItem;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of two parameters on a scroll item returning bool (TESObjectREFR*, TESObjectREFR*).
struct ScriptNativeFunction2 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction2* BSScript_NativeFunction2_ctor_ScrollItem(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction2* ScriptNativeFunction2::BSScript_NativeFunction2_ctor_ScrollItem(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 2);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction2_vftable_ScrollItem;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x40);
	m_parameters[1].m_type = ObjectParameterType(*apVM, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_ScrollItem
