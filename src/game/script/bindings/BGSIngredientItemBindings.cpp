// Functions of game/script/bindings/BGSIngredientItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <utility>
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"

// @f4 0x1413ced10  game/script/bindings/BGSIngredientItemBindings.cpp:20
// src: STRING "Ingredient" (the script object type name it passes); reasoned name. It forwards the type id 0x21 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindIngredientItemTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x21, "Ingredient");
}

// @f4 0x1413ced30  game/script/bindings/BGSIngredientItemBindings.cpp:27
namespace ns_GameScript_BindIngredientItemToScript {
class IngredientItem;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_IngredientItem_bool_vftable, BSScript_NativeFunction1_IngredientItem_void_unsigned_int_vftable, BSScript_NativeFunction0_IngredientItem_unsigned_int_vftable, BSScript_NativeFunction0_IngredientItem_void_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool) throw();

extern bool GameScript_BindIngredientItemToScript_mem_Ingredient_IsHostile_Ingredient_IsHostile(PapyrusVM*, unsigned, IngredientItem*);
extern void GameScript_BindIngredientItemToScript_mem_Ingredient_LearnEffect_Ingredient_LearnEffect(PapyrusVM*, unsigned, IngredientItem*, unsigned);
extern unsigned GameScript_BindIngredientItemToScript_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect(PapyrusVM*, unsigned, IngredientItem*);
extern void GameScript_BindIngredientItemToScript_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects(PapyrusVM*, unsigned, IngredientItem*);

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<unsigned> { enum { id = 3 }; };
template <> struct ScriptType<bool> { enum { id = 5 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*, Arg);
    Callback callback;
public:
    NativeFunction1(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 1) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
        context.restore();
    }
};
}

void GameScript_BindIngredientItemToScript(PapyrusVM** apVM)
{
    using namespace BSScript;
    MemoryContext registration(NativeRegistration);
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction0<IngredientItem, bool>("IsHostile", "Ingredient", GameScript_BindIngredientItemToScript_mem_Ingredient_IsHostile_Ingredient_IsHostile, BSScript_NativeFunction0_IngredientItem_bool_vftable));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction1<IngredientItem, void, unsigned>("LearnEffect", "Ingredient", GameScript_BindIngredientItemToScript_mem_Ingredient_LearnEffect_Ingredient_LearnEffect, BSScript_NativeFunction1_IngredientItem_void_unsigned_int_vftable));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction0<IngredientItem, unsigned>("LearnNextEffect", "Ingredient", GameScript_BindIngredientItemToScript_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect, BSScript_NativeFunction0_IngredientItem_unsigned_int_vftable));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction0<IngredientItem, void>("LearnAllEffects", "Ingredient", GameScript_BindIngredientItemToScript_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects, BSScript_NativeFunction0_IngredientItem_void_vftable));
    registration.restore();
}
}   // namespace ns_GameScript_BindIngredientItemToScript

// @f4 0x1413cf020  game/script/bindings/BGSIngredientItemBindings.cpp:29
namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_IsHostile_Ingredient_IsHostile {
struct Record { unsigned char unknown[0xb0]; int count; };

bool GameScript_BindIngredientItemToScript_mem_Ingredient_IsHostile_Ingredient_IsHostile(void*, void*, const Record* apSelf)
{
    return apSelf->count > 0;
}
}   // namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_IsHostile_Ingredient_IsHostile

// @f4 0x1413cf040  game/script/bindings/BGSIngredientItemBindings.cpp:30
namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_LearnEffect_Ingredient_LearnEffect {
class IngredientItem { public: void SetIngredientEffectLearned(unsigned); };

void GameScript_BindIngredientItemToScript_mem_Ingredient_LearnEffect_Ingredient_LearnEffect(void*, void*, IngredientItem* apSelf, unsigned arg1)
{
    apSelf->SetIngredientEffectLearned(arg1);
}
}   // namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_LearnEffect_Ingredient_LearnEffect

// @f4 0x1413cf060  game/script/bindings/BGSIngredientItemBindings.cpp:31
namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect {
class IngredientItem;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void IngredientItem_LearnNextIngredientEffect(void*, void*, void*);

void GameScript_BindIngredientItemToScript_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect(void* apArg1, void* apArg2, IngredientItem* apSelf)
{
    IngredientItem_LearnNextIngredientEffect(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_LearnNextEffect_Ingredient_LearnNextEffect

// @f4 0x1413cf070  game/script/bindings/BGSIngredientItemBindings.cpp:32
namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects {
class IngredientItem;
// Same code as 0x14088d7f0 (matched). Original name unknown.

void IngredientItem_LearnAllIngredientEffects(void*, void*, void*);

void GameScript_BindIngredientItemToScript_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects(void* apArg1, void* apArg2, IngredientItem* apSelf)
{
    IngredientItem_LearnAllIngredientEffects(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindIngredientItemToScript_mem_Ingredient_LearnAllEffects_Ingredient_LearnAllEffects

// @f4 0x1413cf090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSIngredientItemBindings_lambda_8e8510b7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSIngredientItemBindings_lambda_8e8510b7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSIngredientItemBindings_lambda_8e8510b7_operator_call

// @f4 0x1413cf110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSIngredientItemBindings_lambda_391dff72_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSIngredientItemBindings_lambda_391dff72_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSIngredientItemBindings_lambda_391dff72_operator_call

// @f4 0x1413cf1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIngredientItemBindings_lambda_f321cf96_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSIngredientItemBindings_lambda_f321cf96_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSIngredientItemBindings_lambda_f321cf96_operator_call

// @f4 0x1413cf1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIngredientItemBindings_lambda_f321cf96_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSIngredientItemBindings_lambda_f321cf96_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSIngredientItemBindings_lambda_f321cf96_helper_func_cdecl

// @f4 0x1413cf1f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSIngredientItemBindings_lambda_5dbea6d9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSIngredientItemBindings_lambda_5dbea6d9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSIngredientItemBindings_lambda_5dbea6d9_operator_call

// @f4 0x1413cf240  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSIngredientItemBindings_lambda_5dbea6d9_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1413cf2a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_IngredientItem_unsigned_int_ctor {
// BSScript::NativeFunction0<IngredientItem,unsigned int>::NativeFunction0  // src: PDB 1.10.155

// BSScript::NativeFunction0<IngredientItem,unsigned int> vftable  // src: PDB 1.10.155
extern const unsigned char BSScript_NativeFunction0_IngredientItem_unsigned_int_vftable[];

// Per-thread initialization flag of the script runtime.  // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS;

// BSScript::NF_util::NativeFunctionBase::NativeFunctionBase  // src: PDB 1.10.155
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* self, const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiNumParams);

// Parameter classes of the registered stub.  // src: PDB 1.10.155
struct IngredientItem;
struct IVirtualMachine;

// A native function stub: the VM calls it with the running machine, the stack id and the self object.
typedef unsigned int (__fastcall* NativeStubFn)(IVirtualMachine* a_vm, unsigned int a_stackID, IngredientItem* a_self);

// BSScript::TypeInfo  // src: PDB 1.10.155
struct TypeInfo {
    union {
        void* pComplexTypeInfo;      // a complex type, or a raw-type code
        unsigned int rawType;
    } uData;

    TypeInfo() { uData.pComplexTypeInfo = nullptr; }
};

// Holds the thread-local initialization flag while the return type is set up.  // src: PDB 1.10.155
struct InitStateScope {
    int saved;

    InitStateScope() : saved(etMemContextS) {}
    ~InitStateScope() { etMemContextS = saved; }
};

// BSScript::NativeFunction0<IngredientItem,unsigned int>  // src: PDB 1.10.155
struct NativeFunction0UInt {
    const unsigned char* vftable;    // 0x00
    char pad08[0x20];                // 0x08: NativeFunctionBase fields
    TypeInfo kRetType;               // 0x28
    char pad30[0x20];                // 0x30: NativeFunctionBase fields
    NativeStubFn pStub;              // 0x50
};

NativeFunction0UInt* BSScript_NativeFunction0_IngredientItem_unsigned_int_ctor(NativeFunction0UInt* self, const char* asName, const char* asObjName, NativeStubFn apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(self, asName, asObjName, false, 0);
    self->pStub = apStub;
    self->vftable = BSScript_NativeFunction0_IngredientItem_unsigned_int_vftable;
    {
        InitStateScope scope;
        TypeInfo retType;
        retType.uData.rawType = 3;       // UInt
        self->kRetType = retType;
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_unsigned_int_ctor

// @f4 0x1413cf320  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_IngredientItem_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_IngredientItem_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_IngredientItem_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_IngredientItem_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_void_ctor

// @f4 0x1413cf3a0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_IngredientItem_bool_ctor {
extern char BSScript_NativeFunction0_IngredientItem_bool_vftable;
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
Function* BSScript_NativeFunction0_IngredientItem_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_IngredientItem_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_bool_ctor

// @f4 0x1413cf420  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_IngredientItem_void_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_IngredientItem_void_unsigned_int_vftable[];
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

NativeFunction* BSScript_NativeFunction1_IngredientItem_void_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_IngredientItem_void_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_IngredientItem_void_unsigned_int_ctor

// @f4 0x1413cf500
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_IngredientItem {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_NF_util_NativeFunctionBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Destroys the object, then frees its memory when the low flag bit is set.
void* BSScript_NativeFunction0_scalar_deleting_dtor_IngredientItem(void* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_IngredientItem

// @f4 0x1413cf560
namespace ns_BSScript_NativeFunction0_IngredientItem_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_IngredientItem_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_void_scalar_deleting_dtor

// @f4 0x1413cf5c0
namespace ns_BSScript_NativeFunction0_IngredientItem_bool_scalar_deleting_dtor {
struct MemoryManager;
struct NativeIngredientFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSScript_NF_util_NativeFunctionBase_dtor(NativeIngredientFunction* function);

struct NativeIngredientFunction
{
    NativeIngredientFunction* BSScript_NativeFunction0_IngredientItem_bool_scalar_deleting_dtor(uint32_t deleteFlags);
};

NativeIngredientFunction* NativeIngredientFunction::BSScript_NativeFunction0_IngredientItem_bool_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_bool_scalar_deleting_dtor

// @f4 0x1413cf620
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_IngredientItem {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_IngredientItem(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_IngredientItem

// @f4 0x1413cf740  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_0_BGSIngredientItemBindings_2 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_0_BGSIngredientItemBindings_2

// @f4 0x1413cf820  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_IngredientItem {
namespace BSScript {

struct IComplexType;
struct IngredientItem;
struct VirtualMachine;

struct Variable {
    union TypeData {
        int eRawType;
        IComplexType* pComplexTypeInfo;
    } VarType;
    unsigned __int64 uiValue;
};

}

using BSScript::IngredientItem;
using BSScript::Variable;
using BSScript::VirtualMachine;

extern Variable BSScript_Variable_QNoneValue_noneVar;
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;

extern "C" {
IngredientItem* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(Variable* arSelf, VirtualMachine* apVM);
void BSScript_Variable_Cleanup(Variable* value);
void BSScript_Variable_Assign(Variable* dest, const Variable& source);
void atexit_atonexit(void(__fastcall* fn)());
void atexit_BSScript_Variable_QNoneValue_noneVar();
}

typedef void(__fastcall* StubProc)(VirtualMachine*, unsigned int, IngredientItem*, unsigned int);

static inline void swapVariables(Variable* a, Variable* b)
{
    Variable::TypeData t = a->VarType;
    a->VarType = b->VarType;
    b->VarType = t;
    unsigned __int64 v = a->uiValue;
    a->uiValue = b->uiValue;
    b->uiValue = v;
}

// BSScript::NativeFunction1<IngredientItem,void,unsigned int>::StubHandler<unsigned int,unsigned int,0,DummyStruct>::CallStub  // src: PDB 1.10.155
bool BSScript_NativeFunction1_StubHandler_CallStub_IngredientItem(Variable* arSelf, StubProc apStub, unsigned int p1, VirtualMachine* apVM, unsigned int auiStackID, Variable* arRetValue)
{
    bool bStubCalled = true;
    IngredientItem* pItem = BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arSelf, apVM);
    if (pItem != nullptr)
        apStub(apVM, auiStackID, pItem, p1);
    else
        bStubCalled = false;

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_noneVar.VarType.pComplexTypeInfo = nullptr;
        BSScript_Variable_QNoneValue_noneVar.VarType.eRawType = 0;
        BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    Variable result;
    result.VarType.pComplexTypeInfo = nullptr;
    result.VarType.eRawType = 0;
    result.uiValue = 0;
    BSScript_Variable_Assign(&result, BSScript_Variable_QNoneValue_noneVar);

    swapVariables(&result, arRetValue);

    BSScript_Variable_Cleanup(&result);
    return bStubCalled;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_IngredientItem

// @f4 0x1413cf900  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_bool {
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
Actor* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_bool

// @f4 0x1413cf9c0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_IngredientItem_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x21)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x21u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x21u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_IngredientItem_ExtractFromVariable

// @f4 0x1413cfa80  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_IngredientItem_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_IngredientItem_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_unsigned_int_HasStub

// @f4 0x1413cfa90  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_IngredientItem_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_IngredientItem_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_void_HasStub

// @f4 0x1413cfaa0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_IngredientItem_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_IngredientItem_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_bool_HasStub

// @f4 0x1413cfab0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_IngredientItem_void_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_IngredientItem_void_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_IngredientItem_void_unsigned_int_HasStub

// @f4 0x1413cfac0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_IngredientItem_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IngredientItem_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413cfad0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_IngredientItem_unsigned_int_MarshallAndDispatch {
class IngredientItem;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_0_BGSIngredientItemBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<IngredientItem, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_0_BGSIngredientItemBindings(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<IngredientItem, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_unsigned_int_MarshallAndDispatch

// @f4 0x1413cfb30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_IngredientItem_void_MarshallAndDispatch {
struct ScriptStack;
struct ScriptValue;
struct VirtualMachine;
struct IngredientItem;

typedef void (*IngredientCallback)(VirtualMachine*, uint32_t, IngredientItem*);

struct StackFrame
{
    ScriptStack* stack;
};

uint32_t BSScript_Stack_GetPageForFrame(ScriptStack* stack, const StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_0_BGSIngredientItemBindings_2(const ScriptValue* base, IngredientCallback callback,
                  VirtualMachine* vm, uint32_t stackId, ScriptValue& result);

struct IngredientNativeFunction
{
    void* vtable;
    const char* functionName;
    const char* className;
    const char* stateName;
    uint64_t returnType;
    uint64_t parameterInfo[5];
    IngredientCallback callback;

    bool BSScript_NativeFunction0_IngredientItem_void_MarshallAndDispatch(const ScriptValue* base, VirtualMachine* vm, uint32_t stackId,
                      ScriptValue& result, const StackFrame& frame);
};

bool IngredientNativeFunction::BSScript_NativeFunction0_IngredientItem_void_MarshallAndDispatch(const ScriptValue* arSelf, VirtualMachine* arVM,
                                           uint32_t auiStackID, ScriptValue& arRetVal,
                                           const StackFrame& arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame.stack, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_0_BGSIngredientItemBindings_2(arSelf, callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_void_MarshallAndDispatch

// @f4 0x1413cfb90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_IngredientItem_bool_MarshallAndDispatch {
class IngredientItem;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<IngredientItem, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_IngredientItem_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<IngredientItem, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_IngredientItem_bool_MarshallAndDispatch

// @f4 0x1413cfbf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_IngredientItem {
struct ScriptVM;

struct ScriptValue {
    uint64_t type;
    int32_t intValue;
};

struct StackFrame {
    ScriptVM* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* state;
    void* kSelf_VarType;
    void* kSelf_uiValue;
    uint32_t uiSize;
};

struct IngredientNative {
    void* vtable;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* function;
};

extern uint32_t BSScript_Stack_GetPageForFrame(ScriptVM* vm, StackFrame* stack);
extern ScriptValue* BSScript_Stack_GetStackFrameVariable(ScriptVM* vm, StackFrame* stack, uint32_t a, uint32_t b);
extern int BSScript_TypeInfo_GetRawType(ScriptValue* v);
extern void BSScript_NativeFunction1_StubHandler_CallStub_IngredientItem(void* a, void* b, int32_t n, void* c, uint32_t d, void* e);

static int32_t GetCount(StackFrame* stack)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(stack->rkParent, stack);
    if (stack->uiSize > 0) {
        ScriptValue* v = BSScript_Stack_GetStackFrameVariable(stack->rkParent, stack, 0, index);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t n = v->intValue;
            if (n < 0)
                n = 0;
            return n;
        }
    }
    return 0;
}

void BSScript_NativeFunction1_MarshallAndDispatch_IngredientItem(IngredientNative* self, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t n = GetCount(arStackFrame);
    BSScript_NativeFunction1_StubHandler_CallStub_IngredientItem(arSelf, self->function, n, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_IngredientItem

// @f4 0x1413cfca0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_IngredientItem_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x21, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_IngredientItem_TypeMatches

// @f4 0x142ad9060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings

// @f4 0x142ad9070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings

// @f4 0x142ad9080  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSIngredientItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSIngredientItemBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings

// @f4 0x142ad90b0  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSIngredientItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSIngredientItemBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSIngredientItemBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSIngredientItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSIngredientItemBindings);
}

// @f4 0x142ad90e0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSIngredientItemBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSIngredientItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSIngredientItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSIngredientItemBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSIngredientItemBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSIngredientItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSIngredientItemBindings

// @f4 0x142ad9110  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSIngredientItemBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSIngredientItemBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings

// @f4 0x142ad9140  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSIngredientItemBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSIngredientItemBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings

// @f4 0x142bf9750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSIngredientItemBindings

// @f4 0x142bf9760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSIngredientItemBindings

// @f4 0x142bf9770
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSIngredientItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSIngredientItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSIngredientItemBindings

// @f4 0x142bf9780
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSIngredientItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSIngredientItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSIngredientItemBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSIngredientItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSIngredientItemBindings

// @f4 0x142bf9790
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSIngredientItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSIngredientItemBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSIngredientItemBindings); }

// @f4 0x142bf97a0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSIngredientItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings() { BSFixedString_dtor(&sStateVarNameC_BGSIngredientItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSIngredientItemBindings

// @f4 0x142bf97b0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSIngredientItemBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSIngredientItemBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSIngredientItemBindings
