#include "f4_common.h"
#include <new>

class GameVM;

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* pString;
};

namespace BSScript
{
class IVirtualMachine;

// The log a script VM reports its errors to.
class ErrorLogger
{
    friend class ::GameVM;

public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

private:
    void PostCachedError(const class ICachedErrorMessage& arMessage, Severity aeSeverity);
};

// An error message that is only formatted when the log asks for it.
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

class IVMDebugInterface
{
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog();
    virtual void DumpStackFrameToLog(uint32_t auiStackID, uint32_t auiFrame, bool abVariables);
    virtual void GetStackFrame(uint32_t auiStackID, uint32_t auiFrame, bool abVariables, BSFixedString& arResult);
    virtual void DumpPersistenceInformationToLog(const char* apPrefix, uint64_t aObject) const;
    virtual void DumpEventRelayInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName) const;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, uint64_t aHandle) const;
    virtual bool GetHandleType(uint64_t aHandle, uint32_t& auiType) const;
    virtual bool IsHandleLoaded(uint64_t aHandle) const;
    virtual bool IsHandleObjectAvailable(uint64_t aHandle) const;
    virtual bool ShouldAttemptToCleanHandle(uint64_t aHandle) const;
    virtual uint64_t EmptyHandle() const;
};
}

namespace GameScript
{
class AnimCallbackMgr
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class CombatEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, const BSScript::IVirtualMachine& arVM) const;
};
class CustomEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class DistanceEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class InventoryEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class LOSEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class MenuEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class SleepEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class TeleportEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class TimerEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class TrackedStatsEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
class WaitEventHandler
{
public:
    void DumpEventInformationToLog(const char* apPrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
};
}

// The event handler singletons.
extern GameScript::AnimCallbackMgr* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
extern GameScript::CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern GameScript::CustomEventHandler* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern GameScript::DistanceEventHandler* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern GameScript::InventoryEventHandler* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern GameScript::LOSEventHandler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern GameScript::MenuEventHandler* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern GameScript::SleepEventHandler* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern GameScript::TeleportEventHandler* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern GameScript::TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern GameScript::TrackedStatsEventHandler* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern GameScript::WaitEventHandler* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;

// BSScript::Internal::CachedErrorMessageImpl<lambda> vtable (the closure type is unnamed).  src: RTTI
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_vftable[];

// Captures of the message lambda: the object, the script name and the VM.
struct EventRegistrationsMessageFunctor
{
    EventRegistrationsMessageFunctor(uint64_t aObjectHandle, const BSFixedString& arScriptName, GameVM* apVM) :
        aObject(aObjectHandle), aScriptName(arScriptName), pVM(apVM)
    {
    }

    uint64_t aObject;
    BSFixedString aScriptName;
    GameVM* pVM;
};

// The CachedErrorMessageImpl<lambda> base part: sets the lambda's vtable after ICachedErrorMessage's constructor.
class __declspec(novtable) EventRegistrationsMessageBase : public BSScript::ICachedErrorMessage
{
protected:
    EventRegistrationsMessageBase() { *reinterpret_cast<const void* const**>(this) = BSScript_Internal_CachedErrorMessageImpl_lambda_452e3826_vftable; }
};

// CachedErrorMessageImpl<lambda>: the functor and the formatted text.
class __declspec(novtable) EventRegistrationsMessage : public EventRegistrationsMessageBase
{
public:
    explicit EventRegistrationsMessage(const EventRegistrationsMessageFunctor& arFunctor) : pFunctor(&arFunctor) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    const EventRegistrationsMessageFunctor* pFunctor;
    BSFixedString kCachedMessage;
};

template <class T>
class BSTSmartPointer
{
public:
    T& operator*() const { return *pObject; }

    T* pObject;
};

class GameVM
{
public:
    void DumpEventRegistrationsToLog(uint64_t aObject, const BSFixedString& aScriptName);

    char pad000[0xB0];
    BSTSmartPointer<BSScript::IVirtualMachine> impl;  // B0
    void* pSaveLoadInterface;                         // B8
    BSScript::IVMDebugInterface* pDebugInterface;     // C0
    char pad0C8[0x130 - 0xC8];
    BSScript::ErrorLogger kLogger;                    // 130
    char pad131[0x1E0 - 0x131];
    BSScript::IObjectHandlePolicy kHandlePolicy;      // 1E0
};

// src: PC_PDB_2019 0x1413745c0
void GameVM::DumpEventRegistrationsToLog(uint64_t aObject, const BSFixedString& aScriptName)
{
    const BSScript::IObjectHandlePolicy& rHandlePolicy = kHandlePolicy;
    if (aObject != rHandlePolicy.EmptyHandle() && pDebugInterface) {
        kLogger.PostCachedError(EventRegistrationsMessage(EventRegistrationsMessageFunctor(aObject, aScriptName, this)), BSScript::ErrorLogger::kInfo);
        pDebugInterface->DumpEventRelayInformationToLog("\t", aObject, aScriptName);
        BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, *impl);
        BSTSingletonSDMBase_pinstanceS_CustomEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_DistanceEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_LOSEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_MenuEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_SleepEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_TimerEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        BSTSingletonSDMBase_pinstanceS_WaitEventHandler->DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
    }
}
