// Functions of game/script/bindings/BGSBGSSoundCategorySnapshotBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "shared/HandlePolicy.h"
#include "shared/ScriptObjectRef.h"

// @f4 0x1412c82d0  game/script/bindings/BGSBGSSoundCategorySnapshotBindings.cpp:26
// Same code as 0x1413f1340 (matched). Original name unknown.

void TESAudio_PushCategorySnapshot(void* a_target, float a_value);

void GameScript_mem_SoundCategorySnapshot_Push(void* a_context, void* a_source, void* a_target, float a_value)
{
	TESAudio_PushCategorySnapshot(a_target, a_value);
}

// @f4 0x1412c82f0  game/script/bindings/BGSBGSSoundCategorySnapshotBindings.cpp:37
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESAudio_RemoveCategorySnapshot(void*, void*, void*);

void GameScript_mem_SoundCategorySnapshot_Remove(void* apArg1, void* apArg2, void* apArg3)
{
    TESAudio_RemoveCategorySnapshot(apArg3, apArg2, apArg3);
}

// @f4 0x1412c8300  game/script/bindings/BGSBGSSoundCategorySnapshotBindings.cpp:47
// src: STRING "SoundCategorySnapshot" (the script object type name it passes); reasoned name. It forwards the type id 0x98 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSSoundCategorySnapshotTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x98, "SoundCategorySnapshot");
}

// @f4 0x1412c84d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_ctor

// @f4 0x1412c8550  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_ctor

// @f4 0x1412c8610
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSSoundCategorySnapshot {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_scalar_deleting_dtor_BGSSoundCategorySnapshot(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSSoundCategorySnapshot

// @f4 0x1412c8670
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundCategorySnapshot {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundCategorySnapshot(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundCategorySnapshot

// @f4 0x1412c86d0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategorySnapshot {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback; then the script result is reset to a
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

Item* BSScript_TypeTraits_BGSSoundCategorySnapshot_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategorySnapshot(ItemSource* arSelf, ItemCallback apStub, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSSoundCategorySnapshot_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategorySnapshot

// @f4 0x1412c87b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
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

Item* BSScript_TypeTraits_BGSSoundCategorySnapshot_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot(ItemSource* arSelf, ItemCallback apStub, float p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSSoundCategorySnapshot_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot

// @f4 0x1412c8890  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSSoundCategorySnapshot_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x98)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x98u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x98u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundCategorySnapshot_ExtractFromVariable

// @f4 0x1412c8950  bsscript/bsscripttypetraitsfloat.inl:42
char* BSScript_Stack_GetStackFrameVariable(char*, char*, uint32_t, uint32_t);
uint32_t BSScript_TypeInfo_GetRawType(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float BSScript_TypeTraits_float_GetFromStackFrame(char* akFrame, uint32_t auiIndex, uint32_t auiPageHint)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((akFrame + 0x38));
    if (auiIndex < value1) {
        char* value2 = *reinterpret_cast<char**>(akFrame);
        char* result3 = BSScript_Stack_GetStackFrameVariable(value2, akFrame, auiIndex, auiPageHint);
        uint32_t result4 = BSScript_TypeInfo_GetRawType(result3);
        if (result4 == 4) {
            float value5 = *reinterpret_cast<float*>((result3 + 0x8));
            return value5;
        }
        return 0.0f;
    }
    return 0.0f;
}

// @f4 0x1412c89b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategorySnapshot_void_HasStub

// @f4 0x1412c89c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategorySnapshot_void_float_HasStub

// @f4 0x1412c89d0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSSoundCategorySnapshot_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSSoundCategorySnapshot_IsValid()
{
    return vtable != 0;
}

// @f4 0x1412c89e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSSoundCategorySnapshot {
class BGSSoundCategorySnapshot;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategorySnapshot(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategorySnapshot(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSSoundCategorySnapshot, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSSoundCategorySnapshot

// @f4 0x1412c8a40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundCategorySnapshot {
class BGSSoundCategorySnapshot;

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

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSSoundCategorySnapshot, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSSoundCategorySnapshot

// @f4 0x1412c8ae0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSSoundCategorySnapshot_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x98, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundCategorySnapshot_TypeMatches

// @f4 0x142ad2240  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings

// @f4 0x142ad2270  bsscript/bsscriptconstants.h:42
struct FixedString;
extern FixedString sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings();
int atexit_atonexit(void (*cleanup)());

int init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings, "");
    return atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings);
}

// @f4 0x142ad22a0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings

// @f4 0x142ad22d0  bsscript/bsscriptconstants.h:44
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategorySnapshotBindings();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategorySnapshotBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSSoundCategorySnapshotBindings, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategorySnapshotBindings);
}

// @f4 0x142ad2300  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings

// @f4 0x142bf6da0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSoundCategorySnapshotBindings); }

// @f4 0x142bf6db0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategorySnapshotBindings

// @f4 0x142bf6dc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSoundCategorySnapshotBindings); }

// @f4 0x142bf6dd0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategorySnapshotBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategorySnapshotBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSoundCategorySnapshotBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategorySnapshotBindings

// @f4 0x142bf6de0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSoundCategorySnapshotBindings); }
