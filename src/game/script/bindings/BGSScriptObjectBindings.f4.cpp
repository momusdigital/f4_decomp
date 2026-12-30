// Functions of game/script/bindings/BGSScriptObjectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>
#include <stdlib.h>
#include <new>
#include "shared/ScriptNativeFunctionBase.h"
#include "shared/ScriptObjectTypeInfo.h"
#include "shared/ScriptObjectTypePtr.h"
#include "shared/ScriptParameter.h"
#include "shared/ScriptTypeInfo.h"
#include "shared/ScriptVirtualMachine.h"
#include "shared/VMRefHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "TESObjectREFR.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSListForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocation.h"
#include "types/BGSMessage.h"
#include "types/BGSOutfit.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESFaction.h"
#include "types/TESWeather.h"

// @f4 0x1413d66c0  game/script/bindings/BGSScriptObjectBindings.cpp:54
namespace ns_GameScript_mem_ScriptObject_AddInventoryEventFilter {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_add_an_inventory_filter_to_an_unb[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void CreateStruct() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
bool GameScript_InventoryEventHandler_ValidInventoryFilter(Unknown* handler, Unknown_Arg* argument);
void GameScript_InventoryEventHandler_AddInventoryEventFilter(Unknown* handler, Unknown_Ref* ref, Unknown_Arg* argument);
void GameScript_LogFormError_TESForm(Unknown_Arg* argument, const char* text, IVirtualMachine* vm, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_AddInventoryEventFilter(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Arg* arg1)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
        if (GameScript_InventoryEventHandler_ValidInventoryFilter(handler, arg1)) {
            Unknown_Ref ref(apSelf);
            GameScript_InventoryEventHandler_AddInventoryEventFilter(handler, &ref, arg1);
        } else {
            GameScript_LogFormError_TESForm(arg1, "is not a valid inventory item or form list", apVM, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_add_an_inventory_filter_to_an_unb);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_AddInventoryEventFilter

// @f4 0x1413d6df0  game/script/bindings/BGSScriptObjectBindings.cpp:155
namespace ns_GameScript_mem_ScriptObject_CastAs {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

// Script type information, reference counted.  src: modding community (BSScript::ObjectTypeInfo)
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

// Owning pointer to an ObjectTypeInfo.
struct ObjectTypeInfoPtr
{
    ObjectTypeInfoPtr() : info(0) {}
    ~ObjectTypeInfoPtr()
    {
        ObjectTypeInfo* held = info;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0) {
            delete held;
        }
    }

    ObjectTypeInfo* info;
};

class ScriptObject;

// Owning pointer to a script object.
struct ScriptObjectPtr
{
    ScriptObjectPtr() : object(0) {}

    ScriptObject* object;
};

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name, ObjectTypeInfoPtr* type) = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void CreateStruct() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual bool CastObject(Unknown_Ref* object, ObjectTypeInfoPtr* type, ScriptObjectPtr* result) = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
};

int BSFixedString_QLength(const BSFixedString& name);

ScriptObjectPtr GameScript_mem_ScriptObject_CastAs(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, const BSFixedString& arg1)
{
    ScriptObjectPtr result;
    if (BSFixedString_QLength(arg1)) {
        ObjectTypeInfoPtr sptype;
        if (apVM->GetScriptObjectType(arg1, &sptype)) {
            if (sptype.info && (sptype.info->flags & 3) == 3) {
                Unknown_Ref ref(apSelf);
                apVM->CastObject(&ref, &sptype, &result);
            }
        }
    } else {
        CachedErrorMessageString message("Cannot cast to a script with no name");
        apVM->ReportError(&message, auiStackID, 2);
    }
    return result;
}
}   // namespace ns_GameScript_mem_ScriptObject_CastAs

// @f4 0x1413d7080  game/script/bindings/BGSScriptObjectBindings.cpp:214
namespace ns_GameScript_mem_ScriptObject_RegisterForAnimationEvent {
// Checks an object's type, then looks up an entry keyed by a form and a name with an object reference; reports a script error on failure.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_char_vftable), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void CreateStruct() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

// A form; only its identifier is used here.
class Unknown_Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// Lookup key: a form identifier and a name.
struct AnimEvent
{
    AnimEvent(uint32_t formID, const BSFixedString& name) : formID(formID), name(name) {}

    uint32_t formID;
    BSFixedString name;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
bool GameScript_AnimCallbackMgr_AddEvent(Unknown* handler, const AnimEvent& key, Unknown_Ref& ref);

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);
extern const char str_Cannot_register_for_an_animation_event_o[];
void BSScript_IVirtualMachine_PostErrorToLogger_char_57(IVirtualMachine* vm, const char* text, uint32_t stackID, uint32_t severity);

bool GameScript_mem_ScriptObject_RegisterForAnimationEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Form* arg1, const BSFixedString& arg2)
{
    bool result = false;
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        if (arg1) {
            Unknown_Ref ref(apSelf);
            result = GameScript_AnimCallbackMgr_AddEvent(BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr, AnimEvent(arg1->formID, arg2), ref);
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_char_57(apVM, str_Cannot_register_for_an_animation_event_o, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv);
        apVM->ReportError(&message, auiStackID, 2);
    }
    return result;
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForAnimationEvent

// @f4 0x1413d7210  game/script/bindings/BGSScriptObjectBindings.cpp:241
namespace ns_GameScript_mem_ScriptObject_RegisterForCustomEvent {
// Checks an object's type, then hands it and a second object to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*> vtables)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];
extern const char str_Cannot_register_unbound_script_to_receiv_2[];
extern const char str_Cannot_register_for_a_custom_event_on_an[];
extern const char str_s_cannot_register_for_s_events_because_i[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

struct CachedErrorMessageBuffer : CachedErrorMessageBase
{
    CachedErrorMessageBuffer(char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void CreateStruct() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void GetSavePatcherInterface() = 0;
    virtual void RegisterForLogEvent() = 0;
    virtual void UnregisterForLogEvent() = 0;
    virtual void RegisterForStatsEvent() = 0;
    virtual void UnregisterForStatsEvent() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
bool GameScript_CustomEventHandler_CanReceiveCustomEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Arg* argument);
void GameScript_CustomEventHandler_RegisterForCustomEvent(Unknown* handler, Unknown_Ref* other, Unknown_Arg* argument, Unknown_Ref* ref);
void BSScript_Object_CastToString(Unknown_Object* object, char* buffer, uint32_t size, uint32_t flags);
const char* BSFixedString_QString(Unknown_Arg* argument);
void BSScript_IVirtualMachine_PostErrorToLogger_char_53(IVirtualMachine* vm, const char* text, uint32_t stackID, uint32_t severity);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

void GameScript_mem_ScriptObject_RegisterForCustomEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* arg1, Unknown_Arg* arg2)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        if (arg1) {
            Unknown_Ref spself(apSelf);
            if (GameScript_CustomEventHandler_CanReceiveCustomEvent(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, &spself, arg2)) {
                Unknown_Ref otherRef(arg1);
                GameScript_CustomEventHandler_RegisterForCustomEvent(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, &otherRef, arg2, &spself);
            } else {
                char objName[0x100];
                BSScript_Object_CastToString(spself.object, objName, sizeof(objName), 0);
                char buffer[0x400];
                FormatTextBuffer(buffer, sizeof(buffer), str_s_cannot_register_for_s_events_because_i, objName, BSFixedString_QString(arg2));
                CachedErrorMessageBuffer message(buffer);
                apVM->ReportError(&message, auiStackID, 2);
            }
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_char_53(apVM, str_Cannot_register_for_a_custom_event_on_an, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_2);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForCustomEvent

// @f4 0x1413d74a0  game/script/bindings/BGSScriptObjectBindings.cpp:280
namespace ns_GameScript_mem_ScriptObject_RegisterForDetectionLOSGain {
struct FormObject {
    char pad_00[0x1a];
    uint8_t formType;
};

struct IObjectHandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual uint64_t GetHandle(uint32_t type, const FormObject* object);
};

struct HandleSource {
    virtual void slot_00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t GetCurrentHandle();
};

struct ErrorMessage {
    void* vtable;
    const char* text;
    char name[8];
};

struct IVirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual void slot_1f();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual IObjectHandlePolicy* GetHandlePolicy();
    virtual void later_00();
    virtual void later_01();
    virtual void later_02();
    virtual void later_03();
    virtual void later_04();
    virtual void later_05();
    virtual void later_06();
    virtual void later_07();
    virtual void ReportError(ErrorMessage* message, uint32_t stackId, int severity);
};

struct ScriptObject {
    char pad_00[8];
    int refCount;
};

extern HandleSource* BSScript_Object_pHandlePolicy;
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_register_unbound_script_to_receiv_3;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

uint64_t BSScript_Object_GetHandle(ScriptObject* object);
bool GameScript_CheckDetectionLOSValid(FormObject* viewer, FormObject* target, IVirtualMachine* vm, uint32_t stackId);
void GameScript_LOSEventHandler_RegisterForDetectGainLOSEvent(void* singleton, ScriptObject** object, uint64_t viewerHandle, uint64_t targetHandle);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(void* manager, void* flags);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(char* name);
void BSFixedString_dtor(char* name);

struct ScriptObjectRef {
    ScriptObject* object;
    explicit ScriptObjectRef(ScriptObject* source) : object(source)
    {
        if (object)
            BSScript_Object_IncRef(object);
    }
    ~ScriptObjectRef()
    {
        ScriptObject* held = object;
        if (held) {
            if (BSScript_Object_DecRef(held) == 0) {
                BSScript_Object_dtor(held);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
            }
        }
    }
};

void GameScript_mem_ScriptObject_RegisterForDetectionLOSGain(IVirtualMachine* apVM, uint32_t auiStackID, ScriptObject* apSelf, FormObject* arg1, FormObject* arg2)
{
    if (BSScript_Object_GetHandle(apSelf) != BSScript_Object_pHandlePolicy->GetCurrentHandle()) {
        if (GameScript_CheckDetectionLOSValid(arg1, arg2, apVM, auiStackID)) {
            IObjectHandlePolicy* policy = apVM->GetHandlePolicy();
            uint64_t viewerHandle = policy->GetHandle(arg1->formType, arg1);
            uint64_t targetHandle = policy->GetHandle(arg2->formType, arg2);
            ScriptObjectRef reference(apSelf);
            GameScript_LOSEventHandler_RegisterForDetectGainLOSEvent(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, &reference.object, viewerHandle, targetHandle);
        }
    } else {
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.text = &str_Cannot_register_unbound_script_to_receiv_3;
        BSFixedString_ctor(message.name);
        apVM->ReportError(&message, auiStackID, 2);
        BSFixedString_dtor(message.name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForDetectionLOSGain

// @f4 0x1413d7640  game/script/bindings/BGSScriptObjectBindings.cpp:304
namespace ns_GameScript_mem_ScriptObject_RegisterForDetectionLOSLost {
struct FormObject {
    char pad_00[0x1a];
    uint8_t formType;
};

struct IObjectHandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual uint64_t GetHandle(uint32_t type, const FormObject* object);
};

struct HandleSource {
    virtual void slot_00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t GetCurrentHandle();
};

struct ErrorMessage {
    void* vtable;
    const char* text;
    char name[8];
};

struct IVirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual void slot_1f();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual IObjectHandlePolicy* GetHandlePolicy();
    virtual void later_00();
    virtual void later_01();
    virtual void later_02();
    virtual void later_03();
    virtual void later_04();
    virtual void later_05();
    virtual void later_06();
    virtual void later_07();
    virtual void ReportError(ErrorMessage* message, uint32_t stackId, int severity);
};

struct ScriptObject {
    char pad_00[8];
    int refCount;
};

extern HandleSource* BSScript_Object_pHandlePolicy;
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_register_unbound_script_to_receiv_3;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

uint64_t BSScript_Object_GetHandle(ScriptObject* object);
bool GameScript_CheckDetectionLOSValid(FormObject* viewer, FormObject* target, IVirtualMachine* vm, uint32_t stackId);
void GameScript_LOSEventHandler_RegisterForDetectLostLOSEvent(void* singleton, ScriptObject** object, uint64_t viewerHandle, uint64_t targetHandle);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(void* manager, void* flags);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(char* name);
void BSFixedString_dtor(char* name);

struct ScriptObjectRef {
    ScriptObject* object;
    explicit ScriptObjectRef(ScriptObject* source) : object(source)
    {
        if (object)
            BSScript_Object_IncRef(object);
    }
    ~ScriptObjectRef()
    {
        ScriptObject* held = object;
        if (held) {
            if (BSScript_Object_DecRef(held) == 0) {
                BSScript_Object_dtor(held);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
            }
        }
    }
};

void GameScript_mem_ScriptObject_RegisterForDetectionLOSLost(IVirtualMachine* apVM, uint32_t auiStackID, ScriptObject* apSelf, FormObject* arg1, FormObject* arg2)
{
    if (BSScript_Object_GetHandle(apSelf) != BSScript_Object_pHandlePolicy->GetCurrentHandle()) {
        if (GameScript_CheckDetectionLOSValid(arg1, arg2, apVM, auiStackID)) {
            IObjectHandlePolicy* policy = apVM->GetHandlePolicy();
            uint64_t viewerHandle = policy->GetHandle(arg1->formType, arg1);
            uint64_t targetHandle = policy->GetHandle(arg2->formType, arg2);
            ScriptObjectRef reference(apSelf);
            GameScript_LOSEventHandler_RegisterForDetectLostLOSEvent(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, &reference.object, viewerHandle, targetHandle);
        }
    } else {
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.text = &str_Cannot_register_unbound_script_to_receiv_3;
        BSFixedString_ctor(message.name);
        apVM->ReportError(&message, auiStackID, 2);
        BSFixedString_dtor(message.name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForDetectionLOSLost

// @f4 0x1413d77e0  game/script/bindings/BGSScriptObjectBindings.cpp:330
namespace ns_GameScript_mem_ScriptObject_RegisterForDirectLOSGain {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

// A form; only its type code is used here.
class Unknown_Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

class Unknown_Handle;
class Unknown_Param;

class Unknown_TypeTable
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual Unknown_Handle* GetHandle(uint32_t formType, const Unknown_Form* form) = 0;
};

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown_TypeTable* GetTypeTable() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

extern const char str_Cannot_register_unbound_script_to_receiv_3[];
extern const char str_Cannot_register_for_LOS_gain_events_with[];
extern const char str_Cannot_register_for_LOS_gain_events_with_2[];

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
void GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Handle* first, Unknown_Param* firstParam, Unknown_Handle* second, Unknown_Param* secondParam);
void BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(IVirtualMachine* vm, const char* text, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_RegisterForDirectLOSGain(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Form* arg1, Unknown_Form* arg2, Unknown_Param* arg3, Unknown_Param* arg4)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        if (arg1) {
            if (arg2) {
                Unknown_TypeTable* table = apVM->GetTypeTable();
                Unknown_Handle* firstHandle = table->GetHandle(arg1->formType, arg1);
                Unknown_Handle* secondHandle = table->GetHandle(arg2->formType, arg2);
                Unknown_Ref ref(apSelf);
                GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, &ref, firstHandle, arg3, secondHandle, arg4);
            } else {
                BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(apVM, str_Cannot_register_for_LOS_gain_events_with, auiStackID, 2);
            }
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(apVM, str_Cannot_register_for_LOS_gain_events_with_2, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_3);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForDirectLOSGain

// @f4 0x1413d79c0  game/script/bindings/BGSScriptObjectBindings.cpp:367
namespace ns_GameScript_mem_ScriptObject_RegisterForDirectLOSLost {
// Checks an object's type and hands it, with two forms, to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_3[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Info;
class Unknown_Extra;

// A game form; only the type byte is used here.
struct Unknown_Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void Unk06() = 0;
    virtual Unknown_Info* GetInfo(uint32_t formType, Unknown_Form* form) = 0;
};

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual IObjectHandlePolicy* GetObjectRegistry() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown_TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern Unknown_TypeSource* BSScript_Object_pHandlePolicy;

class Unknown_Handler;
extern Unknown_Handler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern const char str_Cannot_register_for_LOS_lost_events_with[];
extern const char str_Cannot_register_for_LOS_lost_events_with_2[];
void BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(IVirtualMachine* vm, const char* text, uint32_t stackID, uint32_t severity);
void GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent(Unknown_Handler* handler, Unknown_Ref* ref, Unknown_Info* first, Unknown_Extra* firstExtra, Unknown_Info* second, Unknown_Extra* secondExtra);

void GameScript_mem_ScriptObject_RegisterForDirectLOSLost(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Form* arg1, Unknown_Form* arg2, Unknown_Extra* arg3, Unknown_Extra* arg4)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        if (arg1) {
            if (arg2) {
                IObjectHandlePolicy* registry = apVM->GetObjectRegistry();
                Unknown_Info* firstInfo = registry->GetInfo(arg1->formType, arg1);
                Unknown_Info* secondInfo = registry->GetInfo(arg2->formType, arg2);
                Unknown_Ref ref(apSelf);
                GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, &ref, firstInfo, arg3, secondInfo, arg4);
            } else {
                BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(apVM, str_Cannot_register_for_LOS_lost_events_with, auiStackID, 2);
            }
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(apVM, str_Cannot_register_for_LOS_lost_events_with_2, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_3);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForDirectLOSLost

// @f4 0x1413d7ba0  game/script/bindings/BGSScriptObjectBindings.cpp:403
namespace ns_GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent {
// Checks two objects and a distance, then hands them to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_4[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class IObjectHandlePolicy;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual IObjectHandlePolicy* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern const char str_Cannot_register_for_a_distance_less_than[];
bool GameScript_DistanceEventHandler_ValidDistanceObject(Unknown* handler, Unknown_Type* type);
void GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Type* first, Unknown_Type* second, float distance);
void GameScript_LogHandleError(Unknown_Type* type, const char* text, IVirtualMachine* vm, uint32_t stackID, uint32_t severity);
void BSScript_IVirtualMachine_PostErrorToLogger_char_72(IVirtualMachine* vm, const char* text, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* arg1, Unknown_Object* arg2, float arg3)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Type* fallback = apVM->Unk33()->GetType();
        Unknown_Type* firstType = arg1 ? BSScript_Object_GetHandle(arg1) : fallback;
        Unknown_Type* secondType = arg2 ? BSScript_Object_GetHandle(arg2) : fallback;
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
        if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, firstType)) {
            if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, secondType)) {
                if (arg3 >= 0.0f) {
                    Unknown_Ref ref(apSelf);
                    GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler, &ref, firstType, secondType, arg3);
                } else {
                    BSScript_IVirtualMachine_PostErrorToLogger_char_72(apVM, str_Cannot_register_for_a_distance_less_than, auiStackID, 2);
                }
            } else {
                GameScript_LogHandleError(secondType, "is not a valid object to check distance with", apVM, auiStackID, 2);
            }
        } else {
            GameScript_LogHandleError(firstType, "is not a valid object to check distance with", apVM, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_4);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent

// @f4 0x1413d7dd0  game/script/bindings/BGSScriptObjectBindings.cpp:447
namespace ns_GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent {
// Checks two objects against a global handler and passes them with a distance, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv[];
extern const char str_Cannot_register_for_a_distance_greater_t[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class IObjectHandlePolicy;
class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual IObjectHandlePolicy* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;


class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
bool GameScript_DistanceEventHandler_ValidDistanceObject(Unknown* handler, Unknown_Type* type);
void GameScript_DistanceEventHandler_RegisterForDistanceGreaterThanEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Type* first, Unknown_Type* second, float distance);
void GameScript_LogHandleError(Unknown_Type* type, const char* text, IVirtualMachine* vm, uint32_t stackID, uint32_t severity);
void BSScript_IVirtualMachine_PostErrorToLogger_char_75(IVirtualMachine* vm, const char* text, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* arg1, Unknown_Object* arg2, float arg3)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Type* fallback = apVM->Unk33()->GetType();
        Unknown_Type* first = arg1 ? BSScript_Object_GetHandle(arg1) : fallback;
        Unknown_Type* second = arg2 ? BSScript_Object_GetHandle(arg2) : fallback;
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
        if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, first)) {
            if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, second)) {
                if (arg3 >= 0.0f) {
                    Unknown_Ref ref(apSelf);
                    GameScript_DistanceEventHandler_RegisterForDistanceGreaterThanEvent(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler, &ref, first, second, arg3);
                } else {
                    BSScript_IVirtualMachine_PostErrorToLogger_char_75(apVM, str_Cannot_register_for_a_distance_greater_t, auiStackID, 2);
                }
            } else {
                GameScript_LogHandleError(second, "is not a valid object to check distance with", apVM, auiStackID, 2);
            }
        } else {
            GameScript_LogHandleError(first, "is not a valid object to check distance with", apVM, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent

// @f4 0x1413d8000  game/script/bindings/BGSScriptObjectBindings.cpp:497
namespace ns_GameScript_mem_ScriptObject_RegisterForHitEvent {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object)
class Object
{
public:
    ~Object();
    static void operator delete(void* apBlock) { MemoryManager::GetSingleton().Deallocate(apBlock, false); }

    unsigned __int64 GetHandle() const;
    void IncRef();
    unsigned int DecRef();
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abIncludeHandle) const;
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 EmptyHandle() const;
};
} // namespace BSScript

namespace BSScript
{
class Object;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
} // namespace BSScript


extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogHandleError(unsigned __int64 auiHandle, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 (GameScript::CombatEventHandler)
class CombatEventHandler
{
public:
    enum BoolFilter
    {
        kIgnore = 0,
        kTrue = 1,
        kFalse = 2
    };

    static BoolFilter ToBoolFilter(int aiValue)
    {
        if (aiValue < 0)
            return kIgnore;
        return aiValue != 0 ? kTrue : kFalse;
    }

    bool ValidHitTarget(unsigned __int64 auiTarget);
    bool ValidHitCauseFilter(unsigned __int64 auiCause);
    bool ValidHitSourceFilter(const TESForm* apSource);
    bool ValidHitProjectileFilter(const TESForm* apProjectile);
    void RegisterForHitEvent(const BSTSmartPointer<BSScript::Object>& arspScript, unsigned __int64 auiTarget, unsigned __int64 auiCause, const TESForm* apSource,
                             const TESForm* apProjectile, BoolFilter aePowerAttack, BoolFilter aeSneakAttack, BoolFilter aeBashAttack, BoolFilter aeHitBlocked,
                             bool abMatch);
};
} // namespace GameScript

// GameScript::CombatEventHandler::pinstanceS.  src: PC_PDB_2019 (static member)
extern GameScript::CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;

namespace GameScript
{
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForHitEvent
// src: PC_PDB_2019 0x1413d8000
void mem_ScriptObject_RegisterForHitEvent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf, BSScript::Object* arg1, BSScript::Object* arg2, TESForm* arg3,
                   TESForm* arg4, int arg5, int arg6, int arg7, int arg8, bool arg9)
{
    if (apSelf->GetHandle() != BSScript_Object_pHandlePolicy->EmptyHandle())
    {
        unsigned __int64 uiEmpty = apVM->GetObjectHandlePolicy().EmptyHandle();
        unsigned __int64 uiTarget = arg1 ? arg1->GetHandle() : uiEmpty;
        unsigned __int64 uiCause = arg2 ? arg2->GetHandle() : uiEmpty;
        CombatEventHandler* pHandler = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        if (pHandler->ValidHitTarget(uiTarget))
        {
            if (pHandler->ValidHitCauseFilter(uiCause))
            {
                if (pHandler->ValidHitSourceFilter(arg3))
                {
                    if (pHandler->ValidHitProjectileFilter(arg4))
                    {
                        pHandler->RegisterForHitEvent(BSTSmartPointer<BSScript::Object>(apSelf), uiTarget, uiCause, arg3, arg4, CombatEventHandler::ToBoolFilter(arg5),
                                                      CombatEventHandler::ToBoolFilter(arg6), CombatEventHandler::ToBoolFilter(arg7),
                                                      CombatEventHandler::ToBoolFilter(arg8), arg9);
                    }
                    else
                    {
                        LogFormError(arg4, "is not a valid OnHit projectile filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
                    }
                }
                else
                {
                    LogFormError(arg3, "is not a valid OnHit source filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
                }
            }
            else
            {
                LogHandleError(uiCause, "is not a valid OnHit cause filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            LogHandleError(uiTarget, "is not a valid OnHit target", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot register unbound script to receive hit events"), auiStackID,
                        BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForHitEvent

// @f4 0x1413d8310  game/script/bindings/BGSScriptObjectBindings.cpp:546
namespace ns_GameScript_mem_ScriptObject_RegisterForLooksMenuEvent {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_5[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
void GameScript_MenuEventHandler_RegisterForLooksMenuEvent(Unknown* handler, Unknown_Ref* ref);

void GameScript_mem_ScriptObject_RegisterForLooksMenuEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Ref ref(apSelf);
        GameScript_MenuEventHandler_RegisterForLooksMenuEvent(BSTSingletonSDMBase_pinstanceS_MenuEventHandler, &ref);
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_5);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForLooksMenuEvent

// @f4 0x1413d8680  game/script/bindings/BGSScriptObjectBindings.cpp:608
namespace ns_GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*> vtables)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];
extern const char str_Cannot_register_unbound_script_to_receiv_5[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

struct CachedErrorMessageText : CachedErrorMessageBase
{
    CachedErrorMessageText(char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
bool GameScript_MenuEventHandler_ValidMenuName(Unknown* handler, Unknown_Arg* menuName);
void GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Arg* menuName);
const char* BSFixedString_QString(Unknown_Arg* menuName);

void GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Arg* arg1)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
        if (GameScript_MenuEventHandler_ValidMenuName(handler, arg1)) {
            Unknown_Ref ref(apSelf);
            GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(handler, &ref, arg1);
        } else {
            char buffer[1024];
            FormatTextBuffer(buffer, sizeof(buffer), "\"%s\" is not a valid menu name.", BSFixedString_QString(arg1));
            CachedErrorMessageText message(buffer);
            apVM->ReportError(&message, auiStackID, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_5);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent

// @f4 0x1413d8820  game/script/bindings/BGSScriptObjectBindings.cpp:634
namespace ns_GameScript_mem_ScriptObject_RegisterForPlayerSleep {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_7[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
void GameScript_SleepEventHandler_RegisterObjForEvents(Unknown* handler, Unknown_Ref* ref);

void GameScript_mem_ScriptObject_RegisterForPlayerSleep(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Ref ref(apSelf);
        GameScript_SleepEventHandler_RegisterObjForEvents(BSTSingletonSDMBase_pinstanceS_SleepEventHandler, &ref);
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_7);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForPlayerSleep

// @f4 0x1413d8950  game/script/bindings/BGSScriptObjectBindings.cpp:650
namespace ns_GameScript_mem_ScriptObject_RegisterForPlayerTeleport {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_8[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
void GameScript_TeleportEventHandler_RegisterObjForEvents(Unknown* handler, Unknown_Ref* ref);

void GameScript_mem_ScriptObject_RegisterForPlayerTeleport(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Ref ref(apSelf);
        GameScript_TeleportEventHandler_RegisterObjForEvents(BSTSingletonSDMBase_pinstanceS_TeleportEventHandler, &ref);
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_8);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForPlayerTeleport

// @f4 0x1413d8a80  game/script/bindings/BGSScriptObjectBindings.cpp:666
namespace ns_GameScript_mem_ScriptObject_RegisterForPlayerWait {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_9[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
void GameScript_WaitEventHandler_RegisterObjForEvents(Unknown* handler, Unknown_Ref* ref);

void GameScript_mem_ScriptObject_RegisterForPlayerWait(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Ref ref(apSelf);
        GameScript_WaitEventHandler_RegisterObjForEvents(BSTSingletonSDMBase_pinstanceS_WaitEventHandler, &ref);
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_9);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForPlayerWait

// @f4 0x1413d8d50  game/script/bindings/BGSScriptObjectBindings.cpp:712
namespace ns_GameScript_mem_ScriptObject_RegisterForRemoteEvent {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object)
class Object
{
public:
    ~Object();
    static void operator delete(void* apBlock) { MemoryManager::GetSingleton().Deallocate(apBlock, false); }

    unsigned __int64 GetHandle() const;
    void IncRef();
    unsigned int DecRef();
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abIncludeHandle) const;
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 EmptyHandle() const;
};
} // namespace BSScript

namespace BSScript
{
class Object;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual bool CanRegisterForRemoteEvent(unsigned __int64 auiSourceHandle, const BSFixedString& arEventName);
    virtual bool RegisterForRemoteEvent(unsigned __int64 auiSourceHandle, const BSFixedString& arEventName, const BSTSmartPointer<Object>& arspTarget);
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
extern const char str_s_does_not_receive_s_events_registration[];
extern const char str_Cannot_register_unbound_script_to_receiv_10[];

namespace GameScript
{
// src: PC_PDB_2019 0x1413d8d50
bool mem_ScriptObject_RegisterForRemoteEvent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf, BSScript::Object* arg1, const BSFixedString& arg2)
{
    bool bResult = false;
    if (apSelf->GetHandle() != BSScript_Object_pHandlePolicy->EmptyHandle())
    {
        if (arg1)
        {
            unsigned __int64 uiSourceHandle = arg1->GetHandle();
            if (apVM->CanRegisterForRemoteEvent(uiSourceHandle, arg2))
            {
                bResult = apVM->RegisterForRemoteEvent(uiSourceHandle, arg2, BSTSmartPointer<BSScript::Object>(apSelf));
            }
            else
            {
                char objBuffer[1024];
                arg1->CastToString(objBuffer, 1024, false);
                char errorBuffer[1024];
                FormatTextBuffer(errorBuffer, 1024, str_s_does_not_receive_s_events_registration, objBuffer, arg2.QString());
                apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(errorBuffer), auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            apVM->PostErrorToLogger("Cannot register for an event from a None object", auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Cannot_register_unbound_script_to_receiv_10), auiStackID, BSScript::ErrorLogger::kError);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForRemoteEvent

// @f4 0x1413d8fa0  game/script/bindings/BGSScriptObjectBindings.cpp:750
namespace ns_GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<lambda> vtables)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_vftable[];
extern const char str_Cannot_register_unbound_script_to_receiv_11[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

// Error message built lazily from a captured argument.
struct CachedErrorMessageLambda : CachedErrorMessageBase
{
    CachedErrorMessageLambda(Unknown_Arg** captured)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_vftable;
        argument = captured;
        BSFixedString_ctor(&cachedText);
    }

    Unknown_Arg** argument;
    BSFixedString cachedText;
};

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
bool GameScript_TrackedStatsEventHandler_RegisterObjForEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Arg* argument, uint32_t flags);

void GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Arg* arg1, uint32_t arg2)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        bool failed;
        {
            Unknown_Ref ref(apSelf);
            failed = !GameScript_TrackedStatsEventHandler_RegisterObjForEvent(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler, &ref, arg1, arg2);
        }
        if (failed) {
            Unknown_Arg* captured = arg1;
            CachedErrorMessageLambda message(&captured);
            apVM->ReportErrorNoStack(&message, 2);
        }
    } else {
        CachedErrorMessageString message(str_Cannot_register_unbound_script_to_receiv_11);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent

// @f4 0x1413d9340  game/script/bindings/BGSScriptObjectBindings.cpp:796
namespace ns_GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
void GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(BSTSingletonSDMBase_pinstanceS_InventoryEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters

// @f4 0x1413d9460  game/script/bindings/BGSScriptObjectBindings.cpp:821
namespace ns_GameScript_mem_ScriptObject_SendCustomEvent {
// Collects the values held by a script variable and hands them, with an object, to a global handler.

// A 16-byte script value; the class is not identified yet.
struct Unknown_Value;
void BSScript_Variable_Cleanup(Unknown_Value* value);

struct Unknown_Value
{
    ~Unknown_Value() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    uint64_t data;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// A scratch-heap array of values.
struct Unknown_ValueArray
{
    Unknown_ValueArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_ValueArray()
    {
        Unknown_Value* items = static_cast<Unknown_Value*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Unknown_Value();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class VirtualMachine;

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown_Arg;
class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;

void BSScript_ArrayWrapper_GetArrayCopy(const Unknown_Value& value, Unknown_ValueArray* values, VirtualMachine* vm);
void GameScript_CustomEventHandler_SendCustomEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Arg* argument, Unknown_ValueArray* values);

void GameScript_mem_ScriptObject_SendCustomEvent(VirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* object, Unknown_Arg* arg1, Unknown_Value arg2)
{
    Unknown_ValueArray keventArgs;
    BSScript_ArrayWrapper_GetArrayCopy(arg2, &keventArgs, apVM);
    Unknown_Ref ref(object);
    GameScript_CustomEventHandler_SendCustomEvent(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, &ref, arg1, &keventArgs);
}
}   // namespace ns_GameScript_mem_ScriptObject_SendCustomEvent

// @f4 0x1413d9660  game/script/bindings/BGSScriptObjectBindings.cpp:855
#pragma push_macro("VSLOT")
namespace ns_GameScript_mem_ScriptObject_SetPropertyValueNoWait {
// GameScript::(anonymous namespace)::mem_ScriptObject_SetPropertyValueNoWait: asks the VM to set the named property
// on the script object without waiting (no callback); on failure posts an error through the VM's stack trace
// (severity kError).
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_ef55d7a0aba434f7f25bdb3b01ce777b>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable as the vptr (user OK 2026-12-03).

#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    operator const char*() const { return QString(); }

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiFlags;           // 00
    void* pType;                    // 08
    BSFixedString sCurrentState;    // 10
    void* pLockStructure;           // 18
    unsigned __int64 hHandle;       // 20
    unsigned int uiRefCountAndHandleLock;   // 28
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    volatile long uiRefCount;   // 08
};

class TypeInfo {
public:
    unsigned __int64 uiData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
private:
    void Cleanup();
    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08
};
}

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer(BSScript::Object* apObject) : ptr(apObject) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        BSScript::Object* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
private:
    BSScript::Object* ptr;
};

template <>
class BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        BSScript::IStackCallbackFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    BSScript::IStackCallbackFunctor* ptr;
};

namespace BSScript {
class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34)
    virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arObject, const char* apPropertyName, const Variable& arNewValue,
                                  const BSTSmartPointer<IStackCallbackFunctor>& arCallback);   // +0x118
    VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

    template <class T>
    void PostErrorToLogger(const T& arFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) {
        TraceStack(Internal::CachedErrorMessageImpl<T>(arFunctor), auiStackID, aeSeverity);
    }
};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable[];   // vtable of CachedErrorMessageImpl<lambda_ef55d7a0aba434f7f25bdb3b01ce777b>

namespace GameScript {
namespace {
// the error lambda's closure: [apSelf, &arg1]
struct SetPropertyErrorClosure {
    SetPropertyErrorClosure(BSScript::Object* apObject, const BSFixedString& arName) : apSelf(apObject), arg1(arName) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable; }

    BSScript::Object* apSelf;
    const BSFixedString& arg1;
};

// src: PC_PDB_2019 0x1413d9660
void mem_ScriptObject_SetPropertyValueNoWait(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf,
                                             const BSFixedString& arg1, BSScript::Variable arg2) {
    if (!apVM->SetPropertyValue(BSTSmartPointer<BSScript::Object>(apSelf), arg1, arg2, BSTSmartPointer<BSScript::IStackCallbackFunctor>()))
        apVM->PostErrorToLogger(SetPropertyErrorClosure(apSelf, arg1), auiStackID, BSScript::ErrorLogger::kError);
}
}
}
}   // namespace ns_GameScript_mem_ScriptObject_SetPropertyValueNoWait
#pragma pop_macro("VSLOT")

// @f4 0x1413d98a0  game/script/bindings/BGSScriptObjectBindings.cpp:877
namespace ns_GameScript_mem_ScriptObject_StartTimer {
// Starts a script timer for a bound object, reporting a script error for unbound scripts.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
void GameScript_TimerEventHandler_StartTimer(Unknown* timers, float interval, uint32_t timerID, Unknown_Ref* ref);

void GameScript_mem_ScriptObject_StartTimer(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, float arg1, uint32_t arg2)
{
    Unknown_Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(apSelf) != expected) {
        Unknown_Ref ref(apSelf);
        GameScript_TimerEventHandler_StartTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, arg1, arg2, &ref);
    } else {
        CachedErrorMessageString message("Unbound scripts cannot start timers");
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_StartTimer

// @f4 0x1413d9bd0  game/script/bindings/BGSScriptObjectBindings.cpp:922
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllCustomEvents {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
void GameScript_CustomEventHandler_UnregisterForAllCustomEvents(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForAllCustomEvents(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_CustomEventHandler_UnregisterForAllCustomEvents(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllCustomEvents

// @f4 0x1413d9de0  game/script/bindings/BGSScriptObjectBindings.cpp:957
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(BSTSingletonSDMBase_pinstanceS_MenuEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents

// @f4 0x1413d9e70  game/script/bindings/BGSScriptObjectBindings.cpp:968
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct CountedObject;
void BSScript_Object_IncRef(CountedObject* object);
uint32_t BSScript_Object_DecRef(CountedObject* object);
void BSScript_Object_dtor(CountedObject* object);

// A counted pointer that destroys and frees its object on the last release.
class CountedPointer {
public:
    CountedPointer(CountedObject* object) : object(object) {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~CountedPointer() {
        CountedObject* held = object;
        if (held && BSScript_Object_DecRef(held) == 0) {
            BSScript_Object_dtor(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    CountedObject* object;
};

struct ObjectQueue;
extern ObjectQueue* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
void GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(ObjectQueue* queue, CountedPointer& object);

// Hands object to the global queue, holding a reference for the duration.
void GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents(void* apVM, void* auiStackID, CountedObject* object) {
    CountedPointer pointer(object);
    GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(BSTSingletonSDMBase_pinstanceS_CombatEventHandler, pointer);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents

// @f4 0x1413d9f90  game/script/bindings/BGSScriptObjectBindings.cpp:989
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
void GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents

// @f4 0x1413da020  game/script/bindings/BGSScriptObjectBindings.cpp:1002
namespace ns_GameScript_mem_ScriptObject_UnregisterForAnimationEvent {
// Looks up an entry keyed by a form and a name, passing it an object reference; reports a script error when the form is missing.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_an_animation_event[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_char_vftable), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

// A form; only its identifier is used here.
class Unknown_Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// Lookup key: a form identifier and a name.
struct AnimEvent
{
    AnimEvent(uint32_t formID, const BSFixedString& name) : formID(formID), name(name) {}

    uint32_t formID;
    BSFixedString name;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
void GameScript_AnimCallbackMgr_RemoveEvent(Unknown* handler, const AnimEvent& key, Unknown_Ref& ref);

void GameScript_mem_ScriptObject_UnregisterForAnimationEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Form* form, const BSFixedString& arg2)
{
    if (form) {
        Unknown_Ref ref(apSelf);
        GameScript_AnimCallbackMgr_RemoveEvent(BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr, AnimEvent(form->formID, arg2), ref);
    } else {
        CachedErrorMessageString message(str_Cannot_unregister_for_an_animation_event);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAnimationEvent

// @f4 0x1413da160  game/script/bindings/BGSScriptObjectBindings.cpp:1016
namespace ns_GameScript_mem_ScriptObject_UnregisterForCustomEvent {
// Passes two object references and an argument to a global handler; reports a script error when the second object is missing.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_a_custom_event_on[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_char_vftable), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown_Arg;
class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
void GameScript_CustomEventHandler_UnregisterForCustomEvent(Unknown* handler, Unknown_Ref* target, Unknown_Arg* argument, Unknown_Ref* source);

void GameScript_mem_ScriptObject_UnregisterForCustomEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* target, Unknown_Arg* arg2)
{
    if (target) {
        Unknown_Ref sourceRef(apSelf);
        Unknown_Ref targetRef(target);
        GameScript_CustomEventHandler_UnregisterForCustomEvent(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, &targetRef, arg2, &sourceRef);
    } else {
        CachedErrorMessageString message(str_Cannot_unregister_for_a_custom_event_on);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForCustomEvent

// @f4 0x1413da440  game/script/bindings/BGSScriptObjectBindings.cpp:1055
namespace ns_GameScript_mem_ScriptObject_UnregisterForHitEvent {
// Passes an object reference, two forms and several tri-state values to a global handler; reports a script error when the first form is missing.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_a_hit_event_from_a[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_char_vftable), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class Unknown_Type;
class IObjectHandlePolicy;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual IObjectHandlePolicy* GetTypeSource() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};

class Unknown_Form;
class Unknown_Arg;
Unknown_Type* BSScript_Object_GetHandle(Unknown_Form* form);

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
void GameScript_CombatEventHandler_UnregisterForHitEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Type* type, Unknown_Type* otherType,
                   Unknown_Arg* first, Unknown_Arg* second, uint32_t state1, uint32_t state2, uint32_t state3, uint32_t state4, bool flag);

// Maps a script integer to a state: negative -> 0, zero -> 2, positive -> 1.
static uint32_t ToState(int32_t value)
{
    if (value < 0) {
        return 0;
    }
    return value == 0 ? 2 : 1;
}

void GameScript_mem_ScriptObject_UnregisterForHitEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Form* form,
                   Unknown_Form* arg2, Unknown_Arg* arg3, Unknown_Arg* arg4,
                   int32_t arg5, int32_t arg6, int32_t arg7, int32_t arg8, bool arg9)
{
    if (form) {
        Unknown_Type* otherType = arg2 ? BSScript_Object_GetHandle(arg2) : apVM->GetTypeSource()->GetType();
        uint32_t state4 = ToState(arg8);
        uint32_t state3 = ToState(arg7);
        uint32_t state2 = ToState(arg6);
        uint32_t state1 = ToState(arg5);
        Unknown_Ref ref(apSelf);
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        GameScript_CombatEventHandler_UnregisterForHitEvent(handler, &ref, BSScript_Object_GetHandle(form), otherType, arg3, arg4, state1, state2, state3, state4, arg9);
    } else {
        CachedErrorMessageString message(str_Cannot_unregister_for_a_hit_event_from_a);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForHitEvent

// @f4 0x1413da870  game/script/bindings/BGSScriptObjectBindings.cpp:1110
namespace ns_GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent {
// Hands an object and two types to a global handler; reports a script error when the first type source is missing.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_a_magic_effect_app[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;
class IObjectHandlePolicy;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual IObjectHandlePolicy* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual Unknown_Type* GetType() = 0;
};


class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
void GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Type* type, Unknown_Type* baseType, Unknown_Arg* argument, bool flag);

void GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* typeObject, Unknown_Object* arg2, Unknown_Arg* arg3, bool arg4)
{
    if (typeObject) {
        Unknown_Type* baseType;
        if (arg2) {
            baseType = BSScript_Object_GetHandle(arg2);
        } else {
            baseType = apVM->Unk33()->GetType();
        }
        Unknown_Ref ref(apSelf);
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(handler, &ref, BSScript_Object_GetHandle(typeObject), baseType, arg3, arg4);
    } else {
        CachedErrorMessageString message(str_Cannot_unregister_for_a_magic_effect_app);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent

// @f4 0x1413da9e0  game/script/bindings/BGSScriptObjectBindings.cpp:1126
namespace ns_GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent {
// Hands an object to the menu handler, reporting a script error when the menu name is unknown.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
bool GameScript_MenuEventHandler_ValidMenuName(Unknown* handler, Unknown_Arg* menuName);
void GameScript_MenuEventHandler_UnregisterForMenuOpenCloseEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Arg* menuName);
const char* BSFixedString_QString(Unknown_Arg* menuName);

void GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Arg* arg1)
{
    Unknown* handler = BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
    if (GameScript_MenuEventHandler_ValidMenuName(handler, arg1)) {
        Unknown_Ref ref(apSelf);
        GameScript_MenuEventHandler_UnregisterForMenuOpenCloseEvent(handler, &ref, arg1);
    } else {
        char sbuffer[1024];
        FormatTextBuffer(sbuffer, sizeof(sbuffer), "\"%s\" is not a valid menu name.", BSFixedString_QString(arg1));
        CachedErrorMessageString message(sbuffer);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent

// @f4 0x1413dab40  game/script/bindings/BGSScriptObjectBindings.cpp:1143
namespace ns_GameScript_mem_ScriptObject_UnregisterForPlayerSleep {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
void GameScript_SleepEventHandler_UnregisterObjForEvents(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForPlayerSleep(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_SleepEventHandler_UnregisterObjForEvents(BSTSingletonSDMBase_pinstanceS_SleepEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForPlayerSleep

// @f4 0x1413dabd0  game/script/bindings/BGSScriptObjectBindings.cpp:1154
namespace ns_GameScript_mem_ScriptObject_UnregisterForPlayerTeleport {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
void GameScript_TeleportEventHandler_UnregisterObjForEvents(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForPlayerTeleport(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_TeleportEventHandler_UnregisterObjForEvents(BSTSingletonSDMBase_pinstanceS_TeleportEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForPlayerTeleport

// @f4 0x1413dac60  game/script/bindings/BGSScriptObjectBindings.cpp:1165
namespace ns_GameScript_mem_ScriptObject_UnregisterForPlayerWait {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
void GameScript_WaitEventHandler_UnregisterObjForEvents(Unknown* owner, Unknown_Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForPlayerWait(void* apVM, void* auiStackID, Unknown_Object* object)
{
    Unknown_Ref ref(object);
    GameScript_WaitEventHandler_UnregisterObjForEvents(BSTSingletonSDMBase_pinstanceS_WaitEventHandler, &ref);
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForPlayerWait

// @f4 0x1413dacf0  game/script/bindings/BGSScriptObjectBindings.cpp:1177
namespace ns_GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

class Unknown;
extern Unknown* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern const char str_Cannot_unregister_for_a_radiation_damage[];
void GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(Unknown* handler, Unknown_Ref* ref, Unknown_Type* type);

void GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* source)
{
    if (source) {
        Unknown_Ref ref(apSelf);
        Unknown* handler = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(handler, &ref, BSScript_Object_GetHandle(source));
    } else {
        CachedErrorMessageString message(str_Cannot_unregister_for_a_radiation_damage);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent

// @f4 0x1413dae20  game/script/bindings/BGSScriptObjectBindings.cpp:1191
namespace ns_GameScript_mem_ScriptObject_UnregisterForRemoteEvent {
// Passes an object, typed by a second object, to the virtual machine; reports a script error if the second object is missing.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_an_event_from_a_No[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown_Arg;
class Unknown_Type;
class Unknown_Ref;

class IVirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29(Unknown_Type* type, Unknown_Arg* argument, Unknown_Ref* ref) = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;
class Unknown_Type;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);
Unknown_Type* BSScript_Object_GetHandle(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    explicit Unknown_Ref(Unknown_Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};


void GameScript_mem_ScriptObject_UnregisterForRemoteEvent(IVirtualMachine* apVM, uint32_t auiStackID, Unknown_Object* apSelf, Unknown_Object* typeSource, Unknown_Arg* arg2)
{
    if (typeSource) {
        Unknown_Type* type = BSScript_Object_GetHandle(typeSource);
        Unknown_Ref ref(apSelf);
        apVM->Unk29(type, arg2, &ref);
    } else {
        CachedErrorMessageString message(str_Cannot_unregister_for_an_event_from_a_No);
        apVM->ReportError(&message, auiStackID, 2);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForRemoteEvent

// @f4 0x1413ddff0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(IVirtualMachine* handler, const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    handler->Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint

// @f4 0x1413de110  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_58_uint {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_58_uint

// @f4 0x1413de1a0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_62 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_62

// @f4 0x1413de230  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_63 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_63

// @f4 0x1413de2c0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_65_uint {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_65_uint

// @f4 0x1413de3e0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_75 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_75(IVirtualMachine* handler, const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    handler->Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_75

// @f4 0x1413de4f0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9581e4b0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9581e4b0

// @f4 0x1413de580  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ef55d7a0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ef55d7a0

// @f4 0x1413ded10  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_Object_BSFixedString {
// src: PC_PDB_2019 0x1413ded10

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<BSTSmartPointer<Object> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Object, BSTSmartPointer<Object>, const BSFixedString&>::NativeFunction1(
    const char*,
    const char*,
    BSTSmartPointer<Object> (*)(IVirtualMachine*, uint32_t, Object*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_ctor_Object_BSFixedString

// @f4 0x1413def60  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor {
// src: PC_PDB_2019 0x1413def60

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Object, void, Object*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor

// @f4 0x1413df060  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_TESForm_ctor {
// src: PC_PDB_2019 0x1413df060

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Object, void, TESForm*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, TESForm*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_TESForm_ctor

// @f4 0x1413df4d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_Object_BSFixedString {
// src: PC_PDB_2019 0x1413df4d0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, Object*, const BSFixedString&>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_BSFixedString

// @f4 0x1413df5f0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_BGSScriptObjectBindings {
// src: PC_PDB_2019 0x1413df5f0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, Object*, Object*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, Object*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSScriptObjectBindings

// @f4 0x1413df790  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_BSScript_Object_void_Actor_TESObjectREFR_ctor {
// src: PC_PDB_2019 0x1413df790

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class Actor { public: enum { kTypeID = 0x41 }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, Actor*, TESObjectREFR*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Actor*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_BSScript_Object_void_Actor_TESObjectREFR_ctor

// @f4 0x1413df920  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_Object_TESObjectREFR_BSFixedString {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction2_vftable_Object_TESObjectREFR;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction2* BSScript_NativeFunction2_ctor_Object_TESObjectREFR_BSFixedString(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction2* ScriptNativeFunction2::BSScript_NativeFunction2_ctor_Object_TESObjectREFR_BSFixedString(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 2);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction2_vftable_Object_TESObjectREFR;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x40);
	m_parameters[1].m_type = RawParameterType(2, false);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_TESObjectREFR_BSFixedString

// @f4 0x1413dfa40  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_Object_TESObjectREFR {
// src: PC_PDB_2019 0x1413dfa40

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, TESObjectREFR*, TESObjectREFR*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, TESObjectREFR*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_TESObjectREFR

// @f4 0x1413dfd60  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_Object_bool_BSFixedString {
// src: PC_PDB_2019 0x1413dfd60

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, bool, Object*, const BSFixedString&>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Object*, Object*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_bool_BSFixedString

// @f4 0x1413dfe90  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_Object_bool_TESObjectREFR {
// src: PC_PDB_2019 0x1413dfe90

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, bool, TESObjectREFR*, const BSFixedString&>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Object*, TESObjectREFR*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_bool_TESObjectREFR

// @f4 0x1413dffb0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_Object {
// src: PC_PDB_2019 0x1413dffb0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        pTable->pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<Object, void, Object*, Object*, float>::NativeFunction3(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, Object*, float),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction3_ctor_Object

// @f4 0x1413e0160  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction4_ctor_Object_TESForm {
// src: PC_PDB_2019 0x1413e0160

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC_BGSScriptObjectBindings, apVM.get());
    }
};
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2, class Arg3>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2, Arg3);

    NativeFunction4(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 4)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        pTable->pEntries[2].second = GetRawType<Arg2>::Get(apVM);
        pTable->pEntries[3].second = GetRawType<Arg3>::Get(apVM);
    }

    virtual ~NativeFunction4();

protected:
    StubType pStub;
};

template NativeFunction4<Object, void, Object*, Object*, TESForm*, bool>::NativeFunction4(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, Object*, TESForm*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction4_ctor_Object_TESForm

// @f4 0x1413e0330  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction4_ctor_BSFixedString {
// src: PC_PDB_2019 0x1413e0330

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2, class Arg3>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2, Arg3);

    NativeFunction4(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 4)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        kDescTable.pEntries[2].second = GetRawType<Arg2>::Get(apVM);
        kDescTable.pEntries[3].second = GetRawType<Arg3>::Get(apVM);
    }

    virtual ~NativeFunction4();

protected:
    StubType pStub;
};

template NativeFunction4<Object, void, TESObjectREFR*, TESObjectREFR*, const BSFixedString&, const BSFixedString&>::NativeFunction4(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, TESObjectREFR*, TESObjectREFR*, const BSFixedString&, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction4_ctor_BSFixedString

// @f4 0x1413e1820  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BSTSmartPointer {
// Calls a native function that returns an object, and packs the object into the script result.

class ObjectTypeInfoPtr;

namespace BSScript
{
    // Reference-counted type information for a script object class.
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kObject = 1
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
    };
}

// Holds a reference to a BSScript::ObjectTypeInfo.
class ObjectTypeInfoPtr
{
public:
    ObjectTypeInfoPtr() : object(0) {}
    ~ObjectTypeInfoPtr()
    {
        BSScript::ObjectTypeInfo* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    BSScript::ObjectTypeInfo* object;
};

// The type of a script object of the given class (or an array of them).
BSScript::TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypeInfoPtr& objectType, bool isArray);

namespace BSScript
{
    class Variable;
}

void BSScript_Variable_Cleanup(BSScript::Variable* var);

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

void BSScript_Object_IncRef(Unknown_Object* object);
int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }

    Unknown_Object* object;
};

void BSScript_Variable_FromObject_BSScriptVariable(BSScript::Variable* var, const Unknown_Ref& value);

namespace BSScript
{
    class Variable
    {
    public:
        explicit Variable(const TypeInfo& valueType) : type(valueType), value(0) {}
        ~Variable() { BSScript_Variable_Cleanup(this); }

        void Swap(Variable& other)
        {
            TypeInfo oldType = type;
            type = other.type;
            other.type = oldType;
            uint64_t oldValue = value;
            value = other.value;
            other.value = oldValue;
        }

        TypeInfo type;
        uint64_t value;
    };
}

class VirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name, ObjectTypeInfoPtr& objectType) = 0;
};

extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;

class Unknown_Self;
class Unknown_Arg;
Unknown_Object** BSScript_Variable_AsObjectReference(Unknown_Self* self);

typedef Unknown_Ref (*Unknown_Function)(VirtualMachine* vm, uint32_t stackID, Unknown_Object* object, Unknown_Arg* argument);

// The script type of the objects this function returns.
inline BSScript::TypeInfo GetReturnType(VirtualMachine* vm)
{
    ObjectTypeInfoPtr objectType;
    return vm->GetScriptObjectType(sBaseObjectNameC_BGSScriptObjectBindings, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(objectType, false) : BSScript::TypeInfo(BSScript::TypeInfo::kObject);
}

// A script variable holding an object, typed with the object's script class.
inline BSScript::Variable MakeObjectVariable(const Unknown_Ref& value, VirtualMachine* vm)
{
    BSScript::Variable packed(GetReturnType(vm));
    BSScript_Variable_FromObject_BSScriptVariable(&packed, value);
    return packed;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BSTSmartPointer(Unknown_Self* arSelf, Unknown_Function apStub, Unknown_Arg* p1, VirtualMachine* apVM, uint32_t auiStackID, BSScript::Variable* arRetValue)
{
    Unknown_Object* object = *BSScript_Variable_AsObjectReference(arSelf);
    if (object) {
        MakeObjectVariable(apStub(apVM, auiStackID, object, p1), apVM).Swap(*arRetValue);
        return true;
    }
    return false;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BSTSmartPointer

// @f4 0x1413e2b40  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Object_bool {
// src: PC_PDB_2019 0x1413e2b40



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<BSScript::Object, bool>::StubHandler<bool, false, NativeFunction0<BSScript::Object, bool>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*), Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Object_bool

// @f4 0x1413e2c00  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_bool_BSFixedString {
// src: PC_PDB_2019 0x1413e2c00



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<BSScript::Object, bool, BSFixedString const &>::StubHandler<bool, BSFixedString const &, false, NativeFunction1<BSScript::Object, bool, BSFixedString const &>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSFixedString const &), BSFixedString const &, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_bool_BSFixedString

// @f4 0x1413e2cd0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_ArrayWrapper {
// src: PC_PDB_2019 0x1413e2cd0



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable> >::StubHandler<bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, false, NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable> >::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_ArrayWrapper

// @f4 0x1413e2df0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_BGSScriptObjectBindings {
// src: PC_PDB_2019 0x1413e2df0



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::StubHandler<bool, BSFixedString const &, BSScript::Variable, false, NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSFixedString const &, BSScript::Variable), BSFixedString const &, BSScript::Variable, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_BGSScriptObjectBindings

// @f4 0x1413e2f00  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_BGSScriptObjectBindings_2 {
// src: PC_PDB_2019 0x1413e2f00

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};


template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class IngredientItem;
class SpellItem;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::StubHandler<bool, BSScript::Object *, BSFixedString const &, false, NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSScript::Object *, BSFixedString const &), BSScript::Object *, BSFixedString const &, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_BGSScriptObjectBindings_2

// @f4 0x1413e2fe0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_TESObjectREFR_BSFixedString {
// src: PC_PDB_2019 0x1413e2fe0

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};


template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class IngredientItem;
class SpellItem;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::StubHandler<bool, TESObjectREFR *, BSFixedString const &, false, NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, TESObjectREFR *, BSFixedString const &), TESObjectREFR *, BSFixedString const &, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_TESObjectREFR_BSFixedString

// @f4 0x1413e33b0  bsscript/bsscripttypetraitsarray.inl:47
namespace ns_BSScript_TypeTraits_GetFromStackFrame {
namespace BSScript
{
    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kVar = 6,
            kArrayOffset = 10
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        TypeInfo() { data = 0; }
        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
        TypeInfo(const TypeInfo& other) { data = other.data; }

        TypeInfo ArrayType() const
        {
            TypeInfo result(*this);
            result.rawType += kArrayOffset;
            return result;
        }

        bool operator==(const TypeInfo& other) const { return data == other.data; }
    };

    class Variable;
}

void BSScript_Variable_Cleanup(BSScript::Variable* var);
void BSScript_Variable_Assign(BSScript::Variable* dst, const BSScript::Variable* src);

namespace BSScript
{
    class Variable
    {
    public:
        TypeInfo type;
        uint64_t value;

        Variable() : type(TypeInfo::kNone), value(0) {}
        static TypeInfo VarArrayType() { return TypeInfo(TypeInfo::kVar).ArrayType(); }

        Variable(const Variable& other) : type(TypeInfo::kNone), value(0) { BSScript_Variable_Assign(this, &other); }
        // An empty (none) array of the given element type.
        explicit Variable(const TypeInfo& elementType) : type(TypeInfo::kNone), value(0) { SetNoneArray(elementType.ArrayType()); }
        // A copy of src when it holds a Var[] array, otherwise an empty Var[] array.
        explicit Variable(const Variable* src) : type(TypeInfo::kNone), value(0)
        {
            if (VarArrayType() == src->type)
                *this = *src;
            else
                SetNoneArray(VarArrayType());
        }
        ~Variable() { BSScript_Variable_Cleanup(this); }

        Variable& operator=(const Variable& other)
        {
            BSScript_Variable_Assign(this, &other);
            return *this;
        }

        void SetNoneArray(const TypeInfo& arrayType)
        {
            Variable old;
            old.type = type;
            old.value = value;
            value = 0;
            type = arrayType;
        }
    };

    struct Stack;

    struct StackFrame
    {
        Stack* parent;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint32_t size;
    };
}

BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t pageHint);

// Reads argument index of a native call frame as a Var[] array; empty when the argument is missing.
BSScript::Variable BSScript_TypeTraits_GetFromStackFrame(const BSScript::StackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint)
{
    return auiIndex < akFrame->size ? BSScript::Variable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint))
                               : BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kVar));
}
}   // namespace ns_BSScript_TypeTraits_GetFromStackFrame

// @f4 0x1413e34f0  bsscript/bsscripttypetraits.h:173
namespace ns_BSScript_TypeTraits_BSScript_Variable_GetFromStackFrame {
namespace BSScript {

class Stack;
class StackFrame;
class IVirtualMachine;

class TypeInfo {
public:
    union {
        uint64_t uiRawType;
        uint32_t eType;
    };

    TypeInfo() : uiRawType(0) {
        eType = 0;
    }
};

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;

    Variable() : VarType(), uiValue(0) {}

    Variable(Variable&& arOther) : VarType(), uiValue(0) {
        std::swap(arOther.VarType, VarType);
        std::swap(arOther.uiValue, uiValue);
    }

    ~Variable() {
        Cleanup();
    }

    Variable AsVar() const;

private:
    void Cleanup();
};

class Stack {
public:
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    uint32_t uiRefCount;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM);
};

inline Variable UnpackVariable(const Variable& arVar, IVirtualMachine&) {
    return arVar.AsVar();
}

// src: PC_PDB_2019 0x1413e34f0
Variable TypeTraits<Variable>::GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM) {
    return (auiIndex < aFrame.uiSize)
        ? UnpackVariable(aFrame.rkParent.GetStackFrameVariable(&aFrame, auiIndex, auiPageHint), arVM)
        : Variable();
}

}
}   // namespace ns_BSScript_TypeTraits_BSScript_Variable_GetFromStackFrame

// @f4 0x1413e3f10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_BGSScriptObjectBindings {
class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString()
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    void* pData;
};

namespace BSScript
{
    class Object;
    class Stack;
    class IVirtualMachine;
    class StackFrame;

    namespace Internal
    {
        class VirtualMachine;
    }

    union TypeData
    {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    };

    struct TypeInfo
    {
        TypeData uData;

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = 0;
        }
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;

        Variable() : uiValue(0) {}

        Variable(const Variable& arOther) : uiValue(0)
        {
            Assign(arOther);
        }

        Variable(Variable&& arOther)
        {
            std::swap(arOther.VarType, VarType);
            uint64_t uiOtherVal = arOther.uiValue;
            arOther.uiValue = 0;
            uiValue = uiOtherVal;
        }

        ~Variable()
        {
            Cleanup();
        }

        const BSFixedString& AsStringReference() const;
        Variable AsVar() const;

    private:
        void Cleanup();
        void Assign(const Variable& arOther);
    };

    class Stack
    {
    public:
        uint32_t GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        uint32_t uiIP;
        Variable kSelf;
        uint32_t uiSize;
        bool bInstructionsValid;
    };

    template <typename TBase, typename TRet, typename TArg1, typename TArg2>
    class NativeFunction2
    {
    public:
        struct DummyStruct {};

        typedef TRet(__cdecl* StubFunc)(IVirtualMachine*, uint32_t, TBase*, TArg1, TArg2);

        template <typename R, typename A1, typename A2, int N, typename TDummy>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, StubFunc apStub, A1 aArg1, A2 aArg2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arRetVal);
        };

        uint8_t pad08[0x48];
        StubFunc pStub;

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
    };

    template <typename T>
    T UnpackValue(const Variable& arVar);

    template <>
    inline const BSFixedString& UnpackValue<const BSFixedString&>(const Variable& arVar)
    {
        return arVar.AsStringReference();
    }

    template <>
    inline Variable UnpackValue<Variable>(const Variable& arVar)
    {
        return arVar.AsVar();
    }

    // src: PC_PDB_2019 0x1413e3f10
    template <>
    bool NativeFunction2<Object, void, const BSFixedString&, Variable>::MarshallAndDispatch(
        Variable& arSelf,
        Internal::VirtualMachine& arVM,
        uint32_t auiStackID,
        Variable& arRetVal,
        const StackFrame& arStackFrame) const
    {
        uint32_t uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        const BSFixedString& rArg1 = (arStackFrame.uiSize > 0)
            ? UnpackValue<const BSFixedString&>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage))
            : BSFixedString::QEmptyString();
        Variable p2 = (arStackFrame.uiSize > 1)
            ? UnpackValue<Variable>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage))
            : Variable();
        return StubHandler<void, const BSFixedString&, Variable, 0, DummyStruct>::CallStub(
            arSelf, pStub, rArg1, p2, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_BGSScriptObjectBindings

// @f4 0x1413e47c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_BSFixedString_BGSScriptObjectBindings {
class BSFixedString;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString()
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }

    void* pData;
};

namespace BSScript
{
    class Object;
    class Stack;
    class IVirtualMachine;
    class StackFrame;

    namespace Internal
    {
        class VirtualMachine;
    }

    union TypeData
    {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    };

    struct TypeInfo
    {
        TypeData uData;

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = 0;
        }
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;

        Variable() : uiValue(0) {}

        Variable(const Variable& arOther) : uiValue(0)
        {
            Assign(arOther);
        }

        Variable(Variable&& arOther)
        {
            std::swap(arOther.VarType, VarType);
            uint64_t uiOtherVal = arOther.uiValue;
            arOther.uiValue = 0;
            uiValue = uiOtherVal;
        }

        ~Variable()
        {
            Cleanup();
        }

        const BSFixedString& AsStringReference() const;
        Variable AsVar() const;

    private:
        void Cleanup();
        void Assign(const Variable& arOther);
    };

    class Stack
    {
    public:
        uint32_t GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        uint32_t uiIP;
        Variable kSelf;
        uint32_t uiSize;
        bool bInstructionsValid;
    };

    template <typename TBase, typename TRet, typename TArg1, typename TArg2>
    class NativeFunction2
    {
    public:
        struct DummyStruct {};

        typedef TRet(__cdecl* StubFunc)(IVirtualMachine*, uint32_t, TBase*, TArg1, TArg2);

        template <typename R, typename A1, typename A2, int N, typename TDummy>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, StubFunc apStub, A1 aArg1, A2 aArg2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arRetVal);
        };

        uint8_t pad08[0x48];
        StubFunc pStub;

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
    };

    template <typename T>
    T UnpackValue(const Variable& arVar);

    template <>
    inline const BSFixedString& UnpackValue<const BSFixedString&>(const Variable& arVar)
    {
        return arVar.AsStringReference();
    }

    template <>
    inline Variable UnpackValue<Variable>(const Variable& arVar)
    {
        return arVar.AsVar();
    }

    // src: PC_PDB_2019 0x1413e47c0
    template <>
    bool NativeFunction2<Object, bool, const BSFixedString&, Variable>::MarshallAndDispatch(
        Variable& arSelf,
        Internal::VirtualMachine& arVM,
        uint32_t auiStackID,
        Variable& arRetVal,
        const StackFrame& arStackFrame) const
    {
        uint32_t uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        const BSFixedString& rArg1 = (arStackFrame.uiSize > 0)
            ? UnpackValue<const BSFixedString&>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage))
            : BSFixedString::QEmptyString();
        Variable p2 = (arStackFrame.uiSize > 1)
            ? UnpackValue<Variable>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage))
            : Variable();
        return StubHandler<bool, const BSFixedString&, Variable, 0, DummyStruct>::CallStub(
            arSelf, pStub, rArg1, p2, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_BSFixedString_BGSScriptObjectBindings
