// Functions of game/script/bindings/BGSBGSSceneBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "MemoryManager.h"
#include "types/QueuedPromoteQuestTask.h"

// @f4 0x1413b5900  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSBGSSceneBindings_lambda_df608cef_operator_call: notify the optional object, then report success.
int BGSBGSSceneBindings_lambda_df608cef_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x1413b5930  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSBGSSceneBindings_lambda_df608cef_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1413b5960  game/script/bindings/BGSBGSSceneBindings.cpp:26
namespace ns_GameScript_mem_Scene_ForceStart {
extern const char str_cannot_force_start_scene_because_its_par[];  // error text: the scene's quest is not running

class TESForm {
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this function reads.
class TESQuest : public TESForm {
public:
    enum { QUEST_RUNNING = 0x01, QUEST_STOPPING = 0x80 };

    bool IsRunning() const { return (usFlags & QUEST_RUNNING) != 0; }
    bool IsStopping() const { return (usFlags & QUEST_STOPPING) != 0; }

    char pad08[0xf4 - 0x08];
    unsigned short usFlags;     // F4
    char padf6[0x2d0 - 0xf6];
    QueuedPromoteQuestTask* pStartingEvent;       // 2D0
};

// src: PC_PDB_2019 (class and member names, layout)
class BGSScene : public TESForm {
public:
    void ForceSceneStart();

    char pad08[0xa8 - 0x08];
    TESQuest* pParentQuest;     // A8
};

namespace BSScript {
    class IVirtualMachine;

    class ErrorLogger {
    public:
        enum Severity { kInfo, kWarning, kError, kFatal };
    };
}

namespace GameScript {
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    namespace {
        // src: PC_PDB_2019 0x1413b5960
        void mem_Scene_ForceStart(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSScene* apSelf)
        {
            TESQuest* pQuest = apSelf->pParentQuest;
            if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->pStartingEvent)
                apSelf->ForceSceneStart();
            else
                LogFormError(apSelf, str_cannot_force_start_scene_because_its_par, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }

}
}   // namespace ns_GameScript_mem_Scene_ForceStart

// @f4 0x1413b59d0  game/script/bindings/BGSBGSSceneBindings.cpp:38
namespace ns_GameScript_mem_Scene_Start {
extern "C" void BGSScene_SetSceneActive(void* object, bool flag);
extern "C" void GameScript_LogFormError_TESForm(void* object, const char* message, void* argument,
                              uint32_t value, uint32_t kind);
extern "C" char str_cannot_start_scene_because_its_parent_qu[];

// The state object the third argument may carry at +0xa8.
// src: reasoned name
struct SubState {
    char pad0[0xf4];
    // The flag byte is also observed from other threads, so the shared view is
    // volatile while the owning thread reads it plainly.
    union {
        uint8_t flags;            // +0xf4
        volatile uint8_t shared;  // +0xf4
    };
    char padf5[0x2d0 - 0xf5];
    void* blocker;  // +0x2d0
};

// The object the caller passes third.
// src: reasoned name
struct Owner {
    char pad0[0xa8];
    SubState* state;  // +0xa8
};

// Reports the action, or forwards it when the state says it may be combined.
// src: reasoned name
void ReportAction(void* apVM, uint32_t auiStackID, Owner* apSelf)
{
    SubState* state = apSelf->state;
    if (state == NULL)
        goto report;
    if ((state->flags & 1) == 0)
        goto report;
    {
        uint8_t flags = state->shared >> 7;
        if ((flags & 1) != 0)
            goto report;
    }
    if (state->blocker != NULL)
        goto report;
    BGSScene_SetSceneActive(apSelf, true);
    return;
report:
    GameScript_LogFormError_TESForm(apSelf, str_cannot_start_scene_because_its_parent_qu, apVM, auiStackID, 2);
}
}   // namespace ns_GameScript_mem_Scene_Start

// @f4 0x1413b5a40  game/script/bindings/BGSBGSSceneBindings.cpp:50
namespace ns_GameScript_mem_Scene_Stop {
struct Arg2;

struct Arg2
{
	char pad00[0x28];
	unsigned int u28;
};

unsigned __int64 BGSScene_EndAllSceneDialogue(Arg2*);

void GameScript_mem_Scene_Stop(void*, void*, Arg2* apSelf)
{
	unsigned __int64 endAllSceneDialogue = BGSScene_EndAllSceneDialogue(apSelf);
	unsigned __int64 v0 = endAllSceneDialogue;
	apSelf->u28 = apSelf->u28 | 0x100000;
}
}   // namespace ns_GameScript_mem_Scene_Stop

// @f4 0x1413b5a70  game/script/bindings/BGSBGSSceneBindings.cpp:62
// src: STRING "Scene" (the script object type name it passes); reasoned name. It forwards the type id 0x7E and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSSceneTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x7E, "Scene");
}

// @f4 0x1413b5a90  game/script/bindings/BGSBGSSceneBindings.cpp:69
namespace ns_GameScript_BindBGSSceneToScript {
struct ObjectTypeInfo { virtual ~ObjectTypeInfo(); long references; };


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct TypeInfo
{
    enum Kind
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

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

    TypeInfo() {}
    explicit TypeInfo(Kind kind) : encoding(0) { primitive.kind = kind; }
    TypeInfo& operator=(const TypeInfo& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    TypeInfo type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual bool GetType(unsigned formType, ObjectTypeInfo** result);
    virtual void Method10();
    virtual void Method11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction0_BGSScene_void_vftable[];
void GameScript_mem_Scene_ForceStart();
extern const void* const BSScript_NativeFunction0_BGSScene_TESQuest_vftable[];
const TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* result, ObjectTypeInfo* const* info, bool array);
void GameScript_BindBGSSceneToScript_mem_Scene_GetOwningQuest_Scene_GetOwningQuest_address();
extern const void* const BSScript_NativeFunction1_BGSScene_bool_unsigned_int_vftable[];
void GameScript_BindBGSSceneToScript_mem_Scene_IsActionComplete_Scene_IsActionComplete_address();
extern const void* const BSScript_NativeFunction0_BGSScene_bool_vftable[];
void GameScript_BindBGSSceneToScript_mem_Scene_IsPlaying_Scene_IsPlaying();
extern const void* const BSScript_NativeFunction1_BGSScene_void_bool_vftable[];
void GameScript_BindBGSSceneToScript_mem_Scene_Pause_Scene_Pause();
void GameScript_mem_Scene_Start();
void GameScript_mem_Scene_Stop();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, TypeInfo::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = TypeInfo(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, TypeInfo::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, TypeInfo::Kind result,
                                          TypeInfo::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = TypeInfo(result);
    function->parameters[0].type = TypeInfo(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, TypeInfo::Kind result, TypeInfo::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

inline TypeInfo QuestType(IVirtualMachine* registry) {
    ObjectTypeInfo* info = 0;
    TypeInfo resolved;
    TypeInfo fallback;
    const TypeInfo* type;
    if (registry->GetType(0x50, &info))
        type = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&resolved, &info, false);
    else {
        fallback.encoding = 0;
        fallback.primitive.kind = TypeInfo::kObject;
        type = &fallback;
    }
    TypeInfo selected;
    selected = *type;
    ObjectTypeInfo* retained = info;
    if (retained && !_InterlockedDecrement(&retained->references))
        delete retained;
    return selected;
}

void GameScript_BindBGSSceneToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);

    apVM->BindNativeMethod(NewFunction0("ForceStart", "Scene", false, GameScript_mem_Scene_ForceStart, BSScript_NativeFunction0_BGSScene_void_vftable, TypeInfo::kNone));
    {
        NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
        NativeFunction* registration;
        if (function) {
            BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, "GetOwningQuest", "Scene", false, 0);
            function->dispatch = BSScript_NativeFunction0_BGSScene_TESQuest_vftable;
            function->callback = GameScript_BindBGSSceneToScript_mem_Scene_GetOwningQuest_Scene_GetOwningQuest_address;
            AllocationContext context;
            context.Enter(0x12);
            function->returnType = QuestType(apVM);
            context.Leave();
            registration = function;
        } else {
            registration = 0;
        }
        apVM->BindNativeMethod(registration);
    }
    apVM->BindNativeMethod(NewFunction1("IsActionComplete", "Scene", false, GameScript_BindBGSSceneToScript_mem_Scene_IsActionComplete_Scene_IsActionComplete_address, BSScript_NativeFunction1_BGSScene_bool_unsigned_int_vftable, TypeInfo::kBoolean, TypeInfo::kInteger));
    apVM->BindNativeMethod(NewFunction0("IsPlaying", "Scene", false, GameScript_BindBGSSceneToScript_mem_Scene_IsPlaying_Scene_IsPlaying, BSScript_NativeFunction0_BGSScene_bool_vftable, TypeInfo::kBoolean));
    apVM->BindNativeMethod(NewFunction1("Pause", "Scene", false, GameScript_BindBGSSceneToScript_mem_Scene_Pause_Scene_Pause, BSScript_NativeFunction1_BGSScene_void_bool_vftable, TypeInfo::kNone, TypeInfo::kBoolean));
    apVM->BindNativeMethod(NewFunction0("Start", "Scene", false, GameScript_mem_Scene_Start, BSScript_NativeFunction0_BGSScene_void_vftable, TypeInfo::kNone));
    apVM->BindNativeMethod(NewFunction0("Stop", "Scene", false, GameScript_mem_Scene_Stop, BSScript_NativeFunction0_BGSScene_void_vftable, TypeInfo::kNone));

    context.Leave();
}
}   // namespace ns_GameScript_BindBGSSceneToScript

// @f4 0x1413b5fd0  game/script/bindings/BGSBGSSceneBindings.cpp:72
namespace ns_GameScript_BindBGSSceneToScript_mem_Scene_GetOwningQuest_Scene_GetOwningQuest {
struct Record
{
    unsigned char unknown[0xa8];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindBGSSceneToScript_mem_Scene_GetOwningQuest_Scene_GetOwningQuest(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindBGSSceneToScript_mem_Scene_GetOwningQuest_Scene_GetOwningQuest

// @f4 0x1413b5fe0  game/script/bindings/BGSBGSSceneBindings.cpp:73
void BGSScene_GetSceneActionComplete(void*, unsigned);

void GameScript_BindBGSSceneToScript_mem_Scene_IsActionComplete_Scene_IsActionComplete(void*, void*, void* object, unsigned value)
{
    BGSScene_GetSceneActionComplete(object, value);
}

// @f4 0x1413b6000  game/script/bindings/BGSBGSSceneBindings.cpp:74
namespace ns_GameScript_BindBGSSceneToScript_mem_Scene_IsPlaying_Scene_IsPlaying {
struct Record
{
    unsigned char unknown[0x28];
    unsigned value;
};

unsigned GameScript_BindBGSSceneToScript_mem_Scene_IsPlaying_Scene_IsPlaying(void*, void*, const Record* apSelf)
{
    return apSelf->value & 1;
}
}   // namespace ns_GameScript_BindBGSSceneToScript_mem_Scene_IsPlaying_Scene_IsPlaying

// @f4 0x1413b6010  game/script/bindings/BGSBGSSceneBindings.cpp:75
namespace ns_GameScript_BindBGSSceneToScript_mem_Scene_Pause_Scene_Pause {
namespace BSScript {
class IVirtualMachine;
}

class TESQuest;
class BGSScene : public TESForm
{
public:
    uint64_t unk20;
    unsigned int uiFlags;   // 0x28
    unsigned int unk2c;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unka0;
    TESQuest* pParentQuest;   // 0xa8
};

namespace GameScript {

// src: STRING "Pause" (native function of the script class Scene)
void Pause(BSScript::IVirtualMachine*, unsigned int, BGSScene* apSelf, bool arg1)
{
    const unsigned int pausedFlag = 4;
    if (arg1)
        apSelf->uiFlags |= pausedFlag;
    else
        apSelf->uiFlags &= ~pausedFlag;
}

}
}   // namespace ns_GameScript_BindBGSSceneToScript_mem_Scene_Pause_Scene_Pause

// @f4 0x1413b6040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSSceneBindings_lambda_b3e2a844_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSSceneBindings_lambda_b3e2a844_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSSceneBindings_lambda_b3e2a844_operator_call

// @f4 0x1413b60c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSSceneBindings_lambda_3d276afe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSSceneBindings_lambda_3d276afe_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSSceneBindings_lambda_3d276afe_operator_call

// @f4 0x1413b6150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSceneBindings_lambda_275e9ab3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSSceneBindings_lambda_275e9ab3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSSceneBindings_lambda_275e9ab3_operator_call

// @f4 0x1413b61a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSceneBindings_lambda_275e9ab3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSSceneBindings_lambda_275e9ab3_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSSceneBindings_lambda_275e9ab3_helper_func_cdecl

// @f4 0x1413b6220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSceneBindings_lambda_70d01690_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSSceneBindings_lambda_70d01690_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSSceneBindings_lambda_70d01690_operator_call

// @f4 0x1413b6240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSSceneBindings_lambda_70d01690_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSBGSSceneBindings_lambda_70d01690_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSBGSSceneBindings_lambda_70d01690_helper_func_cdecl

// @f4 0x1413b64a0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESQuest_BGSBGSSceneBindings {
struct ObjectTypeInfo
{
	virtual ~ObjectTypeInfo();
	int uiRefCount;
	int unk0C;
	int unk10;
};

struct Object
{
	void* unk00;
	ObjectTypeInfo* pType;
};

struct IObjectHandlePolicy
{
	virtual void Unk00();
	virtual bool HandleIsType(unsigned int a_id, void* a_value);
	virtual void GetHandleType();
	virtual void IsHandleLoaded();
	virtual void IsHandleObjectAvailable();
	virtual void ShouldAttemptToCleanHandle();
	virtual void* EmptyHandle();
	virtual void* GetHandleForObject(unsigned int a_type, void* a_arg);
};

struct IVirtualMachine
{
	virtual void Unk00();
	virtual void SetLoader();
	virtual void SetLinkedCallback();
	virtual void Update();
	virtual void UpdateTasklets();
	virtual void SetOverstressed();
	virtual void IsCompletelyFrozen();
	virtual void RegisterObjectType();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual bool GetTypeIDForScriptObject(int* a_key, unsigned int* a_out);
	virtual void GetScriptObjectsWithATypeID();
	virtual void GetParentNativeType();
	virtual void TypeIsValid();
	virtual void ReloadType();
	virtual void TasksToJobs();
	virtual void CalculateFullReloadList();
	virtual void GetScriptStructType();
	virtual void GetScriptStructTypeNoLoad();
	virtual void GetChildStructTypes();
	virtual void Unk16();
	virtual void Unk17();
	virtual void CreateStruct();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void BindNativeMethod();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void ForEachBoundObject();
	virtual void FindBoundObject();
	virtual void MoveBoundObjects();
	virtual void ResetAllBoundObjects();
	virtual void CastObject();
	virtual void SetPropertyValue();
	virtual void GetPropertyValue();
	virtual void Unk25();
	virtual void Unk26();
	virtual void HandleImplementsEvent();
	virtual void AddEventRelay();
	virtual void RemoveEventRelay();
	virtual void RemoveAllEventRelays();
	virtual void SendEvent();
	virtual void DispatchStaticCall();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void DispatchUnboundMethodCall();
	virtual void IsWaitingOnLatent();
	virtual void ReturnFromLatent();
	virtual void GetErrorLogger();
	virtual void Unk33();
	virtual void Unk34();
	virtual void* Unk35();
};

void BSScript_ObjectBindPolicy_BindObject(void* a_mgr, void* a_owner, void* a_value);

struct Owner
{
	Object* holder;
	void BSScript_Internal_BindCObject_TESQuest_BGSBGSSceneBindings(void* a_arg, IObjectHandlePolicy* a_target, IVirtualMachine* a_source);
};

void Owner::BSScript_Internal_BindCObject_TESQuest_BGSBGSSceneBindings(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
	ObjectTypeInfo* obj = 0;
	unsigned int id = 0;
	if (holder->pType) {
		obj = holder->pType;
		_InterlockedIncrement((long*)&obj->uiRefCount);
	}
	if (arVM->GetTypeIDForScriptObject(&obj->unk10, &id)) {
		void* value = akHandlePolicy->GetHandleForObject(0x50, akCObj);
		if (akHandlePolicy->HandleIsType(id, value) || value == akHandlePolicy->EmptyHandle()) {
			BSScript_ObjectBindPolicy_BindObject(arVM->Unk35(), this, value);
		}
	}
	if (obj && _InterlockedDecrement((long*)&obj->uiRefCount) == 0) {
		delete obj;
	}
}
}   // namespace ns_BSScript_Internal_BindCObject_TESQuest_BGSBGSSceneBindings

// @f4 0x1413b6650  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSScene_void_ctor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class BGSScene;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2.
    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction0@VBGSScene@@X@BSScript@@6B@)
    template <class Base, class R>
    class NativeFunction0 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        NativeFunction0(const char* name, const char* className, void* function);
        virtual ~NativeFunction0();

        void* callback;              // 0x50
    };
}

// Registers the return type (int ()) under memory context 0x12.
template <>
BSScript::NativeFunction0<BGSScene, void>::NativeFunction0(const char* name, const char* className, void* function)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(name, className, false, 0), callback(function)
{
    ScopedMemoryContext context(0x12);
    returnType = TypeInfo(0);
}
}   // namespace ns_BSScript_NativeFunction0_BGSScene_void_ctor

// @f4 0x1413b66d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSScene_bool_ctor {
extern char BSScript_NativeFunction0_BGSScene_bool_vftable;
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
Function* BSScript_NativeFunction0_BGSScene_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_BGSScene_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_BGSScene_bool_ctor

// @f4 0x1413b6750  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_ctor {
extern char BSScript_NativeFunction1_BGSScene_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_BGSScene_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_BGSScene_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_ctor

// @f4 0x1413b67f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSScene_bool_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BGSScene_bool_unsigned_int_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BGSScene_bool_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_BGSScene_bool_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BGSScene_bool_unsigned_int_ctor

// @f4 0x1413b68e0
namespace ns_BSScript_NativeFunction0_BGSScene_TESQuest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSScene_TESQuest_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSScene_TESQuest_scalar_deleting_dtor

// @f4 0x1413b6940
namespace ns_BSScript_NativeFunction0_BGSScene_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSScene_void_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSScene_void_scalar_deleting_dtor

// @f4 0x1413b69a0
namespace ns_BSScript_NativeFunction0_BGSScene_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSScene_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction0_BGSScene_bool_scalar_deleting_dtor

// @f4 0x1413b6a00
namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_BGSScene_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_scalar_deleting_dtor

// @f4 0x1413b6a60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_BGSScene_bool_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x1413b6b60  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSScene_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSScene_ExtractFromVariable(arSelf, apVM);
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
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_0

// @f4 0x1413b6c40  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_BGSScene_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_BGSScene_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings

// @f4 0x1413b6d20  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_bool {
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
Actor* BSScript_TypeTraits_BGSScene_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_BGSScene_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_bool

// @f4 0x1413b6eb0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSScene_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_BGSScene_ExtractFromVariable(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x7eu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x7eu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSScene_ExtractFromVariable

// @f4 0x1413b6f70  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSScene_TESQuest_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSScene_TESQuest_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSScene_TESQuest_HasStub

// @f4 0x1413b6f80  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSScene_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSScene_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSScene_void_HasStub

// @f4 0x1413b6f90  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSScene_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSScene_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSScene_bool_HasStub

// @f4 0x1413b6fa0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSScene_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_HasStub

// @f4 0x1413b6fb0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSScene_bool_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSScene_bool_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSScene_bool_unsigned_int_HasStub

// @f4 0x1413b6fc0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSScene_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSScene_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413b6fd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSScene_TESQuest_MarshallAndDispatch {
class BGSScene;
class TESQuest;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_TESQuest(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSScene, TESQuest*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_TESQuest(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSScene, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSScene_TESQuest_MarshallAndDispatch

// @f4 0x1413b7030  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSScene_void_MarshallAndDispatch {
class BGSScene;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSScene, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSScene, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSScene_void_MarshallAndDispatch

// @f4 0x1413b7090  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSScene_bool_MarshallAndDispatch {
class BGSScene;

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
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSScene, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSScene_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSScene, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSScene_bool_MarshallAndDispatch

// @f4 0x1413b70f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_MarshallAndDispatch {
class BGSScene;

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

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSScene, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSScene, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSScene_void_bool_MarshallAndDispatch

// @f4 0x1413b71a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSScene_bool_unsigned_int_MarshallAndDispatch {
class BGSScene;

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
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings_2(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BGSScene, bool, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSScene_bool_0_BGSBGSSceneBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_BGSScene_bool_unsigned_int_MarshallAndDispatch

// @f4 0x1413b7250  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSScene_TypeMatches {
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
        if (sub && BSScript_Object_pHandlePolicy->Check(0x7e, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSScene_TypeMatches

// @f4 0x142ad7e50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSSceneBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSSceneBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSSceneBindings, 0);
}

// @f4 0x142ad7e60  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSSceneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSSceneBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings

// @f4 0x142ad7e90  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSSceneBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSSceneBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings

// @f4 0x142ad7ec0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSSceneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSSceneBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings

// @f4 0x142ad7ef0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSSceneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSSceneBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings

// @f4 0x142ad7f20  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSSceneBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSSceneBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings

// @f4 0x142ad7f50  game/script/BGSGameScriptUtils.h:49
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSBGSSceneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSBGSSceneBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSBGSSceneBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSBGSSceneBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSBGSSceneBindings);
}

// @f4 0x142bf9030
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSSceneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSSceneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSSceneBindings

// @f4 0x142bf9040
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSSceneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSSceneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSSceneBindings

// @f4 0x142bf9050
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSSceneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSSceneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSSceneBindings

// @f4 0x142bf9060
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSSceneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSSceneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSSceneBindings

// @f4 0x142bf9070
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSSceneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSSceneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSSceneBindings

// @f4 0x142bf9080
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSSceneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSBGSSceneBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSBGSSceneBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSBGSSceneBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSBGSSceneBindings
