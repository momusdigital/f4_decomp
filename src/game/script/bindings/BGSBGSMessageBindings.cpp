// Functions of game/script/bindings/BGSBGSMessageBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"
#include "shared/EntryManager.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "types/BGSBaseAlias.h"
#include "types/HelpMessageManager.h"

// @f4 0x1413aef10  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSBGSMessageBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1413aef30  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSBGSMessageBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413aef70  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSBGSMessageBindings_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1413aef80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSMessageBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSMessageBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSMessageBindings_lambda_3917b636_operator_call

// @f4 0x1413aefd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSMessageBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSMessageBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSMessageBindings_lambda_4b841932_operator_call

// @f4 0x1413af020  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSBGSMessageBindings_lambda_b36daa5a_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1413af050  shared/tesforms/character/BGSBaseAlias.h:166

// Lambda helper: refresh a message alias from its external source, then report success.
int BGSBGSMessageBindings_lambda_b36daa5a_helper_func_cdecl(BGSBaseAlias* apAlias) // src: PDB 1.10.155
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}

// @f4 0x1413af5c0  game/script/bindings/BGSBGSMessageBindings.cpp:129
namespace ns_GameScript_mem_Message_ShowAsHelpMessage {
extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;

void HelpMessageManager_AddHelpMessage(void* self, void* a2, void* a3, float f4, float f5, int i6, void* p7, int i8);

void GameScript_mem_Message_ShowAsHelpMessage(void* apVM, void* auiStackID, void* apSelf, void* arg1, float arg2, float arg3, int arg4, void* arg5, int arg6)
{
    HelpMessageManager_AddHelpMessage(BSTSingletonSDMBase_pinstanceS_HelpMessageManager, apSelf, arg1, arg2, arg3, arg4, arg5, arg6);
}
}   // namespace ns_GameScript_mem_Message_ShowAsHelpMessage

// @f4 0x1413af620  game/script/bindings/BGSBGSMessageBindings.cpp:138
namespace ns_GameScript_mem_Message_UnshowAsHelpMessage {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
void HelpMessageManager_DeactivateHelpMessage(void*, void*, void*);

void GameScript_mem_Message_UnshowAsHelpMessage(void* apVM, void* auiStackID, void* apSelf)
{
    HelpMessageManager_DeactivateHelpMessage(BSTSingletonSDMBase_pinstanceS_HelpMessageManager, apSelf, apSelf);
}
}   // namespace ns_GameScript_mem_Message_UnshowAsHelpMessage

// @f4 0x1413af640  game/script/bindings/BGSBGSMessageBindings.cpp:150
// GameScript_BindBGSMessageTypeToScript: asks the wrapped interface (slot 7) for entry 0x6C named "Message".

class NamedEntrySource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void* GetEntry(unsigned int a_id, const char* a_name);
};

struct NamedEntrySourceRef
{
    void* GameScript_BindBGSMessageTypeToScript();

    NamedEntrySource* source;
};

void* NamedEntrySourceRef::GameScript_BindBGSMessageTypeToScript()
{
    return source->GetEntry(0x6c, "Message");
}

// @f4 0x1413af660  game/script/bindings/BGSBGSMessageBindings.cpp:157
namespace ns_GameScript_BindBGSMessageToScript {
class BGSMessage;
class BSFixedString;
namespace BSScript { struct StaticFunctionTag; }
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeLatentFunction9_vftable, BSScript_NativeFunction0_BGSMessage_void_vftable, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString;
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

typedef bool (*ShowCallback)(PapyrusVM*, unsigned, BGSMessage*, float, float, float, float, float, float, float, float, float);
typedef void (*HelpCallback)(PapyrusVM*, unsigned, BGSMessage*, const BSFixedString&, float, float, int, const BSFixedString&, int);
extern bool GameScript_latentMem_Message_Show(PapyrusVM*, unsigned, BGSMessage*, float, float, float, float, float, float, float, float, float);
extern void GameScript_mem_Message_ShowAsHelpMessage(PapyrusVM*, unsigned, BGSMessage*, const BSFixedString&, float, float, int, const BSFixedString&, int);
extern void GameScript_mem_Message_UnshowAsHelpMessage(PapyrusVM*, unsigned, BGSMessage*);
extern void GameScript_BindBGSMessageToScript_st_Message_ClearHelpMessages_Message_ClearHelpMessages(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*);
extern void GameScript_BindBGSMessageToScript_st_Message_ResetHelpMessage_Message_ResetHelpMessage(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, const BSFixedString&);
extern void BSScript_NativeFunction9_ctor_BGSMessage(NativeFunctionBase*, const char*, const char*, ShowCallback, PapyrusVM**) throw();
extern NativeFunctionBase* BSScript_NativeFunction6_ctor_BGSMessage(void*, const char*, const char*, HelpCallback, PapyrusVM**) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<const BSFixedString&> { enum { id = 2 }; };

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
    bool isCallableFromTasklets;
    bool isLatent;
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase() {}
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
    NativeFunction0(const char* name, const char* object, Callback cb, bool isStatic, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, isStatic, 0) {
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
    NativeFunction1(const char* name, const char* object, Callback cb, bool isStatic, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, isStatic, 1) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
        context.restore();
    }
};
}

struct ShowMessageFunction : NativeFunctionBase {
    ShowCallback callback;
    ShowMessageFunction(PapyrusVM** machine) throw() {
        BSScript_NativeFunction9_ctor_BGSMessage(this, "Show", "Message", GameScript_latentMem_Message_Show, machine);
        dispatch = &BSScript_NativeLatentFunction9_vftable;
        result = ParameterType(3);
        isLatent = true;
    }
};

void GameScript_BindBGSMessageToScript(PapyrusVM** apVM)
{
    using namespace BSScript;
    MemoryContext registration(NativeRegistration);
    const char* object = "Message";
    (*apVM)->methods->bindNativeMethod(*apVM, new ShowMessageFunction(apVM));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(ShowMessageFunction));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction6_ctor_BGSMessage(storage, "ShowAsHelpMessage", object, GameScript_mem_Message_ShowAsHelpMessage, apVM) : 0;
        (*apVM)->methods->bindNativeMethod(*apVM, method);
    }
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction0<BGSMessage, void>("UnshowAsHelpMessage", object, GameScript_mem_Message_UnshowAsHelpMessage, false, BSScript_NativeFunction0_BGSMessage_void_vftable));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction0<StaticFunctionTag, void>("ClearHelpMessages", object, GameScript_BindBGSMessageToScript_st_Message_ClearHelpMessages_Message_ClearHelpMessages, true, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable));
    (*apVM)->methods->bindNativeMethod(*apVM,
        new NativeFunction1<StaticFunctionTag, void, const BSFixedString&>("ResetHelpMessage", object, GameScript_BindBGSMessageToScript_st_Message_ResetHelpMessage_Message_ResetHelpMessage, true, BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString));
    registration.restore();
}
}   // namespace ns_GameScript_BindBGSMessageToScript

// @f4 0x1413af9b0  game/script/bindings/BGSBGSMessageBindings.cpp:162
namespace ns_GameScript_BindBGSMessageToScript_st_Message_ClearHelpMessages_Message_ClearHelpMessages {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
void HelpMessageManager_ClearHelpMessages(void*);

void GameScript_BindBGSMessageToScript_st_Message_ClearHelpMessages_Message_ClearHelpMessages()
{
    HelpMessageManager_ClearHelpMessages(BSTSingletonSDMBase_pinstanceS_HelpMessageManager);
}
}   // namespace ns_GameScript_BindBGSMessageToScript_st_Message_ClearHelpMessages_Message_ClearHelpMessages

// @f4 0x1413af9d0  game/script/bindings/BGSBGSMessageBindings.cpp:163
namespace ns_GameScript_BindBGSMessageToScript_st_Message_ResetHelpMessage_Message_ResetHelpMessage {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

extern HelpMessageManager* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;   // the help message manager

namespace GameScript {

// src: STRING "ResetHelpMessage" (native function of the script class Message)
void ResetHelpMessage(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arg1)
{
    BSTSingletonSDMBase_pinstanceS_HelpMessageManager->ResetHelpMessage(arg1);
}

}
}   // namespace ns_GameScript_BindBGSMessageToScript_st_Message_ResetHelpMessage_Message_ResetHelpMessage

// @f4 0x1413afa00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSMessageBindings_lambda_74a97519_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSMessageBindings_lambda_74a97519_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSMessageBindings_lambda_74a97519_operator_call

// @f4 0x1413afa80  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSMessageBindings_lambda_1d8ab95c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1413afb10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSMessageBindings_lambda_29576f70_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSMessageBindings_lambda_29576f70_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSMessageBindings_lambda_29576f70_operator_call

// @f4 0x1413afb30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSMessageBindings_lambda_29576f70_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSBGSMessageBindings_lambda_29576f70_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSMessageBindings_lambda_29576f70_helper_func_cdecl

// @f4 0x1413afb80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSMessageBindings_lambda_a013341e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSBGSMessageBindings_lambda_a013341e_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSBGSMessageBindings_lambda_a013341e_operator_call

// @f4 0x1413afbd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSMessageBindings_lambda_a013341e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSMessageBindings_lambda_a013341e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSMessageBindings_lambda_a013341e_helper_func_cdecl

// @f4 0x1413afc30  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_ctor

// @f4 0x1413afcb0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSMessage_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSMessage_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BGSMessage_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSMessage_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSMessage_void_ctor

// @f4 0x1413afd30  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_BGSBGSMessageBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString[];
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

NativeFunction* BSScript_NativeFunction1_ctor_BGSBGSMessageBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_StaticFunctionTag_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_BGSBGSMessageBindings

// @f4 0x1413afdd0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction6_ctor_BGSMessage {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction6_vftable_BGSMessage[];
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

NativeFunction* BSScript_NativeFunction6_ctor_BGSMessage(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 6);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction6_vftable_BGSMessage;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(3);
		kArray[4].kType = TypeInfo(2);
		kArray[5].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction6_ctor_BGSMessage

// @f4 0x1413afef0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction9_ctor_BGSMessage {
class BGSMessage;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9>
    class NativeFunction9 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9);

        NativeFunction9(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413afef0
    template <>
    NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::NativeFunction9(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 9)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(5);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
        paramType = &params[2].type;
        *paramType = MakeType(4);
        paramType = &params[3].type;
        *paramType = MakeType(4);
        paramType = &params[4].type;
        *paramType = MakeType(4);
        paramType = &params[5].type;
        *paramType = MakeType(4);
        paramType = &params[6].type;
        *paramType = MakeType(4);
        paramType = &params[7].type;
        *paramType = MakeType(4);
        paramType = &params[8].type;
        *paramType = MakeType(4);
    }
}
}   // namespace ns_BSScript_NativeFunction9_ctor_BGSMessage

// @f4 0x1413b0050  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction9_ctor {
extern const void* const BSScript_NativeLatentFunction9_vftable; // ??_7?$NativeLatentFunction9@VBGSMessage@@HMMMMMMMMM@BSScript@@6B@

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

// NativeLatentFunction9<BGSMessage, int, ...> (vtable ??_7?$NativeLatentFunction9@VBGSMessage@@HMMMMMMMMM@BSScript@@6B@): a latent native member function of BGSMessage.
class BGSMessageLatentNativeFunction9
{
public:
    typedef void* Callback;

    BGSMessageLatentNativeFunction9(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction9_ctor_BGSMessage(BSScript::BGSMessageLatentNativeFunction9* function, const char* name, const char* className,
                   BSScript::BGSMessageLatentNativeFunction9::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction9<BGSMessage, int, ...> vtable); int is script type 3
BGSMessageLatentNativeFunction9::BGSMessageLatentNativeFunction9(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction9_ctor_BGSMessage(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction9_vftable;
    apVM = TypeInfo(3); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction9_ctor

// @f4 0x1413b0130
namespace ns_GameScript_ScriptMessageBoxCallback_dtor {
extern char IMessageBoxCallback_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ScriptMessageBoxCallback_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(self) = IMessageBoxCallback_vftable;
}
}   // namespace ns_GameScript_ScriptMessageBoxCallback_dtor

// @f4 0x1413b0170  game/script/bindings/BGSBGSMessageBindings.cpp:37
namespace ns_GameScript_ScriptMessageBoxCallback_operator_call {
extern "C" int BSScript_TypeInfo_GetRawType(void* aType);
extern "C" void BSScript_Variable_Cleanup(void* aVar);

union TypeInfo
{
    unsigned __int64 data;
    unsigned int rawType;
};

struct Variable
{
    TypeInfo type;
    unsigned __int64 value;
};

struct VmSmartPointer
{
    void* pPtr;
};

class ScriptMessageBoxCallback
{
public:
    virtual void operator()(char acButtonPressed);
    unsigned int refCount;
    unsigned int unk0c;
    unsigned int uiStackID;
    unsigned int unk14;
    VmSmartPointer pVM;
};

// src: PC_PDB_2019 0x1413b0170
void ScriptMessageBoxCallback::operator()(char acButtonPressed)
{
    void* vm = pVM.pPtr;
    TypeInfo t;
    t.data = 0;
    Variable var;
    t.rawType = 3;
    var.type = t;
    var.value = 0;

    if (BSScript_TypeInfo_GetRawType(&var.type) == 3)
        var.value = (unsigned int)(int)acButtonPressed;

    void** vtable = *(void***)vm;
    void (__fastcall* callback)(void*, unsigned int, void*) = (void (__fastcall*)(void*, unsigned int, void*))vtable[49];
    callback(vm, uiStackID, &var);
    BSScript_Variable_Cleanup(&var);
}
}   // namespace ns_GameScript_ScriptMessageBoxCallback_operator_call

// @f4 0x1413b01f0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSBGSMessageBindings {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct NativeFunction;
void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunction* function);

NativeFunction* BSScript_NativeFunction0_scalar_deleting_dtor_BGSBGSMessageBindings(NativeFunction* function, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(function);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, function, false);
    }
    return function;
}
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BGSBGSMessageBindings

// @f4 0x1413b0250
namespace ns_BSScript_NativeFunction0_BGSMessage_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSMessage_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSMessage_void_scalar_deleting_dtor

// @f4 0x1413b02b0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSMessageBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSMessageBindings(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSBGSMessageBindings

// @f4 0x1413b0310
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_dtor_BGSMessage(void* apArg1, int apArg2)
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

// @f4 0x1413b0370
namespace ns_BSScript_NativeFunction9_scalar_deleting_dtor_BGSMessage {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction9_scalar_deleting_dtor_BGSMessage(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction9_scalar_deleting_dtor_BGSMessage

// @f4 0x1413b03d0
namespace ns_BSScript_NativeLatentFunction9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction9_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeLatentFunction9_scalar_deleting_dtor

// @f4 0x1413b0430
namespace ns_GameScript_ScriptMessageBoxCallback_scalar_deleting_dtor {
// GameScript::ScriptMessageBoxCallback::`scalar deleting destructor'  // src: PDB 1.10.155
// Releases the script VM reference, restores the IMessageBoxCallback
// vftable, and frees the object through the memory manager when asked.

// IMessageBoxCallback vftable  // src: RTTI
extern const unsigned char IMessageBoxCallback_vftable[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// Ref-counted base with the intrusive count at offset 8  // src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    virtual ~BSIntrusiveRefCounted() {}
    long uiRefCount;
};

namespace BSScript {
struct IVirtualMachine : BSIntrusiveRefCounted {};  // src: PDB 1.10.155
}

// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_IVirtualMachine
{
    BSScript::IVirtualMachine* pPtr;
};

// GameScript::ScriptMessageBoxCallback  // src: PDB 1.10.155
struct ScriptMessageBoxCallback
{
    const unsigned char* vftable;                 // 0x00
    long uiRefCount;                              // 0x08
    unsigned int pad0C;                           // 0x0c
    unsigned int uiStackID;                       // 0x10
    BSTSmartPointer_IVirtualMachine pVM;          // 0x18
};

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release);

ScriptMessageBoxCallback* GameScript_ScriptMessageBoxCallback_scalar_deleting_dtor(ScriptMessageBoxCallback* self, int flags)
{
    BSScript::IVirtualMachine* pPtr = self->pVM.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
        delete pPtr;

    self->vftable = IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GameScript_ScriptMessageBoxCallback_scalar_deleting_dtor

// @f4 0x1413b04b0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSMessageBindings {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base);

// src: reasoned name (calls the static native function pointer with no base object and no arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0);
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
    return true;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSMessageBindings

// @f4 0x1413b0560  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSMessage {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSMessage_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSMessage

// @f4 0x1413b0640  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSMessageBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSMessageBindings: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSMessageBindings(ItemSource*, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSMessageBindings

// @f4 0x1413b06f0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_BGSMessage {
struct Variable {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(const void* var, void* vm);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1413b06f0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, void*, const void*, float, float, int32_t, const void*, int32_t),
    const void* p1,
    float p2,
    float p3,
    int32_t p4,
    const void* p5,
    int32_t p6,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_BGSMessage_ExtractFromVariable(&arSelf, apVM);
    if (obj) {
        apStub(apVM, auiStackID, obj, p1, p2, p3, p4, p5, p6);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction6_StubHandler_CallStub_BGSMessage

// @f4 0x1413b0970  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSMessage_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6cu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6cu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_ExtractFromVariable

// @f4 0x1413b0a30  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_HasStub

// @f4 0x1413b0a40  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSMessage_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSMessage_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSMessage_void_HasStub

// @f4 0x1413b0a50  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSBGSMessageBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSBGSMessageBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSBGSMessageBindings

// @f4 0x1413b0a60  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction6_HasStub_BGSMessage {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction6_HasStub_BGSMessage(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_BGSMessage

// @f4 0x1413b0a70  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction9_HasStub_BGSMessage {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction9_HasStub_BGSMessage(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction9_HasStub_BGSMessage

// @f4 0x1413b0a80  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSMessage_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSMessage_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b0a90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSBGSMessageBindings {
namespace BSScript {
struct StaticFunctionTag;
}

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSMessageBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSBGSMessageBindings(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSBGSMessageBindings

// @f4 0x1413b0af0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSMessage_void_MarshallAndDispatch {
class BGSMessage;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSMessage(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSMessage, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSMessage(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSMessage, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSMessage_void_MarshallAndDispatch

// @f4 0x1413b0b50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSBGSMessageBindings {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct StackFrame {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSMessageBindings(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_BGSBGSMessageBindings(NativeFunctionOwner* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t value = BSScript_Stack_GetPageForFrame(arStackFrame->object, arStackFrame);
    BSFixedString* name;
    if (arStackFrame->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->object, arStackFrame, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSBGSMessageBindings(arSelf, owner->handler, name, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSBGSMessageBindings

// @f4 0x1413b0e50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction9_MarshallAndDispatch_BGSMessage {
class BGSMessage;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
typedef BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float,
                                  float, float, float, float, float>
    DispatchFunction;
extern bool BSScript_NativeFunction9_StubHandler_CallStub_BGSMessage(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);

static inline float readFloat(const Variable *argument) {
  float value;
  if (BSScript_TypeInfo_GetRawType(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the BGSMessage specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &arSelf, IVirtualMachine &arVM,
                                           unsigned auiStackID, Variable &arRetVal,
                                           const StackFrame &arStackFrame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
  float first = unpack(arStackFrame, 0, page);
  float second = unpack(arStackFrame, 1, page);
  float third = unpack(arStackFrame, 2, page);
  float fourth = unpack(arStackFrame, 3, page);
  float fifth = unpack(arStackFrame, 4, page);
  float sixth = unpack(arStackFrame, 5, page);
  float seventh = unpack(arStackFrame, 6, page);
  float eighth = unpack(arStackFrame, 7, page);
  float ninth = unpack(arStackFrame, 8, page);
  return BSScript_NativeFunction9_StubHandler_CallStub_BGSMessage(arSelf, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction9_MarshallAndDispatch_BGSMessage

// @f4 0x1413b1150  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSMessage_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x6c, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_TypeMatches

// @f4 0x142ad71c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSBGSMessageBindings {
extern float DEG_1_BGSBGSMessageBindings;
extern float DEG_15_BGSBGSMessageBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSBGSMessageBindings()
{
    DEG_15_BGSBGSMessageBindings = DEG_1_BGSBGSMessageBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSBGSMessageBindings

// @f4 0x142ad71e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSBGSMessageBindings {
extern float DEG_TO_RAD_BGSBGSMessageBindings;
extern float DEG_1_BGSBGSMessageBindings;

void init_DEG_1_BGSBGSMessageBindings()
{
    DEG_1_BGSBGSMessageBindings = DEG_TO_RAD_BGSBGSMessageBindings;
}
}   // namespace ns_init_DEG_1_BGSBGSMessageBindings

// @f4 0x142ad7200  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSMessageBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSMessageBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSMessageBindings, 0);
}

// @f4 0x142ad7210  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSBGSMessageBindings {
extern float fHk2BSScaleSC_BGSBGSMessageBindings;
extern float fBS2HkScaleSC_BGSBGSMessageBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSBGSMessageBindings()
{
    fBS2HkScaleSC_BGSBGSMessageBindings = 1.0f / fHk2BSScaleSC_BGSBGSMessageBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSBGSMessageBindings

// @f4 0x142ad7230  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSBGSMessageBindings;
extern float fMaxAngleToConsiderForwardC_BGSBGSMessageBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBGSMessageBindings()
{
    fMaxAngleToConsiderForwardC_BGSBGSMessageBindings = DEG_15_BGSBGSMessageBindings;
}

// @f4 0x142ad7250  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSBGSMessageBindings {
extern float DEG_1_BGSBGSMessageBindings;
extern float fSmallAngleS_BGSBGSMessageBindings;

void init_Movement_Constants_fSmallAngleS_BGSBGSMessageBindings()
{
    fSmallAngleS_BGSBGSMessageBindings = DEG_1_BGSBGSMessageBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSBGSMessageBindings

// @f4 0x142ad7270  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSBGSMessageBindings {
extern float DEG_1_BGSBGSMessageBindings;
extern float fSmallAngleSpeedS_BGSBGSMessageBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSBGSMessageBindings()
{
    fSmallAngleSpeedS_BGSBGSMessageBindings = DEG_1_BGSBGSMessageBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSBGSMessageBindings

// @f4 0x142ad7290  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSMessageBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSMessageBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings

// @f4 0x142ad72c0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSMessageBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSMessageBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings

// @f4 0x142ad72f0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSMessageBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSMessageBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings

// @f4 0x142ad7320  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSMessageBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSMessageBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings

// @f4 0x142ad7350  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMessageBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSMessageBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMessageBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMessageBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSMessageBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMessageBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMessageBindings

// @f4 0x142ad7380  game/script/BGSGameScriptUtils.h:49
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSBGSMessageBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSBGSMessageBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSBGSMessageBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSBGSMessageBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSBGSMessageBindings);
}

// @f4 0x142ad73b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBGSMessageBindings {
extern float fBS2HkScaleSC_BGSBGSMessageBindings;
extern float vBS2HkScaleSC_BGSBGSMessageBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSBGSMessageBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSBGSMessageBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSBGSMessageBindings()
{
	vBS2HkScaleSC_BGSBGSMessageBindings = fBS2HkScaleSC_BGSBGSMessageBindings;
	vBS2HkScaleSC_m128_f32_1_BGSBGSMessageBindings = fBS2HkScaleSC_BGSBGSMessageBindings;
	vBS2HkScaleSC_m128_f32_2_BGSBGSMessageBindings = fBS2HkScaleSC_BGSBGSMessageBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBGSMessageBindings

// @f4 0x142ad73e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBGSMessageBindings {
extern float fHk2BSScaleSC_BGSBGSMessageBindings;
extern float vHk2BSScaleSC_BGSBGSMessageBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSBGSMessageBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSBGSMessageBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSBGSMessageBindings()
{
	vHk2BSScaleSC_BGSBGSMessageBindings = fHk2BSScaleSC_BGSBGSMessageBindings;
	vHk2BSScaleSC_m128_f32_1_BGSBGSMessageBindings = fHk2BSScaleSC_BGSBGSMessageBindings;
	vHk2BSScaleSC_m128_f32_2_BGSBGSMessageBindings = fHk2BSScaleSC_BGSBGSMessageBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBGSMessageBindings

// @f4 0x142bf8ae0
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

// @f4 0x142bf8b70
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSMessageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSMessageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSMessageBindings

// @f4 0x142bf8b80
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSMessageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSMessageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSMessageBindings

// @f4 0x142bf8b90
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSMessageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSMessageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSMessageBindings

// @f4 0x142bf8ba0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSMessageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSMessageBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSMessageBindings

// @f4 0x142bf8bb0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSMessageBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSMessageBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSMessageBindings); }

// @f4 0x142bf8bc0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSMessageBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSBGSMessageBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSBGSMessageBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSBGSMessageBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSMessageBindings
