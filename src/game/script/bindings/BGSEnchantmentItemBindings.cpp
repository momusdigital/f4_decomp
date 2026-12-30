// Functions of game/script/bindings/BGSEnchantmentItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/ScriptObjectRef.h"

// @f4 0x1413bf3f0  game/script/bindings/BGSEnchantmentItemBindings.cpp:20
// src: STRING "Enchantment" (the script object type name it passes); reasoned name. It forwards the type id 0x18 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindEnchantmentItemTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x18, "Enchantment");
}

// @f4 0x1413bf510  game/script/bindings/BGSEnchantmentItemBindings.cpp:29
struct Record { unsigned char unknown[0xb0]; int count; };

bool GameScript_BindEnchantmentItemToScript_mem_Enchantment_IsHostile_Enchantment_IsHostile(void*, void*, const Record* self)
{
    return self->count > 0;
}

// @f4 0x1413bf540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEnchantmentItemBindings_lambda_375af456_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSEnchantmentItemBindings_lambda_375af456_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSEnchantmentItemBindings_lambda_375af456_operator_call

// @f4 0x1413bf5c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEnchantmentItemBindings_lambda_dffa382e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSEnchantmentItemBindings_lambda_dffa382e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSEnchantmentItemBindings_lambda_dffa382e_operator_call

// @f4 0x1413bf650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEnchantmentItemBindings_lambda_43758ad8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSEnchantmentItemBindings_lambda_43758ad8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSEnchantmentItemBindings_lambda_43758ad8_operator_call

// @f4 0x1413bf670  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSEnchantmentItemBindings_lambda_43758ad8_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x1413bf6a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEnchantmentItemBindings_lambda_cfbc4ffc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEnchantmentItemBindings_lambda_cfbc4ffc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEnchantmentItemBindings_lambda_cfbc4ffc_operator_call

// @f4 0x1413bf6f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEnchantmentItemBindings_lambda_cfbc4ffc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEnchantmentItemBindings_lambda_cfbc4ffc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEnchantmentItemBindings_lambda_cfbc4ffc_helper_func_cdecl

// @f4 0x1413bf750  bsscript/bsscriptnativefunctionimpl.inl:56
extern char BSScript_NativeFunction0_EnchantmentItem_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_EnchantmentItem_bool_ctor(Function* object, void* first, void* second, void* callback) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &BSScript_NativeFunction0_EnchantmentItem_bool_vftable;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}

// @f4 0x1413bf7e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_EnchantmentItem_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413bf840  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_EnchantmentItem {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct VariableCopy
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit VariableCopy(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~VariableCopy() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	VariableCopy& operator=(VariableCopy&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_EnchantmentItem_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_EnchantmentItem(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_EnchantmentItem_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_EnchantmentItem

// @f4 0x1413bf900  bsscript/bsscripttypetraitsobject.inl:318
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_EnchantmentItem_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x18u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x18u, handle);
            }
        }
    }
    return result;
}

// @f4 0x1413bf9c0  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_EnchantmentItem_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413bf9d0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_EnchantmentItem_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_EnchantmentItem_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413bf9e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_EnchantmentItem_bool_MarshallAndDispatch {
class EnchantmentItem;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_EnchantmentItem(BSScript::Variable& baseValue, BSScript::NativeFunction0<EnchantmentItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_EnchantmentItem(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<EnchantmentItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_EnchantmentItem_bool_MarshallAndDispatch

// @f4 0x1413bfa40  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_EnchantmentItem_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x18, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_EnchantmentItem_TypeMatches

// @f4 0x142ad8be0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSEnchantmentItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSEnchantmentItemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings

// @f4 0x142ad8c10  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSEnchantmentItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSEnchantmentItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings

// @f4 0x142ad8c40  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSEnchantmentItemBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSEnchantmentItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSEnchantmentItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSEnchantmentItemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSEnchantmentItemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSEnchantmentItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSEnchantmentItemBindings

// @f4 0x142ad8c70  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSEnchantmentItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSEnchantmentItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSEnchantmentItemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSEnchantmentItemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSEnchantmentItemBindings);
}

// @f4 0x142ad8ca0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings

// @f4 0x142bf95b0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSEnchantmentItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSEnchantmentItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSEnchantmentItemBindings

// @f4 0x142bf95c0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSEnchantmentItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSEnchantmentItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSEnchantmentItemBindings

// @f4 0x142bf95d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSEnchantmentItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSEnchantmentItemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSEnchantmentItemBindings); }

// @f4 0x142bf95e0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSEnchantmentItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSEnchantmentItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSEnchantmentItemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSEnchantmentItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSEnchantmentItemBindings

// @f4 0x142bf95f0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEnchantmentItemBindings
