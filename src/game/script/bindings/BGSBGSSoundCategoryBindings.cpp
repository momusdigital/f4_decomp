// Functions of game/script/bindings/BGSBGSSoundCategoryBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>
#include "shared/HandlePolicy.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "types/BSSoundCategoryHandle.h"

// @f4 0x1413b78d0  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:27
namespace ns_GameScript_mem_SoundCategory_Pause {
struct EventSource;
void BSSoundCategoryHandle_ctor(BSSoundCategoryHandle* scope, EventSource* source);
void BSSoundCategoryHandle_Pause(BSSoundCategoryHandle* scope, void* a, void* b);

struct SourceOwnerBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct EventSource {
    uint64_t unk00;
};

struct SourceOwner : SourceOwnerBase, EventSource {
};

// Opens a scope on owner's event source and fires it with no arguments.
void GameScript_mem_SoundCategory_Pause(void* apVM, void* auiStackID, SourceOwner* owner) {
    BSSoundCategoryHandle scope;
    BSSoundCategoryHandle_ctor(&scope, owner);
    BSSoundCategoryHandle_Pause(&scope, 0, 0);
}
}   // namespace ns_GameScript_mem_SoundCategory_Pause

// @f4 0x1413b7910  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:41
namespace ns_GameScript_mem_SoundCategory_UnPause {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* BSSoundCategoryHandle_ctor(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee
extern "C" void BSSoundCategoryHandle_Unpause(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name
//
// The unused first two parameters are what put the live argument in r8; the
// 8-byte local is then allocated in r8's home slot (`lea rcx,[rsp+0x40]`).
void GameScript_mem_SoundCategory_UnPause(void* apVM, void* auiStackID, void* pArgument)
{
    Wrapper kWrapper;

    BSSoundCategoryHandle_ctor(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    BSSoundCategoryHandle_Unpause(&kWrapper, NULL, NULL);
}
}   // namespace ns_GameScript_mem_SoundCategory_UnPause

// @f4 0x1413b7950  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:54
namespace ns_GameScript_mem_SoundCategory_Mute {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* BSSoundCategoryHandle_ctor(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee (sibling of
// BSSoundCategoryHandle_Unpause)
extern "C" void BSSoundCategoryHandle_Mute(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name (sibling of 0x1413b7910; differs only in the finisher)
void GameScript_mem_SoundCategory_Mute(void* apVM, void* auiStackID, void* pArgument)
{
    Wrapper kWrapper;

    BSSoundCategoryHandle_ctor(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    BSSoundCategoryHandle_Mute(&kWrapper, NULL, NULL);
}
}   // namespace ns_GameScript_mem_SoundCategory_Mute

// @f4 0x1413b7990  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:67
namespace ns_GameScript_mem_SoundCategory_UnMute {
// Stores the object pointer in the holder.  src: reasoned name
extern "C" void* BSSoundCategoryHandle_ctor(void* aHolder, void* aObject);

// Applies the holder's state to its object.  src: reasoned name
extern "C" void BSSoundCategoryHandle_Unmute(void* aHolder, unsigned char aFlag, unsigned short aMode);

// The temporary holder.  src: reasoned name
struct Holder
{
    void* m_pObject;  // 0x00
};

// Builds a temporary reference to the owner's sub-object.
// src: reasoned name
void GameScript_mem_SoundCategory_UnMute(void* apVM, void* auiStackID, void* apSelf)
{
    Holder catHandle;
    BSSoundCategoryHandle_ctor(&catHandle, apSelf != NULL ? (char*)apSelf + 0x30 : NULL);
    BSSoundCategoryHandle_Unmute(&catHandle, 0, 0);
}
}   // namespace ns_GameScript_mem_SoundCategory_UnMute

// @f4 0x1413b79d0  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:81
namespace ns_GameScript_mem_SoundCategory_SetVolume {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSSoundCategoryHandle_ctor(void*, void*, Object*);
void BSSoundCategoryHandle_SetVolume(void*, float);

void GameScript_mem_SoundCategory_SetVolume(void* apVM, void* auiStackID, Object* apArg3, float arg1)
{
    __int64 tmp;
    void* value;
    if (apArg3 != 0)
    {
        value = &apArg3->m30;
    }
    else
    {
        value = 0;
    }
    BSSoundCategoryHandle_ctor(&tmp, value, apArg3);
    BSSoundCategoryHandle_SetVolume(&tmp, arg1);
}
}   // namespace ns_GameScript_mem_SoundCategory_SetVolume

// @f4 0x1413b7a10  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:95
namespace ns_GameScript_mem_SoundCategory_SetFrequency {
// Interface part of the holder, at offset 0x30.
struct Target {
    void* vtbl;
};

struct Holder {
    char pad00[0x30];
    Target target;
};

// Small handle built on the stack around a target.
struct TargetHandle {
    void* ref;

    void BSSoundCategoryHandle_ctor(Target* target);
    void BSSoundCategoryHandle_SetFrequency(float value);
};

// Wraps the holder's target in a handle (none for a null holder) and passes the value to it.
// src: reasoned (FUN_ placeholder until the owning class is known)
void GameScript_mem_SoundCategory_SetFrequency(void* apVM, void* auiStackID, Holder* holder, float arg1)
{
    TargetHandle handle;
    handle.BSSoundCategoryHandle_ctor(holder ? &holder->target : 0);
    handle.BSSoundCategoryHandle_SetFrequency(arg1);
}
}   // namespace ns_GameScript_mem_SoundCategory_SetFrequency

// @f4 0x1413b7a50  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:108
// src: STRING "SoundCategory" (the script object type name it passes); reasoned name. It forwards the type id 0x86 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSSoundCategoryTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x86, "SoundCategory");
}

// @f4 0x1413b7e70  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSSoundCategory_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSSoundCategory_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSSoundCategory_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_ctor

// @f4 0x1413b7ef0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BGSSoundCategory_void_float_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BGSSoundCategory_void_float_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BGSSoundCategory_void_float_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_ctor

// @f4 0x1413b7fb0
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSSoundCategory_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_scalar_deleting_dtor

// @f4 0x1413b8010
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundCategory {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundCategory(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSSoundCategory

// @f4 0x1413b8070  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategory {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategory

// @f4 0x1413b8150  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategory {
struct Variable;

extern "C" void BSScript_Variable_Assign(Variable* self, const Variable* other);
extern "C" void BSScript_Variable_Cleanup(Variable* self);

// A 16-byte script value: the first word is the tagged representation (a small
// immediate value or a tagged pointer) and the second the payload that the tag
// describes.  The destructor and the assignment are the engine's own routines.
// src: reasoned name (tagged script value, tagged-immediate shape in the code)
struct Variable {
    union {
        uint64_t representation;
        uint32_t VarType_uData_eRawType;
    };
    void* payload;

    Variable() {
        representation = 0;
        VarType_uData_eRawType = 0;
        payload = 0;
    }

    Variable& operator=(const Variable& other) {
        BSScript_Variable_Assign(this, &other);
        return *this;
    }

    void swap(Variable& other) {
        uint64_t tag = representation;
        uint64_t otherTag = other.representation;
        other.representation = tag;
        void* otherData = other.payload;
        representation = otherTag;
        void* data = payload;
        payload = otherData;
        other.payload = data;
    }

    ~Variable() { BSScript_Variable_Cleanup(this); }
};

extern "C" void* BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(void* a1, void* a4, float value);
extern "C" void atexit_atonexit(void* registration);

extern "C" Variable BSScript_Variable_QNoneValue_noneVar;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" uint8_t atexit_BSScript_Variable_QNoneValue_noneVar_address;

typedef void (*VisitFunc)(void* context, int mode, void* hit, float value);

// Looks the hit up, reports it through the visitor and hands the caller a copy
// of the cached script value.
extern "C" bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategory(void* arSelf, VisitFunc apStub, float p1, void* apVM, int auiStackID,
                              Variable* arRetValue) {
    bool ok = true;
    void* hit = BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(arSelf, apVM, p1);
    if (hit)
        apStub(apVM, auiStackID, hit, p1);
    else
        ok = false;

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable();
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }

    Variable temp;
    temp = BSScript_Variable_QNoneValue_noneVar;
    temp.swap(*arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategory

// @f4 0x1413b8230  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x86u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x86u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundCategory_ExtractFromVariable

// @f4 0x1413b82f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSSoundCategory_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_HasStub

// @f4 0x1413b8300  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSSoundCategory_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_HasStub

// @f4 0x1413b8310  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSSoundCategory_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSSoundCategory_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b8320  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_MarshallAndDispatch {
class BGSSoundCategory;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategory(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSSoundCategory, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSSoundCategory(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSSoundCategory, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSSoundCategory_void_MarshallAndDispatch

// @f4 0x1413b8380  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_MarshallAndDispatch {
class BGSSoundCategory;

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

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategory(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundCategory, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategory(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSSoundCategory, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSSoundCategory_void_float_MarshallAndDispatch

// @f4 0x1413b8420  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSSoundCategory_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x86, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundCategory_TypeMatches

// @f4 0x142ad8070  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSSoundCategoryBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSSoundCategoryBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad80a0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSSoundCategoryBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSSoundCategoryBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad80d0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSSoundCategoryBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSSoundCategoryBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad8100  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSSoundCategoryBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSSoundCategoryBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142ad8130  bsscript/bsscriptconstants.h:43
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings);
}

// @f4 0x142bf90e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf90f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf9100
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf9110
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSoundCategoryBindings

// @f4 0x142bf9120
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSoundCategoryBindings
