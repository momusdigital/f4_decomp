// Functions of game/script/bindings/BGSEffectSettingBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <cstdlib>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <string.h>
#include "BSFixedString.h"
#include <memory>
#include "shared/ManagedObject.h"

// @f4 0x1413bed90  game/script/bindings/BGSEffectSettingBindings.cpp:38
// src: STRING "MagicEffect" (the script object type name it passes); reasoned name. It forwards the type id 0x15 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindEffectSettingTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x15, "MagicEffect");
}

// @f4 0x1413beee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEffectSettingBindings_lambda_9b0357a6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSEffectSettingBindings_lambda_9b0357a6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSEffectSettingBindings_lambda_9b0357a6_operator_call

// @f4 0x1413bef60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEffectSettingBindings_lambda_50c9617b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSEffectSettingBindings_lambda_50c9617b_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSEffectSettingBindings_lambda_50c9617b_operator_call

// @f4 0x1413beff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEffectSettingBindings_lambda_30637fa6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSEffectSettingBindings_lambda_30637fa6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSEffectSettingBindings_lambda_30637fa6_operator_call

// @f4 0x1413bf010  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSEffectSettingBindings_lambda_30637fa6_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x1413bf040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEffectSettingBindings_lambda_f82799ea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEffectSettingBindings_lambda_f82799ea_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEffectSettingBindings_lambda_f82799ea_operator_call

// @f4 0x1413bf090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEffectSettingBindings_lambda_f82799ea_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEffectSettingBindings_lambda_f82799ea_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEffectSettingBindings_lambda_f82799ea_helper_func_cdecl

// @f4 0x1413bf0f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_EffectSetting_bool_ctor {
extern char BSScript_NativeFunction0_EffectSetting_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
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
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_EffectSetting_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_EffectSetting_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_EffectSetting_bool_ctor

// @f4 0x1413bf170  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction0_EffectSetting_BSFixedString_ctor {
extern const void* const BSScript_NativeLatentFunction0_EffectSetting_BSFixedString_vftable; // ??_7?$NativeLatentFunction0@VEffectSetting@@AEBVBSFixedString@@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<EffectSetting, BSFixedString, ...> (vtable ??_7?$NativeLatentFunction0@VEffectSetting@@AEBVBSFixedString@@@BSScript@@6B@): a latent native member function of EffectSetting.
class EffectSettingLatentNativeFunction0
{
public:
    typedef void* Callback;

    EffectSettingLatentNativeFunction0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction0_EffectSetting_bool_ctor(BSScript::EffectSettingLatentNativeFunction0* function, const char* name, const char* className,
                   BSScript::EffectSettingLatentNativeFunction0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<EffectSetting, BSFixedString, ...> vtable); BSFixedString is script type 2
EffectSettingLatentNativeFunction0::EffectSettingLatentNativeFunction0(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction0_EffectSetting_bool_ctor(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction0_EffectSetting_BSFixedString_vftable;
    apVM = TypeInfo(2); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction0_EffectSetting_BSFixedString_ctor

// @f4 0x1413bf1e0
namespace ns_BSScript_NativeFunction0_EffectSetting_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_EffectSetting_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_EffectSetting_bool_scalar_deleting_dtor

// @f4 0x1413bf240
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager initFence

extern void BSScript_NF_util_NativeFunctionBase_dtor(void *thisPtr);                        // BSScript::NF_util::NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSScript::NativeLatentFunction0<EffectSetting, BSFixedString const &>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSScript_NativeLatentFunction0_scalar_deleting_dtor_EffectSetting(void *thisPtr, int shouldDeallocate)
{
    BSScript_NF_util_NativeFunctionBase_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }

    return thisPtr;
}

// @f4 0x1413bf2a0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_EffectSetting_bool {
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
Actor* BSScript_TypeTraits_EffectSetting_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_EffectSetting_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_EffectSetting_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_EffectSetting_bool

// @f4 0x1413bf360  bsscript/bsscriptnativefunctionimpl.inl:160
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_EffectSetting_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}

// @f4 0x1413bf370  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_EffectSetting_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_EffectSetting_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413bf380  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_EffectSetting_bool_MarshallAndDispatch {
class EffectSetting;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_EffectSetting_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<EffectSetting, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_EffectSetting_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<EffectSetting, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_EffectSetting_bool_MarshallAndDispatch

// @f4 0x142ad8ab0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEffectSettingBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEffectSettingBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEffectSettingBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEffectSettingBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEffectSettingBindings

// @f4 0x142ad8ac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings

// @f4 0x142ad8ad0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSEffectSettingBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSEffectSettingBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings

// @f4 0x142ad8b00  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSEffectSettingBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSEffectSettingBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSEffectSettingBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSEffectSettingBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSEffectSettingBindings);
}

// @f4 0x142ad8b30  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSEffectSettingBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSEffectSettingBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSEffectSettingBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSEffectSettingBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSEffectSettingBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSEffectSettingBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSEffectSettingBindings

// @f4 0x142ad8b60  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSEffectSettingBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSEffectSettingBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings

// @f4 0x142ad8b90  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSEffectSettingBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSEffectSettingBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings

// @f4 0x142bf9520
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEffectSettingBindings()
{
}

// @f4 0x142bf9530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEffectSettingBindings

// @f4 0x142bf9540
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSEffectSettingBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSEffectSettingBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSEffectSettingBindings

// @f4 0x142bf9550
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSEffectSettingBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSEffectSettingBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSEffectSettingBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSEffectSettingBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSEffectSettingBindings

// @f4 0x142bf9560
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSEffectSettingBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSEffectSettingBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSEffectSettingBindings); }

// @f4 0x142bf9570
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSEffectSettingBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings() { BSFixedString_dtor(&sStateVarNameC_BGSEffectSettingBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSEffectSettingBindings

// @f4 0x142bf9580
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSEffectSettingBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSEffectSettingBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSEffectSettingBindings
