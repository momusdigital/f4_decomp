// Functions of game/script/bindings/BGSTESTopicBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/Sink.h"

// @f4 0x14144e9b0  game/script/bindings/BGSTESTopicBindings.cpp:25
struct Data { unsigned char unknown[0x20]; unsigned flags; };
struct Owner { unsigned char unknown[0x38]; Data* data; };

void GameScript_mem_Topic_Add(void*, void*, Owner* self)
{
    self->data->flags |= 1;
}

// @f4 0x14144e9c0  game/script/bindings/BGSTESTopicBindings.cpp:35
struct Holder {
    Sink* sink;
};

// Reports entry 78 as "Topic".  src: STRING "Topic"
void GameScript_BindTESTopicTypeToScript(Holder* holder)
{
    holder->sink->Report(78, "Topic");
}

// @f4 0x14144eae0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESTopic_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESTopic_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_TESTopic_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESTopic_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESTopic_void_ctor

// @f4 0x14144eb70
struct NativeScriptFunction;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(NativeScriptFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NativeScriptFunction* BSScript_NativeFunction0_TESTopic_void_scalar_deleting_dtor(NativeScriptFunction* function, uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}

// @f4 0x14144ebd0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESTopic {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_TESTopic: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_TESTopic_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_TESTopic(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESTopic_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESTopic

// @f4 0x14144ecb0  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESTopic_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x14144ecc0  bsscript/bsscripttypetraits.h:94
bool BSScript_SelfTraits_TESTopic_IsValid(const void *object) {
  return *reinterpret_cast<void *const *>(object) != nullptr;
}

// @f4 0x14144ecd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESTopic_void_MarshallAndDispatch {
class TESTopic;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_TESTopic(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESTopic, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESTopic(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESTopic, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESTopic_void_MarshallAndDispatch

// @f4 0x142add110  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESTopicBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESTopicBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESTopicBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESTopicBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESTopicBindings

// @f4 0x142add140  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESTopicBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESTopicBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESTopicBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicBindings);
}

// @f4 0x142add170  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESTopicBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESTopicBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings

// @f4 0x142add1a0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESTopicBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESTopicBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings

// @f4 0x142add1d0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESTopicBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESTopicBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicBindings

// @f4 0x142bfb150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESTopicBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESTopicBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESTopicBindings); }

// @f4 0x142bfb160
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESTopicBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESTopicBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESTopicBindings

// @f4 0x142bfb170
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESTopicBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESTopicBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESTopicBindings

// @f4 0x142bfb180
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESTopicBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESTopicBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESTopicBindings

// @f4 0x142bfb190
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESTopicBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESTopicBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESTopicBindings); }
