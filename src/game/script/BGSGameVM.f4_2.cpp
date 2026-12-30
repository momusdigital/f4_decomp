// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <utility>
#include "shared/Handler.h"
#include "TESObjectREFR.h"
#include "types/ScrapHeap.h"

// @f4 0x141376bd0  game/script/BGSGameVM.cpp:2684
namespace ns_GameVM_LoadGameImpl {
// src: PC_PDB_2019 0x141376bd0

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

void BSFixedString_ctor(BSFixedString* apString);
void BSFixedString_dtor(BSFixedString* apString);

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable[];
extern const char str_Papyrus_attempted_to_load_a_save_flagged[];
extern const char str_Forcing_return_for_this_stack_due_to_fai[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        pText = apText;
        BSFixedString_ctor(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct VersionErrorFunctor {
    const uint16_t* pVersion;
};

struct CachedVersionErrorMessage : ICachedErrorMessage {
    explicit CachedVersionErrorMessage(const VersionErrorFunctor& arFunctor)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = BSScript_Internal_CachedErrorMessageImpl_lambda_06310060_vftable;
        pFunctor = &arFunctor;
        BSFixedString_ctor(&sCached);
    }
    ~CachedVersionErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const VersionErrorFunctor* pFunctor;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

struct IHandleReaderWriter {
    const void* pVTable;
    const void* pPolicy;
};
void GameScript_SaveFileHandleReaderWriter_ctor(IHandleReaderWriter* apThis, const void* apPolicy);
void BSScript_IHandleReaderWriter_dtor(IHandleReaderWriter* apThis);

struct SaveFileHandleReaderWriter : IHandleReaderWriter {
    explicit SaveFileHandleReaderWriter(const void* apPolicy) { GameScript_SaveFileHandleReaderWriter_ctor(this, apPolicy); }
    ~SaveFileHandleReaderWriter() { BSScript_IHandleReaderWriter_dtor(this); }
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void SaveGame();
    virtual bool LoadGame(const BSStorage& aStorage, IHandleReaderWriter& arHandles, bool& arbDataValid, bool& arbDataMissing);
};

class TypeInfo {
public:
    enum RawType { kNone = 0 };
    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    union {
        RawType rawType;
        uint64_t data;
    };
};

class Variable {
public:
    Variable() : varType(TypeInfo::kNone), uiValue(0) {}
    ~Variable() { Cleanup(this); }
    static void Cleanup(Variable* apThis);
    TypeInfo varType;
    uint64_t uiValue;
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

extern Handler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_SleepEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_CustomEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_WaitEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
extern Handler* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
extern Handler* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;
extern Handler* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern Handler* BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr;

bool GameScript_TimerEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_LOSEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_SleepEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_TrackedStatsEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_InventoryEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_CustomEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_CombatEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_DistanceEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_MenuEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_WaitEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_TeleportEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_LoadAllBindingData(const BSStorage& aStorage);
bool GameScript_AnimCallbackMgr_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_PathingCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);
bool GameScript_QuestCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);
bool GameScript_SoundCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);

class GameVM;
bool GameVM_LoadUserLogs(GameVM* apThis, const BSStorage& aStorage, bool& arbDataValid);
bool GameVM_LoadDelayedFunctors(GameVM* apThis, const BSStorage& aStorage, uint16_t ausVersion, BSScrapArray<uint32_t>& arForceReturnLatents, bool& arbDataValid);
void GameScript_ObjectBindPolicy_ResolveScriptProperties(void* apPolicy);

class IVirtualMachine {
public:
    virtual void V00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
    virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void V22(); virtual void V23();
    virtual void CreateStruct(); virtual void V25(); virtual void V26(); virtual void BindNativeMethod(); virtual void V28(); virtual void V29(); virtual void ForEachBoundObject(); virtual void FindBoundObject();
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue(); virtual void GetPropertyValue(); virtual void V37(); virtual void V38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall(); virtual void V45(); virtual void V46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arValue);
    virtual void GetErrorLogger(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void GetSavePatcherInterface(); virtual void RegisterForLogEvent(); virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent(); virtual void UnregisterForStatsEvent();
    virtual void TraceStack(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
};

class GameVM {
public:
    char pad000[0xb0];
    IVirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x1e0 - 0x131];
    char kHandlePolicy[0xa8];
    char kObjectBindPolicy[0xd8];

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad);
};

static inline bool ReadVersion(const BSStorage& aStorage, uint16_t& arusVersion)
{
    uint16_t usValue;
    if (aStorage.Read(sizeof(usValue), &usValue) == 0) {
        arusVersion = usValue;
        return true;
    }
    return false;
}

bool GameVM::LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad)
{
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, CachedStringErrorMessage("Loading game..."), ErrorLogger::kInfo);
    GameScript_ObjectBindPolicy_ResolveScriptProperties(kObjectBindPolicy);
    SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
    bool bdataValid = true;
    bool bdataMissing = false;
    bool bloaded = pSaveLoadInterface->LoadGame(aStorage, handleReaderWriter, bdataValid, bdataMissing);
    MemoryContextScope scope(0x12);
    uint16_t usloadedVersion = 0;
    bloaded = bloaded && ReadVersion(aStorage, usloadedVersion);
    bdataMissing = bdataMissing || usloadedVersion == 0xffff;
    BSScrapArray<uint32_t> forceReturnLatents;
    if (!bdataMissing) {
        if (usloadedVersion > 0x11) {
            VersionErrorFunctor functor = { &usloadedVersion };
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, CachedVersionErrorMessage(functor), ErrorLogger::kError);
            bloaded = false;
        } else if (bloaded) {
            bool bok = GameScript_TimerEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *pSaveLoadInterface, aStorage, bdataValid)
                && GameVM_LoadUserLogs(this, aStorage, bdataValid)
                && GameVM_LoadDelayedFunctors(this, aStorage, usloadedVersion, forceReturnLatents, bdataValid)
                && GameScript_LOSEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_LOSEventHandler, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && GameScript_SleepEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_SleepEventHandler, *pSaveLoadInterface, aStorage, bdataValid)
                && GameScript_TrackedStatsEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && GameScript_InventoryEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_InventoryEventHandler, *pSaveLoadInterface, aStorage, usloadedVersion, bdataValid)
                && GameScript_CustomEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_CustomEventHandler, *pSaveLoadInterface, aStorage, bdataValid);
            if (usloadedVersion >= 2)
                bok = bok && GameScript_CombatEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_CombatEventHandler, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 3)
                bok = bok && GameScript_DistanceEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_DistanceEventHandler, *pSaveLoadInterface, handleReaderWriter, aStorage, bdataValid);
            if (usloadedVersion >= 5)
                bok = bok && GameScript_MenuEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_MenuEventHandler, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 9)
                bok = bok && GameScript_WaitEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_WaitEventHandler, *pSaveLoadInterface, aStorage, bdataValid)
                    && GameScript_TeleportEventHandler_LoadGame(BSTSingletonSDMBase_pinstanceS_TeleportEventHandler, *pSaveLoadInterface, aStorage, bdataValid);
            bloaded = bok && GameScript_LoadAllBindingData(aStorage)
                && GameScript_AnimCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr, *pSaveLoadInterface, aStorage, bdataValid)
                && GameScript_PathingCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr, aStorage)
                && GameScript_QuestCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr, aStorage)
                && GameScript_SoundCallbackMgr_LoadGame(BSTSingletonSDMBase_pinstanceS_SoundCallbackMgr, aStorage);
        }
    } else {
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&kLogger, CachedStringErrorMessage(str_Papyrus_attempted_to_load_a_save_flagged), ErrorLogger::kError);
    }
    arbFatalLoad = !bloaded || bdataMissing;
    Variable noneVal;
    for (uint32_t uiStackID : forceReturnLatents) {
        IVirtualMachine* pVM = pImpl;
        pVM->TraceStack(CachedStringErrorMessage(str_Forcing_return_for_this_stack_due_to_fai), uiStackID, ErrorLogger::kError);
        pImpl->ReturnFromLatent(uiStackID, noneVal);
    }
    return bloaded && bdataValid;
}
}   // namespace ns_GameVM_LoadGameImpl

// @f4 0x141378650  game/script/BGSGameVM.cpp:733
namespace ns_BGSGameVM_lambda_6d02d13e_operator_call {

// BSTArrayBase constructor and destructor (not declared in BSTArray.h yet; called as free functions on the base).
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace BSScript {
class IVirtualMachine;

// The type of a script value.
class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    Variable& operator=(const Variable& arRHS)
    {
        Assign(arRHS);
        return *this;
    }

    // Moves by swapping, so the temporary releases what this held.
    Variable& operator=(Variable&& arRHS)
    {
        std::swap(arRHS.kType, kType);
        std::swap(arRHS.kValue, kValue);
        return *this;
    }

    ~Variable() { Cleanup(); }

private:
    void Cleanup();
    void Assign(const Variable& arRHS);

    TypeInfo kType;
    uint64_t kValue;   // the value union
};

}

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (not bound in the symbol map).
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

// The scrap-heap block of a BSScrapArray.  src: symbol map (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool SetSize(uint32_t auiSize);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ArgumentFunctor;

// What the closure refers to (layout from this function only; the first two members are not read here).
struct RefEventArguments {
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    const ArgumentFunctor* pArgFunctor; // fills the event's own arguments
    TESObjectREFR* pRef;                // passed as the first argument
    BSScript::IVirtualMachine* pVM;
};

// The closure of a lambda in BGSGameVM.cpp: it puts the reference first, then the functor's arguments.
struct RefEventArgumentLambda {
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const RefEventArguments& rArguments;
};

// src: PC_PDB_2019 0x141378650 (<lambda_070e0ad789e821c749ce9775d354103d>::operator(); closure type named here)
bool RefEventArgumentLambda::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope context(0x12);
    BSScrapArray<BSScript::Variable> eventArgsA;
    const bool bResult = (*rArguments.pArgFunctor)(eventArgsA);
    if (bResult) {
        arArgs.SetSize(eventArgsA.size + 1);
        {
            BSScript::Variable refVar = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameVM(rArguments.pRef, *rArguments.pVM);
            arArgs[0] = std::move(refVar);
        }
        for (uint32_t i = 0; i < eventArgsA.size; ++i) {
            arArgs[i + 1] = eventArgsA[i];
        }
    }
    return bResult;
}
}   // namespace ns_BGSGameVM_lambda_6d02d13e_operator_call
