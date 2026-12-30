// Functions of game/script/eventhandlers/BGSGameScriptInventoryEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <functional>
#include "shared/BSStringT.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/InstancePool.h"
#include "shared/InternedString.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/PoolState.h"
#include "shared/ScatterTable.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/StringHandle.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "BSTArray_inst.h"
#include "shared/BSStorage.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "shared/ScatterEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/HolotapeChatterEvent.h"
#include "types/TESContainerChangedEvent.h"
#include "types/TBO_InstanceData.h"
#include "types/HolotapePlayEvent.h"
#include "enums/BSContainer.h"

// @f4 0x141326980  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:300
namespace ns_GameScript_InventoryEventHandler_ctor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct TESEquipEvent;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event* event, void* source) = 0;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long refCount;     // 0x08
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer& operator=(T* p)
    {
        T* old = ptr;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* ptr;
};

namespace GameScript
{
    class HandlePolicy;
    class InventoryEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[1];                      // 0x1e0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;       // GameVM* pinstanceS
extern GameScript::InventoryEventHandler* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;    // InventoryEventHandler* pinstanceS
extern char BSTScatterTableKernel_deadbeef_InventoryFilter;          // 0xdeadbeef marker

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = static_cast<T*>(this); }
    char pad;
};

struct LocalInventoryFilterLock : BSSpinLock
{
    LocalInventoryFilterLock() throw() { owningThread = 0; lockCount = 0; }
};

struct LocalInventoryFilters
{
    LocalInventoryFilters() throw() : f54(0), f58(0), f5c(0), marker(&BSTScatterTableKernel_deadbeef_InventoryFilter), pTable(0) {}
    char pad48[0x0c];
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    void* marker;       // 0x60
    char pad68[8];
    void* pTable;       // 0x70
};

namespace GameScript
{
    class InventoryEventHandler
        : public BSTEventSink<HolotapeChatterEvent>,
          public BSTEventSink<HolotapePlayEvent>,
          public BSTEventSink<TESContainerChangedEvent>,
          public BSTEventSink<TESEquipEvent>,
          public BSTSingletonSDM<InventoryEventHandler>
    {
    public:
        InventoryEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const HolotapeChatterEvent* event, void* source);
        virtual void ProcessEvent(const HolotapePlayEvent* event, void* source);
        virtual void ProcessEvent(const TESContainerChangedEvent* event, void* source);
        virtual void ProcessEvent(const TESEquipEvent* event, void* source);

        GameVM& rGameVM;                            // 0x28
        HandlePolicy& rHandlePolicy;                // 0x30
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;   // 0x38
        LocalInventoryFilterLock InventoryFilterLock;   // 0x40
        LocalInventoryFilters InventoryFilters;     // 0x48
    };

    // src: PC_PDB_2019 0x141326980
    InventoryEventHandler::InventoryEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        pVM = BSTSingletonSDMBase_pinstanceS_GameVM->pImpl;
    }
}
}   // namespace ns_GameScript_InventoryEventHandler_ctor

// @f4 0x141326a50  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:306
namespace ns_GameScript_InventoryEventHandler_dtor {
uint64_t BSTScatterTableBase_dtor_InventoryFilter(uint64_t);
class IVirtualMachine {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char GameScript_InventoryEventHandler_vftable_HolotapeChatterEvent[];
extern unsigned char GameScript_InventoryEventHandler_vftable_HolotapePlayEvent[];
extern unsigned char GameScript_InventoryEventHandler_vftable_TESContainerChangedEvent[];
extern unsigned char GameScript_InventoryEventHandler_vftable_TESEquipEvent[];
extern unsigned char BSTEventSink_TESEquipEvent_vftable[];
extern unsigned char BSTEventSink_TESContainerChangedEvent_vftable[];
extern unsigned char BSTEventSink_HolotapePlayEvent_vftable[];
extern unsigned char BSTEventSink_HolotapeChatterEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;

uint64_t GameScript_InventoryEventHandler_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_HolotapeChatterEvent);
    *reinterpret_cast<uint64_t*>((self + 0x50) - 0x48) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_HolotapePlayEvent);
    *reinterpret_cast<uint64_t*>((self + 0x50) - 0x40) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_TESContainerChangedEvent);
    *reinterpret_cast<uint64_t*>((self + 0x50) - 0x38) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_TESEquipEvent);
    BSTScatterTableBase_dtor_InventoryFilter((self + 0x50));
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(BSTEventSink_TESEquipEvent_vftable);
        *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_TESContainerChangedEvent_vftable);
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapePlayEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(BSTEventSink_TESEquipEvent_vftable);
        *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_TESContainerChangedEvent_vftable);
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapePlayEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
    }
    reinterpret_cast<IVirtualMachine*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(BSTEventSink_TESEquipEvent_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_TESContainerChangedEvent_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapePlayEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
    BSTSingletonSDMBase_pinstanceS_InventoryEventHandler = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
}
}   // namespace ns_GameScript_InventoryEventHandler_dtor

// @f4 0x141326af0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:312
void TESObjectREFR_Events_RegisterForContainerChanged(void*);
void TESObjectREFR_Events_RegisterForEquip(void*);
void TESObjectREFR_Events_RegisterForHolotapeChatter(void*);
void TESObjectREFR_Events_RegisterForHolotapePlay(void*);

void GameScript_InventoryEventHandler_RegisterForAllGameEvents(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    TESObjectREFR_Events_RegisterForContainerChanged(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    TESObjectREFR_Events_RegisterForEquip(v2);
    TESObjectREFR_Events_RegisterForHolotapeChatter(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    TESObjectREFR_Events_RegisterForHolotapePlay(v3);
}

// @f4 0x141326b50  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:321
void TESObjectREFR_Events_UnregisterForContainerChanged(void*);
void TESObjectREFR_Events_UnregisterForEquip(void*);
void TESObjectREFR_Events_UnregisterForHolotapeChatter(void*);
void TESObjectREFR_Events_UnregisterForHolotapePlay(void*);

void GameScript_InventoryEventHandler_UnregisterForAllGameEvents(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    TESObjectREFR_Events_UnregisterForContainerChanged(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    TESObjectREFR_Events_UnregisterForEquip(v2);
    TESObjectREFR_Events_UnregisterForHolotapeChatter(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    TESObjectREFR_Events_UnregisterForHolotapePlay(v3);
}

// @f4 0x141327600  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:471
namespace ns_GameScript_InventoryEventHandler_ValidInventoryFilter {

extern "C" bool TESContainer_ContainerCanHoldType(uint32_t type);

class GameScript
{
public:
    class InventoryEventHandler
    {
    public:
        bool ValidInventoryFilter(TESForm const* apFilter);
    };
};

// src: PC_PDB_2019 0x141327600
bool GameScript::InventoryEventHandler::ValidInventoryFilter(TESForm const* apFilter)
{
    bool result = (apFilter == nullptr);
    if (!result)
    {
        uint32_t type = apFilter->cFormType;
        result = (type == 0x5e || type == 4 || type == 8 || TESContainer_ContainerCanHoldType(type) != false);
    }
    return result;
}
}   // namespace ns_GameScript_InventoryEventHandler_ValidInventoryFilter

// @f4 0x141328a50  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:718
namespace ns_GameScript_InventoryEventHandler_DumpEventInformationToLog {

typedef BSStringT<char, 64, FixedLengthMemoryManagementPol> IndentedPrefix;

extern "C" const char str_s_7[];

// src: PC_PDB_2019, string lifetime operations
extern "C" void BSFixedString_ctor(BSFixedString* string);
extern "C" void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString& source);
extern "C" void BSFixedString_dtor(BSFixedString* string);

namespace BSScript {
class Object;
class IVirtualMachine;

// src: PC_PDB_2019, cached error message interface
struct CachedErrorMessageDispatch;
extern "C" const CachedErrorMessageDispatch BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;

// src: PC_PDB_2019, cached error message lifetime operations
class ICachedErrorMessage {
public:
    const CachedErrorMessageDispatch* dispatch;
};
}

extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

namespace BSScript {
namespace Internal {
// src: reasoned name for the cached message that captures the line prefix
struct CachedPrefixMessage : ICachedErrorMessage {
    const char* const* capturedPrefix;
    BSFixedString cachedMessage;
};
}

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger;
}

extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger* logger, const BSScript::ICachedErrorMessage& message,
                    unsigned int severity);

class GameVM;
class HolotapeChatterEvent;
class HolotapePlayEvent;
class TESContainerChangedEvent;
class TESEquipEvent;


namespace GameScript {
class HandlePolicy;
namespace Internal { class InventoryFilter; }

// src: reasoned names for the inventory-filter map fields
struct InventoryFilterEntry {
    BSScript::Object* object;
    Internal::InventoryFilter* filter;
    InventoryFilterEntry* next;
};

struct InventoryFilterMap {
    uint64_t tableState;
    unsigned int sizeMask;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const InventoryFilterEntry* sentinel;
    void* allocator;
    InventoryFilterEntry* table;
};

// src: reasoned names for the visitor's captures and return values
enum VisitResult { Stop, Continue };

struct LogInventoryFilter {
    unsigned __int64 object;
    BSFixedString script;
    BSScript::ErrorLogger* logger;
    const IndentedPrefix* indentedPrefix;
};

// src: PC_PDB_2019 0x141328a50
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
public:
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject,
                                   const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

private:
    void* singletonState; // src: PC_PDB_2019, singleton base
    GameVM& rGameVM;
    HandlePolicy& rHandlePolicy;
    BSScript::IVirtualMachine* pVM;
    BSSpinLock InventoryFilterLock;
    InventoryFilterMap InventoryFilters;
};
}

extern "C" GameScript::VisitResult BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call(const GameScript::LogInventoryFilter* visitor,
                                     BSScript::Object* const& object,
                                     GameScript::Internal::InventoryFilter* const& filter);

// src: PC_PDB_2019 0x141328a50
void GameScript::InventoryEventHandler::DumpEventInformationToLog(
    const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
    BSScript::ErrorLogger& arLogger) const {
    IndentedPrefix indentedPrefix;
    indentedPrefix.SPrintF(str_s_7, apLinePrefix);

    const char* const linePrefix = apLinePrefix;
    BSScript::Internal::CachedPrefixMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.dispatch = &BSScript::BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;
    message.capturedPrefix = &linePrefix;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&arLogger, message, 0);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);

    BSSpinLock* lock = const_cast<BSSpinLock*>(&InventoryFilterLock);
    struct LockGuardState {
        BSSpinLock* lock;
    } guard = { lock };
    guard.lock->Lock();

    LogInventoryFilter logFilter;
    logFilter.object = aObject;
    BSFixedString_ctor_2(&logFilter.script, aScriptName);
    logFilter.logger = &arLogger;
    logFilter.indentedPrefix = &indentedPrefix;

    const InventoryFilterEntry* current = 0;
    const InventoryFilterEntry* scanEnd = 0;
    if (InventoryFilters.table) {
        current = InventoryFilters.table;
        scanEnd = InventoryFilters.table + InventoryFilters.capacity;
        // Q14: Keep the scan state separate from advancing the entry.
        bool advance = true;
        while (advance) {
            advance = current < scanEnd && !current->next;
            if (advance) {
                ++current;
            }
        }
    }

    const InventoryFilterEntry* const end =
        InventoryFilters.table ? InventoryFilters.table + InventoryFilters.capacity : 0;
    VisitResult result = Continue;
    while (current != end && result == Continue) {
        result = BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call(&logFilter, current->object, current->filter);
        do {
            ++current;
        } while (current < scanEnd && !current->next);
    }

    BSFixedString_dtor(&logFilter.script);
    if (guard.lock) {
        guard.lock->Unlock();
    }
}
}   // namespace ns_GameScript_InventoryEventHandler_DumpEventInformationToLog

// @f4 0x141328c00  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:41
namespace ns_SimpleFormPassesFilter {
class TESForm;
class BGSKeyword;
template <class T1, class T2> struct BSTTuple;

namespace BGSTypedFormValuePair
{
union SharedVal;
unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray, const TESForm* apForm);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;


enum ENUM_FORM_ID
{
    kKeywordType = 4,
    kComponentType = 8,
    kMiscObjectType = 0x23
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
};

class BGSKeyword : public TESForm
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);
};

class TESObjectREFR : public TESForm
{
public:
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    IKeywordFormBase keywordBase;
};

class TESObjectMISC : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t SoundTagComponent; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t cModel_pData; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t TextureName_pData; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t pPutdownSound; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150;
    FormValueArray* pFormValues;
};

// src: PC_PDB_2019 0x141328c00
bool SimpleFormPassesFilter(const TESForm& aBaseObjectToCheck, const TESObjectREFR* apRefrToCheck, const TESForm* apFormToCheckAgainst)
{
    bool bPasses = apFormToCheckAgainst != 0;
    if (bPasses)
    {
        if (aBaseObjectToCheck.iFormID == apFormToCheckAgainst->iFormID
            || (apRefrToCheck && apRefrToCheck->iFormID == apFormToCheckAgainst->iFormID))
        {
            bPasses = true;
        }
        else
        {
            bPasses = false;
            switch (apFormToCheckAgainst->GetFormType())
            {
            case kKeywordType:
                if (apRefrToCheck)
                {
                    bPasses = apRefrToCheck->keywordBase.HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                }
                if (!bPasses)
                {
                    const BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(&aBaseObjectToCheck);
                    if (pKeywords)
                    {
                        bPasses = pKeywords->HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                    }
                }
                break;
            case kComponentType:
                if (aBaseObjectToCheck.GetFormType() == kMiscObjectType)
                {
                    bPasses = BGSTypedFormValuePair::GetFormValue(static_cast<const TESObjectMISC&>(aBaseObjectToCheck).pFormValues, apFormToCheckAgainst) != 0;
                }
                break;
            default:
                break;
            }
        }
    }
    return bPasses;
}
}   // namespace ns_SimpleFormPassesFilter

// @f4 0x141328cf0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:105
namespace ns_FormPassesFilter {


bool SimpleFormPassesFilter_TESForm_TESObjectREFR(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst);
void BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(TESForm const* form, void** args);

namespace {
// src: PC_PDB_2019 0x141328cf0
bool FormPassesFilter(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst)
{
    bool bretVal = apFormToCheckAgainst == 0;
    if (bretVal || !apBaseObjectToCheck)
        return bretVal;
    if (apFormToCheckAgainst->cFormType == 0x5e)
    {
        void* args[3] = { &bretVal, &apBaseObjectToCheck, &apRefrToCheck };
        BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(apFormToCheckAgainst, args);
    }
    else
    {
        return SimpleFormPassesFilter_TESForm_TESObjectREFR(apBaseObjectToCheck, apRefrToCheck, apFormToCheckAgainst);
    }
    return bretVal;
}
}
}   // namespace ns_FormPassesFilter

// @f4 0x141328d80  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:117
namespace ns_BGSGameScriptInventoryEventHandler_lambda_e8f792d5_operator_call {
struct CompareContext
{
    uint8_t* result;
    struct Left
    {
        uint8_t* value;
    }* left;
    struct Right
    {
        uint8_t* value;
    }* right;
};

uint8_t SimpleFormPassesFilter_TESForm_TESObjectREFR(void* left, void* right);

bool BGSGameScriptInventoryEventHandler_lambda_e8f792d5_operator_call(CompareContext* context)
{
    uint8_t compared = SimpleFormPassesFilter_TESForm_TESObjectREFR(context->left->value, context->right->value);
    *context->result = compared;
    return *context->result == 0;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_e8f792d5_operator_call

// @f4 0x141328dc0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:164
namespace ns_GameScript_Internal_InventoryFilter_AddFilter {
// GameScript::Internal::InventoryFilter::AddFilter (0x141328dc0): adds a form's id (0 for none) to the filter set.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                entry_type* pFree = 0;
                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};


namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter : public BSIntrusiveRefCounted
        {
        public:
            void AddFilter(const TESForm* apFilterForm);

            BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> Filters;    // 08
        };
    }
}

// src: PC_PDB_2019 0x141328dc0
void GameScript::Internal::InventoryFilter::AddFilter(const TESForm* apFilterForm)
{
    if (apFilterForm)
    {
        const unsigned int uiFormID = apFilterForm->iFormID;
        Filters.Insert(uiFormID);
    }
    else
        Filters.Insert(0);
}
}   // namespace ns_GameScript_Internal_InventoryFilter_AddFilter

// @f4 0x141329080  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:174
namespace ns_GameScript_Internal_InventoryFilter_RemoveFilter {
struct FilterEntry
{
    uint32_t key;
    uint32_t unk04;
    FilterEntry* next;
};


struct InventoryFilter
{
    uint8_t unk00[0x14];
    uint32_t bucketCount;
    uint32_t count;
    uint8_t unk1c[4];
    FilterEntry* sentinel;
    uint8_t unk28[8];
    FilterEntry* table;
    void RemoveFilter(const TESForm* form);
};

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);

void InventoryFilter::RemoveFilter(const TESForm* form)
{
    uint32_t crc;
    if (form != 0) {
        uint32_t formId = form->iFormID;
        BSCRC32_GenerateCRC_2(crc, formId, 0);

        FilterEntry* table = this->table;
        if (table == 0)
            return;

        uint32_t index = (bucketCount - 1) & crc;
        FilterEntry* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry* empty = 0;
        FilterEntry* previous = empty;
        for (;;) {
            if (entry->key == formId)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry), nextEntry, sizeof(FilterEntry));
            (&nextEntry->next)[0] = empty;
        }
        (&count)[0]++;
    } else {
        BSCRC32_GenerateCRC_2(crc, 0, 0);

        FilterEntry* table = this->table;
        if (table == 0)
            return;

        uint32_t index = (bucketCount - 1) & crc;
        FilterEntry* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry* empty = 0;
        uint32_t key = (uint32_t)(uintptr_t)empty;
        FilterEntry* previous = empty;
        for (;;) {
            if (entry->key == key)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry), nextEntry, sizeof(FilterEntry));
            (&nextEntry->next)[0] = empty;
        }
        (&count)[0]++;
    }
}
}   // namespace ns_GameScript_Internal_InventoryFilter_RemoveFilter

// @f4 0x1413291c0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:186
namespace ns_GameScript_Internal_InventoryFilter_PassesFilter {
class TESForm;
class TESObjectREFR;

// BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct FilterEntry
{
    unsigned int uiFormID;
    FilterEntry* pNext;
};

// BSTScatterTable<unsigned int, unsigned int, ...> holding the filter's form IDs  // src: PDB 1.10.155
struct FilterSet
{
    char pad00[0x0C];
    unsigned int uiSize;     // +0x0C
    char pad10[0x18];
    FilterEntry* pTable;     // +0x28
};

// Arguments the visitor lambda works on.
struct FilterMatcher
{
    bool* pbfound;
    const TESForm** ppBaseObject;
    const TESObjectREFR** ppRefr;
};

extern int BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(FilterMatcher* matcher, unsigned int uiFormID);

namespace GameScript
{
namespace Internal
{
class InventoryFilter
{
public:
    bool PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const;

private:
    char pad00[0x08];        // BSIntrusiveRefCounted base  // src: PDB 1.10.155
    FilterSet Filters;       // +0x08  // src: PDB 1.10.155
};
}
}

// src: PC_PDB_2019 0x1413291c0
bool GameScript::Internal::InventoryFilter::PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const
{
    bool bfound = false;
    if (apBaseObject == nullptr && apRefr == nullptr)
        return false;

    FilterMatcher matcher;
    matcher.pbfound = &bfound;
    matcher.ppBaseObject = &apBaseObject;
    matcher.ppRefr = &apRefr;

    FilterEntry* pTable = Filters.pTable;
    FilterEntry* pEnd = nullptr;
    FilterEntry* pCurr = nullptr;
    FilterEntry* pLast = nullptr;

    if (pTable != nullptr)
    {
        pCurr = Filters.pTable;
        pLast = &pTable[Filters.uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false)
            ++pCurr;
    }

    if (Filters.pTable != nullptr)
        pEnd = &pTable[Filters.uiSize];

    int iResult = 1;
    if (pCurr != pEnd)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(&matcher, pCurr->uiFormID);
            do
                ++pCurr;
            while (pCurr < pLast && pCurr->pNext == nullptr);
        } while (pCurr != pEnd);
        return bfound;
    }

    return false;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_PassesFilter

// @f4 0x1413292c0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:204
namespace ns_GameScript_Internal_InventoryFilter_Save {

namespace BSStorageDefs
{
    struct StreamBuffer
    {
        uint64_t Capacity;
        void* Buffer;
        uint8_t* pHead;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage() {}
    virtual uint64_t GetSize() = 0;
    virtual uint64_t GetPosition() = 0;
    virtual uint32_t Seek(int64_t offset, uint32_t mode) = 0;
    virtual uint32_t Read(uint64_t size, uint8_t* data) = 0;
    virtual uint32_t Write(uint64_t size, const uint8_t* data) = 0;

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, uint64_t size);


struct FilterSet
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    ScatterEntry* pTable;
};

namespace GameScript
{
namespace Internal
{

class InventoryFilter : public BSIntrusiveRefCounted
{
public:
    uint8_t pad08[8];
    FilterSet Filters;

    bool Save(BSStorage& arStorage) const;
};

}
}

struct WriteFunctor
{
    bool* bretVal;
    BSStorage* arStorage;
};

union WriteSlot
{
    uint32_t count;
    WriteFunctor* functor;
};

void BSTScatterTableBase_ForEachImpl_lambda_1db04ca2(const FilterSet* filters, WriteSlot* slot);

// src: PC_PDB_2019 0x1413292c0
bool GameScript::Internal::InventoryFilter::Save(BSStorage& arStorage) const
{
    const FilterSet* filters = &Filters;
    WriteSlot slot;
    slot.count = filters->uiSize - filters->uiFree;

    uint32_t errorCode;
    if (arStorage.UseStreamBuffer && arStorage.upStreamBuffer)
    {
        errorCode = BSStorage_PrepareStreamBuffer(&arStorage, 4);
        if (errorCode == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = arStorage.upStreamBuffer;
            *reinterpret_cast<uint32_t*>(buffer->pHead) = slot.count;
            buffer->pHead += 4;
        }
    }
    else
    {
        errorCode = arStorage.Write(4, reinterpret_cast<const uint8_t*>(&slot.count));
    }

    bool bretVal = (errorCode == 0);
    if (bretVal)
    {
        WriteFunctor writeFunctor;
        writeFunctor.bretVal = &bretVal;
        writeFunctor.arStorage = &arStorage;
        slot.functor = &writeFunctor;
        BSTScatterTableBase_ForEachImpl_lambda_1db04ca2(filters, &slot);
    }
    return bretVal;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_Save

// @f4 0x141329370  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:236
namespace ns_GameScript_Internal_InventoryFilter_SaveEmpty {
struct StreamBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class BSStorage
{
public:
    virtual void unknown000();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    StreamBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

int BSStorage_PrepareStreamBuffer(BSStorage* object, int count);

bool GameScript_Internal_InventoryFilter_SaveEmpty(BSStorage& object)
{
    int value = 0;
    if (object.UseStreamBuffer == 0 || object.upStreamBuffer == 0)
        return object.Write(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(&object, 4);
    if (result == 0)
    {
        StreamBuffer* buffer = object.upStreamBuffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_SaveEmpty

// @f4 0x1413293f0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:246
namespace ns_GameScript_Internal_InventoryFilter_Load {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void _01();
    virtual void _02();
    virtual void _03();
    virtual int Read(uint64_t aSize, void* apBuffer) const;
};

namespace GameScript {
    bool ReadFormIDFromSave(const BSStorage& arStorage, uint32_t& arFormID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aValue, uint32_t aSeed);
}

template <typename K> struct BSTScatterTableDefaultHashPolicy {};
template <typename K, typename V, typename Policy>
struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* next;
};
template <typename K, typename V, typename Policy, typename Hash, typename Alloc, uint32_t N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy> SetEntry;

template <typename Traits>
class BSTScatterTableBase {
public:
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    SetEntry* sentinel;
    uint64_t pad18;
    SetEntry* entries;

    static __forceinline uint32_t Hash(const uint32_t& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

    static __forceinline void Construct(SetEntry* e, const uint32_t& k, SetEntry* n) {
        e->key = k;
        e->next = n;
    }

    __forceinline SetEntry* GetFreeEntry(SetEntry* table) {
        SetEntry* result = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (capacity - 1);
                SetEntry* cand = &table[lastFree];
                if (!cand->next) {
                    result = cand;
                }
            } while (!result);
            --freeCount;
        }
        return result;
    }

    __forceinline bool SetAt(SetEntry* table, uint32_t hash, const uint32_t& key) {
        if (!table) {
            return false;
        }
        uint32_t mask = capacity - 1;
        SetEntry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, sentinel);
            --freeCount;
            return true;
        }
        SetEntry* cur = entry;
        do {
            if (cur->key == key) {
                return true;
            }
            cur = cur->next;
        } while (cur != sentinel);

        SetEntry* freeEntry = GetFreeEntry(table);
        if (!freeEntry) {
            return false;
        }

        SetEntry* home = &table[Hash(entry->key) & (capacity - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            SetEntry* prev = home;
            while (prev->next != entry) {
                prev = prev->next;
            }
            memcpy_s(freeEntry, sizeof(SetEntry), entry, sizeof(SetEntry));
            prev->next = freeEntry;
            Construct(entry, key, sentinel);
        }
        return true;
    }

    __forceinline void Insert(const uint32_t& key) {
        uint32_t hash = Hash(key);
        while (!SetAt(entries, hash, key)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    uint32_t,
    uint32_t,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<uint32_t>,
    BSTScatterTableHeapAllocator<SetEntry>,
    8> FormSetTraits;

struct InventoryFilter {
    uint8_t pad00[0x10];
    BSTScatterTableBase<FormSetTraits> set;
    bool Load(const BSStorage& storage, uint16_t version);
};

static __forceinline bool ReadCount(const BSStorage& storage, uint32_t& count) {
    __declspec(align(8)) uint32_t raw;
    int err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    return err == 0;
}

bool InventoryFilter::Load(const BSStorage& aStorage, uint16_t ausLoadVersion) {
    uint32_t count2 = 0;
    uint32_t count1 = 0;
    bool ok = ReadCount(aStorage, count1);
    if (ok && ausLoadVersion < 2) {
        ok = ReadCount(aStorage, count2);
    }
    uint32_t uiformID = 0;
    for (uint32_t i = 0; ok && i < count1; ++i) {
        ok = GameScript::ReadFormIDFromSave(aStorage, uiformID);
        if (ok) {
            set.Insert(uiformID);
        }
    }
    if (ok && ausLoadVersion < 2) {
        for (uint32_t i = 0; ok && i < count2; ++i) {
            ok = GameScript::ReadFormIDFromSave(aStorage, uiformID);
            if (ok) {
                set.Insert(uiformID);
            }
        }
    }
    return ok;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_Load

// @f4 0x1413297a0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:280
namespace ns_GameScript_Internal_InventoryFilter_DumpEventInformationToLog {
struct InventoryFilter
{
    uint8_t m_auGap00[0x10];
    void DumpEventInformationToLog(void* apLinePrefix, void* arLogger);
};

struct Capture
{
    void*  m_pA3;
    void** m_ppA2;
};

extern "C" void BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27(void* ctx, Capture** ppCapture);

void InventoryFilter::DumpEventInformationToLog(void* apLinePrefix, void* arLogger)
{
    Capture cap;
    cap.m_pA3 = arLogger;
    cap.m_ppA2 = &apLinePrefix;

    Capture* pCap = &cap;
    BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27((char*)this + 0x10, &pCap);
}
}   // namespace ns_GameScript_Internal_InventoryFilter_DumpEventInformationToLog

// @f4 0x141329800  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:191
namespace ns_BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call {
struct EvalNode
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct EvalContext
{
    bool* status;
    void** left;
    void** right;
};

EvalNode* TESForm_GetFormByNumericID(int type);
void BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(EvalNode* node, void** args);
bool SimpleFormPassesFilter_TESForm_TESObjectREFR(void* left, void* right);

bool BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(EvalContext* context, int auiFormID)
{
    EvalNode* node = TESForm_GetFormByNumericID(auiFormID);
    void* rightValue = *context->right;
    void* leftValue = *context->left;
    bool failed = node == 0;

    if (!failed && leftValue != 0)
    {
        if (node->unk1a == 0x5e)
        {
            void* args[3];
            args[0] = &failed;
            args[1] = &leftValue;
            args[2] = &rightValue;
            BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(node, args);
        }
        else
        {
            failed = SimpleFormPassesFilter_TESForm_TESObjectREFR(leftValue, rightValue);
        }
    }

    *context->status = failed;
    return *context->status == 0;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call

// @f4 0x1413298c0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:210
bool GameScript_WriteFormIDToSave(void* arg);

struct PendingState {
    char* active;
    void* owner;
};

int BGSGameScriptInventoryEventHandler_lambda_1db04ca2_operator_call(PendingState* self)
{
    int value = (*self->active != 0) && GameScript_WriteFormIDToSave(self->owner);
    *self->active = (char)value;
    return *self->active != 0;
}

// @f4 0x1413299e0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:285
namespace ns_BGSGameScriptInventoryEventHandler_lambda_5eb4f15b_operator_call {
int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(uint8_t *, char *, uint64_t, char *, uint32_t, ...);
uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void BGSGameScriptInventoryEventHandler_lambda_5eb4f15b_operator_call(uint64_t *self,uint8_t *arMessage)
{
    int64_t *v1;
    char *v2;
    uint32_t v3;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } buffer;

    v1 = (int64_t *)self[1];
    buffer.f1 = (char *)0x0;
    v3 = 0;
    buffer.f2 = 0;
    if (v1 != (int64_t *)0x0) {
        v3 = *(uint32_t *)((int64_t)v1 + 0x14);
        v2 = (char *)(*(uint64_t (**)(int64_t *))(*v1 + 0x1d0))(v1);
    }
    else {
        v2 = "<null form>";
    }
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(buffer.f0,"%s%s (%08X)",*self,v2,v3);
    v2 = "";
    if (buffer.f1 != (char *)0x0) {
        v2 = buffer.f1;
    }
    BSFixedString_operator_shl(arMessage,v2);
    return;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_5eb4f15b_operator_call

// @f4 0x141329aa0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:348
namespace ns_BGSGameScriptInventoryEventHandler_lambda_131d4fd0_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer {
        uint64_t unk00;
        uint64_t SaveGame;
        uint8_t* pCurrent;

        template <typename T>
        void Write(const T& arVal)
        {
            *reinterpret_cast<T*>(pCurrent) = arVal;
            pCurrent += sizeof(T);
        }
    };
}

class BSStorage {
public:
    virtual void unk00() = 0;
    virtual void GetSize() = 0;
    virtual void GetPosition() = 0;
    virtual void Seek() = 0;
    virtual void Read() = 0;
    virtual BSStorageDefs::ErrorCode Write(uint32_t auiSize, const void* apData) = 0;

    template <typename T>
    BSStorageDefs::ErrorCode WriteValue(const T& arVal)
    {
        if (bUseStreamBuffer && pStreamBuffer) {
            BSStorageDefs::ErrorCode eErr = PrepareStreamBuffer(sizeof(T));
            if (eErr != BSStorageDefs::kNone)
                return eErr;
            pStreamBuffer->Write(arVal);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), &arVal);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiSize);

public:
    uint64_t unk08_data;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool bUseStreamBuffer;
};

namespace GameScript {
namespace Internal {
    class InventoryFilter {
    public:
        bool Save(BSStorage& arStorage) const;
        static bool SaveEmpty(BSStorage& arStorage);
    };
}
}

class IVMSaveLoadInterface {
public:
    virtual void unk00() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void MarkSaveInvalid() = 0;
    virtual void GetSaveGameVersion() = 0;
    virtual void CleanupSave() = 0;
    virtual void CleanupLoad() = 0;
    virtual void DropAllRunningData() = 0;
    virtual uint64_t GetHandle(const void* apObject) const = 0;
};

struct lambda_131d4fd078bb4d82eb8320ba562fe43d {
    bool& rbSuccess;
    BSStorage& rStorage;
    const IVMSaveLoadInterface* pHandlePolicy;

    BSContainer::ForEachResult operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const;
};

// src: PC_PDB_2019 0x141329aa0
BSContainer::ForEachResult lambda_131d4fd078bb4d82eb8320ba562fe43d::operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const
{
    rbSuccess = rbSuccess && (rStorage.WriteValue(pHandlePolicy->GetHandle(apObject)) == BSStorageDefs::kNone);
    if (apFilter) {
        rbSuccess = rbSuccess && apFilter->Save(rStorage);
    } else {
        rbSuccess = rbSuccess && GameScript::Internal::InventoryFilter::SaveEmpty(rStorage);
    }
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_131d4fd0_operator_call

// @f4 0x141329bb0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:414
extern "C" {
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_7[];
    extern const char str_empty[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct FmtBuf {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    FmtBuf() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : str_empty; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    FmtBuf b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_Object_with_save_ID_0x_016I64X_is_missin_7, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}

// @f4 0x141329c30  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:523
namespace ns_BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(TESObjectREFR* apRef, void* apVM) throw();

struct Holder { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct LocalLambda
{
    TESObjectREFR*& rpFirst;
    Holder& rHolder;
    TESObjectREFR*& rpSecond;

    bool BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool LocalLambda::BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call

// @f4 0x14132a090  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:600
namespace ns_BGSGameScriptInventoryEventHandler_lambda_0bc23d5b_operator_call {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(TESObjectREFR* apRef, void* apVM) throw();
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler(TESObjectREFR* apRef, void* apVM) throw();

struct Holder { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct LocalLambda
{
    TESObjectREFR*& rpFirst;
    Holder& rHolder;
    TESObjectREFR*& rpSecond;

    bool BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool LocalLambda::BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_0bc23d5b_operator_call

// @f4 0x14132a1c0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:643
namespace ns_BGSGameScriptInventoryEventHandler_lambda_ce7b2ef8_operator_call {
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kString = 2, kFloat = 4 };
    TypeInfo(RawType t) { data.bits = 0; data.raw = t; }
    RawType GetRawType() const;
    union {
        RawType raw;
        uint64_t bits;
    } data;
};

class Variable {
public:
    Variable(const TypeInfo& t) : type(t), data(0) {}
    void ReplaceWith(Variable& other) {
        std::swap(other.type, type);
        std::swap(other.data, data);
        other.Cleanup();
    }
    void FromString(const BSFixedString& value);
    void FromFloat(float f) {
        if (type.GetRawType() == TypeInfo::kFloat)
            data = *(uint32_t*)&f;
    }
private:
    void Cleanup();
    TypeInfo type;
    uint64_t data;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->QBuffer())[index];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct HolotapeChatterEvent {
    TESObjectREFR* source;
    BSFixedString chatter;
    float time;
};

class ThreadMemoryContext {
public:
    explicit ThreadMemoryContext(uint32_t context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const {
        etMemContextS = previousContext;
    }
private:
    uint32_t previousContext;
};

struct HolotapeChatterCallback {
    bool BGSGameScriptInventoryEventHandler_lambda_ce7b2ef8_operator_call(BSScrapArray<BSScript::Variable>& arArgs) const;
    const HolotapeChatterEvent* event;
};

// src: PC_PDB_2019 0x14132a1c0 (lambda operator() in BGSGameScriptInventoryEventHandler.cpp)
bool HolotapeChatterCallback::BGSGameScriptInventoryEventHandler_lambda_ce7b2ef8_operator_call(BSScrapArray<BSScript::Variable>& arArgs) const {
    ThreadMemoryContext ctx(18);
    arArgs.SetSize(2);
    {
        BSScript::Variable argument(BSScript::TypeInfo::kString);
        argument.FromString(event->chatter);
        arArgs[0].ReplaceWith(argument);
    }
    {
        const float time = event->time;
        BSScript::Variable argument(BSScript::TypeInfo::kFloat);
        argument.FromFloat(time);
        arArgs[1].ReplaceWith(argument);
    }
    ctx.Restore();
    return true;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_ce7b2ef8_operator_call

// @f4 0x14132a320  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:724
namespace ns_BGSGameScriptInventoryEventHandler_lambda_4e0beadb_operator_call {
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
void BGSGameScriptInventoryEventHandler_lambda_4e0beadb_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sInventory Filters:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_4e0beadb_operator_call

// @f4 0x14132a380  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:751
namespace ns_BGSGameScriptInventoryEventHandler_lambda_cfa19c96_ctor {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BGSGameScriptInventoryEventHandler_lambda_cfa19c96_ctor(uint64_t self, uint64_t _AObject, uint64_t _AScriptName, uint64_t _ArLogger, uint64_t _IndentedPrefix)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(_AObject);
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = value1;
    BSFixedString_ctor_2((self + 8), _AScriptName);
    *reinterpret_cast<uint64_t*>(self + 0x10) = _ArLogger;
    *reinterpret_cast<uint64_t*>(self + 0x18) = _IndentedPrefix;
    return self;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_cfa19c96_ctor

// @f4 0x14132a3d0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:732
namespace ns_BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call {
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Output {
    Target* target;
};

struct Info {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Context {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    Info* unk18;
};

struct Message {
    void* function;
};

struct FixedString {
    void* data;
    uint32_t length;
};

struct Slots {
    void* first;
    void* second;
};

struct CachedError {
    void* vtable;
    Slots* args;
};

struct MessageData {
    uint64_t unk00;
    uint64_t Menu_pData;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pResultKW;
    uint64_t apIncludeList;
    uint64_t apExcludeList;
    uint64_t pHighlightLoc;
    FixedString name;
};

extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
extern uint8_t str_empty;
extern uint8_t str_s_7;

void* BSScript_Object_GetHandle(void* function);
int BSFixedString_QLength(uint64_t* guard);
bool BSScript_IsTypeOrParentType(uint64_t* guard, void* function);
void BSScript_ICachedErrorMessage_ctor(CachedError* error);
void BSFixedString_ctor(FixedString* string);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* object, CachedError* error, int flags);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedError* error);
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(MessageData* data, void* format, void* name);
void BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27(void* target, Slots** indirect);
}

int BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call(Context* context, Message* message, Output* aspFilter)
{
    if (message->function != 0 && BSScript_Object_GetHandle(message->function) == context->unk00 &&
        (!BSFixedString_QLength(&context->unk08) || BSScript_IsTypeOrParentType(&context->unk08, message->function)))
    {

    Slots slots;
    slots.first = context->unk18;
    slots.second = message;
    void* object = context->unk10;

    CachedError error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
    error.args = &slots;

    FixedString formatted;
    BSFixedString_ctor(&formatted);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(object, &error, 0);
    BSFixedString_dtor(&formatted);
    BSScript_ICachedErrorMessage_dtor(&error);

    void* fallback = &str_empty;
    MessageData filterPrefix;
    filterPrefix.name.data = 0;
    filterPrefix.name.length = 0;

    void* name = fallback;
    if (context->unk18->unk40 != 0)
        name = context->unk18->unk40;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&filterPrefix, &str_s_7, name);

    if (filterPrefix.name.data != 0)
        fallback = filterPrefix.name.data;

    slots.first = context->unk10;
    void* finalName = fallback;
    slots.second = &finalName;
    Slots* indirect = &slots;
    BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27(&aspFilter->target->unk10, &indirect);

    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call

// @f4 0x14132a570  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:736
namespace ns_BGSGameScriptInventoryEventHandler_lambda_93e4c1ed_operator_call {
// The game's interned string type; its assignment operator is out of line.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* rhs);
};

extern const char str_empty; // empty fallback string

extern void BSScript_Object_CastToString(void* source, char* buffer, uint32_t length, int flags);
extern void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* self, const char* format, ...);

struct NameHolder
{
    uint8_t pad00[0x40];
    const char* name; // +0x40
};

struct DataHolder
{
    void* value; // +0x00
};

class InventoryRef
{
public:
    NameHolder* nameHolder; // +0x00
    DataHolder* dataHolder; // +0x08
};

// Fixed-capacity text builder the engine's formatting helper writes through.
struct TextBuffer
{
    char buffer[0x400];   // +0x000
    const char* data;     // +0x400
    uint32_t length;      // +0x408

    TextBuffer() : data(0), length(0) {}

    const char* c_str() const { return data ? data : &str_empty; }
};

BSFixedString& BGSGameScriptInventoryEventHandler_lambda_93e4c1ed_operator_call(InventoryRef* self, BSFixedString& arMessage)
{
    char objectString[0x400];

    BSScript_Object_CastToString(self->dataHolder->value, objectString, 0x400, 0);

    TextBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%s%s contains inventory filters:",
                  self->nameHolder->name ? self->nameHolder->name : &str_empty,
                  objectString);

    return arMessage = buffer.c_str();
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_93e4c1ed_operator_call

// @f4 0x14132a630  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptInventoryEventHandler_lambda_06971695_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptInventoryEventHandler_lambda_06971695_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_06971695_operator_call

// @f4 0x14132a6b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptInventoryEventHandler_lambda_d1a4e331_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptInventoryEventHandler_lambda_d1a4e331_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_d1a4e331_operator_call

// @f4 0x14132a720  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler {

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

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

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
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(const void* form, IVirtualMachine* arVM)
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
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler

// @f4 0x14132aba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryEventHandler_lambda_9d351c54_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptInventoryEventHandler_lambda_9d351c54_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_9d351c54_operator_call

// @f4 0x14132abf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryEventHandler_lambda_9d351c54_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptInventoryEventHandler_lambda_9d351c54_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_9d351c54_helper_func_cdecl

// @f4 0x14132ac70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryEventHandler_lambda_36e9de4b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptInventoryEventHandler_lambda_36e9de4b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_36e9de4b_operator_call

// @f4 0x14132ac90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptInventoryEventHandler_lambda_36e9de4b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptInventoryEventHandler_lambda_36e9de4b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptInventoryEventHandler_lambda_36e9de4b_helper_func_cdecl

// @f4 0x14132acc0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler {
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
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
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler

// @f4 0x14132ad90  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler {

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct Object {
    void* unk00;          // 00
    NiObjectNET* pType;  // 08
};

struct Owner {
    Object* data;  // 00
};

struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct IVirtualMachine : Registry {
    virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType();
    virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes(); virtual void UnkB0(); virtual void UnkB8(); virtual void CreateStruct();
    virtual void UnkC8(); virtual void UnkD0(); virtual void BindNativeMethod(); virtual void UnkE0();
    virtual void UnkE8(); virtual void ForEachBoundObject(); virtual void FindBoundObject(); virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue(); virtual void GetPropertyValue();
    virtual void Unk128(); virtual void Unk130(); virtual void HandleImplementsEvent(); virtual void AddEventRelay();
    virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
    virtual void Unk168(); virtual void Unk170(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent(); virtual void GetErrorLogger(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler(Owner* owner, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->pType) {
        object = owner->data->pType;
        _InterlockedIncrement(&object->refCount);
    }
    if (arVM->Lookup(&object->name, &index)) {
        void* item = akHandlePolicy->Find(0, akCObj);
        if (akHandlePolicy->IsValidIndex(index, item) || item == akHandlePolicy->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler

// @f4 0x14132b890  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_Bind {
struct Params {
    uint64_t v0, v1, v2, v3, v4;
    Params() {}
    Params(const Params& o) : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4) {}
};
extern "C" void std_Func_class_Do_alloc_TESObjectREFR(void* self, Params params, bool* result);
void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_Bind(void* self, Params aFunc)
{
    bool result;
    std_Func_class_Do_alloc_TESObjectREFR(self, aFunc, &result);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_Bind

// @f4 0x14132b910  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_Bind {
void std_Func_class_Do_alloc_TESObjectREFR(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_Bind(char* self, char* arg1, char* _Ax, char* _Func)
{
    uint64_t out1;
    std_Func_class_Do_alloc_TESObjectREFR(self, _Func, &out1);
    return self;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_Bind

// @f4 0x14132b9a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const ScatterTableKey* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter

// @f4 0x14132bc70  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_Bind {
// src: reasoned name. Copies a five-word descriptor then registers it.
void std_Func_class_Do_alloc_TESObjectREFR(void* self, const void* descriptor, void** resultOut);

struct Descriptor
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

void* BSCore_CreateThreadScrapFunction_Bind(void* self, const Descriptor* arFunctor)
{
    Descriptor copy = *arFunctor;
    void* result;
    std_Func_class_Do_alloc_TESObjectREFR(self, &copy, &result);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_Bind

// @f4 0x14132bd70  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_lambda_1db04ca2 {
void BSTScatterTableBase_ForEachImpl_lambda_1db04ca2(void* self, void** value);

void BSTSetBase_ForEach_lambda_1db04ca2(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_1db04ca2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_1db04ca2

// @f4 0x14132bd90  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_8d8b4e27 {
void BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27(void* self, void** value);

void BSTSetBase_ForEach_lambda_8d8b4e27(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_8d8b4e27

// @f4 0x14132bdc0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_eef4d553 {
extern "C" uint32_t BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(void* visitor, uint32_t key);

struct Entry {
    uint32_t key;
    uint32_t padKey;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(arFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_eef4d553

// @f4 0x14132be60  shared/tesforms/gameplay/BGSListForm.h:130
namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5 {
struct IndexBuffer {
    uint32_t* values;
    uint64_t unk08;
    uint32_t count;
};

struct BGSListForm {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    void** ArrayOfForms_pBuffer;
    uint64_t unk28;
    uint32_t ArrayOfForms_iSize;
    IndexBuffer* pScriptAddedTempFormA;
};

struct State {
    uint8_t* result;
    void** first;
    void** second;
};

uint8_t SimpleFormPassesFilter_TESForm_TESObjectREFR(void* a, void* b);
void* TESForm_GetFormByNumericID(uint32_t index);

void BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(BGSListForm* source, State* arFunc)
{
    int ok = 1;
    uint32_t i = 0;

    for (; i < source->ArrayOfForms_iSize && ok == 1; ++i) {
        void* item = source->ArrayOfForms_pBuffer[i];
        void** second = arFunc->second;
        void** first = arFunc->first;
        *arFunc->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(SimpleFormPassesFilter_TESForm_TESObjectREFR)(*first, *second, item);
        ok = (*arFunc->result == 0);
    }

    if (source->pScriptAddedTempFormA && ok == 1) {
        for (i = 0; i < source->pScriptAddedTempFormA->count && ok == 1; ++i) {
            void* item = TESForm_GetFormByNumericID(source->pScriptAddedTempFormA->values[i]);
            void** second = arFunc->second;
            void** first = arFunc->first;
            *arFunc->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(SimpleFormPassesFilter_TESForm_TESObjectREFR)(*first, *second, item);
            ok = (*arFunc->result == 0);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5

// @f4 0x14132bf20  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_131d4fd0 {
int BGSGameScriptInventoryEventHandler_lambda_131d4fd0_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_131d4fd0(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSGameScriptInventoryEventHandler_lambda_131d4fd0_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_131d4fd0

// @f4 0x14132bfc0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfa19c96 {
// BSTScatterTableEntry  // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    void* key;
    void* value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableBase  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char pad0[4];
    unsigned int uiSize;
    char pad8[24];
    BSTScatterTableEntry* pTable;
    void ForEachImpl(const void* aFunctor);
};

// <lambda_cfa19c96500b466a7c679b8b487a537f>::operator()  // src: PDB 1.10.155
int BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call(const void* aFunctor, const void* apKey, void* apValue);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase::ForEachImpl(const void* aFunctor)
{
    BSTScatterTableEntry* pTable = this->pTable;
    BSTScatterTableEntry* pEnd = nullptr;
    BSTScatterTableEntry* pCurr = nullptr;
    BSTScatterTableEntry* pLast = nullptr;

    if (pTable != nullptr) {
        pCurr = this->pTable;
        pLast = &pTable[uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false) {
            ++pCurr;
        }
    }

    if (this->pTable != nullptr) {
        pEnd = &pTable[uiSize];
    }

    int result = 1;
    while (pCurr != pEnd) {
        if (result != 1) {
            break;
        }
        result = BGSGameScriptInventoryEventHandler_lambda_cfa19c96_operator_call(aFunctor, pCurr, &pCurr->value);
        do {
            ++pCurr;
        } while (pCurr < pLast && pCurr->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfa19c96

// @f4 0x14132c060  bscore/BSTScatterTable.h:1505
// src: PC_PDB_2019 0x14132c060
//
// Iteration over the set of form IDs whose inventory event could not be handled. The table is a
// scatter table of 16-byte entries; empty slots are marked by a null link field. For every live
// entry the form is resolved and a cached error message naming that form is posted.

extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable[];                  // cached-error-message vftable
extern "C" void BSScript_ICachedErrorMessage_ctor(void* apMessage);   // BSScript::ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* apMessage);   // BSScript::ICachedErrorMessage dtor
extern "C" void BSFixedString_ctor(void* apString);    // BSFixedString ctor
extern "C" void BSFixedString_dtor(void* apString);    // BSFixedString dtor
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* apLogger, void const* apMessage, bool abError);


struct InventoryTableEntry {
    unsigned int key;
    unsigned int value;
    void* next;
};

class InventoryFormSetTable {
public:
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    InventoryTableEntry* pTable;
};

static_assert(sizeof(InventoryTableEntry) == 16, "entry stride");
static_assert(sizeof(InventoryFormSetTable) == 40, "table layout");

// State the shim functor closes over.
struct InventoryErrorSource {
    void* m_logger;
    BSFixedString* m_text;
};

// The functor's captured values: the message text and the offending form.
struct InventoryErrorValues {
    void* m_text;
    TESForm* m_form;
};

// A cached error message: vtable, the values it formats with, and the output string.
struct CachedInventoryErrorMessage {
    void const* m_vtable;
    InventoryErrorValues const* m_values;
    BSFixedString m_msg;
};

struct InventoryEventForEachFunctor {
    InventoryErrorSource* m_source;
};

void BSTScatterTableBase_ForEachImpl_lambda_8d8b4e27(InventoryFormSetTable const* self, InventoryEventForEachFunctor const* aFunctor)
{
    InventoryTableEntry* p = 0;
    InventoryTableEntry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    InventoryTableEntry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    if (p == end2)
        return;

    do {
        void* pSrcLog = aFunctor->m_source;
        TESForm* pForm = TESForm::GetFormByNumericID(p->key);
        void* pText = ((void**)pSrcLog)[1];
        void* pTextData = *(void**)pText;
        pSrcLog = *(void**)pSrcLog;

        InventoryErrorValues kValues;
        kValues.m_text = pTextData;
        kValues.m_form = pForm;

        CachedInventoryErrorMessage kCached;
        BSScript_ICachedErrorMessage_ctor(&kCached);
        kCached.m_values = &kValues;
        kCached.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;
        BSFixedString_ctor(&kCached.m_msg);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(pSrcLog, &kCached, false);
        BSFixedString_dtor(&kCached.m_msg);
        BSScript_ICachedErrorMessage_dtor(&kCached);

        do { p += 1; } while (p < end1 && p->next == 0);
    } while (p != end2);
}

// @f4 0x14132c170  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_eef4d553 {
extern "C" uint32_t BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(void* visitor, uint32_t key);

struct Entry {
    uint32_t key;
    uint32_t padKey;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void** aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BGSGameScriptInventoryEventHandler_lambda_eef4d553_operator_call(*aFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_eef4d553

// @f4 0x14132c210  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1db04ca2 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)

namespace GameScript {
// GameScript::WriteFormIDToSave  // src: modding community (Buffout 4 PDB)
bool WriteFormIDToSave(BSStorage& storage, uint32_t formID);
}

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_1db04ca2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1db04ca2823299075effd8511c5ece2a_: writes each form id until one fails (its type has no name in C++).
struct WriteFormIDs {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        ok = ok && GameScript::WriteFormIDToSave(storage, formID);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
};

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(uint32_t& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::BSTScatterTableBase_ForEachImpl_lambda_1db04ca2<SetForEachShimFunctor<WriteFormIDs>>(SetForEachShimFunctor<WriteFormIDs>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1db04ca2

// @f4 0x14132c2e0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler {
void BSTSmartPointer_operator_assign_InventoryFilter(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_InventoryFilter(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler

// @f4 0x14132c350  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_InventoryFilter {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_InventoryFilter(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_InventoryFilter

// @f4 0x14132c410  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_4e0beadb {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_4e0beadb(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4e0beadb

// @f4 0x14132c490  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_5eb4f15b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_5eb4f15b(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5eb4f15b

// @f4 0x14132c510  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_93e4c1ed {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_93e4c1ed(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_93e4c1ed

// @f4 0x14132c590  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ded7290a {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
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
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ded7290a

// @f4 0x14132c610  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler {
// BSScript::Object: only its reference-count increment is used here.
struct Object {
    void BSScript_Object_IncRef() throw();   // BSScript::Object::IncRef
};

// The key: BSTSmartPointer<BSScript::Object>.
struct FixedStr {
    Object* pData;
    __forceinline FixedStr(const FixedStr& o) : pData(o.pData) {
        if (o.pData) { o.pData->BSScript_Object_IncRef(); }
    }
};

// GameScript::Internal::InventoryFilter: an intrusive count, then a set at +0x10 that its destructor tears down.
struct InventoryFilter {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(uint64_t* m);   // the filter set's BSTScatterTableBase destructor
}

struct SmartPtr {
    InventoryFilter* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        InventoryFilter* old = ptr;
        InventoryFilter* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&old->member10);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_InventoryFilter(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_InventoryFilter(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14132c610 (sibling 0x14016e920 is the BSFixedString-keyed table)
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_InventoryFilter(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_InventoryFilter(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_InventoryFilter(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler

// @f4 0x14132c7e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandle {
void BSTScatterTableBase_Rehash_InventoryFilter(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandle(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_InventoryFilter(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandle

// @f4 0x14132c8c0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_0bc23d5b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0bc23d5b;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_0bc23d5b), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_0bc23d5b

// @f4 0x14132c960  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_3786e970 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3786e970;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_3786e970), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_3786e970

// @f4 0x14132ca00  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_ce7b2ef8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ce7b2ef8;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_ce7b2ef8 {
    explicit ScriptArrayCallbackImpl_ce7b2ef8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_ce7b2ef8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_ce7b2ef8_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_ce7b2ef8));
    function->impl = new (block) ScriptArrayCallbackImpl_ce7b2ef8(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_ce7b2ef8

// @f4 0x14132caa0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_fde5815b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_fde5815b;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_fde5815b), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_fde5815b

// @f4 0x14132cb40  VC/functional:515
namespace ns_std_Func_class_Do_alloc_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_lambda_ffd3f523[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct BSTThreadScrapSTLAllocator {
    BSTThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventBinding {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
};

struct InventoryEventImpl {
    const void* vtable;
    InventoryEventBinding binding;
    uint8_t pad30[0x10];
};

struct InventoryEventFunction {
    void* storage[3];
    InventoryEventImpl* impl;
};

// src: PC_PDB_2019 0x14132cb40
void std_Func_class_Do_alloc_TESObjectREFR(InventoryEventFunction* self, const InventoryEventBinding& _Val, BSTThreadScrapSTLAllocator _Ax)
{
    BSTThreadScrapSTLAllocator allocator;
    InventoryEventImpl* result = 0;
    void* block = allocator.allocate(sizeof(InventoryEventImpl));
    if (block) {
        result = new (block) InventoryEventImpl;
        result->vtable = std_Func_impl_vftable_lambda_ffd3f523;
        result->binding = _Val;
    }
    self->impl = result;
}
}   // namespace ns_std_Func_class_Do_alloc_TESObjectREFR

// @f4 0x14132cc10  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_0bc23d5b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0bc23d5b;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_0bc23d5b), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_0bc23d5b

// @f4 0x14132ccb0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_3786e970 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3786e970;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_3786e970), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_3786e970

// @f4 0x14132cdf0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_fde5815b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_fde5815b;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_fde5815b), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_fde5815b

// @f4 0x14132d220  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_InventoryFilter {
extern "C" long _InterlockedIncrement(volatile long* addend);

namespace BSScript { struct Object; }

namespace GameScript { namespace Internal {
// InventoryFilter ref-count word at offset zero. // src: PDB 1.10.155
struct InventoryFilter
{
    long refCount;
};
}}

// BSScript::Object::IncRef // src: PDB 1.10.155
void BSScript_Object_IncRef(BSScript::Object* aObject);

// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object>,
// BSTSmartPointer<GameScript::Internal::InventoryFilter> > // src: PDB 1.10.155
struct ScatterTableKVStorage
{
    BSScript::Object* key;
    GameScript::Internal::InventoryFilter* value;
};

// BSTScatterTableDefaultKVStorage<...>::BSTScatterTableDefaultKVStorage // src: PDB 1.10.155
ScatterTableKVStorage* BSTScatterTableDefaultKVStorage_ctor_InventoryFilter(ScatterTableKVStorage* thisPtr,
                                     BSScript::Object* const* aKey,
                                     GameScript::Internal::InventoryFilter* const* aValue)
{
    thisPtr->key = *aKey;
    if (*aKey != nullptr)
        BSScript_Object_IncRef(*aKey);
    thisPtr->value = *aValue;
    if (*aValue != nullptr)
        _InterlockedIncrement(&(*aValue)->refCount);
    return thisPtr;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_InventoryFilter

// @f4 0x14132d270  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_InventoryFilter {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_InventoryFilter(char* self, char* apNext, char* aKey, char* aValue)
{
    char* value1 = *reinterpret_cast<char**>(aKey);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(aKey);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>(aValue);
    *reinterpret_cast<char**>((self + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(aValue);
    if (value6 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    *reinterpret_cast<char**>((self + 0x10)) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_InventoryFilter

// @f4 0x14132d450  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_ctor

// @f4 0x14132d490  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_ctor

// @f4 0x14132d4d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_ctor

// @f4 0x14132d510  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_ctor

// @f4 0x14132d880  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_InventoryFilter {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_InventoryFilter(TableEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_InventoryFilter(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_InventoryFilter(entry, &entry->value);
                entry->next = NULL;
                BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_InventoryFilter

// @f4 0x14132d950
namespace ns_BSTScatterTableDefaultKVStorage_dtor_InventoryFilter {
// Releases the two references held by a small holder: a shared block at +08, then an object at +00.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// The payload of the shared block; the class is not identified yet.
struct Unknown_Payload;
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(Unknown_Payload* payload);

// A shared block: a reference count followed by its payload at +10.
struct InventoryFilter
{
    long uiRefCount;
    uint32_t unk04;
    uint64_t unk08;
};

struct Unknown_Holder
{
    Unknown_Object* object;
    InventoryFilter* shared;
};

void BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(Unknown_Holder* holder)
{
    InventoryFilter* shared = holder->shared;
    if (shared && _InterlockedDecrement(&shared->uiRefCount) == 0) {
        BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(reinterpret_cast<Unknown_Payload*>(shared + 1));
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(shared, false);
    }

    Unknown_Object* object = holder->object;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_InventoryFilter

// @f4 0x14132da60  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_InventoryFilter {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_InventoryFilter(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy((value1 + 0x10));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_InventoryFilter

// @f4 0x14132db10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_dtor

// @f4 0x14132db30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_dtor

// @f4 0x14132db50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_dtor

// @f4 0x14132db70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_dtor

// @f4 0x14132dc30  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_InventoryFilter {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct SharedPayload {
    void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy();
};

struct SharedData {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    SharedPayload payload;
};

struct SharedPointer {
    SharedPointer& BSTSmartPointer_operator_assign_InventoryFilter(const SharedPointer& other);

    SharedData* data;
};

// Assigns other, releasing the old data.
SharedPointer& SharedPointer::BSTSmartPointer_operator_assign_InventoryFilter(const SharedPointer& aRhs) {
    SharedData* incoming = aRhs.data;
    SharedData* old = data;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        data = incoming;
        if (old && !_InterlockedDecrement(&old->refCount)) {
            old->payload.BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy();
            GetMemoryManager()->Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_InventoryFilter

// @f4 0x14132dd70  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_lambda_1db04ca2_operator_call {
class BSStorage;

namespace GameScript {
    bool WriteFormIDToSave(BSStorage& storage, uint32_t formId);
}

struct SaveContext {
    bool* ok;
    BSStorage* storage;
};

struct SaveFunctor {
    SaveContext* ctx;
};

extern "C" uint32_t BSTSetBase_SetForEachShimFunctor_lambda_1db04ca2_operator_call(SaveFunctor* self, const uint32_t* akKey) {
    SaveContext* ctx = self->ctx;
    *ctx->ok = *ctx->ok && GameScript::WriteFormIDToSave(*ctx->storage, *akKey);
    return *ctx->ok ? 1 : 0;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_lambda_1db04ca2_operator_call

// @f4 0x14132ddc4
namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_BGSGameScriptInventoryEventHandler {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase {
    virtual ~InventoryEventHandlerPrimaryBase();
};

struct InventoryEventHandlerSecondaryBase {
    virtual ~InventoryEventHandlerSecondaryBase();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase, public InventoryEventHandlerSecondaryBase {
public:
    // src: RTTI 0x14132ddc4
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GameScript::InventoryEventHandler>();
}   // namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132ddd0
namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_BGSGameScriptInventoryEventHandler_2 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase {
    virtual ~InventoryEventHandlerPrimaryBase();
    char pad[0x8];
};

struct InventoryEventHandlerSecondaryBase {
    virtual ~InventoryEventHandlerSecondaryBase();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase, public InventoryEventHandlerSecondaryBase {
public:
    // src: RTTI 0x14132ddd0
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GameScript::InventoryEventHandler>();
}   // namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132dddc
namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_BGSGameScriptInventoryEventHandler_3 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase {
    virtual ~InventoryEventHandlerPrimaryBase();
    char pad[0x10];
};

struct InventoryEventHandlerSecondaryBase {
    virtual ~InventoryEventHandlerSecondaryBase();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase, public InventoryEventHandlerSecondaryBase {
public:
    // src: RTTI 0x14132dddc
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GameScript::InventoryEventHandler>();
}   // namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132ddf0
namespace ns_BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HolotapeChatterEvent;

// src: RTTI (BSTEventSink<HolotapeChatterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapeChatterEvent>::BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor

// @f4 0x14132de40
namespace ns_BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HolotapePlayEvent;

// src: RTTI (BSTEventSink<HolotapePlayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapePlayEvent>::BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor

// @f4 0x14132de90
namespace ns_BSTEventSink_TESEquipEvent_scalar_deleting_dtor {
struct TESEquipEvent;

template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event*, void*);
};

extern "C" {
    extern int32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

typedef BSTEventSink<TESEquipEvent> EquipEventSink;

EquipEventSink* BSTEventSink_TESEquipEvent_scalar_deleting_dtor(EquipEventSink* sink, unsigned flags)
{
    sink->EquipEventSink::~EquipEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESEquipEvent_scalar_deleting_dtor

// @f4 0x14132dee0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_InventoryFilter {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_InventoryFilter(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_InventoryFilter(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_InventoryFilter

// @f4 0x14132df40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4e0beadb {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4e0beadb

// @f4 0x14132dfb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5eb4f15b {
struct MemoryManager;
struct CachedErrorMessage;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(InternedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* formatterContext;
    InternedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5eb4f15b(uint32_t destructionFlags);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5eb4f15b(uint32_t destructionFlags)
{
    BSFixedString_dtor(&cachedText);
    BSScript_ICachedErrorMessage_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5eb4f15b

// @f4 0x14132e020
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_93e4c1ed {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_93e4c1ed

// @f4 0x14132e090
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ded7290a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ded7290a

// @f4 0x14132e100
namespace ns_std_Func_base_scalar_deleting_dtor_BSTSmartPointer_Object {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSTSmartPointer_Object[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_base_scalar_deleting_dtor_BSTSmartPointer_Object(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_BSTSmartPointer_Object(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSTSmartPointer_Object;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSTSmartPointer_Object

// @f4 0x14132e150
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0bc23d5b {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_0bc23d5b(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_0bc23d5b(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0bc23d5b

// @f4 0x14132e1a0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_3786e970 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSScript
{
    class Variable;
}

// src: RTTI
template <class T>
class BSScrapArray;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> CallbackBase;

// A stored callback taking the script's argument array.
struct Callback : CallbackBase
{
    Callback* std_Func_impl_scalar_deleting_dtor_lambda_3786e970(uint32_t flags);
};

// Deleting destructor: runs the base destructor and frees the callback when bit 0 is set.
Callback* Callback::std_Func_impl_scalar_deleting_dtor_lambda_3786e970(uint32_t flags)
{
    this->CallbackBase::~CallbackBase();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_3786e970

// @f4 0x14132e1f0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ce7b2ef8 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_ce7b2ef8(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_ce7b2ef8(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ce7b2ef8

// @f4 0x14132e240
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fde5815b {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSTSmartPointer_Object[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_fde5815b(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_fde5815b(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSTSmartPointer_Object;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fde5815b

// @f4 0x14132e290
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ffd3f523 {
struct ScriptCallableBase
{
    const void* dispatch;

    ScriptCallableBase* std_Func_impl_scalar_deleting_dtor_lambda_ffd3f523(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_BSScrapArray[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ScriptCallableBase* ScriptCallableBase::std_Func_impl_scalar_deleting_dtor_lambda_ffd3f523(uint32_t flags)
{
    dispatch = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ffd3f523

// @f4 0x14132e2e0
namespace ns_GameScript_InventoryEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_InventoryEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_InventoryEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_InventoryEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_InventoryEventHandler_scalar_deleting_dtor

// @f4 0x14132e340
namespace ns_GameScript_Internal_InventoryFilter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void*);

void* GameScript_Internal_InventoryFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy((char*)apArg1 + 0x10);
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
}   // namespace ns_GameScript_Internal_InventoryFilter_scalar_deleting_dtor

// @f4 0x14132e3b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_InventoryFilter {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_InventoryFilter(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_InventoryFilter

// @f4 0x14132e470  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_InventoryFilter {
struct TargetObject
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

void BSScript_Object_IncRef(void* ptr);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_InventoryFilter(TargetObject* apEntry, void* apNext, void** aKey, void** aValue)
{
    if (apEntry == NULL)
        return;
    apEntry->unknown000 = *aKey;
    if (*aKey != NULL)
        BSScript_Object_IncRef(*aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_InventoryFilter

// @f4 0x14132e4d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_InventoryFilter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_InventoryFilter(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_InventoryFilter

// @f4 0x14132e560  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132e5c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_InventoryFilter {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_InventoryFilter(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_InventoryFilter(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_InventoryFilter(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_InventoryFilter

// @f4 0x14132e660  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_GetErrorMsg {
// src: PC_PDB_2019 0x14132e660
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the inventory filters message

void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};


typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct InventoryFiltersMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sInventory Filters:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedInventoryFiltersMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    InventoryFiltersMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;          // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // empty BSFixedString
void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedInventoryFiltersMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedMessage == BSFixedString_QEmptyString_empty) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_GetErrorMsg

// @f4 0x14132e730  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptInventoryEventHandler_lambda_5eb4f15b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptInventoryEventHandler_lambda_5eb4f15b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_GetErrorMsg

// @f4 0x14132e7b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptInventoryEventHandler_lambda_93e4c1ed_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptInventoryEventHandler_lambda_93e4c1ed_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_GetErrorMsg

// @f4 0x14132e830  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
extern char str_Object_with_save_ID_0x_016I64X_is_missin_7[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_GetErrorMsg(CachedErrorMessageStandIn* self, void* arMessage) {
    const char* text = str_empty;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Object_with_save_ID_0x_016I64X_is_missin_7, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign(arMessage, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_GetErrorMsg

// @f4 0x14132e900  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x14132e9f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_InventoryFilter {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_InventoryFilter()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_InventoryFilter

// @f4 0x14132ea00  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:144
namespace ns_GameScript_Internal_InventoryFilter_QHasFilters {
struct Record
{
    unsigned __int64 field00, field08;
    unsigned int field10;
    unsigned int first;
    unsigned int second;
};

// src: reasoned - tests whether the record's two integer values differ.
bool RecordValuesDiffer(const Record* record)
{
    return (record->first - record->second) != 0;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_QHasFilters

// @f4 0x14132ea10  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_InventoryEventHandler {
extern char BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_InventoryEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_InventoryEventHandler() const
{
    return &BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_InventoryEventHandler

// @f4 0x14132ea20  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_InventoryFilter(void* value)
{
    return value;
}

// @f4 0x14132ea30  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_InventoryFilter(void* value)
{
    return value;
}

// @f4 0x14132ea40  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_InventoryFilter(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x14132ea50  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_InventoryFilter {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_InventoryFilter(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_InventoryFilter

// @f4 0x14132ea60  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_InventoryFilter {
extern char BSTScatterTableKernel_deadbeef_InventoryFilter;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_InventoryFilter() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_InventoryFilter() const
{
    return &BSTScatterTableKernel_deadbeef_InventoryFilter;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_InventoryFilter

// @f4 0x14132ea70  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_InventoryFilter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_InventoryFilter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_InventoryFilter

// @f4 0x14132ea80  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_InventoryFilter {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_InventoryFilter(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_InventoryFilter

// @f4 0x14132ea90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_InventoryFilter {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_InventoryFilter(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_InventoryFilter

// @f4 0x14132eba0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_InventoryFilter {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_InventoryFilter(char* apPtr)
{
    if (apPtr != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(apPtr));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy((apPtr + 0x10));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_InventoryFilter

// @f4 0x14132ebf0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_InventoryFilter {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_InventoryFilter(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_InventoryFilter

// @f4 0x14132ec40  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_InventoryFilter {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_InventoryFilter(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_InventoryFilter(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_InventoryFilter

// @f4 0x14132ec60  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_InventoryFilter {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_InventoryFilter(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_InventoryFilter(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_InventoryFilter

// @f4 0x14132ecc0  bscore/BSTScatterTable.h:1030
namespace ns_BSTScatterTableBase_ReserveImpl_InventoryFilter {
// Lock-ceremony globals (claim 115 family).
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void* MemoryManager_Allocate(void*, int64_t, int, int);

// 0x18-byte element with a zeroed qword at +0x10.
struct Elem185 {
    char pad1[0x10];        // Q4 debt
    uint64_t f10;           // +0x10
};

// Holder: buffer at +0x20, counts at +0x04/+0x08/+0x0c.
struct H185 {
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04
    uint32_t f08;           // +0x08
    uint32_t fc;            // +0x0c
    char pad2[0x10];        // Q4 debt (0x10-0x1f)
    void* f20;              // +0x20
};

void BSTScatterTableBase_ReserveImpl_InventoryFilter(H185* h, uint32_t auiSize)
{
    if (auiSize == 0) {
        return;
    }
    if (h->f20 != 0 || h->f04 != 0) {
        return;
    }
    uint32_t n = 1;
    uint32_t k = n + 30;
    while (n < auiSize && k--) {
        n += n;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (int64_t)n * 24, 0, 0);
    h->f20 = mem;
    if (mem) {
        h->f04 = n;
        h->f08 = n;
        h->fc = n;
        if (n) {
            Elem185* e = (Elem185*)mem;
            do {
                e->f10 = 0;
                ++e;
            } while (--n);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_InventoryFilter

// @f4 0x14132edc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_InventoryFilter(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_InventoryFilter(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132ef10  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandle_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_InventoryFilter(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandle_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandler(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_InventoryFilter(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptInventoryEventHandle_2

// @f4 0x14132efd0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0bc23d5b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0bc23d5b;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_0bc23d5b;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0bc23d5b

// @f4 0x14132f060  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_3786e970 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3786e970;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_3786e970;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_3786e970

// @f4 0x14132f0f0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ce7b2ef8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ce7b2ef8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ce7b2ef8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ce7b2ef8

// @f4 0x14132f170  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_fde5815b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_fde5815b;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_fde5815b;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_fde5815b

// @f4 0x14132f200  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ffd3f523 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_ffd3f523[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_TESObjectREFR(void* src, void* mem)
{
    Scratch scratch;
    scratch.value = 0;
    if (mem == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        mem = ScrapHeap_Allocate(heap, 0x40, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = std_Func_impl_vftable_lambda_ffd3f523;
        ((void**)mem)[1] = ((void**)src)[1];
        ((void**)mem)[2] = ((void**)src)[2];
        ((void**)mem)[3] = ((void**)src)[3];
        ((void**)mem)[4] = ((void**)src)[4];
        ((void**)mem)[5] = ((void**)src)[5];
    }
    return mem;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ffd3f523

// @f4 0x14132f2a0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0bc23d5b {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bc23d5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda0bc23d5bFuncImpl
{
    virtual Lambda0bc23d5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bc23d5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bc23d5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0bc23d5bFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0bc23d5b

// @f4 0x14132f300  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_3786e970 {
// std_Func_impl_Delete_this_lambda_3786e970: std::function implementation slot 4 (delete this) for a callable stored with the
// thread scrap allocator: destroys the callable, then frees its block to the scrap heap when
// a_deallocate is set.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

struct ScrapHeap;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(InstancePool* a_pool);
void ScrapHeap_Deallocate(ScrapHeap* a_heap, void* a_block);

class ScrapFunctionImpl
{
public:
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void std_Func_impl_Delete_this_lambda_3786e970(bool a_deallocate);
    virtual void Destroy(bool a_deallocate);
};

void ScrapFunctionImpl::std_Func_impl_Delete_this_lambda_3786e970(bool _Deallocate)
{
    Destroy(false);
    if (_Deallocate) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), this);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_3786e970

// @f4 0x14132f360  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ce7b2ef8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ce7b2ef8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdace7b2ef8FuncImpl
{
    virtual Lambdace7b2ef8FuncImpl* _Copy(void* where) = 0;
    virtual Lambdace7b2ef8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdace7b2ef8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdace7b2ef8FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ce7b2ef8

// @f4 0x14132f3c0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_fde5815b {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fde5815b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdafde5815bFuncImpl
{
    virtual Lambdafde5815bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafde5815bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafde5815bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafde5815bFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_fde5815b

// @f4 0x14132f420  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ffd3f523 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ffd3f523...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaffd3f523FuncImpl
{
    virtual Lambdaffd3f523FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaffd3f523FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaffd3f523FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaffd3f523FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ffd3f523

// @f4 0x14132f480  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_0bc23d5b {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptInventoryEventHandler_lambda_0bc23d5b_operator_call(void*);

void std_Func_impl_Do_call_lambda_0bc23d5b(Object* apArg1)
{
    BGSGameScriptInventoryEventHandler_lambda_0bc23d5b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0bc23d5b

// @f4 0x14132f490  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_3786e970 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call(void*);

void std_Func_impl_Do_call_lambda_3786e970(Object* apArg1)
{
    BGSGameScriptInventoryEventHandler_lambda_3786e970_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_3786e970

// @f4 0x14132f4a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ce7b2ef8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptInventoryEventHandler_lambda_ce7b2ef8_operator_call(void*);

void std_Func_impl_Do_call_lambda_ce7b2ef8(Object* apArg1)
{
    BGSGameScriptInventoryEventHandler_lambda_ce7b2ef8_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ce7b2ef8

// @f4 0x14132f4b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_fde5815b {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptInventoryEventHandler_lambda_fde5815b_operator_call(void*);

void std_Func_impl_Do_call_lambda_fde5815b(Object* apArg1)
{
    BGSGameScriptInventoryEventHandler_lambda_fde5815b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_fde5815b

// @f4 0x14132f4c0  VC/functional:239
void BGSGameScriptInventoryEventHandler_lambda_ffd3f523_operator_call(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void std_Func_impl_Do_call_lambda_ffd3f523(char* self, void* _V0)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x28));
    BGSGameScriptInventoryEventHandler_lambda_ffd3f523_operator_call((self + 0x8), _V0, v1);
}

// @f4 0x14132f4d0  VC/xrefwrap:326
void* std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f4e0  VC/xrefwrap:321
void* std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f4f0  VC/xrefwrap:326
void* std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f500  VC/xrefwrap:321
void* std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f510  VC/xrefwrap:326
void* std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f520  VC/xrefwrap:321
void* std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f530  VC/xrefwrap:326
void* std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f540  VC/xrefwrap:321
void* std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f550  VC/xrefwrap:326
void* std_Callable_base_Get_Bind_Ph_1_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f560  VC/xrefwrap:321
void* std_Callable_base_Get_Bind_Ph_1_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f570  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0bc23d5b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0bc23d5b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0bc23d5b

// @f4 0x14132f580  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_3786e970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_3786e970(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_3786e970

// @f4 0x14132f590  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ce7b2ef8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ce7b2ef8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ce7b2ef8

// @f4 0x14132f5a0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_fde5815b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_fde5815b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_fde5815b

// @f4 0x14132f5b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ffd3f523 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ffd3f523(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ffd3f523

// @f4 0x14132f5c0  VC/tuple:521
void* std_tuple_Get_rest_TESObjectREFR_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f5d0  VC/tuple:521
void* std_tuple_Get_rest_TESObjectREFR_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f5e0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_TESObjectREFR_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}

// @f4 0x14132f5f0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_TESObjectREFR_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14132f600  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0bc23d5b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0bc23d5b;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_0bc23d5b;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_0bc23d5b

// @f4 0x14132f690  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_3786e970 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_3786e970;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_3786e970;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_3786e970

// @f4 0x14132f720  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ce7b2ef8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ce7b2ef8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ce7b2ef8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ce7b2ef8

// @f4 0x14132f7a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_fde5815b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_fde5815b;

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

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_fde5815b;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_fde5815b

// @f4 0x14132f830  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ffd3f523 {
extern const void* const std_Func_impl_vftable_lambda_ffd3f523;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_32f830 {
    ThreadScrapSTLAllocator_32f830() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventCallbackImpl {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator_32f830 allocator;
    uint8_t pad50[8];
};

// src: PC_PDB_2019 0x14132f830
InventoryEventCallbackImpl* std_Func_impl_Move_TESObjectREFR(InventoryEventCallbackImpl* impl, void* _Where)
{
    ThreadScrapSTLAllocator_32f830 allocator;
    InventoryEventCallbackImpl* copy = static_cast<InventoryEventCallbackImpl*>(_Where);
    if (!copy) {
        copy = static_cast<InventoryEventCallbackImpl*>(allocator.allocate(sizeof(InventoryEventCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ffd3f523;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ffd3f523

// @f4 0x14132f8d0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0bc23d5b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0bc23d5b()
{
    return lambda_0bc23d5b_RTTI_Type_Descriptor;
}

// @f4 0x14132f8e0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_3786e970_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_3786e970()
{
    return lambda_3786e970_RTTI_Type_Descriptor;
}

// @f4 0x14132f8f0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ce7b2ef8_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ce7b2ef8()
{
    return lambda_ce7b2ef8_RTTI_Type_Descriptor;
}

// @f4 0x14132f900  VC/functional:239
// src: reasoned name

extern unsigned char lambda_fde5815b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_fde5815b()
{
    return lambda_fde5815b_RTTI_Type_Descriptor;
}

// @f4 0x14132f910  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_TESObjectREFR[];

void* std_Func_impl_Target_type_lambda_ffd3f523()
{
    return std_Bind_TESObjectREFR;
}

// @f4 0x14132f920  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_0bc23d5b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_0bc23d5b(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_0bc23d5b

// @f4 0x14132f970  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_3786e970 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_3786e970(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_3786e970

// @f4 0x14132f9c0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ce7b2ef8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ce7b2ef8(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ce7b2ef8

// @f4 0x14132fa10  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_fde5815b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_fde5815b(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_fde5815b

// @f4 0x14132fa60  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Bind {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Bind(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Bind

// @f4 0x14132fab0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_0bc23d5b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_0bc23d5b(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_0bc23d5b

// @f4 0x14132fb00  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_3786e970 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_3786e970(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_3786e970

// @f4 0x14132fb50  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ce7b2ef8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ce7b2ef8(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ce7b2ef8

// @f4 0x14132fba0  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_fde5815b(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x14132fbf0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Bind {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Bind(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Bind

// @f4 0x142ad35d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler

// @f4 0x142ad35e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler

// @f4 0x142ad35f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptInventoryEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptInventoryEventHandler, 0);
}

// @f4 0x142ad3600  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptInventoryEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3620  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptInventoryEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3650  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptInventoryEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptInventoryEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3680  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:23
namespace ns_init_sOnContainerChangedEventC {
struct BSFixedString;
extern BSFixedString sOnContainerChangedEventC;

void BSFixedString_ctor_char(BSFixedString* value, const char* text);
void atexit_sOnContainerChangedEventC();
int atexit_atonexit(void (*cleanup)());

int init_sOnContainerChangedEventC()
{
    BSFixedString_ctor_char(&sOnContainerChangedEventC, "OnContainerChanged");
    return atexit_atonexit(atexit_sOnContainerChangedEventC);
}
}   // namespace ns_init_sOnContainerChangedEventC

// @f4 0x142ad36b0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:24
namespace ns_init_sOnEquippedEventC {
class BSFixedString;

extern BSFixedString sOnEquippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnEquippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnEquippedEventC()
{
    BSFixedString_ctor_char(&sOnEquippedEventC, "OnEquipped");
    atexit_atonexit(atexit_sOnEquippedEventC);
}
}   // namespace ns_init_sOnEquippedEventC

// @f4 0x142ad36e0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:25
namespace ns_init_sOnHolotapeChatterEventC {
class BSFixedString;

extern BSFixedString sOnHolotapeChatterEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnHolotapeChatterEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnHolotapeChatterEventC()
{
    BSFixedString_ctor_char(&sOnHolotapeChatterEventC, "OnHolotapeChatter");
    atexit_atonexit(atexit_sOnHolotapeChatterEventC);
}
}   // namespace ns_init_sOnHolotapeChatterEventC

// @f4 0x142ad3710  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:26
namespace ns_init_sOnHolotapePlayEventC {
class BSFixedString;

extern BSFixedString sOnHolotapePlayEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnHolotapePlayEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnHolotapePlayEventC()
{
    BSFixedString_ctor_char(&sOnHolotapePlayEventC, "OnHolotapePlay");
    atexit_atonexit(atexit_sOnHolotapePlayEventC);
}
}   // namespace ns_init_sOnHolotapePlayEventC

// @f4 0x142ad3740  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:27
namespace ns_init_sOnItemAddedEventC {
class BSFixedString;

extern BSFixedString sOnItemAddedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemAddedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemAddedEventC()
{
    BSFixedString_ctor_char(&sOnItemAddedEventC, "OnItemAdded");
    atexit_atonexit(atexit_sOnItemAddedEventC);
}
}   // namespace ns_init_sOnItemAddedEventC

// @f4 0x142ad3770  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:29
namespace ns_init_sOnItemEquippedEventC {
class BSFixedString;

extern BSFixedString sOnItemEquippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemEquippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemEquippedEventC()
{
    BSFixedString_ctor_char(&sOnItemEquippedEventC, "OnItemEquipped");
    atexit_atonexit(atexit_sOnItemEquippedEventC);
}
}   // namespace ns_init_sOnItemEquippedEventC

// @f4 0x142ad37a0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:28
namespace ns_init_sOnItemRemovedEventC {
class BSFixedString;

extern BSFixedString sOnItemRemovedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemRemovedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemRemovedEventC()
{
    BSFixedString_ctor_char(&sOnItemRemovedEventC, "OnItemRemoved");
    atexit_atonexit(atexit_sOnItemRemovedEventC);
}
}   // namespace ns_init_sOnItemRemovedEventC

// @f4 0x142ad37d0  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:30
namespace ns_init_sOnItemUnequippedEventC {
class BSFixedString;

extern BSFixedString sOnItemUnequippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemUnequippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemUnequippedEventC()
{
    BSFixedString_ctor_char(&sOnItemUnequippedEventC, "OnItemUnequipped");
    atexit_atonexit(atexit_sOnItemUnequippedEventC);
}
}   // namespace ns_init_sOnItemUnequippedEventC

// @f4 0x142ad3800  game/script/eventhandlers/BGSGameScriptInventoryEventHandler.cpp:31
namespace ns_init_sOnUnequippedEventC {
class BSFixedString;

extern BSFixedString sOnUnequippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnUnequippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnUnequippedEventC()
{
    BSFixedString_ctor_char(&sOnUnequippedEventC, "OnUnequipped");
    atexit_atonexit(atexit_sOnUnequippedEventC);
}
}   // namespace ns_init_sOnUnequippedEventC

// @f4 0x142ad3830  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptInventoryEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3860  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptInventoryEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3890  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad38c0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptInventoryEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler

// @f4 0x142ad38f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptInventoryEventHandler = fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler = fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler = fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3920  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptInventoryEventHandler = fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler = fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler = fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7570
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7580
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7590
namespace ns_atexit_sOnContainerChangedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnContainerChangedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnContainerChangedEventC() { BSFixedString_dtor(&sOnContainerChangedEventC); }
}   // namespace ns_atexit_sOnContainerChangedEventC

// @f4 0x142bf75a0
namespace ns_atexit_sOnEquippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEquippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnEquippedEventC() { BSFixedString_dtor(&sOnEquippedEventC); }
}   // namespace ns_atexit_sOnEquippedEventC

// @f4 0x142bf75b0
namespace ns_atexit_sOnHolotapeChatterEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHolotapeChatterEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnHolotapeChatterEventC() { BSFixedString_dtor(&sOnHolotapeChatterEventC); }
}   // namespace ns_atexit_sOnHolotapeChatterEventC

// @f4 0x142bf75c0
namespace ns_atexit_sOnHolotapePlayEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHolotapePlayEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnHolotapePlayEventC() { BSFixedString_dtor(&sOnHolotapePlayEventC); }
}   // namespace ns_atexit_sOnHolotapePlayEventC

// @f4 0x142bf75d0
namespace ns_atexit_sOnItemAddedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemAddedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnItemAddedEventC() { BSFixedString_dtor(&sOnItemAddedEventC); }
}   // namespace ns_atexit_sOnItemAddedEventC

// @f4 0x142bf75e0
namespace ns_atexit_sOnItemEquippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemEquippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnItemEquippedEventC() { BSFixedString_dtor(&sOnItemEquippedEventC); }
}   // namespace ns_atexit_sOnItemEquippedEventC

// @f4 0x142bf75f0
namespace ns_atexit_sOnItemRemovedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemRemovedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnItemRemovedEventC() { BSFixedString_dtor(&sOnItemRemovedEventC); }
}   // namespace ns_atexit_sOnItemRemovedEventC

// @f4 0x142bf7600
namespace ns_atexit_sOnItemUnequippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemUnequippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnItemUnequippedEventC() { BSFixedString_dtor(&sOnItemUnequippedEventC); }
}   // namespace ns_atexit_sOnItemUnequippedEventC

// @f4 0x142bf7610
namespace ns_atexit_sOnUnequippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnUnequippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnUnequippedEventC() { BSFixedString_dtor(&sOnUnequippedEventC); }
}   // namespace ns_atexit_sOnUnequippedEventC

// @f4 0x142bf7620
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7630
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7640
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7650
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler
