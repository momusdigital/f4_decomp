// Functions of game/script/bindings/BGSTESEffectShaderBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/FixedString.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/PapyrusVariable.h"
#include "shared/Sink.h"
#include "shared/TwoPointers.h"

// @f4 0x1413e8fa0  bsmain/BSModelDB.h:365
TwoPointers* BGSTESEffectShaderBindings_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x1413e8fc0  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSTESEffectShaderBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413e9170  game/script/bindings/BGSTESEffectShaderBindings.cpp:58
namespace ns_GameScript_mem_EffectShader_Stop {
void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Log(Internal::CachedErrorMessageImpl<const char*>* msg, uint32_t a, uint32_t severity);
    void GameScript_mem_EffectShader_Stop(uint32_t id, void* unused, void* object);
};

}

extern const char str_Cannot_stop_an_effect_shader_on_a_None_o[];
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_FinishShaderEffect(void* a, void* b);
void BSScript::Logger::GameScript_mem_EffectShader_Stop(uint32_t auiStackID, void* apSelf, void* arg1)
{
    if (arg1)
    {
        ProcessLists_FinishShaderEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, arg1);
        return;
    }
    {
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg(str_Cannot_stop_an_effect_shader_on_a_None_o);
    Log(&msg, auiStackID, 2);
    BSFixedString_dtor(&msg.text);
    BSScript_ICachedErrorMessage_dtor(&msg);
    }
}
}   // namespace ns_GameScript_mem_EffectShader_Stop

// @f4 0x1413e9210  game/script/bindings/BGSTESEffectShaderBindings.cpp:69
struct Holder {
    Sink* sink;
};

// Reports entry 88 as "EffectShader".  src: STRING "EffectShader"
void GameScript_BindTESEffectShaderTypeToScript(Holder* holder)
{
    holder->sink->Report(88, "EffectShader");
}

// @f4 0x1413e9380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESEffectShaderBindings_lambda_7ca04166_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESEffectShaderBindings_lambda_7ca04166_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESEffectShaderBindings_lambda_7ca04166_operator_call

// @f4 0x1413e9400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESEffectShaderBindings_lambda_0bc39e61_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESEffectShaderBindings_lambda_0bc39e61_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESEffectShaderBindings_lambda_0bc39e61_operator_call

// @f4 0x1413e9490  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESEffectShaderBindings_lambda_405d0fc3_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1413e94e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESEffectShaderBindings_lambda_405d0fc3_helper_func_cdecl {
// An entry of the store. Only the kind word this unit reads is named; the
// entry's class sits in bits 28-30 of that word.
struct StoreEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t kind;   // 0x0c
};

// The global store the entry is filed in. Only the table that starts at 0x100
// is named; the rest of the store is not touched here.
struct EntryStore {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
    uint64_t table;   // 0x100
};

extern "C" EntryStore* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* table, StoreEntry* entry);

// Files the entry in the store when its kind word says it belongs to one of the
// shared classes, then re-checks the word before reporting success.
// src: reasoned name (the kind check and the store lookup are shared by the
// whole family of functors around this block).
bool BGSTESEffectShaderBindings_lambda_405d0fc3_helper_func_cdecl(StoreEntry** aHandle)
{
    EntryStore* store = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    StoreEntry* entry = *aHandle;

    switch (entry->kind & 0x70000000u) {
    case 0x10000000u:
    case 0x20000000u:
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&store->table, entry);
        if (entry->kind & 0x70000000u) {
            if (entry->kind)
                return true;
        }
        break;
    }
    return true;
}
}   // namespace ns_BGSTESEffectShaderBindings_lambda_405d0fc3_helper_func_cdecl

// @f4 0x1413e9560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESEffectShaderBindings_lambda_b2925ff1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESEffectShaderBindings_lambda_b2925ff1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESEffectShaderBindings_lambda_b2925ff1_operator_call

// @f4 0x1413e9580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESEffectShaderBindings_lambda_b2925ff1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSTESEffectShaderBindings_lambda_b2925ff1_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESEffectShaderBindings_lambda_b2925ff1_helper_func_cdecl

// @f4 0x1413e97f0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESEffectShader {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_TESEffectShader(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_TESEffectShader

// @f4 0x1413e9850
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_TESEffectShader(void* apArg1, int apArg2)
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

