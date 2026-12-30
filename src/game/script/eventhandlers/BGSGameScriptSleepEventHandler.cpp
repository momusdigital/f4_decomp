// Functions of game/script/eventhandlers/BGSGameScriptSleepEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/Member20_Object.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x141353b60  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:35
namespace ns_GameScript_SleepEventHandler_ctor {
void GameScript_Internal_BroadcastEventManager_ctor(void* p);

extern void* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern char GameScript_SleepEventHandler_vftable_TESSleepStartEvent[];
extern char GameScript_SleepEventHandler_vftable_TESSleepStopEvent[];

struct IVirtualMachine
{
    virtual void Destroy(int) = 0;
    long refCount;
};

struct BSTSmartPointer
{
    IVirtualMachine* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        IVirtualMachine* old = ptr;
        IVirtualMachine* neu = rhs.ptr;
        if (neu != old)
        {
            if (neu)
            {
                _InterlockedIncrement(&neu->refCount);
            }
            ptr = neu;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    old->Destroy(1);
                }
            }
        }
        return *this;
    }
};

struct SleepEventHandler
{
    void* vt0;
    void* vt8;
    void* pad;
    BSTSmartPointer spVM;
    uint8_t eventManager[0x20];
};

void* GameScript_SleepEventHandler_ctor(SleepEventHandler* self)
{
    void* p = (uint8_t*)self + 0x10;
    BSTSingletonSDMBase_pinstanceS_SleepEventHandler = p ? (void*)((uint8_t*)p - 0x10) : 0;

    self->vt0 = GameScript_SleepEventHandler_vftable_TESSleepStartEvent;
    (&self->vt8)[0] = GameScript_SleepEventHandler_vftable_TESSleepStopEvent;
    self->spVM.ptr = 0;
    GameScript_Internal_BroadcastEventManager_ctor((uint8_t*)self + 0x20);
    self->spVM = *(BSTSmartPointer*)((uint8_t*)BSTSingletonSDMBase_pinstanceS_GameVM + 0xb0);
    return self;
}
}   // namespace ns_GameScript_SleepEventHandler_ctor

// @f4 0x141353c00  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:41
namespace ns_GameScript_SleepEventHandler_dtor {
extern "C" void BSTArray_Clear_BSScript_Object(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void* GameScript_SleepEventHandler_vftable_TESSleepStartEvent;
extern "C" void* GameScript_SleepEventHandler_vftable_TESSleepStopEvent;
extern "C" void* BSTEventSink_TESSleepStopEvent_vftable;
extern "C" void* BSTEventSink_TESSleepStartEvent_vftable;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_SleepEventHandler;

struct RefCounted {
    void** vtable;
    long refCount;
};

extern "C" void GameScript_SleepEventHandler_dtor(uint8_t* self)
{
    *reinterpret_cast<void**>(self) = &GameScript_SleepEventHandler_vftable_TESSleepStartEvent;
    *reinterpret_cast<void**>(self + 8) = &GameScript_SleepEventHandler_vftable_TESSleepStopEvent;
    BSTArray_Clear_BSScript_Object(self + 0x28, 1);
    BSTArrayBase_dtor(self + 0x38);
    BSTArrayHeapAllocator_dtor(self + 0x28);
    RefCounted* ref = *reinterpret_cast<RefCounted**>(self + 0x18);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = ref->vtable;
            reinterpret_cast<void(__fastcall*)(RefCounted*, int)>(vt[0])(ref, 1);
        }
    }
    *reinterpret_cast<void**>(self + 8) = &BSTEventSink_TESSleepStopEvent_vftable;
    *reinterpret_cast<void**>(self) = &BSTEventSink_TESSleepStartEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_SleepEventHandler = 0;
}
}   // namespace ns_GameScript_SleepEventHandler_dtor

// @f4 0x141353c90  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:47
namespace ns_GameScript_SleepEventHandler_RegisterForAllGameEvents {
struct SleepEventHandler
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    void RegisterForAllGameEvents();
};

void TESObjectREFR_Events_RegisterForSleepStartEvent(SleepEventHandler* object);
void TESObjectREFR_Events_RegisterForSleepStopEvent(uint8_t* field);

void SleepEventHandler::RegisterForAllGameEvents()
{
    TESObjectREFR_Events_RegisterForSleepStartEvent(this);
    TESObjectREFR_Events_RegisterForSleepStopEvent(this ? &unknown008 : nullptr);
}
}   // namespace ns_GameScript_SleepEventHandler_RegisterForAllGameEvents

// @f4 0x141353cd0  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:54
namespace ns_GameScript_SleepEventHandler_UnregisterForAllGameEvents {
struct SleepEventHandler
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    void UnregisterForAllGameEvents();
};

void TESObjectREFR_Events_UnregisterForSleepStartEvent(SleepEventHandler* object);
void TESObjectREFR_Events_UnregisterForSleepStopEvent(uint8_t* field);

void SleepEventHandler::UnregisterForAllGameEvents()
{
    TESObjectREFR_Events_UnregisterForSleepStartEvent(this);
    TESObjectREFR_Events_UnregisterForSleepStopEvent(this ? &unknown008 : nullptr);
}
}   // namespace ns_GameScript_SleepEventHandler_UnregisterForAllGameEvents

// @f4 0x141353d10  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:61
namespace ns_GameScript_SleepEventHandler_DropAllRunningData {
struct SleepEventHandler;

struct SleepEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void DropAllRunningData();
};

void GameScript_Internal_BroadcastEventManager_DropAllRunningData(void*);

void SleepEventHandler::DropAllRunningData()
{
    GameScript_Internal_BroadcastEventManager_DropAllRunningData(&m20);
}
}   // namespace ns_GameScript_SleepEventHandler_DropAllRunningData

// @f4 0x141353d20  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:70
namespace ns_GameScript_SleepEventHandler_SaveGame {
struct SleepEventHandler;

struct SleepEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void SaveGame();
};

void GameScript_Internal_BroadcastEventManager_SaveGame(void*);

void SleepEventHandler::SaveGame()
{
    GameScript_Internal_BroadcastEventManager_SaveGame(&m20);
}
}   // namespace ns_GameScript_SleepEventHandler_SaveGame

// @f4 0x141353d30  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:80
namespace ns_GameScript_SleepEventHandler_LoadGame {
struct SleepEventHandler;

struct SleepEventHandler
{
	char pad00[0x18];
	unsigned __int64 spVM;
	Member20_Object k20;
    void LoadGame(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3);
};

extern char str_sleep[];
void GameScript_Internal_BroadcastEventManager_LoadGame(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void SleepEventHandler::LoadGame(unsigned __int64 aSaveLoadInterface, unsigned __int64 aStorage, unsigned __int64 arDataValid)
{
	GameScript_Internal_BroadcastEventManager_LoadGame(&k20, aSaveLoadInterface, aStorage, arDataValid, str_sleep, spVM);
}
}   // namespace ns_GameScript_SleepEventHandler_LoadGame

// @f4 0x141353d60  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:87
namespace ns_GameScript_SleepEventHandler_RegisterObjForEvents {
struct SleepEventHandler;

struct SleepEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void RegisterObjForEvents();
};

void GameScript_Internal_BroadcastEventManager_Register(void*);

void SleepEventHandler::RegisterObjForEvents()
{
    GameScript_Internal_BroadcastEventManager_Register(&m20);
}
}   // namespace ns_GameScript_SleepEventHandler_RegisterObjForEvents

// @f4 0x141353d70  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:94
namespace ns_GameScript_SleepEventHandler_UnregisterObjForEvents {
struct SleepEventHandler;

struct SleepEventHandler
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void UnregisterObjForEvents();
};

void GameScript_Internal_BroadcastEventManager_Unregister(void*);

void SleepEventHandler::UnregisterObjForEvents()
{
    GameScript_Internal_BroadcastEventManager_Unregister(&m20);
}
}   // namespace ns_GameScript_SleepEventHandler_UnregisterObjForEvents

// @f4 0x141353f60  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:143
namespace ns_GameScript_SleepEventHandler_DumpEventInformationToLog {
extern "C" const char str_s_7[];
extern "C" const char str_empty[];
extern "C" const char str_sleep[];
extern "C" const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_vftable[];

struct BSFixedString
{
    void* data;
    ~BSFixedString();
};

struct Lambda
{
    void** contextSlot;
};

struct CachedError
{
    const void* vtable;
    Lambda lambda;
    uint64_t strSlot;
    uint64_t unk18;
};

struct Local
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* message;
    uint32_t unk48;
};

struct BroadcastEventManager
{
    uint64_t EventLock;
};

struct SleepEventHandler
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t spVM;
    BroadcastEventManager EventManager;
    void DumpEventInformationToLog(void* context, uint64_t aObject, uint64_t aScriptName, void* arLogger);
};

extern "C" void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(Local* local, const char* source, void* context, uint64_t arg4);
extern "C" void BSScript_ICachedErrorMessage_ctor(CachedError* cached);
extern "C" void BSFixedString_ctor(BSFixedString* str);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* arg5, CachedError* cached, uint32_t flags);
extern "C" void BSScript_ICachedErrorMessage_dtor(CachedError* cached);
extern "C" void GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog(BroadcastEventManager* part, const char* message, const char* name, uint64_t arg3, uint64_t arg4, void* arg5);

void SleepEventHandler::DumpEventInformationToLog(void* apLinePrefix, uint64_t aObject, uint64_t aScriptName, void* arLogger)
{
    Local indentedPrefix;
    indentedPrefix.message = 0;
    indentedPrefix.unk48 = 0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&indentedPrefix, str_s_7, apLinePrefix, aScriptName);

    CachedError cached;
    void* contextCopy = apLinePrefix;
    BSScript_ICachedErrorMessage_ctor(&cached);
    cached.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_vftable;
    cached.lambda.contextSlot = &contextCopy;

    BSFixedString* str = reinterpret_cast<BSFixedString*>(&cached.strSlot);
    BSFixedString_ctor(str);

    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(arLogger, &cached, 0);
    str->~BSFixedString();
    BSScript_ICachedErrorMessage_dtor(&cached);

    const char* message = indentedPrefix.message != 0 ? indentedPrefix.message : str_empty;
    GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog(&EventManager, message, str_sleep, aObject, aScriptName, arLogger);
}
}   // namespace ns_GameScript_SleepEventHandler_DumpEventInformationToLog

// @f4 0x141354080  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:105
namespace ns_BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call {
struct ArgsSource;
template <class T, class Allocator> struct BSTArray;
namespace BSScript { struct TypeInfo; class Variable; }
bool BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call(ArgsSource* arArgs, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* a2);

namespace BSScript {

struct TypeInfo {
    enum RawType { kFloat = 4 };
    RawType GetRawType() const;
    uint64_t uData;
};

class Variable {
public:
    TypeInfo type;
    uint64_t value;
    void Swap(Variable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }
    friend bool ns_BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call::BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call(ArgsSource* arArgs, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* a2);
private:
    void Cleanup();
};

} // namespace BSScript


template <class T, class Allocator>
struct BSTArray {
    bool SetSize(uint32_t count);
    uint64_t reserved;
    T* pBuffer;
};

struct ArgsSource {
    struct ScrapHeap {
        float x;
        float y;
        void* object;
    }* heap;
    struct Buffer {
        uint64_t reserved[3];
        void* vm;
    }* buffer;
};

extern "C" void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(BSScript::Variable* var, void* object, void* vm);

inline void MakeFloat(BSScript::Variable& var, float number, uint64_t zero)
{
    union {
        uint64_t all;
        uint32_t word;
        float number;
    } bits;
    bits.all = zero;
    bits.word = 4;
    uint64_t typeBits = bits.all;
    var.value = zero;
    var.type.uData = typeBits;
    bits.number = number;
    if (var.type.GetRawType() == BSScript::TypeInfo::kFloat)
        var.value = bits.word;
}

bool BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call(ArgsSource* arArgs, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* a2)
{
    a2->SetSize(3);
    BSScript::Variable var;
    uint64_t zero = 0;

    MakeFloat(var, arArgs->heap->x, zero);
    var.Swap(a2->pBuffer[0]);
    var.Cleanup();

    MakeFloat(var, arArgs->heap->y, zero);
    var.Swap(a2->pBuffer[1]);
    var.Cleanup();

    BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(&var, arArgs->heap->object, arArgs->buffer->vm);
    var.Swap(a2->pBuffer[2]);
    var.Cleanup();

    return true;
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call

// @f4 0x141354310  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:149
namespace ns_BGSGameScriptSleepEventHandler_lambda_4edbfa5e_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void BGSGameScriptSleepEventHandler_lambda_4edbfa5e_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sSleep Events:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_4edbfa5e_operator_call

// @f4 0x141354380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptSleepEventHandler_lambda_5fa6222b_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptSleepEventHandler_lambda_5fa6222b_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_5fa6222b_operator_call

// @f4 0x141354400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptSleepEventHandler_lambda_8b9a51f2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptSleepEventHandler_lambda_8b9a51f2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_8b9a51f2_operator_call

// @f4 0x141354470  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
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
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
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
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptSleepEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptSleepEventHandler(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler

// @f4 0x1413546c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptSleepEventHandler_lambda_c1c1eb97_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptSleepEventHandler_lambda_c1c1eb97_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_c1c1eb97_operator_call

// @f4 0x141354710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptSleepEventHandler_lambda_c1c1eb97_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptSleepEventHandler_lambda_c1c1eb97_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_c1c1eb97_helper_func_cdecl

// @f4 0x141354790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptSleepEventHandler_lambda_6214797a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptSleepEventHandler_lambda_6214797a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_6214797a_operator_call

// @f4 0x1413547b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptSleepEventHandler_lambda_6214797a_helper_func_cdecl {
// BGSGameScriptSleepEventHandler_lambda_6214797a_helper_func_cdecl: hands a_item to the global manager and reports success.

struct GlobalManager
{
    void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* a_item);
};

extern GlobalManager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

bool BGSGameScriptSleepEventHandler_lambda_6214797a_helper_func_cdecl(void* aHandle)
{
    BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptSleepEventHandler_lambda_6214797a_helper_func_cdecl

// @f4 0x1413547e0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptSleepEventHandler {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool HandleIsType(uint32_t value, void* item);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool GetTypeIDForScriptObject(void* key, uint32_t* result);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void CreateStruct();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void BindNativeMethod();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_128();
    virtual void slot_130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_168();
    virtual void slot_170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptSleepEventHandler(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptSleepEventHandler

// @f4 0x141354dd0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_4edbfa5e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_4edbfa5e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4edbfa5e

// @f4 0x141355240  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_ctor

// @f4 0x141355350
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_dtor

// @f4 0x141355390
namespace ns_GameScript_Internal_BroadcastEventManager_dtor {
struct LocalBSTArray {
    BSTArrayBase base;
};

void BSTArray_Clear_BSScript_Object(LocalBSTArray* array, uint8_t flag);
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(LocalBSTArray* array);

struct BroadcastEventManager {
    uint64_t EventLock;
    LocalBSTArray WantsEvents;
};

void GameScript_Internal_BroadcastEventManager_dtor(BroadcastEventManager* holder)
{
    LocalBSTArray* array = &holder->WantsEvents;
    BSTArray_Clear_BSScript_Object(array, 1);
    BSTArrayBase_dtor((uint8_t*)array + 0x10);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_dtor

// @f4 0x1413553d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4edbfa5e {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4edbfa5e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4edbfa5e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4edbfa5e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4edbfa5e* CachedErrorMessageImpl_4edbfa5e::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4edbfa5e

// @f4 0x141355440
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_54a6f70c {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_54a6f70c(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_54a6f70c

// @f4 0x141355490
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ea9bd934 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ea9bd934(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ea9bd934

// @f4 0x1413554e0
namespace ns_GameScript_SleepEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_SleepEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_SleepEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_SleepEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_SleepEventHandler_scalar_deleting_dtor

// @f4 0x141355540  bsscript/bsscripttypetraitsobject.inl:519
namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptSleepEventHandler {
struct ScriptObject;

void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(ScriptObject* object);

// Initializes the object and returns it.
ScriptObject* BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptSleepEventHandler(ScriptObject* object)
{
    BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptSleepEventHandler(object);
    return object;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptSleepEventHandler

// @f4 0x141355560  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern const char str_sSleep_Events[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : str_empty; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x141355560
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_sSleep_Events, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4edbfa5e_GetErrorMsg

// @f4 0x141355640  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_54a6f70c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_54a6f70c;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_54a6f70cd8572b5a19dc8d526b478c14>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_54a6f70c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_54a6f70c;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_54a6f70c

// @f4 0x1413556c0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ea9bd934 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ea9bd934;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ea9bd934_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ea9bd934;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ea9bd934

// @f4 0x141355740  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_54a6f70c {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_54a6f70c...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda54a6f70cFuncImpl
{
    virtual Lambda54a6f70cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda54a6f70cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda54a6f70cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda54a6f70cFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_54a6f70c

// @f4 0x1413557a0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ea9bd934 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ea9bd934...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaea9bd934FuncImpl
{
    virtual Lambdaea9bd934FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaea9bd934FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaea9bd934FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaea9bd934FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ea9bd934

// @f4 0x141355800  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_54a6f70c {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptSleepEventHandler_lambda_54a6f70c_operator_call(void*);

void std_Func_impl_Do_call_lambda_54a6f70c(Object* apArg1)
{
    BGSGameScriptSleepEventHandler_lambda_54a6f70c_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_54a6f70c

// @f4 0x141355810  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ea9bd934 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call(void*);

void std_Func_impl_Do_call_lambda_ea9bd934(Object* apArg1)
{
    BGSGameScriptSleepEventHandler_lambda_ea9bd934_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ea9bd934

// @f4 0x141355820  VC/xrefwrap:326
void* std_Callable_base_lambda_54a6f70c_0_Get_BGSGameScriptSleepEventHandler(void* value)
{
    return value;
}

// @f4 0x141355830  VC/xrefwrap:321
void* std_Callable_base_lambda_54a6f70c_0_Get_BGSGameScriptSleepEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141355840  VC/xrefwrap:326
void* std_Callable_base_lambda_ea9bd934_0_Get_BGSGameScriptSleepEventHandler(void* value)
{
    return value;
}

// @f4 0x141355850  VC/xrefwrap:321
void* std_Callable_base_lambda_ea9bd934_0_Get_BGSGameScriptSleepEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141355860  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_54a6f70c {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_54a6f70c(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_54a6f70c

// @f4 0x141355870  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ea9bd934 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ea9bd934(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ea9bd934

// @f4 0x141355880  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_54a6f70c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_54a6f70c;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_54a6f70cd8572b5a19dc8d526b478c14>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_54a6f70c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_54a6f70c;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_54a6f70c

// @f4 0x141355900  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ea9bd934 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ea9bd934;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ea9bd934_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ea9bd934;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ea9bd934

// @f4 0x141355980  VC/functional:239
// src: reasoned name

extern unsigned char lambda_54a6f70c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_54a6f70c()
{
    return lambda_54a6f70c_RTTI_Type_Descriptor;
}

// @f4 0x141355990  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ea9bd934_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ea9bd934()
{
    return lambda_ea9bd934_RTTI_Type_Descriptor;
}

// @f4 0x1413559a0  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_54a6f70c(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x1413559f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ea9bd934 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ea9bd934(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ea9bd934

// @f4 0x141355a40  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_54a6f70c {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_54a6f70c(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_54a6f70c

// @f4 0x141355a90  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ea9bd934 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ea9bd934(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ea9bd934

// @f4 0x142ad44e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptSleepEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptSleepEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptSleepEventHandler, 0);
}

// @f4 0x142ad44f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptSleepEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptSleepEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptSleepEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptSleepEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptSleepEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptSleepEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4510  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptSleepEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptSleepEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4540  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptSleepEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptSleepEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4570  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:27
namespace ns_init_sOnPlayerSleepStartEventC {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStartEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerSleepStartEventC();
int atexit_atonexit(void (*cleanup)());

void init_sOnPlayerSleepStartEventC()
{
    BSFixedString_ctor_char(&sOnPlayerSleepStartEventC, "OnPlayerSleepStart");
    atexit_atonexit(atexit_sOnPlayerSleepStartEventC);
}
}   // namespace ns_init_sOnPlayerSleepStartEventC

// @f4 0x142ad45a0  game/script/eventhandlers/BGSGameScriptSleepEventHandler.cpp:28
namespace ns_init_sOnPlayerSleepStopEventC {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStopEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerSleepStopEventC();
int atexit_atonexit(void (*cleanup)());

void init_sOnPlayerSleepStopEventC()
{
    BSFixedString_ctor_char(&sOnPlayerSleepStopEventC, "OnPlayerSleepStop");
    atexit_atonexit(atexit_sOnPlayerSleepStopEventC);
}
}   // namespace ns_init_sOnPlayerSleepStopEventC

// @f4 0x142ad45d0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptSleepEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptSleepEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4600  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptSleepEventHandler;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptSleepEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4630  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4660  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptSleepEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptSleepEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptSleepEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptSleepEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptSleepEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptSleepEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptSleepEventHandler = fBS2HkScaleSC_BGSGameScriptSleepEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptSleepEventHandler = fBS2HkScaleSC_BGSGameScriptSleepEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptSleepEventHandler = fBS2HkScaleSC_BGSGameScriptSleepEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptSleepEventHandler

// @f4 0x142ad4690  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptSleepEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptSleepEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptSleepEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptSleepEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptSleepEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptSleepEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptSleepEventHandler = fHk2BSScaleSC_BGSGameScriptSleepEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptSleepEventHandler = fHk2BSScaleSC_BGSGameScriptSleepEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptSleepEventHandler = fHk2BSScaleSC_BGSGameScriptSleepEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptSleepEventHandler

// @f4 0x142bf79f0
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptSleepEventHandler()
{
}

// @f4 0x142bf7a00
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptSleepEventHandler()
{
}

// @f4 0x142bf7a10
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptSleepEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSleepEventHandler

// @f4 0x142bf7a20
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptSleepEventHandler;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSleepEventHandler

// @f4 0x142bf7a30
namespace ns_atexit_sOnPlayerSleepStartEventC {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStartEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_sOnPlayerSleepStartEventC destroys the static string. The paired initializer constructs the "OnPlayerSleepStart" fixed string.
void DestroyOnPlayerSleepStartString()
{
    BSFixedString_dtor(&sOnPlayerSleepStartEventC);
}
}   // namespace ns_atexit_sOnPlayerSleepStartEventC

// @f4 0x142bf7a40
namespace ns_atexit_sOnPlayerSleepStopEventC {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStopEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_sOnPlayerSleepStopEventC destroys the static string. The paired initializer constructs the "OnPlayerSleepStop" fixed string.
void DestroyOnPlayerSleepStopString()
{
    BSFixedString_dtor(&sOnPlayerSleepStopEventC);
}
}   // namespace ns_atexit_sOnPlayerSleepStopEventC

// @f4 0x142bf7a50
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptSleepEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSleepEventHandler

// @f4 0x142bf7a60
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptSleepEventHandler;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSleepEventHandler

// @f4 0x142bf7a70
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSleepEventHandler
