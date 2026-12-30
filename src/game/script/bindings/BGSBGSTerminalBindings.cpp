// Functions of game/script/bindings/BGSBGSTerminalBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ScriptObjectRef.h"
#include "shared/TwoPointers.h"

// @f4 0x1413b84d0  bsmain/BSModelDB.h:365
TwoPointers* BGSBGSTerminalBindings_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x1413b84f0  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSBGSTerminalBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413b8530  game/script/bindings/BGSBGSTerminalBindings.cpp:28
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
void PipboyManager_PlayPipboyOpenTerminalAnim(void*, void*, void*);

void GameScript_mem_Terminal_ShowOnPipboy(void* apArg1, void* apArg2, void* apArg3)
{
    PipboyManager_PlayPipboyOpenTerminalAnim(BSTSingletonSDMBase_pinstanceS_PipboyManager, apArg3, apArg3);
}

// @f4 0x1413b8550  game/script/bindings/BGSBGSTerminalBindings.cpp:38
// src: STRING "Terminal" (the script object type name it passes); reasoned name. It forwards the type id 0x37 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSTerminalTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x37, "Terminal");
}

// @f4 0x1413b8680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSTerminalBindings_lambda_945513ed_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSTerminalBindings_lambda_945513ed_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_945513ed_operator_call

// @f4 0x1413b8700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSTerminalBindings_lambda_69a3c76d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSTerminalBindings_lambda_69a3c76d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_69a3c76d_operator_call

// @f4 0x1413b8780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSTerminalBindings_lambda_d6e678bb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSTerminalBindings_lambda_d6e678bb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_d6e678bb_operator_call

// @f4 0x1413b8800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSTerminalBindings_lambda_1ed15f1a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSTerminalBindings_lambda_1ed15f1a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_1ed15f1a_operator_call

// @f4 0x1413b8880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSTerminalBindings_lambda_13efb577_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSTerminalBindings_lambda_13efb577_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_13efb577_operator_call

// @f4 0x1413b88f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_6255d550_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSTerminalBindings_lambda_6255d550_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_6255d550_operator_call

// @f4 0x1413b8940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_6255d550_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSTerminalBindings_lambda_6255d550_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_6255d550_helper_func_cdecl

// @f4 0x1413b89a0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSTerminalBindings_lambda_dd4e0f8a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1413b89c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_dd4e0f8a_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSBGSTerminalBindings_lambda_dd4e0f8a_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_dd4e0f8a_helper_func_cdecl

// @f4 0x1413b89f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_7b7ed15f_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSTerminalBindings_lambda_7b7ed15f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_7b7ed15f_operator_call

// @f4 0x1413b8a10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_7b7ed15f_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BGSBGSTerminalBindings_lambda_7b7ed15f_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_7b7ed15f_helper_func_cdecl

// @f4 0x1413b8a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_6f9d85a0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSTerminalBindings_lambda_6f9d85a0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_6f9d85a0_operator_call

// @f4 0x1413b8ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_6f9d85a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSTerminalBindings_lambda_6f9d85a0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_6f9d85a0_helper_func_cdecl

// @f4 0x1413b8b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_4afb12c0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSTerminalBindings_lambda_4afb12c0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_4afb12c0_operator_call

// @f4 0x1413b8b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSTerminalBindings_lambda_4afb12c0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSBGSTerminalBindings_lambda_4afb12c0_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSBGSTerminalBindings_lambda_4afb12c0_helper_func_cdecl

// @f4 0x1413b8ba0  bsscript/bsscriptnativefunctionimpl.inl:56
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSTerminal_void_vftable[];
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
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_BGSTerminal_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_BGSTerminal_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}

// @f4 0x1413b8c30
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSTerminal_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413b8c90  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTerminal {
// BSScript::Variable: 16-byte Papyrus VM value, raw type word at +0 and the
// payload at +8. The destructor is BSScript_Variable_Cleanup (src: modding community,
// F4SE/CommonLibF4 BSScript::Variable).
class Variable
{
public:
    union
    {
        uint64_t m_raw;      // +0: type word plus its padding, exchanged as one unit
        uint32_t m_type;     // +0
    };
    union
    {
        uint64_t m_raw;
        void* m_ptr;
        int32_t m_int;
        float m_float;
        bool m_bool;
    } m_value;               // +8
};

extern Variable BSScript_Variable_QNoneValue_noneVar;       // default value used by this dispatch path
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;   // one-shot construction flag for it

extern void* BSScript_TypeTraits_BGSTerminal_ExtractFromVariable(void* base, void* key);
extern void BSScript_Variable_Assign(Variable* dest, const Variable* src);
extern void BSScript_Variable_Cleanup(Variable* self);
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();         // exit-time destructor of BSScript_Variable_QNoneValue_noneVar
extern int atexit_atonexit(void (*callback)());

// src: reasoned name (static-function dispatch helper; callback lookup and
// default-result copy, no RTTI provenance)
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTerminal(void* arSelf, void (*apStub)(void*, unsigned int, void*), void* apVM, unsigned int auiStackID, Variable* arRetValue)
{
    bool done = true;
    void* found = BSScript_TypeTraits_BGSTerminal_ExtractFromVariable(arSelf, apVM);
    if (found)
        apStub(apVM, auiStackID, found);
    else
        done = false;

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        unsigned int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript_Variable_QNoneValue_noneVar.m_raw = 0;
        BSScript_Variable_QNoneValue_noneVar.m_type = 0;
        BSScript_Variable_QNoneValue_noneVar.m_value.m_raw = 0;
        BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }

    Variable packed;
    packed.m_raw = 0;
    packed.m_type = 0;
    packed.m_value.m_raw = 0;
    BSScript_Variable_Assign(&packed, &BSScript_Variable_QNoneValue_noneVar);

    std::swap(arRetValue->m_raw, packed.m_raw);
    std::swap(packed.m_value.m_raw, arRetValue->m_value.m_raw);
    BSScript_Variable_Cleanup(&packed);
    return done;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSTerminal

// @f4 0x1413b8d70  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSTerminal_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSTerminal_ExtractFromVariable(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x37u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x37u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSTerminal_ExtractFromVariable

// @f4 0x1413b8e30  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSTerminal_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413b8e40  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSTerminal_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSTerminal_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b8e50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSTerminal_void_MarshallAndDispatch {
class BGSTerminal;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSTerminal(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSTerminal, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSTerminal(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSTerminal, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSTerminal_void_MarshallAndDispatch

// @f4 0x1413b8eb0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSTerminal_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x37, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSTerminal_TypeMatches

// @f4 0x142ad8430  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSTerminalBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSTerminalBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSTerminalBindings, 0);
}

// @f4 0x142ad8440  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSTerminalBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSTerminalBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings

// @f4 0x142ad8470  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSTerminalBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSTerminalBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings

// @f4 0x142ad84a0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSTerminalBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSTerminalBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings

// @f4 0x142ad84d0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSTerminalBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSTerminalBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings

// @f4 0x142ad8500  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings

// @f4 0x142bf91d0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bf9290
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSTerminalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSTerminalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSTerminalBindings

// @f4 0x142bf92a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSTerminalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSTerminalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSTerminalBindings

// @f4 0x142bf92b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSTerminalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSTerminalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSTerminalBindings

// @f4 0x142bf92c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSTerminalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSTerminalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSTerminalBindings

// @f4 0x142bf92d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSTerminalBindings
