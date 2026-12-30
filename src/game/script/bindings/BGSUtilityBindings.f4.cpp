// Functions of game/script/bindings/BGSUtilityBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141452a00  game/script/bindings/BGSUtilityBindings.cpp:755
namespace ns_GameScript_st_Utility_GetCurrentBudget {
// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_GetCurrentBudget_not_supported_when_memo[];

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
};

BSFixedString GameScript_st_Utility_GetCurrentBudget(IVirtualMachine* apVM, uint32_t auiStackID)
{
    BSFixedString result;
    BSFixedString_ctor(&result);
    CachedErrorMessageString message(str_GetCurrentBudget_not_supported_when_memo);
    apVM->ReportError(&message, auiStackID, 2);
    return result;
}
}   // namespace ns_GameScript_st_Utility_GetCurrentBudget

// @f4 0x141452ba0  game/script/bindings/BGSUtilityBindings.cpp:842
namespace ns_GameScript_st_Utility_GetBudgetName {

// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_GetBudgetName_not_supported_when_memory[];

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
};

BSFixedString GameScript_st_Utility_GetBudgetName(IVirtualMachine* apVM, uint32_t auiStackID)
{
    BSFixedString result;
    BSFixedString_ctor(&result);
    CachedErrorMessageString message(str_GetBudgetName_not_supported_when_memory);
    apVM->ReportError(&message, auiStackID, 2);
    return result;
}
}   // namespace ns_GameScript_st_Utility_GetBudgetName

// @f4 0x141454700  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2c634954 {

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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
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
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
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
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2c634954
