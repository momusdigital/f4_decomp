// Functions of game/script/bindings/BGSBGSShaderParticleGeometryDataBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"
#include "BSFixedString.h"

// @f4 0x1413b72c0  game/script/bindings/BGSBGSShaderParticleGeometryDataBindings.cpp:26
// Same code as 0x1413f1340 (matched). Original name unknown.

void BSTempEffectSPG_FadeInSPG(void* a_target, float a_value);

void GameScript_mem_ShaderParticleGeometry_Apply(void* a_context, void* a_source, void* a_target, float a_value)
{
	BSTempEffectSPG_FadeInSPG(a_target, a_value);
}

// @f4 0x1413b72e0  game/script/bindings/BGSBGSShaderParticleGeometryDataBindings.cpp:37
// Same code as 0x1413f1340 (matched). Original name unknown.

void BSTempEffectSPG_FadeOutSPG(void* a_target, float a_value);

void GameScript_mem_ShaderParticleGeometry_Remove(void* a_context, void* a_source, void* a_target, float a_value)
{
	BSTempEffectSPG_FadeOutSPG(a_target, a_value);
}

// @f4 0x1413b7300  game/script/bindings/BGSBGSShaderParticleGeometryDataBindings.cpp:47
// src: STRING "ShaderParticleGeometry" (the script object type name it passes); reasoned name. It forwards the type id 0x3B and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSShaderParticleGeometryDataTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x3B, "ShaderParticleGeometry");
}

// @f4 0x1413b74f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSShaderParticleGeometryData_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_BGSShaderParticleGeometryData[];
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

NativeFunction* BSScript_NativeFunction1_BGSShaderParticleGeometryData_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_BGSShaderParticleGeometryData;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BGSShaderParticleGeometryData_void_float_ctor

// @f4 0x1413b75a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSShaderParticleGeometryData(void* apArg1, int apArg2)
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

// @f4 0x1413b7600  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSShaderParticleGeometryData {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSShaderParticleGeometryData: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* BSScript_TypeTraits_BGSShaderParticleGeometryData_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSShaderParticleGeometryData(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSShaderParticleGeometryData_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSShaderParticleGeometryData

// @f4 0x1413b76e0  bsscript/bsscripttypetraitsobject.inl:318
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSShaderParticleGeometryData_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x3bu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x3bu, handle);
            }
        }
    }
    return result;
}

// @f4 0x1413b77a0  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSShaderParticleGeometryData(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413b77b0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSShaderParticleGeometryData_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSShaderParticleGeometryData_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b77c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSShaderParticleGeometryData {
class BGSShaderParticleGeometryData;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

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

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSShaderParticleGeometryData(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSShaderParticleGeometryData(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSShaderParticleGeometryData, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSShaderParticleGeometryData

// @f4 0x1413b7860  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSShaderParticleGeometryData_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x3b, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSShaderParticleGeometryData_TypeMatches

// @f4 0x142ad7f80  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142ad7fb0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings {

extern BSFixedString sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings; // sEmptyStateNameC // src: PDB 1.10.155
extern const unsigned char str_empty[];

void __fastcall BSFixedString_ctor_char(BSFixedString *thisPtr, const unsigned char *src); // BSFixedString::BSFixedString // src: PDB 1.10.155
__int64 __fastcall atexit_atonexit(void (*func)(void)); // atexit wrapper
void __fastcall atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings(void); // dynamic atexit destructor for sEmptyStateNameC // src: PDB 1.10.155

// Dynamic initializer for sEmptyStateNameC // src: PDB 1.10.155
void __fastcall init_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings(void)
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142ad7fe0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142ad8010  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings);
}

// @f4 0x142ad8040  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142bf9090
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142bf90a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142bf90b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSShaderParticleGeometryDataBindings); }

// @f4 0x142bf90c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSShaderParticleGeometryDataBindings

// @f4 0x142bf90d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSShaderParticleGeometryDataBindings
