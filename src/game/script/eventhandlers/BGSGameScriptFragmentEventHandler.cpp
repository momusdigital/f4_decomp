// Functions of game/script/eventhandlers/BGSGameScriptFragmentEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <utility>
#include "Setting.h"
#include <new>
#include <functional>
#include <stdint.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "shared/HandleOwner.h"
#include "shared/InitializedOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefStub.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "TESObjectREFR.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/RefCounted.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "types/TESScenePhaseEvent.h"
#include "types/ScrapHeap.h"

// @f4 0x141307560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptFragmentEventHandler_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptFragmentEventHandler_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_3917b636_operator_call

// @f4 0x1413075b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptFragmentEventHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptFragmentEventHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_4b841932_operator_call

// @f4 0x141307600  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSGameScriptFragmentEventHandler_lambda_f0f42286_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x141307630  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSGameScriptFragmentEventHandler_lambda_f0f42286_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x141307660  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:136
namespace ns_GameScript_FragmentEventHandler_ctor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESTopicInfoEvent;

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
    class FragmentSystem;
    class HandlePolicy;
    class FragmentEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[0x368 - 0x1e0];          // 0x1e0
    char kFragmentSystem[1];                    // 0x368
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;       // GameVM* pinstanceS
extern GameScript::FragmentEventHandler* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;    // FragmentEventHandler* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = static_cast<T*>(this); }
    char pad;
};

namespace GameScript
{
    class FragmentEventHandler
        : public BSTEventSink<TerminalMenuItemRunEvent>,
          public BSTEventSink<TESPackageEvent>,
          public BSTEventSink<TESPerkEntryRunEvent>,
          public BSTEventSink<TESQuestStageEvent>,
          public BSTEventSink<TESSceneActionEvent>,
          public BSTEventSink<TESSceneEvent>,
          public BSTEventSink<TESScenePhaseEvent>,
          public BSTEventSink<TESTopicInfoEvent>,
          public BSTSingletonSDM<FragmentEventHandler>
    {
    public:
        FragmentEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const TerminalMenuItemRunEvent* event, void* source);
        virtual void ProcessEvent(const TESPackageEvent* event, void* source);
        virtual void ProcessEvent(const TESPerkEntryRunEvent* event, void* source);
        virtual void ProcessEvent(const TESQuestStageEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneActionEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneEvent* event, void* source);
        virtual void ProcessEvent(const TESScenePhaseEvent* event, void* source);
        virtual void ProcessEvent(const TESTopicInfoEvent* event, void* source);

        GameVM& rGameVM;                            // 0x48
        FragmentSystem& rFragmentSystem;            // 0x50
        HandlePolicy& rHandlePolicy;                // 0x58
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x60
    };

    // src: PC_PDB_2019 0x141307660
    FragmentEventHandler::FragmentEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rFragmentSystem(*(FragmentSystem*)apGameVM->kFragmentSystem),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        spVM = BSTSingletonSDMBase_pinstanceS_GameVM->pImpl;
    }
}
}   // namespace ns_GameScript_FragmentEventHandler_ctor

// @f4 0x141307720  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:142
namespace ns_GameScript_FragmentEventHandler_dtor {
extern char BSTEventSink_TerminalMenuItemRunEvent_vftable[];
extern char BSTEventSink_TESPackageEvent_vftable[];
extern char BSTEventSink_TESPerkEntryRunEvent_vftable[];
extern char BSTEventSink_TESQuestStageEvent_vftable[];
extern char BSTEventSink_TESSceneActionEvent_vftable[];
extern char BSTEventSink_TESSceneEvent_vftable[];
extern char BSTEventSink_TESScenePhaseEvent_vftable[];
extern char BSTEventSink_TESTopicInfoEvent_vftable[];
extern char GameScript_FragmentEventHandler_vftable_TerminalMenuItemRunEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESPackageEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESPerkEntryRunEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESQuestStageEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESSceneActionEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESSceneEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESScenePhaseEvent[];
extern char GameScript_FragmentEventHandler_vftable_TESTopicInfoEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_FragmentEventHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_FragmentEventHandler_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = GameScript_FragmentEventHandler_vftable_TerminalMenuItemRunEvent;
    *reinterpret_cast<char**>((self + 0x8)) = GameScript_FragmentEventHandler_vftable_TESPackageEvent;
    *reinterpret_cast<char**>((self + 0x10)) = GameScript_FragmentEventHandler_vftable_TESPerkEntryRunEvent;
    *reinterpret_cast<char**>((self + 0x18)) = GameScript_FragmentEventHandler_vftable_TESQuestStageEvent;
    *reinterpret_cast<char**>((self + 0x20)) = GameScript_FragmentEventHandler_vftable_TESSceneActionEvent;
    *reinterpret_cast<char**>((self + 0x28)) = GameScript_FragmentEventHandler_vftable_TESSceneEvent;
    *reinterpret_cast<char**>((self + 0x30)) = GameScript_FragmentEventHandler_vftable_TESScenePhaseEvent;
    *reinterpret_cast<char**>((self + 0x38)) = GameScript_FragmentEventHandler_vftable_TESTopicInfoEvent;
    char* value1 = *reinterpret_cast<char**>((self + 0x60));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>((self + 0x38)) = BSTEventSink_TESTopicInfoEvent_vftable;
    *reinterpret_cast<char**>((self + 0x30)) = BSTEventSink_TESScenePhaseEvent_vftable;
    *reinterpret_cast<char**>((self + 0x28)) = BSTEventSink_TESSceneEvent_vftable;
    *reinterpret_cast<char**>((self + 0x20)) = BSTEventSink_TESSceneActionEvent_vftable;
    *reinterpret_cast<char**>((self + 0x18)) = BSTEventSink_TESQuestStageEvent_vftable;
    *reinterpret_cast<char**>((self + 0x10)) = BSTEventSink_TESPerkEntryRunEvent_vftable;
    *reinterpret_cast<char**>((self + 0x8)) = BSTEventSink_TESPackageEvent_vftable;
    *reinterpret_cast<char**>(self) = BSTEventSink_TerminalMenuItemRunEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_FragmentEventHandler = 0;
}
}   // namespace ns_GameScript_FragmentEventHandler_dtor

// @f4 0x141307810  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:148
namespace ns_GameScript_FragmentEventHandler_RegisterForAllGameEvents {
struct FragmentEventHandler {
    char b0[8];
    char m8[8];
    char m10[8];
    char m18[8];
    char m20[8];
    char m28[8];
    char m30[8];
    char m38[8];
    void* RegisterForAllGameEvents();
};

void TESObjectREFR_Events_RegisterForPackage(void* p) throw();
void TESObjectREFR_Events_RegisterForPerkEntryRun(void* p) throw();
void TESObjectREFR_Events_RegisterForQuestStage(void* p) throw();
void TESObjectREFR_Events_RegisterForScene(void* p) throw();
void TESObjectREFR_Events_RegisterForSceneAction(void* p) throw();
void TESObjectREFR_Events_RegisterForScenePhase(void* p) throw();
void TESObjectREFR_Events_RegisterForTerminalMenuItemRun(void* p) throw();
void* TESObjectREFR_Events_RegisterForTopicInfo(void* p) throw();

void* FragmentEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events_RegisterForPackage(this ? m8 : 0);
    TESObjectREFR_Events_RegisterForPerkEntryRun(this ? m10 : 0);
    TESObjectREFR_Events_RegisterForQuestStage(this ? m18 : 0);
    TESObjectREFR_Events_RegisterForScene(this ? m28 : 0);
    TESObjectREFR_Events_RegisterForSceneAction(this ? m20 : 0);
    TESObjectREFR_Events_RegisterForScenePhase(this ? m30 : 0);
    TESObjectREFR_Events_RegisterForTerminalMenuItemRun(this);
    return TESObjectREFR_Events_RegisterForTopicInfo(this ? m38 : 0);
}
}   // namespace ns_GameScript_FragmentEventHandler_RegisterForAllGameEvents

// @f4 0x1413078b0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:161
namespace ns_GameScript_FragmentEventHandler_UnregisterForAllGameEvents {
extern "C" void TESObjectREFR_Events_UnregisterForPackage(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForPerkEntryRun(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForQuestStage(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForScene(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForSceneAction(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForScenePhase(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTopicInfo(void* self);

struct FragmentEventHandler {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    uint8_t unk18[8];
    uint8_t unk20[8];
    uint8_t unk28[8];
    uint8_t unk30[8];
    uint8_t unk38[8];
};

extern "C" void GameScript_FragmentEventHandler_UnregisterForAllGameEvents(FragmentEventHandler* self)
{
    void* rcx;
    if (self != nullptr) {
        rcx = self->unk08;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForPackage(rcx);

    if (self != nullptr) {
        rcx = self->unk10;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForPerkEntryRun(rcx);

    if (self != nullptr) {
        rcx = self->unk18;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForQuestStage(rcx);

    if (self != nullptr) {
        rcx = self->unk28;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForScene(rcx);

    if (self != nullptr) {
        rcx = self->unk20;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForSceneAction(rcx);

    if (self != nullptr) {
        rcx = self->unk30;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForScenePhase(rcx);

    TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(self);

    void* rdi;
    if (self != nullptr) {
        rdi = self->unk38;
    } else {
        rdi = nullptr;
    }
    TESObjectREFR_Events_UnregisterForTopicInfo(rdi);
}
}   // namespace ns_GameScript_FragmentEventHandler_UnregisterForAllGameEvents

// @f4 0x141308d90  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:119
namespace ns_TopicInfoEventArguments_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(void* var, const void* a1, const void* a2);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    const void* p0;
    bool b8;
    uint8_t pad[7];
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x141308d90
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(&tmp, src.p0, src.p10);
        tmp.Swap(arArgs.data[0]);
    }
    {
        bool b1 = src.b8;
        Variable tmp(TypeInfo(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_TopicInfoEventArguments_operator_call

// @f4 0x141308ed0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:185
namespace ns_BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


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

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(void* apVM, TESObjectREFR* apRef) throw();

struct Holder { char pad[8]; void* pVM; };
struct Event { char pad[0x60]; TESObjectREFR* pRef; };

// Lambda in BGSGameScriptFragmentEventHandler.cpp; captures by reference.
struct LocalLambda
{
    Holder& rHolder;
    Event& rEvent;

    bool BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141308ed0 (<lambda>::operator())
bool LocalLambda::BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext scope(0x12);
    arArgs.SetSize(1);
    BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(rHolder.pVM, rEvent.pRef);
    arArgs[0] = std::move(var);
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call

// @f4 0x141308fb0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:193
namespace ns_BGSGameScriptFragmentEventHandler_lambda_17fdcae3_operator_call {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    TypeInfo(RawType aeType) { uiRawType = 0; eRawType = aeType; }

    RawType GetRawType() const throw();

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup() throw();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;          // 00
    void* pData;               // 08
    unsigned int uiCapacity;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize) throw();
    T& operator[](unsigned int auiIndex) { return ((T*)this->pData)[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The script event whose 16-bit value is sent as the fragment's single int argument (reduced).
struct ScriptFragmentEventData
{
    char unk00[0x14];
    unsigned short usValue;   // 14
};

// Packs the event's value as the script call's single int argument (BGSGameScriptFragmentEventHandler.cpp).
struct ScriptFragmentIntArgument
{
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const ScriptFragmentEventData* pEvent;   // 00
};

// src: reasoned (address 0x141308fb0)
bool ScriptFragmentIntArgument::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope scope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = pEvent->usValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_17fdcae3_operator_call

// @f4 0x141309390  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:288
namespace ns_BGSGameScriptFragmentEventHandler_lambda_cd67d977_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint8_t pad[0x14];
    uint16_t f14;
};
struct Src {
    const Inner0* p0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x141309390
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 1);
    {
        uint32_t f142 = src.p0->f14;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = f142;
        }
        tmp.Swap(arArgs.data[0]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_cd67d977_operator_call

// @f4 0x1413094d0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:314
namespace ns_BGSGameScriptFragmentEventHandler_lambda_eaa26a7c_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint8_t pad[0xc];
    uint16_t f0c;
    uint8_t f0e;
};
struct Src {
    const Inner0* p0;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1413094d0
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        uint32_t f0c2 = src.p0->f0c;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = f0c2;
        }
        tmp.Swap(arArgs.data[0]);
    }
    {
        uint32_t f0e2 = src.p0->f0e;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = f0e2;
        }
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_eaa26a7c_operator_call

// @f4 0x1413097b0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:370
namespace ns_BGSGameScriptFragmentEventHandler_lambda_2389b5b4_operator_call {
// src: PC_PDB_2019 0x1413097b0 (Game/Script/EventHandlers/BGSGameScriptFragmentEventHandler.cpp)
// <lambda>::operator()(BSScrapArray<BSScript::Variable>& arArgs): packs the captured int (the fragment's index) as the
// single script argument, under memory context 0x12.

namespace BSScript {
    class TypeInfo;
    class Variable;
}

uint32_t BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type) throw();   // BSScript::TypeInfo::GetRawType
void BSScript_Variable_Cleanup(BSScript::Variable* variable) throw();          // BSScript::Variable::Cleanup

namespace BSScript {
    // The type word of a Papyrus value.  src: modding community (BSScript::TypeInfo)
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kInt = 3
        };

        TypeInfo(RawType rawType) : raw(0) { type = rawType; }

        RawType GetRawType() const { return static_cast<RawType>(BSScript_TypeInfo_GetRawType(this)); }

        union {
            uint64_t raw;
            uint32_t type;
        };
    };

    // A Papyrus value: its type and its payload.  src: RTTI (BSScrapArray<BSScript::Variable>)
    class Variable {
    public:
        Variable(const TypeInfo& type) : varType(type) { value.raw = 0; }
        ~Variable() { BSScript_Variable_Cleanup(this); }

        void SetInt(uint32_t i)
        {
            if (varType.GetRawType() == TypeInfo::kInt)
                value.raw = i;
        }

        TypeInfo varType;
        union {
            void* object;
            uint64_t raw;
            int32_t i;
        } value;
    };
}

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
class ScriptArgumentArray {
public:
    bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(uint32_t auiNewSize) throw();   // SetSize

    void* pScrapHeap;
    BSScript::Variable* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct FragmentStageData {
    uint32_t uiQuest;
    uint32_t uiStage;
};

// Files the allocations made in its scope under a memory context.  src: reasoned name
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class FragmentArgsLambda {
public:
    bool BGSGameScriptFragmentEventHandler_lambda_2389b5b4_operator_call(ScriptArgumentArray& arArgs) const;

    const FragmentStageData* pData;
};

bool FragmentArgsLambda::BGSGameScriptFragmentEventHandler_lambda_2389b5b4_operator_call(ScriptArgumentArray& arArgs) const
{
    MemoryContextScope context(0x12);
    arArgs.BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(1);
    uint32_t uiStage = pData->uiStage;
    BSScript::Variable var = BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kInt));
    var.SetInt(uiStage);
    BSScript::Variable& rArg = arArgs.pData[0];
    BSScript::TypeInfo type = var.varType;
    var.varType = rArg.varType;
    rArg.varType = type;
    uint64_t value = var.value.raw;
    var.value.raw = rArg.value.raw;
    rArg.value.raw = value;
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_2389b5b4_operator_call

// @f4 0x1413098e0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:383
namespace ns_BGSGameScriptFragmentEventHandler_lambda_c7271046_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char str_empty[];
extern const char str_null[];   // "<null>"
extern const char str_scene_s_08X_action_u[];   // str_scene_s_08X_action_u

struct FormatBuffer
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

class TESForm
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName();
};

struct SceneAction
{
    uint32_t formID;
    uint32_t action;
};

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* out, const char* format, ...);

void BGSGameScriptFragmentEventHandler_lambda_c7271046_operator_call(SceneAction** data, BSFixedString* aSourceName)
{
    TESForm* form = TESForm_GetFormByNumericID((*data)->formID);
    FormatBuffer buffer;
    buffer.pString = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_scene_s_08X_action_u, !form ? str_null : form->GetName(), (*data)->formID, (*data)->action);
    *aSourceName = buffer.pString ? buffer.pString : str_empty;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_c7271046_operator_call

// @f4 0x141309990  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:431
namespace ns_BGSGameScriptFragmentEventHandler_lambda_5b7ab3e5_operator_call {
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()
// src: PC_PDB_2019 0x141309990
extern const char str_empty[]; // ""
extern const char str_null[]; // "<null>"
extern const char str_begin[]; // "begin"
extern const char str_end[]; // "end"
extern const char str_scene_s_08X_s[]; // "scene %s (%08X) %s"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void V05();
    virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered();
    virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag();
    virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const; // slot 58 (+0x1d0)
};


template <class T, int N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    operator const char*() const { return pString ? pString : str_empty; }
    T cBuffer[N];
    T* pString;
    unsigned int uiLength;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

struct SceneInfo
{
    unsigned int uiFormID;
    int iState;
};

struct Lambda
{
    SceneInfo* pInfo;
    void operator()(BSFixedString& arOut) const;
};

void Lambda::operator()(BSFixedString& arOut) const
{
    TESForm* pForm = TESForm::GetFormByNumericID(pInfo->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(str_scene_s_08X_s, !pForm ? str_null : pForm->GetFormEditorID(), pInfo->uiFormID, pInfo->iState == 0 ? str_begin : str_end);
    arOut = buffer;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_5b7ab3e5_operator_call

// @f4 0x141309a60  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:481
namespace ns_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call {
class BSFixedString
{
public:
	~BSFixedString();
	BSFixedString& operator=(const char* text);

	void* data;
};

extern const char str_empty[];

struct SceneForm_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call;

struct SceneFormVtbl_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call
{
	void* pad[0x3a];
	const char* (*GetEditorName)(SceneForm_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* form);
};

struct SceneForm_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call
{
	SceneFormVtbl_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* vt;
};

struct SceneState_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call
{
	uint32_t formId;
	uint32_t phase;
};

struct TextBuffer_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call
{
	TextBuffer_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call() : overflow(0), length(0) {}
	char data[0x400];
	char* overflow;
	int32_t length;
};

SceneForm_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* TESForm_GetFormByNumericID(uint32_t formId);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuffer_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* buffer, const char* format, ...);

static const char* NameOf(SceneForm_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* form)
{
	if (!form)
		return "<null>";
	return form->vt->GetEditorName(form);
}

struct SceneRef_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call
{
	SceneState_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* state;

	BSFixedString& BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call(BSFixedString* out);
};

BSFixedString& SceneRef_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call::BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call(BSFixedString* aSourceName)
{
	SceneForm_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call* form = TESForm_GetFormByNumericID(state->formId);
	TextBuffer_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call buffer;
	const char* name = NameOf(form);
	BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "scene %s (%08X) phase %u", name, state->formId, state->phase + 1);
	return *aSourceName = buffer.overflow ? buffer.overflow : str_empty;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call

// @f4 0x141309b10  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:540
namespace ns_BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Info {
    char unknown0[0x10];
    uint32_t id;
    uint32_t hasText;
};

struct BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Owner {
    BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Info* info;

    void BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call(BSFixedString* result);
};

struct BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Buffer {
    char inlineData[0x400];
    const char* text;
    uint32_t length;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Buffer* buffer, const char* format, uint32_t id, const char* name);

extern const char str_end[];
extern const char str_empty[];

// Formats a topic-info description with its id and begin marker into a buffer and stores it in the result string.
void BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Owner::BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call(BSFixedString* aSourceName)
{
    BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call_Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "topic info %08X %s", info->id, info->hasText == 0 ? "begin" : str_end);
    *aSourceName = buffer.text ? buffer.text : str_empty;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call

// @f4 0x141309ba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptFragmentEventHandler_lambda_0dad5ffc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptFragmentEventHandler_lambda_0dad5ffc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_0dad5ffc_operator_call

// @f4 0x141309c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptFragmentEventHandler_lambda_05bb950d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptFragmentEventHandler_lambda_05bb950d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_05bb950d_operator_call

// @f4 0x141309c90  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler {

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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(const void* form, IVirtualMachine* arVM)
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
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler

// @f4 0x14130a320  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSRefAlias {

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
void BSScript_Internal_BindCObject_BGSRefAlias(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa1: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_BGSRefAlias(const void* form, IVirtualMachine* arVM)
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
            if (arVM->GetScriptObjectType(0xa1, typeInfo))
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
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0xa1, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_BGSRefAlias(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSRefAlias

// @f4 0x14130a570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptFragmentEventHandler_lambda_44da882c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptFragmentEventHandler_lambda_44da882c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_44da882c_operator_call

// @f4 0x14130a5c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptFragmentEventHandler_lambda_44da882c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptFragmentEventHandler_lambda_44da882c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_44da882c_helper_func_cdecl

// @f4 0x14130a640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptFragmentEventHandler_lambda_f6f22546_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptFragmentEventHandler_lambda_f6f22546_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_f6f22546_operator_call

// @f4 0x14130a660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptFragmentEventHandler_lambda_f6f22546_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSGameScriptFragmentEventHandler_lambda_f6f22546_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptFragmentEventHandler_lambda_f6f22546_helper_func_cdecl

// @f4 0x14130a690  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler {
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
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
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler

// @f4 0x14130a760  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESPackage_BGSGameScriptFragmentEventHandler {
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();
    long uiRefCount;
    uint32_t pad0C;
    uint64_t sName;
};

struct Object
{
    uint64_t unk00;
    ObjectTypeInfo* pType;
};

struct Owner
{
    Object* holder;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class IVirtualMachine
{
public:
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
    virtual bool Resolve(uint64_t* key, uint32_t* id);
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
    virtual void UnkB8();
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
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
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void* GetTarget();
};

void BSScript_ObjectBindPolicy_BindObject(void* target, Owner* owner, void* entry);

void BSScript_Internal_BindCObject_TESPackage_BGSGameScriptFragmentEventHandler(Owner* owner, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    uint32_t id = 0;
    ObjectTypeInfo* object = 0;
    if (owner->holder->pType)
    {
        object = owner->holder->pType;
        _InterlockedIncrement(&object->uiRefCount);
    }

    if (arVM->Resolve(&object->sName, &id))
    {
        void* entry = akHandlePolicy->Lookup(0x52, akCObj);
        if (akHandlePolicy->IsValid(id, entry) || entry == akHandlePolicy->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        delete object;
}
}   // namespace ns_BSScript_Internal_BindCObject_TESPackage_BGSGameScriptFragmentEventHandler

// @f4 0x14130a830  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptFragmentEventHandler {
struct ObjectTypeInfo;
struct SharedCountedVTable {
    void (*destroy)(ObjectTypeInfo* self, uint32_t flags);
};
struct ObjectTypeInfo {
    SharedCountedVTable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
    void* sName;
};

struct Object {
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Holder {
    Object* pair;
};

struct IObjectHandlePolicy;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(IObjectHandlePolicy* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(IObjectHandlePolicy* self);
    void* (*open)(IObjectHandlePolicy* self, uint32_t kind, void* context);
};
struct IObjectHandlePolicy {
    SinkVTable* vtable;
};

struct IVirtualMachine;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(IVirtualMachine* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(IVirtualMachine* self);
};
struct IVirtualMachine {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSGameScriptFragmentEventHandler(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* held = 0;
    uint32_t value = 0;
    if (holder->pair->pType) {
        held = holder->pair->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->uiRefCount));
    }
    if (arVM->vtable->probe(arVM, &held->sName, &value)) {
        void* item = akHandlePolicy->vtable->open(akHandlePolicy, 0x41, akCObj);
        if (akHandlePolicy->vtable->accept(akHandlePolicy, value, item) || item == akHandlePolicy->vtable->current(akHandlePolicy)) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vtable->target(arVM), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptFragmentEventHandler

// @f4 0x14130a900  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSRefAlias {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_BGSRefAlias(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0xa1, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSRefAlias

// @f4 0x14130ab90  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler {
extern void* std_Func_impl_vftable_SingleActorArgument[];
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void** std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler(void** apThis)
{
	*apThis = std_Func_impl_vftable_SingleActorArgument;
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler

// @f4 0x14130abc0  VC/functional:239
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler {
extern void* std_Func_impl_vftable_SingleObjectRefrHandleArgument[];
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler(void** apThis)
{
	*apThis = std_Func_impl_vftable_SingleObjectRefrHandleArgument;
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b100  VC/xrefwrap:317
namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b120  VC/xrefwrap:415
namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b140  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler_2 {
extern void* std_Func_impl_vftable_SingleActorArgument[];
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void** std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler_2(void** apThis)
{
	*apThis = std_Func_impl_vftable_SingleActorArgument;
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130b170  VC/xrefwrap:317
namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b190  VC/xrefwrap:415
namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b1b0  VC/functional:239
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_2 {
extern void* std_Func_impl_vftable_SingleObjectRefrHandleArgument[];
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_2(void** apThis)
{
	*apThis = std_Func_impl_vftable_SingleObjectRefrHandleArgument;
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130b5d0  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler_3 {
extern void* std_Func_impl_vftable_SingleActorArgument[];
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void** std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler_3(void** apThis)
{
	*apThis = std_Func_impl_vftable_SingleActorArgument;
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_GameScript_SingleActorArgument_BGSGameScriptFragmentEventHandler_3

// @f4 0x14130b600  VC/functional:239
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_3 {
extern void* std_Func_impl_vftable_SingleObjectRefrHandleArgument[];
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_3(void** apThis)
{
	*apThis = std_Func_impl_vftable_SingleObjectRefrHandleArgument;
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_3

// @f4 0x14130c090  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_SingleSimpleArgument_uint[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_SingleSimpleArgument_uint), callable(source) {}
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130c1f0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleActorArgument {
void BSCore_CreateThreadScrapFunction_SingleActorArgument(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleActorArgument(void* apThis)
{
	BSCore_CreateThreadScrapFunction_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleActorArgument

// @f4 0x14130c210  VC/xrefwrap:317
namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130c230  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleActorArgument {

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*) throw();
void* ScrapHeap_Allocate(ScrapHeap*, uint32_t, uint32_t) throw();
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void*, const void*) throw();

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
        return (T*)ScrapHeap_Allocate(heap, (uint32_t)(n * sizeof(T)), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new (p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleActorArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleActorArgument(const SingleActorArgument& other) throw() {
            GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(this, &other);
        }
        ~SingleActorArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

typedef std::_Func_impl<
    std::_Callable_obj<GameScript::SingleActorArgument, false>,
    BSTThreadScrapSTLAllocator<void>,
    bool,
    BSScrapArray<BSScript::Variable>&,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil
> ImplType;

FuncLayout* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleActorArgument(FuncLayout* dst, std::allocator_arg_t, const BSTThreadScrapSTLAllocator<void>& _Ax, GameScript::SingleActorArgument _Func)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<ImplType> al(_Ax);
    ImplType* mem = al.allocate(1);
    dst->impl = new (mem) ImplType(_Func, _Ax);
    return dst;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleActorArgument

// @f4 0x14130c2f0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleObjectRefrHandleArgument {
void BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleObjectRefrHandleArgument(void* apThis)
{
	BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleObjectRefrHandleArgument

// @f4 0x14130c310  VC/xrefwrap:317
namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130c330  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleObjectRefrHandleArgument {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void MemoryManager_UpdateInitState(void*, void*) throw();
extern MemoryManager MemoryManager_Instance_cbuffer;
// The vtable of the callable block this constructor allocates.  src: reasoned (.rdata)
extern void* std_Func_impl_vftable_SingleObjectRefrHandleArgument[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new (p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleObjectRefrHandleArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        ~SingleObjectRefrHandleArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

// The callable block a std::function allocates for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(std_Func_impl_vftable_SingleObjectRefrHandleArgument), arg(a) {}
};

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130c330
FuncLayout* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleObjectRefrHandleArgument(FuncLayout* dst, void* apArgTag, const BSTThreadScrapSTLAllocator<void>& _Ax, GameScript::SingleObjectRefrHandleArgument _Func)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl> al(_Ax);
    FuncImpl* mem = al.allocate(1);
    dst->impl = new (mem) FuncImpl(_Func);
    return dst;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_SingleObjectRefrHandleArgument

// @f4 0x14130c3f0  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments(void* apThis)
{
	BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(apThis);
	return apThis;
}

// @f4 0x14130c440  VC/functional:618
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments {
// Allocates the callable stored in a std::function.  // src: PDB 1.10.155 — std::_Func_class::_Do_alloc
extern "C" void std_Func_class_Do_alloc_TopicInfoEventArguments(void* self, void* functor, char* scratch);

// Reference-counted handle base embedded in script objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Script speaker reference with its handle base at offset 0x20.  // src: PDB 1.10.155
struct SpeakerObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// Functor passed to the std::function constructor.  // src: PDB 1.10.155 — TopicInfoEventArguments
struct TopicInfoEventArguments
{
    SpeakerObject* spSpeaker;
};

struct FunctionBase
{
};

// std::function constructor for topic-info event arguments.  // src: PDB 1.10.155
FunctionBase* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments(FunctionBase* self, int allocatorTag, void* _Ax, TopicInfoEventArguments* _Func)
{
    char scratch;
    std_Func_class_Do_alloc_TopicInfoEventArguments(self, _Func, &scratch);
    SpeakerObject* speaker = _Func->spSpeaker;
    if (speaker != nullptr)
        speaker->handleRef.DecRefHandle();
    return self;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments

// @f4 0x14130c590  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:50
namespace ns_BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd {
struct Variable;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t tls_index;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct LocalVariable
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool BGSGameScriptFragmentEventHandler_lambda_17fdcae3_operator_call(const void* source, Object* destination);
bool BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call(const void* source, Object* destination);
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Object* array, uint32_t count);
void BSScript_Variable_Assign(LocalVariable* destination, const LocalVariable& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            LocalVariable* variable = static_cast<LocalVariable*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c590
bool BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd(const void* aInfoFunctor, const void* aArgFunctor, Object* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    Object infoArgs;
    infoArgs.Construct();

    bool succeeded = BGSGameScriptFragmentEventHandler_lambda_17fdcae3_operator_call(aInfoFunctor, &infoArgs);
    if (succeeded)
    {
        Object fragmentArgs;
        fragmentArgs.Construct();

        succeeded = BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call(aArgFunctor, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<LocalVariable*>(arArgs->heap.data)[index], static_cast<LocalVariable*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<LocalVariable*>(arArgs->heap.data)[infoCount + index], (const LocalVariable&)static_cast<LocalVariable*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace ns_BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd

// @f4 0x14130c760  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:50
namespace ns_BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f {
struct Variable;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t tls_index;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct LocalVariable
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool BGSGameScriptFragmentEventHandler_lambda_2389b5b4_operator_call(const void* source, Object* destination);
bool BGSGameScriptFragmentEventHandler_lambda_53c4cd4f_operator_call(const void* source, Object* destination);
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Object* array, uint32_t count);
void BSScript_Variable_Assign(LocalVariable* destination, const LocalVariable& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            LocalVariable* variable = static_cast<LocalVariable*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c760
bool BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f(const void* aInfoFunctor, const void* aArgFunctor, Object* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    Object infoArgs;
    infoArgs.Construct();

    bool succeeded = BGSGameScriptFragmentEventHandler_lambda_2389b5b4_operator_call(aInfoFunctor, &infoArgs);
    if (succeeded)
    {
        Object fragmentArgs;
        fragmentArgs.Construct();

        succeeded = BGSGameScriptFragmentEventHandler_lambda_53c4cd4f_operator_call(aArgFunctor, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<LocalVariable*>(arArgs->heap.data)[index], static_cast<LocalVariable*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<LocalVariable*>(arArgs->heap.data)[infoCount + index], (const LocalVariable&)static_cast<LocalVariable*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace ns_BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f

// @f4 0x14130c930  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:50
namespace ns_BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d {
struct Variable;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t tls_index;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct LocalVariable
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool BGSGameScriptFragmentEventHandler_lambda_cd67d977_operator_call(const void* source, Object* destination);
bool BGSGameScriptFragmentEventHandler_lambda_74a5677d_operator_call(const void* source, Object* destination);
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Object* array, uint32_t count);
void BSScript_Variable_Assign(LocalVariable* destination, const LocalVariable& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            LocalVariable* variable = static_cast<LocalVariable*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c930
bool BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d(const void* aInfoFunctor, const void* aArgFunctor, Object* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    Object infoArgs;
    infoArgs.Construct();

    bool succeeded = BGSGameScriptFragmentEventHandler_lambda_cd67d977_operator_call(aInfoFunctor, &infoArgs);
    if (succeeded)
    {
        Object fragmentArgs;
        fragmentArgs.Construct();

        succeeded = BGSGameScriptFragmentEventHandler_lambda_74a5677d_operator_call(aArgFunctor, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<LocalVariable*>(arArgs->heap.data)[index], static_cast<LocalVariable*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<LocalVariable*>(arArgs->heap.data)[infoCount + index], (const LocalVariable&)static_cast<LocalVariable*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace ns_BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d

// @f4 0x14130d050  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptFragmentEventHandler {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_SingleSimpleArgument_uint[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_SingleSimpleArgument_uint), callable(source) {}
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptFragmentEventHandler

// @f4 0x14130d100  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_SingleActorArgument {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char std_Func_impl_vftable_SingleActorArgument[];

__int64 GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(__int64, __int64);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction BSCore_CreateThreadScrapFunction_SingleActorArgument(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers((__int64)&tmp, (__int64)&arFunctor);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)ScrapHeap_Allocate(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)std_Func_impl_vftable_SingleActorArgument;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_SingleActorArgument

// @f4 0x14130d210  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char std_Func_impl_vftable_SingleObjectRefrHandleArgument[];

__int64 GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(__int64, __int64);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers((__int64)&tmp, (__int64)&arFunctor);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)ScrapHeap_Allocate(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)std_Func_impl_vftable_SingleObjectRefrHandleArgument;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_SingleObjectRefrHandleArgument

// @f4 0x14130d550  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_099db766 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_099db766;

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
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_099db766), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_099db766

// @f4 0x14130d6c0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_44d85ecd {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_44d85ecd;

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
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_44d85ecd), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_44d85ecd

// @f4 0x14130d760  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_53c4cd4f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_53c4cd4f;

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
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_53c4cd4f), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_53c4cd4f

// @f4 0x14130d830  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_672a9e28 {
// src: RTTI. std::function<bool (BSScrapArray<BSScript::Variable>&)> taking a lambda (lambda_672a9e28...) with
// BSTThreadScrapSTLAllocator: VS2012 <functional> _Func_class::_Do_alloc, which allocates the
// _Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&> from the
// thread scrap heap, constructs it from the lambda and stores it as the function's implementation.

extern const void* std_Func_impl_vftable_lambda_672a9e28;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return static_cast<T*>(ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda672a9e28
{
    void* capture00;
    void* capture08;
};

struct Lambda672a9e28FuncImpl
{
    Lambda672a9e28FuncImpl(const Lambda672a9e28& func,
        const BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>& al = BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>())
        : vftable(&std_Func_impl_vftable_lambda_672a9e28), callee(func), allocator(al)
    {
    }

    const void* vftable;
    Lambda672a9e28 callee;
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> allocator;
};

struct ScrapVariableArrayFunction
{
    void _Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax);

    void* space[3];                  // small-object storage
    Lambda672a9e28FuncImpl* impl;    // 18
};

void ScrapVariableArrayFunction::_Do_alloc(const Lambda672a9e28& _Val, BSTThreadScrapSTLAllocator<void> _Ax)
{
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> al = _Ax;
    Lambda672a9e28FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) Lambda672a9e28FuncImpl(_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_672a9e28

// @f4 0x14130d8d0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_74a5677d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_74a5677d;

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
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_74a5677d), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_74a5677d

// @f4 0x14130d970  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_79fdf6b8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_79fdf6b8;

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
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_79fdf6b8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_79fdf6b8

// @f4 0x14130da70  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_eaa26a7c {
extern const unsigned char std_Func_impl_vftable_lambda_eaa26a7c[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
void* ScrapHeap_Allocate(void* heap, size_t bytes, size_t alignment);

// Callable layout allocated inside the function implementation.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;
    void* event;
    void* owner;
    unsigned char reserved[8];
};

// Function object holding the implementation pointer at offset 0x18.  // src: PDB 1.10.155
struct FuncClass
{
    unsigned char reserved[0x18];
    FuncImpl* impl;
};

// Two captured pointers of the event-handler lambda.  // src: PDB 1.10.155
struct Callable
{
    void* event;
    void* owner;
};

// Stateless scrap allocator forwarded to the allocation hook.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
};

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// Allocates the callable in a scrap block and installs it in the function object.  // src: PDB 1.10.155
void std_Func_class_Do_alloc_lambda_eaa26a7c(FuncClass* self, Callable* _Val, ThreadScrapAllocator _Ax)
{
    FuncClass* p = self;
    Guard guard;
    guard.state = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    FuncImpl* impl = (FuncImpl*)ScrapHeap_Allocate(heap, sizeof(FuncImpl), __alignof(FuncImpl));
    if (impl != nullptr)
    {
        impl->vftable = std_Func_impl_vftable_lambda_eaa26a7c;
        impl->event = _Val->event;
        impl->owner = _Val->owner;
        p->impl = impl;
    }
    else
        p->impl = nullptr;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_eaa26a7c

// @f4 0x14130dba0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_SingleActorArgument {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_SingleActorArgument;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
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
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
void std_Func_class_Do_alloc_SingleActorArgument(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &std_Func_impl_vftable_SingleActorArgument;
        GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace ns_std_Func_class_Do_alloc_SingleActorArgument

// @f4 0x14130dce0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_TopicInfoEventArguments {
// src: RTTI vtable std::_Func_impl<_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_TopicInfoEventArguments[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_30dce0 {
    ThreadScrapSTLAllocator_30dce0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_30dce0 {
};

struct TESObjectREFR {
    uint8_t pad00[0x28];
    volatile long refCount;
};

struct EventArgumentPointer {
    TESObjectREFR* object;
    EventArgumentPointer(const EventArgumentPointer& rhs)
    {
        object = rhs.object;
        TESObjectREFR* ref = rhs.object;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
        }
        object = ref;
    }
};

struct TopicInfoEventArguments {
    EventArgumentPointer argument;
    uint8_t flag08;
    uint8_t pad09[7];
    void* rVM;
    TopicInfoEventArguments(const TopicInfoEventArguments& other)
        : argument(other.argument), flag08(other.flag08), rVM(other.rVM) {}
};

struct TopicInfoEventArgumentsFunctionImpl {
    const void* vtable;
    TopicInfoEventArguments callable;
    ThreadScrapAllocatorCopy_30dce0 allocator;
    explicit TopicInfoEventArgumentsFunctionImpl(const TopicInfoEventArguments& source)
        : vtable(std_Func_impl_vftable_TopicInfoEventArguments), callable(source) {}
};

struct ScriptArrayCallbackFunction_30dce0 {
    void* storage[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dce0
void std_Func_class_Do_alloc_TopicInfoEventArguments(ScriptArrayCallbackFunction_30dce0* function, const TopicInfoEventArguments& _Val)
{
    ThreadScrapSTLAllocator_30dce0 allocator;
    void* block = allocator.allocate(sizeof(TopicInfoEventArgumentsFunctionImpl));
    function->impl = block ? new (block) TopicInfoEventArgumentsFunctionImpl(_Val) : 0;
}
}   // namespace ns_std_Func_class_Do_alloc_TopicInfoEventArguments

// @f4 0x14130dd90  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_099db766 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_099db766;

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
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_099db766), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_099db766

// @f4 0x14130de60  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_443487bc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_443487bc;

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
struct ScriptArrayCallbackImpl_443487bc {
    explicit ScriptArrayCallbackImpl_443487bc(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_443487bc), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_443487bc_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_443487bc));
    function->impl = new (block) ScriptArrayCallbackImpl_443487bc(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_443487bc

// @f4 0x14130df00  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_44d85ecd {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_44d85ecd;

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
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_44d85ecd), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_44d85ecd

// @f4 0x14130dfa0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_53c4cd4f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_53c4cd4f;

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
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_53c4cd4f), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_53c4cd4f

// @f4 0x14130e070  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_672a9e28 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_672a9e28;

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
struct ScriptArrayCallbackImpl_672a9e28 {
    explicit ScriptArrayCallbackImpl_672a9e28(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_672a9e28), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_672a9e28_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_672a9e28));
    function->impl = new (block) ScriptArrayCallbackImpl_672a9e28(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_672a9e28

// @f4 0x14130e110  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_74a5677d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_74a5677d;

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
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_74a5677d), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_74a5677d

// @f4 0x14130e1b0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_79fdf6b8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_79fdf6b8;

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
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_79fdf6b8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_79fdf6b8

// @f4 0x14130e2b0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_eaa26a7c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_eaa26a7c;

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
struct ScriptArrayCallbackImpl_eaa26a7c {
    explicit ScriptArrayCallbackImpl_eaa26a7c(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_lambda_eaa26a7c), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_eaa26a7c_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_eaa26a7c));
    function->impl = new (block) ScriptArrayCallbackImpl_eaa26a7c(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_eaa26a7c

// @f4 0x14130e3e0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_SingleActorArgument {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_SingleActorArgument;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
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
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<GameScript::SingleAc in the 2019 PC symbols; placeholder name kept (template: std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::)
void std_Func_class_Reset_alloc_SingleActorArgument(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &std_Func_impl_vftable_SingleActorArgument;
        GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace ns_std_Func_class_Reset_alloc_SingleActorArgument

// @f4 0x14130e480  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_SingleObjectRefrHandleArgument {

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void MemoryManager_UpdateInitState(void*, void*) throw();
// The vtable of the callable block this reset allocates.  src: reasoned (.rdata)
extern void* std_Func_impl_vftable_SingleObjectRefrHandleArgument[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new (p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    class SingleObjectRefrHandleArgument {
    public:
        void* pArg;
        void* rVM;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        bool operator()(BSScrapArray<BSScript::Variable>&) {
            return false;
        }
    };
}

// The callable block a std::function stores for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(std_Func_impl_vftable_SingleObjectRefrHandleArgument), arg(a) {}
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130e480
void std_Func_class_Reset_alloc_SingleObjectRefrHandleArgument(void* self, GameScript::SingleObjectRefrHandleArgument& _Val, BSTThreadScrapSTLAllocator<void> _Ax)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl> al(_Ax);
    FuncImpl* mem = al.allocate(1);
    FuncImpl** pSlot = reinterpret_cast<FuncImpl**>(static_cast<char*>(self) + 0x18);
    if (mem) {
        new (mem) FuncImpl(_Val);
        *pSlot = mem;
    } else {
        *pSlot = 0;
    }
}
}   // namespace ns_std_Func_class_Reset_alloc_SingleObjectRefrHandleArgument

// @f4 0x14130ea60  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130ea90  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_BGSGameScriptFragmentEventHandler {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_BGSGameScriptFragmentEventHandler(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f070  VC/xrefwrap:409
namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandler {
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_obj_GameScript_SingleActorArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandler

// @f4 0x14130f090  VC/xrefwrap:404
namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_obj_GameScript_SingleActorArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130f0b0  VC/xrefwrap:409
namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandl {
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandl(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandl

// @f4 0x14130f0d0  VC/xrefwrap:404
namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandl_2 {
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void* apThis);

void* std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandl_2(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_Callable_obj_BGSGameScriptFragmentEventHandl_2

// @f4 0x14130f200  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_dtor_bool_BSScript {
void BSTThreadScrapFunction_dtor_bool_BSScript(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace ns_BSTThreadScrapFunction_dtor_bool_BSScript

// @f4 0x14130f470  VC/functional:515
namespace ns_std_Func_class_dtor_BSTSmartPointer_Object {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSTSmartPointer_Object(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSTSmartPointer_Object

// @f4 0x14130f570  VC/functional:239
namespace ns_std_Func_impl_dtor_SingleActorArgument {
extern const unsigned char std_Func_base_vftable_BSScrapArray[];
extern const unsigned char std_Func_impl_vftable_SingleActorArgument[];

// Reference-counted handle base embedded in script argument objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Object carrying the handle base at offset 0x20.  // src: PDB 1.10.155 — TESObjectREFR layout
struct TESObjectREFR
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// std::function implementation holding a single actor argument; the callable
// stores the actor pointer at offset 8.  // src: PDB 1.10.155
struct FuncImplActor
{
    const void* vftable;
    TESObjectREFR* pObject;
};

// Destructor of the std::function wrapper for GameScript::SingleActorArgument.  // src: PDB 1.10.155
void std_Func_impl_dtor_SingleActorArgument(FuncImplActor* self)
{
    self->vftable = std_Func_impl_vftable_SingleActorArgument;
    TESObjectREFR* object = self->pObject;
    if (object != nullptr)
        object->handleRef.DecRefHandle();
    self->vftable = std_Func_base_vftable_BSScrapArray;
}
}   // namespace ns_std_Func_impl_dtor_SingleActorArgument

// @f4 0x14130f5c0  VC/functional:239
namespace ns_std_Func_impl_dtor_SingleObjectRefrHandleArgument {
extern "C" void* std_Func_impl_vftable_SingleObjectRefrHandleArgument;
extern "C" void* std_Func_base_vftable_BSScrapArray;


struct Cls {
    void* vtable;
    uint8_t* ptr;
};

extern "C" void std_Func_impl_dtor_SingleObjectRefrHandleArgument(Cls* self)
{
    self->vtable = &std_Func_impl_vftable_SingleObjectRefrHandleArgument;
    uint8_t* p = self->ptr;
    if (p != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(p + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(rc);
        }
    }
    self->vtable = &std_Func_base_vftable_BSScrapArray;
}
}   // namespace ns_std_Func_impl_dtor_SingleObjectRefrHandleArgument

// @f4 0x14130f610  VC/functional:239
namespace ns_std_Func_impl_dtor_TopicInfoEventArguments {
extern void* std_Func_impl_vftable_TopicInfoEventArguments[];
extern void* std_Func_base_vftable_BSScrapArray[];

// Shared control block that the holder points into; the reference count sits at offset 8.
struct ControlBlock {
    void* vtable;
    long refCount;
};

// Holds a pointer to a shared control block; the vtable slot is switched to the base table on exit.
struct FunctorHandle {
    void* vtable;
    char* block;
};

// Drops one reference on the control block embedded at block + 0x20. When the new count has its low 10 bits clear,
// the block's slot 1 (destroy) is called.
void std_Func_impl_dtor_TopicInfoEventArguments(FunctorHandle* self) {
    self->vtable = std_Func_impl_vftable_TopicInfoEventArguments;
    char* block = self->block;
    if (block != nullptr) {
        ControlBlock* control = (ControlBlock*)(block + 0x20);
        if ((_InterlockedDecrement(&control->refCount) & 0x3ff) == 0) {
            ((void (*)(void*))((void**)control->vtable)[1])(control);
        }
    }
    self->vtable = std_Func_base_vftable_BSScrapArray;
}
}   // namespace ns_std_Func_impl_dtor_TopicInfoEventArguments

// @f4 0x14130f660  VC/functional:637
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_bool_BSScript();
};

void ObjectStub::std_function_dtor_bool_BSScript()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}

// @f4 0x14130f740  game/script/BGSGameScriptArgumentHelpers.h:51
namespace ns_GameScript_SingleSimpleArgument_unsigned_int_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    uint32_t f0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x14130f740
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 1);
    {
        uint32_t v0 = src.f0;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(arArgs.data[0]);
    }
    return true;
}
}   // namespace ns_GameScript_SingleSimpleArgument_unsigned_int_operator_call

// @f4 0x14130f860
namespace ns_BSTEventSink_TESPackageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPackageEvent;

// src: RTTI (BSTEventSink<TESPackageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESPackageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESPackageEvent>::BSTEventSink_TESPackageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESPackageEvent_scalar_deleting_dtor

// @f4 0x14130f8b0
namespace ns_BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPerkEntryRunEvent;

// src: RTTI (BSTEventSink<TESPerkEntryRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESPerkEntryRunEvent>::BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor

// @f4 0x14130f900
namespace ns_BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStageEvent;

// src: RTTI (BSTEventSink<TESQuestStageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStageEvent>::BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor

// @f4 0x14130f950
namespace ns_BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSceneActionEvent;

// src: RTTI (BSTEventSink<TESSceneActionEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSceneActionEvent>::BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor

// @f4 0x14130f9a0
namespace ns_BSTEventSink_TESSceneEvent_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, int);
struct TESSceneEvent;
extern void* BSTEventSink_TESSceneEvent_vftable[];
struct SceneSink { void* vtable; };
SceneSink* BSTEventSink_TESSceneEvent_scalar_deleting_dtor(SceneSink* sink, unsigned char flags) {
    sink->vtable = BSTEventSink_TESSceneEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESSceneEvent_scalar_deleting_dtor

// @f4 0x14130f9f0
namespace ns_BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESScenePhaseEvent;

// src: RTTI (BSTEventSink<TESScenePhaseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESScenePhaseEvent>::BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor

// @f4 0x14130fa40
namespace ns_BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTopicInfoEvent;

// src: RTTI (BSTEventSink<TESTopicInfoEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESTopicInfoEvent>::BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor

// @f4 0x14130fa90
namespace ns_BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TerminalMenuItemRunEvent;

// src: RTTI (BSTEventSink<TerminalMenuItemRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TerminalMenuItemRunEvent>::BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor

// @f4 0x14130fae0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_099db766 {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_099db766(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_099db766(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_099db766

// @f4 0x14130fb30
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_10a9a02b {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_10a9a02b(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_10a9a02b

// @f4 0x14130fb80
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_443487bc {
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

void* std_Func_impl_scalar_deleting_dtor_lambda_443487bc(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_443487bc

// @f4 0x14130fbd0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_44d85ecd {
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

void* std_Func_impl_scalar_deleting_dtor_lambda_44d85ecd(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_44d85ecd

// @f4 0x14130fc20
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_53c4cd4f {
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

void* std_Func_impl_scalar_deleting_dtor_lambda_53c4cd4f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_53c4cd4f

// @f4 0x14130fc70
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5b7ab3e5 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSFixedString[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_5b7ab3e5(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_5b7ab3e5(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSFixedString;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_5b7ab3e5

// @f4 0x14130fcc0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_672a9e28 {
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

void* std_Func_impl_scalar_deleting_dtor_lambda_672a9e28(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_672a9e28

// @f4 0x14130fd10
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_74a5677d {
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

void* std_Func_impl_scalar_deleting_dtor_lambda_74a5677d(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_74a5677d

// @f4 0x14130fd60
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_79fdf6b8 {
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

void* std_Func_impl_scalar_deleting_dtor_lambda_79fdf6b8(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_79fdf6b8

// @f4 0x14130fdb0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_837b3483 {
struct StringCallback
{
    const void* vtable;
};

struct MemoryManager;
extern const char std_Func_base_vftable_BSFixedString;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

StringCallback* std_Func_impl_scalar_deleting_dtor_lambda_837b3483(StringCallback* callback, uint32_t flags)
{
    callback->vtable = &std_Func_base_vftable_BSFixedString;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callback, false);
    }
    return callback;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_837b3483

// @f4 0x14130fe00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c7271046 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c7271046(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c7271046

// @f4 0x14130fe50
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_eaa26a7c {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_BSScrapArray[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArgumentCallable
{
    const void* dispatch;

    ScriptArgumentCallable* std_Func_impl_scalar_deleting_dtor_lambda_eaa26a7c(uint8_t deleteFlags);
};

ScriptArgumentCallable* ScriptArgumentCallable::std_Func_impl_scalar_deleting_dtor_lambda_eaa26a7c(uint8_t deleteFlags)
{
    dispatch = std_Func_base_vftable_BSScrapArray;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_eaa26a7c

// @f4 0x14130fea0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_SingleSimpleArgument_BSTThreadScrapSTLAllocator {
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

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_SingleSimpleArgument_BSTThreadScrapSTLAllocator(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_SingleSimpleArgument_BSTThreadScrapSTLAllocator

// @f4 0x14130fef0
namespace ns_std_Func_impl_scalar_deleting_dtor_SingleActorArgument {
struct Object;
struct TESObjectREFR;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    TESObjectREFR* m8; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_BSScrapArray[];
extern unsigned char std_Func_impl_vftable_SingleActorArgument[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_dtor_SingleActorArgument(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_SingleActorArgument;
    if (apArg1->m8 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    apArg1->m0 = std_Func_base_vftable_BSScrapArray;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_SingleActorArgument

// @f4 0x14130ff80
namespace ns_std_Func_impl_scalar_deleting_dtor_SingleObjectRefrHandleArgument {
struct Object;
struct TESObjectREFR;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    TESObjectREFR* m8; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_BSScrapArray[];
extern unsigned char std_Func_impl_vftable_SingleObjectRefrHandleArgument[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_dtor_SingleObjectRefrHandleArgument(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_SingleObjectRefrHandleArgument;
    if (apArg1->m8 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    apArg1->m0 = std_Func_base_vftable_BSScrapArray;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_SingleObjectRefrHandleArgument

// @f4 0x141310010
namespace ns_std_Func_impl_scalar_deleting_dtor_TopicInfoEventArguments {
struct Object;
struct TESObjectREFR;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    TESObjectREFR* m8; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_BSScrapArray[];
extern unsigned char std_Func_impl_vftable_TopicInfoEventArguments[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_dtor_TopicInfoEventArguments(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_TopicInfoEventArguments;
    if (apArg1->m8 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    apArg1->m0 = std_Func_base_vftable_BSScrapArray;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_TopicInfoEventArguments

// @f4 0x1413100a0
namespace ns_GameScript_FragmentEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_FragmentEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_FragmentEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_FragmentEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_FragmentEventHandler_scalar_deleting_dtor

// @f4 0x141310100  bsscript/bsscripttypetraitsint.inl:211
namespace ns_BSScript_TypeTraits_unsigned_int_CreateVarFromValue {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int BSScript_TypeInfo_GetRawType(void*, int);

void* BSScript_TypeTraits_unsigned_int_CreateVarFromValue(Object* apArg1, int akValue)
{
    void* tmp;
    tmp = 0;
    (*(int*)&tmp) = 3;
    apArg1->m0 = tmp;
    (&apArg1->m8)[0] = 0;
    if (BSScript_TypeInfo_GetRawType(apArg1, akValue) == 3)
    {
        apArg1->m8 = (void*)(unsigned __int64)(unsigned int)akValue;
    }
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_unsigned_int_CreateVarFromValue

// @f4 0x141310150  bsscript/bsscripttypetraitsobject.inl:433
namespace ns_BSScript_TypeTraits_BGSRefAlias_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSRefAlias(void* apThis);

void* BSScript_TypeTraits_BGSRefAlias_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSRefAlias(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSRefAlias_CreateVarFromValue

// @f4 0x141310170  bsscript/bsscripttypetraitsobject.inl:433
void BSScript_Internal_CreateVarFromValue_TESPackage_BGSGameScriptFragmentEventHandler(void* apThis);

void* BSScript_TypeTraits_TESPackage_CreateVarFromValue_BGSGameScriptFragmentEventHandler(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESPackage_BGSGameScriptFragmentEventHandler(apThis);
	return apThis;
}

// @f4 0x1413101d0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSRefAlias_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSRefAlias_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 161, &p)) {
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
}   // namespace ns_BSScript_TypeTraits_BGSRefAlias_QTypeInfo

// @f4 0x141310250  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESPackage_QTypeInfo_BGSGameScriptFragmentEventHandler {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESPackage_QTypeInfo_BGSGameScriptFragmentEventHandler(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 82, &p)) {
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
}   // namespace ns_BSScript_TypeTraits_TESPackage_QTypeInfo_BGSGameScriptFragmentEventHandler

// @f4 0x1413102d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_099db766 {
// vtable of std::_Func_impl<_Callable_obj<lambda_099db766...>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_lambda_099db766;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_099db766;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_099db766

// @f4 0x141310350  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_10a9a02b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_10a9a02b;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_10a9a02b;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_10a9a02b

// @f4 0x1413103d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_443487bc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_443487bc;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_443487bc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_443487bc

// @f4 0x141310450  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_44d85ecd {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_44d85ecd;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_44d85ecd;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_44d85ecd

// @f4 0x1413104d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_53c4cd4f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_53c4cd4f;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_53c4cd4f;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_53c4cd4f

// @f4 0x141310550  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_5b7ab3e5 {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* std_Func_impl_vftable_lambda_5b7ab3e5[];

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, void, BSFixedString&>, written out
// as a stand-in. src: RTTI

// _Func_base: only the vtable pointer.
struct FuncBase {
    const void* const* vtable;
    FuncBase(const void* const* table) : vtable(table) {}
};

// _Callable_obj of a lambda with one 8-byte capture.
struct LambdaCallable {
    const void* capture;
    LambdaCallable(const LambdaCallable& other) : capture(other.capture) {}
};

// BSTThreadScrapSTLAllocator rebound to the 0x18-byte _Func_impl: stateless, allocates from the thread's scrap heap.
// Its user-declared destructor gives the default-argument temporary in the copy an unwind state.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x18, 8);
    }
};

struct LambdaFuncImpl : FuncBase {
    LambdaCallable callee;
    ScrapAllocator allocator;

    LambdaFuncImpl(const LambdaCallable& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(std_Func_impl_vftable_lambda_5b7ab3e5), callee(value), allocator(alloc)
    {
    }

    LambdaFuncImpl* std_Func_impl_Copy_BSFixedString(void* where);
};

// _Copy: clones the callable into where, or into a new scrap-heap block when where is null.
LambdaFuncImpl* LambdaFuncImpl::std_Func_impl_Copy_BSFixedString(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    ::new (_Where) LambdaFuncImpl(callee);
    return static_cast<LambdaFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_5b7ab3e5

// @f4 0x1413105d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_672a9e28 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_672a9e28;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_672a9e28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_672a9e28

// @f4 0x141310650  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_74a5677d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_74a5677d;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_74a5677d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_74a5677d

// @f4 0x1413106d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_79fdf6b8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_79fdf6b8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_79fdf6b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_79fdf6b8

// @f4 0x141310750  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_837b3483 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_837b3483;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_837b3483;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_837b3483

// @f4 0x1413107d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c7271046 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_c7271046;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_c7271046;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c7271046

// @f4 0x141310850  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_eaa26a7c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_eaa26a7c;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_eaa26a7c;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_eaa26a7c

// @f4 0x1413108d0  VC/functional:239
namespace ns_std_Func_impl_Copy_SingleSimpleArgument_uint {
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_SingleSimpleArgument_uint[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_SingleSimpleArgument_uint), kCallable(a) {}
};

void* std_Func_impl_Copy_SingleSimpleArgument_uint(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_SingleSimpleArgument_uint

// @f4 0x141310950  VC/functional:239
namespace ns_std_Func_impl_Copy_SingleActorArgument {
// The function-object implementation being copied: a vtable followed by the
// captured argument.  src: RTTI
struct FuncImpl {
    void* vtable;     // 0x00
    uint8_t pad08[0x18];
};

// The vtable of the copied implementation.  src: RTTI
extern "C" char std_Func_impl_vftable_SingleActorArgument[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The engine memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Returns the per-thread scrap heap of the memory manager.  src: traced callee
extern "C" void* MemoryManager_GetThreadScrapHeap(void* manager);

// Allocates a block from the scrap heap.  src: traced callee
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

// Copies the captured argument into the destination.  src: traced callee
extern "C" void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* dest, void* source);

// A marker slot reserved on the stack for the copy.  src: reasoned name
struct ScrapMarker {
    volatile long value;  // 0x00
};

// Copies the function object into the given storage, allocating it first when
// no storage is supplied.  src: RTTI
FuncImpl* std_Func_impl_Copy_SingleActorArgument(FuncImpl* source, FuncImpl* where)
{
    ScrapMarker marker;
    marker.value = 0;
    FuncImpl* dest = where;
    if (dest == NULL) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        dest = (FuncImpl*)ScrapHeap_Allocate(heap, 0x20, 8);
    }

    if (dest != NULL) {
        dest->vtable = std_Func_impl_vftable_SingleActorArgument;
        GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(&dest->pad08, &source->pad08);
    }

    return dest;
}
}   // namespace ns_std_Func_impl_Copy_SingleActorArgument

// @f4 0x1413109e0  VC/functional:239
namespace ns_std_Func_impl_Copy_SingleObjectRefrHandleArgument {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_SingleObjectRefrHandleArgument[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);
void GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(void*, void*);

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_SingleObjectRefrHandleArgument(void* src, void* mem)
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
        mem = ScrapHeap_Allocate(heap, 0x20, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = std_Func_impl_vftable_SingleObjectRefrHandleArgument;
        GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers((uint8_t*)mem + 8, (uint8_t*)src + 8);
    }
    return mem;
}
}   // namespace ns_std_Func_impl_Copy_SingleObjectRefrHandleArgument

// @f4 0x141310a70  VC/functional:239
namespace ns_std_Func_impl_Copy_TopicInfoEventArguments {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_TopicInfoEventArguments[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, int, int);


struct Entry {
    void* vtable;
    TESObjectREFR* ref;
    uint8_t flag;
    uint8_t pad11[0x7];
    uint64_t extra;
};

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_TopicInfoEventArguments(Entry* src, void* mem)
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
        mem = ScrapHeap_Allocate(heap, 0x28, 8);
    }
    Entry* dst = (Entry*)mem;
    if (dst != nullptr)
    {
        dst->vtable = std_Func_impl_vftable_TopicInfoEventArguments;
        dst->ref = src->ref;
        TESObjectREFR* r = src->ref;
        if (r != nullptr)
        {
            _InterlockedIncrement((long*)&r->m_uiRefCount);
        }
        dst->ref = r;
        dst->flag = src->flag;
        dst->extra = src->extra;
    }
    return dst;
}
}   // namespace ns_std_Func_impl_Copy_TopicInfoEventArguments

// @f4 0x141310b10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_099db766 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_099db766...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda099db766FuncImpl
{
    virtual Lambda099db766FuncImpl* _Copy(void* where) = 0;
    virtual Lambda099db766FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda099db766FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda099db766FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_099db766

// @f4 0x141310b70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_10a9a02b {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_10a9a02b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda10a9a02bFuncImpl
{
    virtual Lambda10a9a02bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda10a9a02bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda10a9a02bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda10a9a02bFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_10a9a02b

// @f4 0x141310bd0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_443487bc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_443487bc...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda443487bcFuncImpl
{
    virtual Lambda443487bcFuncImpl* _Copy(void* where) = 0;
    virtual Lambda443487bcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda443487bcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda443487bcFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_443487bc

// @f4 0x141310c30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_44d85ecd {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_44d85ecd...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda44d85ecdFuncImpl
{
    virtual Lambda44d85ecdFuncImpl* _Copy(void* where) = 0;
    virtual Lambda44d85ecdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda44d85ecdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda44d85ecdFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_44d85ecd

// @f4 0x141310c90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_53c4cd4f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_53c4cd4f...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda53c4cd4fFuncImpl
{
    virtual Lambda53c4cd4fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda53c4cd4fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda53c4cd4fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda53c4cd4fFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_53c4cd4f

// @f4 0x141310cf0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_5b7ab3e5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5b7ab3e5...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda5b7ab3e5FuncImpl
{
    virtual Lambda5b7ab3e5FuncImpl* _Copy(void* where) = 0;
    virtual Lambda5b7ab3e5FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5b7ab3e5FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5b7ab3e5FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_5b7ab3e5

// @f4 0x141310d50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_672a9e28 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_672a9e28...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda672a9e28FuncImpl
{
    virtual Lambda672a9e28FuncImpl* _Copy(void* where) = 0;
    virtual Lambda672a9e28FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda672a9e28FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda672a9e28FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_672a9e28

// @f4 0x141310db0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_74a5677d {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_74a5677d...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda74a5677dFuncImpl
{
    virtual Lambda74a5677dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda74a5677dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda74a5677dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda74a5677dFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_74a5677d

// @f4 0x141310e10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_79fdf6b8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_79fdf6b8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda79fdf6b8FuncImpl
{
    virtual Lambda79fdf6b8FuncImpl* _Copy(void* where) = 0;
    virtual Lambda79fdf6b8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda79fdf6b8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda79fdf6b8FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_79fdf6b8

// @f4 0x141310e70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_837b3483 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_837b3483...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda837b3483FuncImpl
{
    virtual Lambda837b3483FuncImpl* _Copy(void* where) = 0;
    virtual Lambda837b3483FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda837b3483FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda837b3483FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_837b3483

// @f4 0x141310ed0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c7271046 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c7271046...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac7271046FuncImpl
{
    virtual Lambdac7271046FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac7271046FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac7271046FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac7271046FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c7271046

// @f4 0x141310f30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_eaa26a7c {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eaa26a7c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaeaa26a7cFuncImpl
{
    virtual Lambdaeaa26a7cFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeaa26a7cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeaa26a7cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeaa26a7cFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_eaa26a7c

// @f4 0x141310f90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_SingleSimpleArgument_uint {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct SingleSimpleArgumentFuncImpl
{
    virtual SingleSimpleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentFuncImpl() {}

    unsigned int argument;   // the wrapped SingleSimpleArgument<unsigned int>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_SingleSimpleArgument_uint

// @f4 0x141310ff0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_SingleActorArgument {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleActorArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleActorArgumentFuncImpl
{
    virtual SingleActorArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleActorArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleActorArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleActorArgumentFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_SingleActorArgument

// @f4 0x141311050  VC/functional:239
namespace ns_std_Func_impl_Delete_this_SingleObjectRefrHandleArgument {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleObjectRefrHandleArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleObjectRefrHandleArgumentFuncImpl
{
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleObjectRefrHandleArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleObjectRefrHandleArgumentFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_SingleObjectRefrHandleArgument

// @f4 0x1413110b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_TopicInfoEventArguments {
// src: RTTI. std::_Func_impl<std::_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct TopicInfoEventArgumentsFuncImpl
{
    virtual TopicInfoEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual TopicInfoEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~TopicInfoEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void TopicInfoEventArgumentsFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_TopicInfoEventArguments

// @f4 0x141311110  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_099db766 {
extern "C" void BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd(void* rcx, void* rdx, void* r8);

void std_Func_impl_Do_call_lambda_099db766(void* rcx, void* _V0, void* r8) {
    void* r8_val = _V0;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd(rcx_val, rdx_val, r8_val);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_099db766

// @f4 0x141311120  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_10a9a02b {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call(void*);

void std_Func_impl_Do_call_lambda_10a9a02b(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_10a9a02b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_10a9a02b

// @f4 0x141311130  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_443487bc {
// src: PDB 1.10.155
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_call

bool BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d(void *arg0, void *arg1, void *arg2);

struct FuncImplStorage {
	void *unk0;
	void *infoArgs;
	void *fragmentArgs;
};

bool std_Func_impl_Do_call_lambda_443487bc(FuncImplStorage *func, void *_V0) {
	return BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d(func->infoArgs, func->fragmentArgs, _V0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_443487bc

// @f4 0x141311140  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_44d85ecd {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call(void*);

void std_Func_impl_Do_call_lambda_44d85ecd(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_44d85ecd_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_44d85ecd

// @f4 0x141311150  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_53c4cd4f {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_53c4cd4f_operator_call(void*);

void std_Func_impl_Do_call_lambda_53c4cd4f(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_53c4cd4f_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_53c4cd4f

// @f4 0x141311160  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_5b7ab3e5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_5b7ab3e5_operator_call(void*);

void std_Func_impl_Do_call_lambda_5b7ab3e5(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_5b7ab3e5_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_5b7ab3e5

// @f4 0x141311170  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_672a9e28 {
extern "C" void BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f(void* rcx, void* rdx, void* r8);

void std_Func_impl_Do_call_lambda_672a9e28(void* rcx, void* _V0, void* r8) {
    void* r8_val = _V0;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f(rcx_val, rdx_val, r8_val);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_672a9e28

// @f4 0x141311180  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_74a5677d {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_74a5677d_operator_call(void*);

void std_Func_impl_Do_call_lambda_74a5677d(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_74a5677d_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_74a5677d

// @f4 0x141311190  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_79fdf6b8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_79fdf6b8_operator_call(void*);

void std_Func_impl_Do_call_lambda_79fdf6b8(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_79fdf6b8_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_79fdf6b8

// @f4 0x1413111a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_837b3483 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call(void*);

void std_Func_impl_Do_call_lambda_837b3483(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_837b3483_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_837b3483

// @f4 0x1413111b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_c7271046 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_c7271046_operator_call(void*);

void std_Func_impl_Do_call_lambda_c7271046(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_c7271046_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c7271046

// @f4 0x1413111c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_eaa26a7c {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptFragmentEventHandler_lambda_eaa26a7c_operator_call(void*);

void std_Func_impl_Do_call_lambda_eaa26a7c(Object* apArg1)
{
    BGSGameScriptFragmentEventHandler_lambda_eaa26a7c_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_eaa26a7c

// @f4 0x1413111d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_SingleSimpleArgument_uint {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleSimpleArgument_unsigned_int_operator_call(void*);

void std_Func_impl_Do_call_SingleSimpleArgument_uint(Object* apArg1)
{
    GameScript_SingleSimpleArgument_unsigned_int_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_SingleSimpleArgument_uint

// @f4 0x1413111e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_SingleActorArgument {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleActorArgument_operator_call(void*);

void std_Func_impl_Do_call_SingleActorArgument(Object* apArg1)
{
    GameScript_SingleActorArgument_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_SingleActorArgument

// @f4 0x1413111f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_SingleObjectRefrHandleArgument {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleObjectRefrHandleArgument_operator_call(void*);

void std_Func_impl_Do_call_SingleObjectRefrHandleArgument(Object* apArg1)
{
    GameScript_SingleObjectRefrHandleArgument_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_SingleObjectRefrHandleArgument

// @f4 0x141311200  VC/functional:239
namespace ns_std_Func_impl_Do_call_TopicInfoEventArguments {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TopicInfoEventArguments_operator_call(void*);

void std_Func_impl_Do_call_TopicInfoEventArguments(Object* apArg1)
{
    TopicInfoEventArguments_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_TopicInfoEventArguments

// @f4 0x141311210  VC/xrefwrap:326
void* std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311220  VC/xrefwrap:321
void* std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311230  VC/xrefwrap:326
void* std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311240  VC/xrefwrap:321
void* std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311250  VC/xrefwrap:326
void* std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311260  VC/xrefwrap:321
void* std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311270  VC/xrefwrap:326
void* std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311280  VC/xrefwrap:321
void* std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311290  VC/xrefwrap:326
void* std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x1413112a0  VC/xrefwrap:321
void* std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x1413112b0  VC/xrefwrap:326
void* std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x1413112c0  VC/xrefwrap:321
void* std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x1413112d0  VC/xrefwrap:326
void* std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x1413112e0  VC/xrefwrap:321
void* std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x1413112f0  VC/xrefwrap:326
void* std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311300  VC/xrefwrap:321
void* std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311310  VC/xrefwrap:326
void* std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311320  VC/xrefwrap:321
void* std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311330  VC/xrefwrap:326
void* std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311340  VC/xrefwrap:321
void* std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311350  VC/xrefwrap:326
void* std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311360  VC/xrefwrap:321
void* std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311370  VC/xrefwrap:326
void* std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311380  VC/xrefwrap:321
void* std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311390  VC/xrefwrap:326
void* std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x1413113a0  VC/xrefwrap:321
void* std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x1413113b0  VC/xrefwrap:326
void* std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x1413113c0  VC/xrefwrap:321
void* std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x1413113d0  VC/xrefwrap:326
void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x1413113e0  VC/xrefwrap:321
void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x1413113f0  VC/xrefwrap:326
void* std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}

// @f4 0x141311400  VC/xrefwrap:321
void* std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}

// @f4 0x141311410  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_099db766 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_099db766(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_099db766

// @f4 0x141311420  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_10a9a02b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_10a9a02b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_10a9a02b

// @f4 0x141311430  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_443487bc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_443487bc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_443487bc

// @f4 0x141311440  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_44d85ecd {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_44d85ecd(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_44d85ecd

// @f4 0x141311450  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_53c4cd4f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_53c4cd4f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_53c4cd4f

// @f4 0x141311460  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_5b7ab3e5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_5b7ab3e5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_5b7ab3e5

// @f4 0x141311470  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_672a9e28 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_672a9e28(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_672a9e28

// @f4 0x141311480  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_74a5677d {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_74a5677d(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_74a5677d

// @f4 0x141311490  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_79fdf6b8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_79fdf6b8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_79fdf6b8

// @f4 0x1413114a0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_837b3483 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_837b3483(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_837b3483

// @f4 0x1413114b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c7271046 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c7271046(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c7271046

// @f4 0x1413114c0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_eaa26a7c {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_eaa26a7c(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_eaa26a7c

// @f4 0x1413114d0  VC/functional:239
namespace ns_std_Func_impl_Get_SingleSimpleArgument_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_SingleSimpleArgument_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_SingleSimpleArgument_uint

// @f4 0x1413114e0  VC/functional:239
namespace ns_std_Func_impl_Get_SingleActorArgument {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_SingleActorArgument(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_SingleActorArgument

// @f4 0x1413114f0  VC/functional:239
namespace ns_std_Func_impl_Get_SingleObjectRefrHandleArgument {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_SingleObjectRefrHandleArgument(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_SingleObjectRefrHandleArgument

// @f4 0x141311500  VC/functional:239
namespace ns_std_Func_impl_Get_TopicInfoEventArguments {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_TopicInfoEventArguments(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_TopicInfoEventArguments

// @f4 0x141311510  VC/functional:515
class NiPointer {
public:
    bool std_Func_class_Local_BSTSmartPointer_Object();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSTSmartPointer_Object()
{
    return pointer == this;
}

// @f4 0x141311520  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_099db766 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_099db766;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_099db766;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_099db766

// @f4 0x1413115a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_10a9a02b {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_10a9a02b;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_10a9a02b;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_10a9a02b

// @f4 0x141311620  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_443487bc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_443487bc;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_443487bc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_443487bc

// @f4 0x1413116a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_44d85ecd {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_44d85ecd;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_44d85ecd;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_44d85ecd

// @f4 0x141311720  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_53c4cd4f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_53c4cd4f;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_53c4cd4f;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_53c4cd4f

// @f4 0x1413117a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_5b7ab3e5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_5b7ab3e5;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5b7ab3e59f7cb440b252086626e4a60d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_5b7ab3e5_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_5b7ab3e5;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_5b7ab3e5

// @f4 0x141311820  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_672a9e28 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_672a9e28;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_672a9e28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_672a9e28

// @f4 0x1413118a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_74a5677d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_74a5677d;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_74a5677d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_74a5677d

// @f4 0x141311920  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_79fdf6b8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_79fdf6b8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_79fdf6b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_79fdf6b8

// @f4 0x1413119a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_837b3483 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_837b3483;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_837b3483;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_837b3483

// @f4 0x141311a20  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c7271046 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_c7271046;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_c7271046;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_c7271046

// @f4 0x141311aa0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_eaa26a7c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_eaa26a7c;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_eaa26a7c;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_eaa26a7c

// @f4 0x141311ba0  VC/functional:239
namespace ns_std_Func_impl_Move_SingleActorArgument {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_SingleActorArgument;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(void* destination, const void* source);

struct ThreadScrapSTLAllocator_311ba0 {
    ThreadScrapSTLAllocator_311ba0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct SingleActorArgument {
    uint64_t actorHandle;
};

struct SingleActorArgumentFuncImpl {
    const void* vtable;
    SingleActorArgument callable;
    ThreadScrapSTLAllocator_311ba0 allocator;
    uint64_t pad28;
};

// src: PC_PDB_2019 0x141311ba0
SingleActorArgumentFuncImpl* std_Func_impl_Move_SingleActorArgument(SingleActorArgumentFuncImpl* self, void* _Where)
{
    ThreadScrapSTLAllocator_311ba0 allocator;
    SingleActorArgumentFuncImpl* result = static_cast<SingleActorArgumentFuncImpl*>(_Where);
    if (!result) {
        result = static_cast<SingleActorArgumentFuncImpl*>(allocator.allocate(sizeof(SingleActorArgumentFuncImpl)));
    }
    if (result) {
        result->vtable = &std_Func_impl_vftable_SingleActorArgument;
        GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(&result->callable, &self->callable);
    }
    return result;
}
}   // namespace ns_std_Func_impl_Move_SingleActorArgument

// @f4 0x141311d90  VC/functional:239
// src: reasoned name

extern unsigned char lambda_099db766_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_099db766()
{
    return lambda_099db766_RTTI_Type_Descriptor;
}

// @f4 0x141311da0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_10a9a02b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_10a9a02b()
{
    return lambda_10a9a02b_RTTI_Type_Descriptor;
}

// @f4 0x141311db0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_443487bc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_443487bc()
{
    return lambda_443487bc_RTTI_Type_Descriptor;
}

// @f4 0x141311dc0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_44d85ecd_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_44d85ecd()
{
    return lambda_44d85ecd_RTTI_Type_Descriptor;
}

// @f4 0x141311dd0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_53c4cd4f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_53c4cd4f()
{
    return lambda_53c4cd4f_RTTI_Type_Descriptor;
}

// @f4 0x141311de0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_5b7ab3e5_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_5b7ab3e5()
{
    return lambda_5b7ab3e5_RTTI_Type_Descriptor;
}

// @f4 0x141311df0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_672a9e28_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_672a9e28()
{
    return lambda_672a9e28_RTTI_Type_Descriptor;
}

// @f4 0x141311e00  VC/functional:239
// src: reasoned name

extern unsigned char lambda_74a5677d_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_74a5677d()
{
    return lambda_74a5677d_RTTI_Type_Descriptor;
}

// @f4 0x141311e10  VC/functional:239
// src: reasoned name

extern unsigned char lambda_79fdf6b8_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_79fdf6b8()
{
    return lambda_79fdf6b8_RTTI_Type_Descriptor;
}

// @f4 0x141311e20  VC/functional:239
// src: reasoned name

extern unsigned char lambda_837b3483_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_837b3483()
{
    return lambda_837b3483_RTTI_Type_Descriptor;
}

// @f4 0x141311e30  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c7271046_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c7271046()
{
    return lambda_c7271046_RTTI_Type_Descriptor;
}

// @f4 0x141311e40  VC/functional:239
// src: reasoned name

extern unsigned char lambda_eaa26a7c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_eaa26a7c()
{
    return lambda_eaa26a7c_RTTI_Type_Descriptor;
}

// @f4 0x141311e50  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_SingleSimpleArgument_unsigned_int_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_SingleSimpleArgument_uint()
{
    return GameScript_SingleSimpleArgument_unsigned_int_RTTI_Type_Descriptor;
}

// @f4 0x141311e60  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_SingleActorArgument_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_SingleActorArgument()
{
    return GameScript_SingleActorArgument_RTTI_Type_Descriptor;
}

// @f4 0x141311e70  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_SingleObjectRefrHandleArgument_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_SingleObjectRefrHandleArgument()
{
    return GameScript_SingleObjectRefrHandleArgument_RTTI_Type_Descriptor;
}

// @f4 0x141311e80  VC/functional:239
// src: reasoned name

extern unsigned char TopicInfoEventArguments_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_TopicInfoEventArguments()
{
    return TopicInfoEventArguments_RTTI_Type_Descriptor;
}

// @f4 0x141311e90  VC/functional:515
namespace ns_std_Func_class_Tidy_BSTSmartPointer_Object {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSTSmartPointer_Object(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSTSmartPointer_Object

// @f4 0x141311ec0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_099db766 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_099db766(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_099db766

// @f4 0x141311f10  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_10a9a02b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_10a9a02b(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_10a9a02b

// @f4 0x141311f60  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_443487bc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_443487bc(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_443487bc

// @f4 0x141311fb0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_44d85ecd {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_44d85ecd(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_44d85ecd

// @f4 0x141312000  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_53c4cd4f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_53c4cd4f(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_53c4cd4f

// @f4 0x141312050  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_5b7ab3e5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_5b7ab3e5(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_5b7ab3e5

// @f4 0x1413120a0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_672a9e28 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_672a9e28(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_672a9e28

// @f4 0x1413120f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_74a5677d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_74a5677d(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_74a5677d

// @f4 0x141312140  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_79fdf6b8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_79fdf6b8(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_79fdf6b8

// @f4 0x141312190  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_837b3483 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_837b3483(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_837b3483

// @f4 0x1413121e0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c7271046 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_c7271046(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c7271046

// @f4 0x141312230  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_eaa26a7c {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_eaa26a7c(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_eaa26a7c

// @f4 0x141312280  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_SingleSimpleArgument_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_SingleSimpleArgument_uint(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_SingleSimpleArgument_uint

// @f4 0x1413122d0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_SingleActorArgument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_SingleActorArgument(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_SingleActorArgument

// @f4 0x141312320  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_SingleObjectRefrHandleArgument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_SingleObjectRefrHandleArgument(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_SingleObjectRefrHandleArgument

// @f4 0x141312370  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_TopicInfoEventArguments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_TopicInfoEventArguments(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_TopicInfoEventArguments

// @f4 0x1413123c0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_099db766 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_099db766(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_099db766

// @f4 0x141312410  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_10a9a02b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_10a9a02b(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_10a9a02b

// @f4 0x141312460  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_443487bc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_443487bc(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_443487bc

// @f4 0x1413124b0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_44d85ecd {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_44d85ecd(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_44d85ecd

// @f4 0x141312500  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_53c4cd4f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_53c4cd4f(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_53c4cd4f

// @f4 0x141312550  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_5b7ab3e5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_5b7ab3e5(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_5b7ab3e5

// @f4 0x1413125a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_672a9e28 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_672a9e28(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_672a9e28

// @f4 0x1413125f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_74a5677d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_74a5677d(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_74a5677d

// @f4 0x141312640  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_79fdf6b8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_79fdf6b8(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_79fdf6b8

// @f4 0x141312690  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_837b3483 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_837b3483(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_837b3483

// @f4 0x1413126e0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c7271046 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_c7271046(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c7271046

// @f4 0x141312730  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_eaa26a7c {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_eaa26a7c(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_eaa26a7c

// @f4 0x141312780  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_SingleSimpleArgument_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_SingleSimpleArgument_uint(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_SingleSimpleArgument_uint

// @f4 0x1413127d0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_SingleActorArgument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_SingleActorArgument(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_SingleActorArgument

// @f4 0x141312820  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_SingleObjectRefrHandleArgument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_SingleObjectRefrHandleArgument(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_SingleObjectRefrHandleArgument

// @f4 0x141312870  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_TopicInfoEventArguments {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_TopicInfoEventArguments(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_TopicInfoEventArguments

// @f4 0x142ad2df0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e20  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptFragmentEventHandler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ad2e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e40  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptFragmentEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptFragmentEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptFragmentEventHandler);
}

// @f4 0x142ad2e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameScriptFragmentEventHandler {
extern float DEG_1_BGSGameScriptFragmentEventHandler;
extern float DEG_15_BGSGameScriptFragmentEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptFragmentEventHandler()
{
    DEG_15_BGSGameScriptFragmentEventHandler = DEG_1_BGSGameScriptFragmentEventHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptFragmentEventHandler {
extern float DEG_TO_RAD_BGSGameScriptFragmentEventHandler;
extern float DEG_1_BGSGameScriptFragmentEventHandler;

void init_DEG_1_BGSGameScriptFragmentEventHandler()
{
    DEG_1_BGSGameScriptFragmentEventHandler = DEG_TO_RAD_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2ea0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptFragmentEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptFragmentEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptFragmentEventHandler, 0);
}

// @f4 0x142ad2eb0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:32
namespace ns_init_OnActionEventC {
class BSFixedString;

extern BSFixedString OnActionEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnActionEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnActionEventC()
{
    BSFixedString_ctor_char(&OnActionEventC, "OnAction");
    atexit_atonexit(atexit_OnActionEventC);
}
}   // namespace ns_init_OnActionEventC

// @f4 0x142ad2ee0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:33
namespace ns_init_OnBeginEventC {
class BSFixedString;

extern BSFixedString OnBeginEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnBeginEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnBeginEventC()
{
    BSFixedString_ctor_char(&OnBeginEventC, "OnBegin");
    atexit_atonexit(atexit_OnBeginEventC);
}
}   // namespace ns_init_OnBeginEventC

// @f4 0x142ad2f10  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:34
namespace ns_init_OnChangeEventC {
class BSFixedString;

extern BSFixedString OnChangeEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnChangeEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnChangeEventC()
{
    BSFixedString_ctor_char(&OnChangeEventC, "OnChange");
    atexit_atonexit(atexit_OnChangeEventC);
}
}   // namespace ns_init_OnChangeEventC

// @f4 0x142ad2f40  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:35
namespace ns_init_OnEndEventC {
class BSFixedString;

extern BSFixedString OnEndEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnEndEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnEndEventC()
{
    BSFixedString_ctor_char(&OnEndEventC, "OnEnd");
    atexit_atonexit(atexit_OnEndEventC);
}
}   // namespace ns_init_OnEndEventC

// @f4 0x142ad2f70  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:36
namespace ns_init_OnEntryRunEventC {
class BSFixedString;

extern BSFixedString OnEntryRunEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnEntryRunEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnEntryRunEventC()
{
    BSFixedString_ctor_char(&OnEntryRunEventC, "OnEntryRun");
    atexit_atonexit(atexit_OnEntryRunEventC);
}
}   // namespace ns_init_OnEntryRunEventC

// @f4 0x142ad2fa0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:37
namespace ns_init_OnMenuItemRunEventC {
class BSFixedString;

extern BSFixedString OnMenuItemRunEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnMenuItemRunEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnMenuItemRunEventC()
{
    BSFixedString_ctor_char(&OnMenuItemRunEventC, "OnMenuItemRun");
    atexit_atonexit(atexit_OnMenuItemRunEventC);
}
}   // namespace ns_init_OnMenuItemRunEventC

// @f4 0x142ad2fd0  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:38
namespace ns_init_OnPhaseBeginEventC {
class BSFixedString;

extern BSFixedString OnPhaseBeginEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnPhaseBeginEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnPhaseBeginEventC()
{
    BSFixedString_ctor_char(&OnPhaseBeginEventC, "OnPhaseBegin");
    atexit_atonexit(atexit_OnPhaseBeginEventC);
}
}   // namespace ns_init_OnPhaseBeginEventC

// @f4 0x142ad3000  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:39
namespace ns_init_OnPhaseEndEventC {
class BSFixedString;

extern BSFixedString OnPhaseEndEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnPhaseEndEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnPhaseEndEventC()
{
    BSFixedString_ctor_char(&OnPhaseEndEventC, "OnPhaseEnd");
    atexit_atonexit(atexit_OnPhaseEndEventC);
}
}   // namespace ns_init_OnPhaseEndEventC

// @f4 0x142ad3030  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:40
namespace ns_init_OnStageSetEventC {
class BSFixedString;

extern BSFixedString OnStageSetEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnStageSetEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnStageSetEventC()
{
    BSFixedString_ctor_char(&OnStageSetEventC, "OnStageSet");
    atexit_atonexit(atexit_OnStageSetEventC);
}
}   // namespace ns_init_OnStageSetEventC

// @f4 0x142ad3060  game/script/eventhandlers/BGSGameScriptFragmentEventHandler.cpp:41
namespace ns_init_OnStartEventC {
class BSFixedString;

extern BSFixedString OnStartEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnStartEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnStartEventC()
{
    BSFixedString_ctor_char(&OnStartEventC, "OnStart");
    atexit_atonexit(atexit_OnStartEventC);
}
}   // namespace ns_init_OnStartEventC

// @f4 0x142ad3090  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptFragmentEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptFragmentEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptFragmentEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad30b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler {
extern float DEG_15_BGSGameScriptFragmentEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler = DEG_15_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad30d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptFragmentEventHandler {
extern float DEG_1_BGSGameScriptFragmentEventHandler;
extern float fSmallAngleS_BGSGameScriptFragmentEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptFragmentEventHandler()
{
    fSmallAngleS_BGSGameScriptFragmentEventHandler = DEG_1_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptFragmentEventHandler

// @f4 0x142ad30f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler {
extern float DEG_1_BGSGameScriptFragmentEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler = DEG_1_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3110  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptFragmentEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3140  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptFragmentEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptFragmentEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3170  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptFragmentEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad31a0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptFragmentEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad31d0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3200  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptFragmentEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptFragmentEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptFragmentEventHandler = fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler = fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler = fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3230  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptFragmentEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptFragmentEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptFragmentEventHandler = fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler = fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler = fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf7250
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

// @f4 0x142bf72b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptFragmentEventHandler

// @f4 0x142bf72c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptFragmentEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptFragmentEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptFragmentEventHandler

// @f4 0x142bf72d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptFragmentEventHandler

// @f4 0x142bf72e0
namespace ns_atexit_OnActionEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnActionEventC;
void BSFixedString_dtor(void *object);

void atexit_OnActionEventC() { BSFixedString_dtor(&OnActionEventC); }
}   // namespace ns_atexit_OnActionEventC

// @f4 0x142bf72f0
namespace ns_atexit_OnBeginEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnBeginEventC;
void BSFixedString_dtor(void *object);

void atexit_OnBeginEventC() { BSFixedString_dtor(&OnBeginEventC); }
}   // namespace ns_atexit_OnBeginEventC

// @f4 0x142bf7300
namespace ns_atexit_OnChangeEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnChangeEventC;
void BSFixedString_dtor(void *object);

void atexit_OnChangeEventC() { BSFixedString_dtor(&OnChangeEventC); }
}   // namespace ns_atexit_OnChangeEventC

// @f4 0x142bf7310
namespace ns_atexit_OnEndEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnEndEventC;
void BSFixedString_dtor(void *object);

void atexit_OnEndEventC() { BSFixedString_dtor(&OnEndEventC); }
}   // namespace ns_atexit_OnEndEventC

// @f4 0x142bf7320
namespace ns_atexit_OnEntryRunEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnEntryRunEventC;
void BSFixedString_dtor(void *object);

void atexit_OnEntryRunEventC() { BSFixedString_dtor(&OnEntryRunEventC); }
}   // namespace ns_atexit_OnEntryRunEventC

// @f4 0x142bf7330
namespace ns_atexit_OnMenuItemRunEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnMenuItemRunEventC;
void BSFixedString_dtor(void *object);

void atexit_OnMenuItemRunEventC() { BSFixedString_dtor(&OnMenuItemRunEventC); }
}   // namespace ns_atexit_OnMenuItemRunEventC

// @f4 0x142bf7340
namespace ns_atexit_OnPhaseBeginEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPhaseBeginEventC;
void BSFixedString_dtor(void *object);

void atexit_OnPhaseBeginEventC() { BSFixedString_dtor(&OnPhaseBeginEventC); }
}   // namespace ns_atexit_OnPhaseBeginEventC

// @f4 0x142bf7350
namespace ns_atexit_OnPhaseEndEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPhaseEndEventC;
void BSFixedString_dtor(void *object);

void atexit_OnPhaseEndEventC() { BSFixedString_dtor(&OnPhaseEndEventC); }
}   // namespace ns_atexit_OnPhaseEndEventC

// @f4 0x142bf7360
namespace ns_atexit_OnStageSetEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnStageSetEventC;
void BSFixedString_dtor(void *object);

void atexit_OnStageSetEventC() { BSFixedString_dtor(&OnStageSetEventC); }
}   // namespace ns_atexit_OnStageSetEventC

// @f4 0x142bf7370
namespace ns_atexit_OnStartEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnStartEventC;
void BSFixedString_dtor(void *object);

void atexit_OnStartEventC() { BSFixedString_dtor(&OnStartEventC); }
}   // namespace ns_atexit_OnStartEventC

// @f4 0x142bf7380
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf7390
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf73a0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf73b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf73c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler
