// Functions of game/script/bindings/BGSAlchemyItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <utility>
#include <stddef.h>
#include <new>
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"

// @f4 0x1413a4f40  game/script/bindings/BGSAlchemyItemBindings.cpp:20
struct Holder {
    Sink* sink;
};

// Reports entry 48 as "Potion".  src: STRING "Potion"
void GameScript_BindAlchemyItemTypeToScript(Holder* holder)
{
    holder->sink->Report(48, "Potion");
}

// @f4 0x1413a5060  game/script/bindings/BGSAlchemyItemBindings.cpp:29
struct Record { unsigned char unknown[0xb0]; int count; };

bool GameScript_BindAlchemyItemToScript_mem_Potion_IsHostile_Potion_IsHostile(void*, void*, const Record* self)
{
    return self->count > 0;
}

// @f4 0x1413a5090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAlchemyItemBindings_lambda_17d3f0b8_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSAlchemyItemBindings_lambda_17d3f0b8_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSAlchemyItemBindings_lambda_17d3f0b8_operator_call

// @f4 0x1413a5110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAlchemyItemBindings_lambda_20407948_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSAlchemyItemBindings_lambda_20407948_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSAlchemyItemBindings_lambda_20407948_operator_call

// @f4 0x1413a51a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAlchemyItemBindings_lambda_4ded5935_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAlchemyItemBindings_lambda_4ded5935_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAlchemyItemBindings_lambda_4ded5935_operator_call

// @f4 0x1413a51c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSAlchemyItemBindings_lambda_4ded5935_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1413a51f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAlchemyItemBindings_lambda_0133b0e9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSAlchemyItemBindings_lambda_0133b0e9_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSAlchemyItemBindings_lambda_0133b0e9_operator_call

// @f4 0x1413a5240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAlchemyItemBindings_lambda_0133b0e9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAlchemyItemBindings_lambda_0133b0e9_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAlchemyItemBindings_lambda_0133b0e9_helper_func_cdecl

// @f4 0x1413a52a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_AlchemyItem_bool_ctor {
struct AlchemyItem;
struct NativeAlchemyPredicate;

typedef bool (*AlchemyPredicate)(AlchemyItem*);

extern void* BSScript_NativeFunction0_AlchemyItem_bool_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeAlchemyPredicate* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeAlchemyPredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum PrimitiveKind { kBoolean = 5 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit TypeInfo(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeAlchemyPredicate
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    AlchemyPredicate predicate;

    NativeAlchemyPredicate* BSScript_NativeFunction0_AlchemyItem_bool_ctor(const char* name, const char* scriptClass, AlchemyPredicate callback);
};

NativeAlchemyPredicate* NativeAlchemyPredicate::BSScript_NativeFunction0_AlchemyItem_bool_ctor(const char* asName, const char* asObjName,
                                                          AlchemyPredicate apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
    predicate = apStub;
    dispatch = &BSScript_NativeFunction0_AlchemyItem_bool_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = TypeInfo(TypeInfo::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_AlchemyItem_bool_ctor

// @f4 0x1413a5330
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_AlchemyItem_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413a5390  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_AlchemyItem {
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
Actor* BSScript_TypeTraits_AlchemyItem_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_AlchemyItem(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_AlchemyItem_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_AlchemyItem

// @f4 0x1413a5450  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_AlchemyItem_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x30)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x30u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x30u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_AlchemyItem_ExtractFromVariable

// @f4 0x1413a5510  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_AlchemyItem_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413a5520  bsscript/bsscripttypetraits.h:94
// src: reasoned - non-null pointer at 0x0
bool BSScript_SelfTraits_AlchemyItem_IsValid(void* self)
{
    return (*(void**)((char*)self + 0x0)) != nullptr;
}

// @f4 0x1413a5530  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_AlchemyItem_bool_MarshallAndDispatch {
struct VMValue;
struct VMStack;
struct VirtualMachine;

// One call frame on a script stack.
struct StackFrame
{
    VMStack* stack;
};

typedef bool (*AlchemyItemCallback)();

uint32_t BSScript_Stack_GetPageForFrame(VMStack* stack, StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_AlchemyItem(VMValue* result, AlchemyItemCallback callback, VirtualMachine* vm, uint32_t stackID, void* baseValue);

// Papyrus native function binding on an AlchemyItem taking no arguments and returning a bool.
struct AlchemyItemNativeFunction
{
    uint8_t pad00[0x50];
    AlchemyItemCallback callback;  // 0x50

    bool BSScript_NativeFunction0_AlchemyItem_bool_MarshallAndDispatch(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue, StackFrame* frame);
};

// Sets up the frame's arguments (there are none) and invokes the bound callback.
bool AlchemyItemNativeFunction::BSScript_NativeFunction0_AlchemyItem_bool_MarshallAndDispatch(VMValue* arSelf, VirtualMachine* arVM, uint32_t auiStackID, void* arRetVal,
                                              StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->stack, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_AlchemyItem(arSelf, callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_AlchemyItem_bool_MarshallAndDispatch

// @f4 0x1413a5590  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_AlchemyItem_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x30, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_AlchemyItem_TypeMatches

// @f4 0x142ad62d0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSAlchemyItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSAlchemyItemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings

// @f4 0x142ad6300  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSAlchemyItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSAlchemyItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings

// @f4 0x142ad6330  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSAlchemyItemBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSAlchemyItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSAlchemyItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSAlchemyItemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSAlchemyItemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSAlchemyItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSAlchemyItemBindings

// @f4 0x142ad6360  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSAlchemyItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSAlchemyItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSAlchemyItemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSAlchemyItemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSAlchemyItemBindings);
}

// @f4 0x142ad6390  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings

// @f4 0x142bf8610
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSAlchemyItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSAlchemyItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSAlchemyItemBindings

// @f4 0x142bf8620
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSAlchemyItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSAlchemyItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSAlchemyItemBindings

// @f4 0x142bf8630
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSAlchemyItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSAlchemyItemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSAlchemyItemBindings); }

// @f4 0x142bf8640
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSAlchemyItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSAlchemyItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSAlchemyItemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSAlchemyItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSAlchemyItemBindings

// @f4 0x142bf8650
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAlchemyItemBindings
