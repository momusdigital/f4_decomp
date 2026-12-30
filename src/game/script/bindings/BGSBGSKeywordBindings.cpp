// Functions of game/script/bindings/BGSBGSKeywordBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include <stddef.h>
#include "BSFixedString.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "MemoryManager.h"

// @f4 0x1413a82a0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSBGSKeywordBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1413a82c0  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSBGSKeywordBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413a8300  game/script/bindings/BGSBGSKeywordBindings.cpp:35
namespace ns_GameScript_mem_Keyword_SendStoryEvent {
struct Object;
struct IVirtualMachine;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0;
};

struct IVirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct StackObj40
{
    void* m0;
    const char* m8;
};

extern Object* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern int BGSScriptEvent_uiIndex;
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern char str_Cannot_SendStoryEvent_before_start_up_qu[];
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" void* BGSScriptEvent_ctor(void*, void*, void*, void*, void*, int, int);
extern "C" void* BGSStoryEventManager_AddEvent(void*, int, void*);
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*) throw();
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_mem_Keyword_SendStoryEvent(IVirtualMachine* apVM, int auiStackID, void* apSelf, void* apArg4, void* apArg5, void* apArg6, int apArg7, int arg5)
{
    Object* global = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
    void* arg4 = apArg4;
    void* arg3 = apSelf;
    int arg2 = auiStackID;
    IVirtualMachine* arg1 = apVM;
    if (global->md0 != 0)
    {
        unsigned char scriptEvent[12];
        BGSScriptEvent_ctor(scriptEvent, arg3, arg4, apArg5, apArg6, apArg7, arg5);
        void* result2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
        BGSStoryEventManager_AddEvent(result2, BGSScriptEvent_uiIndex, scriptEvent);
        return;
    }
    else
    {
        StackObj40 errorMsg;
        unsigned char errorText[16];
        BSScript_ICachedErrorMessage_ctor(&errorMsg);
        errorMsg.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMsg.m8 = str_Cannot_SendStoryEvent_before_start_up_qu;
        BSFixedString_ctor(errorText);
        arg1->vf60(&errorMsg, arg2, 2);
        BSFixedString_dtor(errorText);
        BSScript_ICachedErrorMessage_dtor(&errorMsg);
    }
}
}   // namespace ns_GameScript_mem_Keyword_SendStoryEvent

// @f4 0x1413a8560  game/script/bindings/BGSBGSKeywordBindings.cpp:80
struct Holder {
    Sink* sink;
};

// Reports entry 4 as "Keyword".  src: STRING "Keyword"
void GameScript_BindBGSKeywordTypeToScript(Holder* holder)
{
    holder->sink->Report(4, "Keyword");
}

// @f4 0x1413a86f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSKeywordBindings_lambda_72a7cca9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSKeywordBindings_lambda_72a7cca9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSKeywordBindings_lambda_72a7cca9_operator_call

// @f4 0x1413a8770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSKeywordBindings_lambda_a8dc0ae7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSKeywordBindings_lambda_a8dc0ae7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSKeywordBindings_lambda_a8dc0ae7_operator_call

// @f4 0x1413a8800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSKeywordBindings_lambda_f43d32c9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSKeywordBindings_lambda_f43d32c9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSKeywordBindings_lambda_f43d32c9_operator_call

// @f4 0x1413a8850  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSKeywordBindings_lambda_f43d32c9_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1413a88d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSKeywordBindings_lambda_e1a8e113_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSKeywordBindings_lambda_e1a8e113_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSKeywordBindings_lambda_e1a8e113_operator_call

// @f4 0x1413a88f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSKeywordBindings_lambda_e1a8e113_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSBGSKeywordBindings_lambda_e1a8e113_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSKeywordBindings_lambda_e1a8e113_helper_func_cdecl

// @f4 0x1413a8d00  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction5_ctor_BGSKeyword {
extern const void* const BSScript_NativeLatentFunction5_vftable_BGSKeyword; // BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t> vtable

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

// NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t>: a latent native member function of BGSKeyword.
class BGSKeywordLatentNativeFunction5
{
public: // members
    typedef void* Callback;

    BGSKeywordLatentNativeFunction5(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction5_ctor_BGSKeyword_bool_BGSLocation(BSScript::BGSKeywordLatentNativeFunction5* function, const char* name, const char* className,
                   BSScript::BGSKeywordLatentNativeFunction5::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, uint32_t, uint32_t> vtable); bool is script type 5
BGSKeywordLatentNativeFunction5::BGSKeywordLatentNativeFunction5(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction5_ctor_BGSKeyword_bool_BGSLocation(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction5_vftable_BGSKeyword;
    apVM = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction5_ctor_BGSKeyword

// @f4 0x1413a8d80
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSKeyword_BGSLocation_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_BGSKeyword_BGSLocation_TESObjectREFR(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSKeyword_BGSLocation_TESObjectREFR

// @f4 0x1413a8de0
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSKeyword_bool_BGSLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ManagedObject
{
    void BSScript_NF_util_NativeFunctionBase_dtor();
};

ManagedObject* BSScript_NativeFunction5_scalar_deleting_dtor_BGSKeyword_bool_BGSLocation(ManagedObject* object, uint32_t deletionFlags)
{
    object->BSScript_NF_util_NativeFunctionBase_dtor();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_BGSKeyword_bool_BGSLocation

// @f4 0x1413a8e40
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction5_scalar_deleting_dtor_BGSKeyword(void* apArg1, int apArg2)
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

// @f4 0x1413a8ea0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BGSKeyword_BGSLocation_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* p2, void* p3, uint32_t p4, uint32_t p5, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4, p5);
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
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BGSKeyword_BGSLocation_0

// @f4 0x1413a90c0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSLocation_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6b)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6bu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6bu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocation_ExtractFromVariable

// @f4 0x1413a9180  bsscript/bsscripttypetraitsobject.inl:340
// Private stand-in for BSScript_TypeTraits_BGSLocation_GetFromStackFrame (Q5 debt until shared headers land).
struct ElementHolder {
    void* lookup;                // 0x00
    char pad0008[0x30];
    unsigned int count;          // 0x38
};

void* BSScript_Stack_GetStackFrameVariable(void* lookup, void* holder, unsigned int index, unsigned int extra);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(void* found, void* link);

// Bounds-checks the index, locates the entry through the lookup side, then
// hands it to the shared completion step along with the caller's link.
void* BSScript_TypeTraits_BGSLocation_GetFromStackFrame(ElementHolder* self, unsigned int index, unsigned int extra, void* link)
{
    if (index < self->count) {
        return BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(self->lookup, self, index, extra), link);
    }

    return NULL;
}

// @f4 0x1413a91c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_BGSKeyword_BGSLocation_TESObjectREFR_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_BGSKeyword_BGSLocation_TESObjectREFR_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_BGSKeyword_BGSLocation_TESObjectREFR_uint

// @f4 0x1413a91d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_BGSKeyword_bool_BGSLocation_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_BGSKeyword_bool_BGSLocation_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_BGSKeyword_bool_BGSLocation_uint

// @f4 0x1413a91e0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSKeyword_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSKeyword_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413a91f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSKeyword_BGSLocation_TESObjectREFR {
class BGSKeyword;
class BGSLocation;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool BSScript_NativeFunction5_StubHandler_CallStub_BGSKeyword_BGSLocation_0(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSKeyword*, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int),
    BGSLocation* aArg1, TESObjectREFR* aArg2, TESObjectREFR* aArg3, unsigned int aArg4, unsigned int aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<BGSLocation*>
{
    static BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static BGSLocation* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413a91f0
template <>
bool NativeFunction5<BGSKeyword, void, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;  // named local: decides arVM r14 / p3 rbp allocation (found by permuter)
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    BGSLocation* p1 = TypeTraits<BGSLocation*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    TESObjectREFR* p2 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    unsigned int p4 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    unsigned int p5 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return BSScript_NativeFunction5_StubHandler_CallStub_BGSKeyword_BGSLocation_0(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSKeyword_BGSLocation_TESObjectREFR

// @f4 0x1413a9390  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSKeyword_bool_BGSLocation {
class BGSKeyword;
class BGSLocation;
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction3<...>::StubHandler<...>::CallStub).
bool BSScript_NativeFunction5_StubHandler_CallStub_BGSKeyword_bool_BGSLocation(BSScript::Variable& arSelf, bool (*apStub)(BSScript::IVirtualMachine*, unsigned int, BGSKeyword*, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int),
    BGSLocation* aArg1, TESObjectREFR* aArg2, TESObjectREFR* aArg3, unsigned int aArg4, unsigned int aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<BGSLocation*>
{
    static BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static BGSLocation* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413a9390
template <>
bool NativeFunction5<BGSKeyword, bool, BGSLocation*, TESObjectREFR*, TESObjectREFR*, unsigned int, unsigned int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;  // named local: decides arVM r14 / p3 rbp allocation (found by permuter)
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    BGSLocation* p1 = TypeTraits<BGSLocation*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    TESObjectREFR* p2 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    unsigned int p4 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    unsigned int p5 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return BSScript_NativeFunction5_StubHandler_CallStub_BGSKeyword_bool_BGSLocation(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSKeyword_bool_BGSLocation

// @f4 0x1413a9530  bsscript/bsscripttypetraitsobject.inl:287
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSLocation_QTypeInfo_BGSBGSKeywordBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 107, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}

// @f4 0x1413a95b0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSLocation_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x6b, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocation_TypeMatches

// @f4 0x142ad6d00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSKeywordBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSKeywordBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSKeywordBindings, 0);
}

// @f4 0x142ad6d10  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSKeywordBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSKeywordBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSKeywordBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSKeywordBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSKeywordBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSKeywordBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSKeywordBindings

// @f4 0x142ad6d40  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSKeywordBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSKeywordBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSKeywordBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSKeywordBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSKeywordBindings);
}

// @f4 0x142ad6d70  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSKeywordBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSKeywordBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings

// @f4 0x142ad6da0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSKeywordBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSKeywordBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings

// @f4 0x142ad6dd0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings

// @f4 0x142bf8990
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSKeywordBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSKeywordBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSKeywordBindings); }

// @f4 0x142bf89a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSKeywordBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSKeywordBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSKeywordBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSKeywordBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSKeywordBindings

// @f4 0x142bf89b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSKeywordBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSKeywordBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSKeywordBindings

// @f4 0x142bf89c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSKeywordBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSKeywordBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSKeywordBindings

// @f4 0x142bf89d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSKeywordBindings); }