// @f4 0x1413e98b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESEffectShader {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESEffectShader_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_TESEffectShader_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument, p1);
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
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESEffectShader

// @f4 0x1413e9990  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESEffectShader {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_TESEffectShader: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* BSScript_TypeTraits_TESEffectShader_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESEffectShader(ItemSource* arSelf, ItemCallback apStub, void* p1, float p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESEffectShader_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESEffectShader

// @f4 0x1413e9a90  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESEffectShader_ExtractFromVariable {
// Forward declarations from PDB 1.10.155
struct TESEffectShader; // src: PDB 1.10.155

struct Variable // src: PDB 1.10.155
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject // src: PDB 1.10.155
{
};

struct ObjectReference // src: PDB 1.10.155
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 BSScript_Object_pHandlePolicy;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int BSScript_TypeInfo_GetRawType(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* BSScript_Variable_AsObjectReference(Variable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 BSScript_Object_GetHandle(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

// BSScript::TypeTraits<TESEffectShader * __ptr64>::ExtractFromVariable  // src: PDB 1.10.155
TESEffectShader* BSScript_TypeTraits_TESEffectShader_ExtractFromVariable(Variable* akVar, void* arVM)
{
    TESEffectShader* result = nullptr;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 0x58, handle))
            {
                object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = BSScript_Object_GetHandle(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                            ->IsHandleLoaded((void*)BSScript_Object_pHandlePolicy, handle))
                    {
                        result = (TESEffectShader*)((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                                     ->GetObjectForHandle((void*)BSScript_Object_pHandlePolicy, 0x58, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESEffectShader_ExtractFromVariable

// @f4 0x1413e9b50  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESEffectShader_void_TESObjectREFR_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction1_TESEffectShader_void_TESObjectREFR_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction1_TESEffectShader_void_TESObjectREFR_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESEffectShader_void_TESObjectREFR_HasStub

// @f4 0x1413e9b60  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESEffectShader {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_TESEffectShader();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_TESEffectShader()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESEffectShader

// @f4 0x1413e9b70  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESEffectShader_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESEffectShader_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413e9b80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESEffectShader {
class TESEffectShader;
class TESObjectREFR;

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

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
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
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESEffectShader(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESEffectShader, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESEffectShader(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESEffectShader, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESEffectShader

// @f4 0x1413e9c20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESEffectShader {
class TESEffectShader;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESEffectShader(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESEffectShader, void, TESObjectREFR*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESObjectREFR* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESEffectShader(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESEffectShader

// @f4 0x1413e9d10  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESEffectShader_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x58, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESEffectShader_TypeMatches

// @f4 0x142ada2d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTESEffectShaderBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESEffectShaderBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESEffectShaderBindings, 0);
}

// @f4 0x142ada2e0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSTESEffectShaderBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESEffectShaderBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings

// @f4 0x142ada310  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESEffectShaderBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESEffectShaderBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings

// @f4 0x142ada340  bsscript/bsscriptconstants.h:45
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSTESEffectShaderBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSTESEffectShaderBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESEffectShaderBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESEffectShaderBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESEffectShaderBindings);
}

// @f4 0x142ada370  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESEffectShaderBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSTESEffectShaderBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSTESEffectShaderBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESEffectShaderBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESEffectShaderBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESEffectShaderBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESEffectShaderBindings

// @f4 0x142ada3a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings

// @f4 0x142ada3d0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSTESEffectShaderBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESEffectShaderBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings

// @f4 0x142bf9dc0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTESEffectShaderBindings()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bf9e40
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESEffectShaderBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESEffectShaderBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESEffectShaderBindings

// @f4 0x142bf9e50
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESEffectShaderBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESEffectShaderBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESEffectShaderBindings

// @f4 0x142bf9e60
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESEffectShaderBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESEffectShaderBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESEffectShaderBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESEffectShaderBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESEffectShaderBindings

// @f4 0x142bf9e70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESEffectShaderBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESEffectShaderBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESEffectShaderBindings); }

// @f4 0x142bf9e80
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESEffectShaderBindings

// @f4 0x142bf9e90
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESEffectShaderBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESEffectShaderBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESEffectShaderBindings
