// Functions of game/script/eventhandlers/BGSGameScriptCombatEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <functional>
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/VarType.h"
#include "TESObjectREFR.h"
#include "shared/EffectSetting.h"
#include "BSTArray_inst.h"
#include "shared/AlwaysMatchFunctor.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"

// @f4 0x1412ea6e0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1500
namespace ns_GameScript_CombatEventHandler_DropAllRunningData {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

extern "C" {
    void __fastcall BSTScatterTableBase_KillTable_HitRegistrationList(void* tbl, void* fn, bool bFree);
    void __fastcall BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList(void* tbl, void* fn, bool bFree);
    void __fastcall BSTScatterTableBase_KillTable_RadiationDamageRegistrationList(void* tbl, void* fn, bool bFree);
    void __fastcall BSTScatterTableKernel_NoOpFunctor_HitRegistrationList(uint64_t* k, void* v);
    void __fastcall BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList(uint64_t* k, void* v);
    void __fastcall BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList(uint64_t* k, void* v);
}

struct CombatEventHandler {
    uint8_t unk0[0x28];
    BSSpinLock m_28;
    uint8_t unk1[8];
    uint8_t m_38[0x28];
    BSSpinLock m_60;
    uint8_t unk2[8];
    uint8_t m_70[0x28];
    BSSpinLock m_98;
    uint8_t unk3[8];
    uint8_t m_a8[0x28];

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x1412ea6e0
void CombatEventHandler::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    {
        BSAutoLock<BSSpinLock> guard(m_28);
        BSTScatterTableBase_KillTable_HitRegistrationList(m_38, BSTScatterTableKernel_NoOpFunctor_HitRegistrationList, false);
    }
    {
        BSAutoLock<BSSpinLock> guard(m_60);
        BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList(m_70, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList, false);
    }
    {
        BSAutoLock<BSSpinLock> guard(m_98);
        BSTScatterTableBase_KillTable_RadiationDamageRegistrationList(m_a8, BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList, false);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_DropAllRunningData

// @f4 0x1412ea820  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1522
namespace ns_GameScript_CombatEventHandler_SaveGame {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

class Unknown_Arg;

// The pair of arguments handed on to each handler.
struct Unknown_Pair {
    void* first;
    void* second;
};

// A handler list guarded by the spin lock in front of it.
class LocalUnknown {
public:
    bool GameScript_SaveMap_HitRegistrationList(uint64_t* scratch, Unknown_Pair* pair, Unknown_Arg* arg, void* first, void* second);
    bool GameScript_SaveMap_MagicEffectApplyRegistrationList(uint64_t* scratch, Unknown_Pair* pair, Unknown_Arg* arg, void* first, void* second);
    bool GameScript_SaveMap_RadiationDamageRegistrationList(uint64_t* scratch, Unknown_Pair* pair, Unknown_Arg* arg, void* first, void* second);

    uint64_t unk00;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

class CombatEventHandler {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSSpinLock lock28;
    LocalUnknown list30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSSpinLock lock60;
    LocalUnknown list68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    BSSpinLock lock98;
    LocalUnknown listA0;

    bool GameScript_CombatEventHandler_SaveGame(Unknown_Arg* arg, void* first, void* second);
};

// Runs the three handler lists in turn, each under its own lock, and stops at the first one that declines.
bool CombatEventHandler::GameScript_CombatEventHandler_SaveGame(Unknown_Arg* aSaveLoadInterface, void* aHandleReaderWriter, void* arStorage)
{
    ContextScope context(0x12);
    Unknown_Pair handleSave;
    handleSave.first = aHandleReaderWriter;
    handleSave.second = arStorage;
    uint64_t handleSort;
    bool result;
    {
        Locker locker(&lock28);
        result = list30.GameScript_SaveMap_HitRegistrationList(&handleSort, &handleSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    if (result) {
        {
            Locker locker(&lock60);
            result = list68.GameScript_SaveMap_MagicEffectApplyRegistrationList(&handleSort, &handleSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
        }
        if (result) {
            Locker locker(&lock98);
            result = listA0.GameScript_SaveMap_RadiationDamageRegistrationList(&handleSort, &handleSave, aSaveLoadInterface, aHandleReaderWriter, arStorage);
        }
    }
    return result;
}
}   // namespace ns_GameScript_CombatEventHandler_SaveGame

// @f4 0x1412ea9b0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1560
namespace ns_GameScript_CombatEventHandler_LoadGame {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Pair {
    void* a3;
    void* a4;
};

struct Obj {
    uint8_t unk00[0x28];
    BSSpinLock lock_28;
    uint8_t sub_30[0x30];
    BSSpinLock lock_60;
    uint8_t sub_68[0x30];
    BSSpinLock lock_98;
    uint8_t sub_a0[0x30];

    bool TargetFunc(void* a2, void* a3, void* a4, uint16_t a5, void* a6);
};

extern "C" bool GameScript_LoadMap_HitRegistrationList(void* sub, Pair* p, void* a2, void* a3, void* a4, void* a6);
extern "C" bool GameScript_LoadMap_MagicEffectApplyRegistrationList(void* sub, Pair* p, void* a2, void* a3, void* a4, void* a6);
extern "C" bool GameScript_LoadMap_RadiationDamageRegistrationList(void* sub, Pair* p, void* a2, void* a3, void* a4, void* a6);

bool Obj::TargetFunc(void* aSaveLoadInterface, void* aHandleReaderWriter, void* aStorage, uint16_t aLoadVersion, void* arDataValid) {
    MemTagGuard tag(0x12);
    Pair handleLoad;
    handleLoad.a3 = aHandleReaderWriter;
    handleLoad.a4 = aStorage;
    bool ok;
    {
        LockGuard g1(&lock_28);
        ok = GameScript_LoadMap_HitRegistrationList(sub_30, &handleLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    if (ok) {
        LockGuard g2(&lock_60);
        ok = GameScript_LoadMap_MagicEffectApplyRegistrationList(sub_68, &handleLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    if (ok && aLoadVersion >= 4) {
        LockGuard g3(&lock_98);
        ok = GameScript_LoadMap_RadiationDamageRegistrationList(sub_a0, &handleLoad, aSaveLoadInterface, aHandleReaderWriter, aStorage, arDataValid);
    }
    return ok;
}
}   // namespace ns_GameScript_CombatEventHandler_LoadGame

// @f4 0x1412eab50  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1599
namespace ns_GameScript_CombatEventHandler_RegisterForHitEvent {
class TESForm;
// Thread-local state value; saved, set for the duration of the call, then restored.
extern __declspec(thread) int etMemContextS;

// Scoped lock over a BSSpinLock pointer.  src: modding community (BSAutoLock)
struct LocalBSAutoLock
{
    BSSpinLock* lock;

    explicit LocalBSAutoLock(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~LocalBSAutoLock()
    {
        if (lock)
            lock->Unlock();
    }
};

// The key and the addresses of the remaining arguments, forwarded together.
// Saves the thread-local state, sets it, and restores it on scope exit.
struct StateScope
{
    int saved;
    explicit StateScope(int state) : saved(etMemContextS) { etMemContextS = state; }
    ~StateScope() { etMemContextS = saved; }
};

struct Arguments
{
    void** key;
    void** arg4;
    void** arg5;
    void** arg6;
    void** arg7;
    void** arg8;
    void** arg9;
    void** arg10;
    void** arg11;
};

struct Map;
void GameScript_AddToMapAndCall_HitRegistrationList(Map* map, void** arg3, Arguments* arguments);

struct CombatEventHandler
{
    char pad00[0x28];
    BSSpinLock lock;             // 0x28
    char map[8];                 // 0x30

    void GameScript_CombatEventHandler_RegisterForHitEvent(void** key, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8, void* arg9, void* arg10, void* arg11);
};

// Under the lock (and with the thread-local state set to 0x12), forwards a non-null key and the arguments to the map.
void CombatEventHandler::GameScript_CombatEventHandler_RegisterForHitEvent(void** apObject, void* ahTarget, void* ahCauseFilter, void* apSourceFilter, void* apProjectileFilter, void* aePowerHitFilter, void* aeSneakHitFilter, void* aeBashHitFilter, void* aeBlockHitFilter, void* abMatchFilter)
{
    if (*apObject)
    {
        StateScope state(0x12);
        LocalBSAutoLock guard(&lock);
        Arguments arguments = { apObject, &ahCauseFilter, &apSourceFilter, &apProjectileFilter, &aePowerHitFilter, &aeSneakHitFilter, &aeBashHitFilter, &aeBlockHitFilter, &abMatchFilter };
        GameScript_AddToMapAndCall_HitRegistrationList((Map*)map, &ahTarget, &arguments);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_RegisterForHitEvent

// @f4 0x1412eac80  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1625
namespace ns_GameScript_CombatEventHandler_UnregisterForHitEvent {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

struct HitFilter {
    uint64_t* ptrs[9];
};

extern "C" {
    void __fastcall GameScript_GetFromMapCallAndClear_lambda_4bdb1f7d(void* map, uint64_t* out, HitFilter* filter);
}

struct CombatEventHandler {
    uint8_t unk0[0x28];
    BSSpinLock m_28;
    uint8_t m_30[0x30];

    void UnregisterForHitEvent(
        uint64_t* pHandle, uint64_t a3, uint64_t a4,
        uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
        uint64_t a9, uint64_t a10, uint64_t a11);
};

// src: PC_PDB_2019 0x1412eac80
void CombatEventHandler::UnregisterForHitEvent(
    uint64_t* apObject, uint64_t ahTarget, uint64_t ahCauseFilter,
    uint64_t apSourceFilter, uint64_t apProjectileFilter, uint64_t aePowerHitFilter, uint64_t aeSneakHitFilter,
    uint64_t aeBashHitFilter, uint64_t aeBlockHitFilter, uint64_t abMatchFilter) {
    if (*apObject == 0) {
        return;
    }
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> guard(m_28);
    HitFilter filter;
    filter.ptrs[0] = apObject;
    filter.ptrs[1] = &ahCauseFilter;
    filter.ptrs[2] = &apSourceFilter;
    filter.ptrs[3] = &apProjectileFilter;
    filter.ptrs[4] = &aePowerHitFilter;
    filter.ptrs[5] = &aeSneakHitFilter;
    filter.ptrs[6] = &aeBashHitFilter;
    filter.ptrs[7] = &aeBlockHitFilter;
    filter.ptrs[8] = &abMatchFilter;
    GameScript_GetFromMapCallAndClear_lambda_4bdb1f7d(m_30, &ahTarget, &filter);
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForHitEvent

// @f4 0x1412eadb0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1641
namespace ns_GameScript_CombatEventHandler_UnregisterForAllHitEvents {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class IVirtualMachine {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void* GetHandleSource();   // +0x198
};

// GameScript::(anonymous namespace)::UnregisterForAllEvents<GameScript::Internal::HitRegistrationList>
void GameScript_UnregisterForAllEvents_HitRegistrationList(const ObjectPtr& a_object, uint64_t a_target, void* a_source, void* a_list);

namespace GameScript {
class CombatEventHandler {
public:
    void UnregisterForAllHitEvents(const ObjectPtr& apObject, uint64_t ahTarget);


    uint8_t unk00[0x20];
    IVirtualMachine* source;   // +0x20
    BSSpinLock lock;            // +0x28
    uint8_t hitRegistrations[8];   // +0x30
};
}

// src: PC_PDB_2019 0x1412eadb0
// When the object is set: removes all its hit registrations for the target, under the lock, with memory context 0x12.
void GameScript::CombatEventHandler::UnregisterForAllHitEvents(const ObjectPtr& apObject, uint64_t ahTarget)
{
    if (apObject.ptr) {
        MemoryContextScope context(0x12);
        BSAutoLock<BSSpinLock> guard(lock);
        GameScript_UnregisterForAllEvents_HitRegistrationList(apObject, ahTarget, source->GetHandleSource(), hitRegistrations);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForAllHitEvents

// @f4 0x1412eb070  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1735
namespace ns_GameScript_CombatEventHandler_RegisterForMagicEffectApplyEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> struct BSTSmartPointer
{
    T* pPtr;
    operator bool() const { return pPtr != 0; }
};
class TESForm;

namespace GameScript
{
    // The arguments of one magic-effect-apply registration, handed by reference to the map update.
    struct MagicEffectApplyRegistration
    {
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject;
        unsigned __int64& ahCasterFilter;
        const TESForm*& apEffectFilter;
        bool& abMatchFilter;
    };

    // Adds the registration to the list kept for the target (creating it when needed).
    void AddToMapAndCall(void* events, const unsigned __int64& ahTarget, const MagicEffectApplyRegistration& registration) throw();

    class CombatEventHandler
    {
    public:
        void RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject,
            unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter);

        char pad00[0x60];
        BSSpinLock MagicEffectApplyLock;             // 0x60
        char MagicEffectApplyEvents[0x30];           // 0x68 BSTHashMap
    };

    // src: PC_PDB_2019 0x1412eb070
    void CombatEventHandler::RegisterForMagicEffectApplyEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject,
        unsigned __int64 ahTarget, unsigned __int64 ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter)
    {
        if (apObject)
        {
            MemoryContextScope scope(0x12);
            BSAutoLock<BSSpinLock> locker(MagicEffectApplyLock);
            MagicEffectApplyRegistration registration = { apObject, ahCasterFilter, apEffectFilter, abMatchFilter };
            AddToMapAndCall(MagicEffectApplyEvents, ahTarget, registration);
        }
    }
}
}   // namespace ns_GameScript_CombatEventHandler_RegisterForMagicEffectApplyEvent

// @f4 0x1412eb230  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1771
namespace ns_GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


class IVirtualMachine
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* Get();              // 0x198
};

struct Table;
void GameScript_UnregisterForAllEvents_MagicEffectApplyRegistrationList(void** a, void* b, void* c, Table* table) throw();

class CombatEventHandler
{
public:
    void GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(void** a, void* b);

    char pad00[0x20];
    IVirtualMachine* source;       // 0x20
    char pad28[0x60 - 0x28];
    BSSpinLock lock;                // 0x60
    char table[1];                  // 0x68
};

void CombatEventHandler::GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(void** apObject, void* ahTarget)
{
    if (*apObject)
    {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock guard(&lock);
        GameScript_UnregisterForAllEvents_MagicEffectApplyRegistrationList(apObject, ahTarget, source->Get(), (Table*)table);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents

// @f4 0x1412eb630  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:1874
namespace ns_GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// Holds a spin lock until the scope ends.
struct Locker
{
    Locker(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, NULL); }
    ~Locker()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class IObjectHandlePolicy
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02();
    virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void* GetValue() throw(); // 0x30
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual IObjectHandlePolicy* GetData() throw(); // 0x198
};

struct GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents_Target
{
    void* object;
};

void GameScript_UnregisterForAllEvents_RadiationDamageRegistrationList(GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents_Target* target, void* value, IObjectHandlePolicy* data, void* extra) throw();

// Reasoned: under the owner's lock and memory context 0x12, hands the source's data to the target.
struct CombatEventHandler
{
    void GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents_Target* target);

    uint8_t               unk00[0x20];
    IVirtualMachine* source; // 0x20
    uint8_t               unk28[0x70];
    BSSpinLock            lock;   // 0x98
    uint8_t               extra[8]; // 0xa0
};

void CombatEventHandler::GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents_Target* apObject)
{
    if (apObject->object)
    {
        MemoryContextScope context(0x12);
        Locker   locker(&lock);
        IObjectHandlePolicy* data = source->GetData();
        GameScript_UnregisterForAllEvents_RadiationDamageRegistrationList(apObject, data->GetValue(), data, extra);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents

// @f4 0x1412ebea0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:2040
namespace ns_GameScript_CombatEventHandler_ForceReleaseObject {
struct CombatEventHandler {
    uint64_t unk00[5];
    BSSpinLock lock_28;
    uint64_t unk30;
    uint64_t sub_38[5];
    BSSpinLock lock_60;
    uint64_t unk68;
    uint64_t sub_70[5];
    BSSpinLock lock_98;
    uint64_t unka0;
    uint64_t sub_a8;
};

extern void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0435c71e(void* sub, void** pArg);
extern void BSTScatterTableBase_ConditionalRemoveImpl_lambda_f8aa3e0c(void* sub, void** pArg);
extern void BSTScatterTableBase_ConditionalRemoveImpl_lambda_889af603(void* sub, void** pArg);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock(nullptr);
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

void __fastcall GameScript_CombatEventHandler_ForceReleaseObject(CombatEventHandler* self, void* arg) {
    {
        LockGuard guard(&self->lock_28);
        void* a = arg;
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_0435c71e(self->sub_38, &a);
    }
    {
        LockGuard guard(&self->lock_60);
        void* a = arg;
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_f8aa3e0c(self->sub_70, &a);
    }
    {
        LockGuard guard(&self->lock_98);
        void* a = arg;
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_889af603(&self->sub_a8, &a);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_ForceReleaseObject

// @f4 0x1412ebfa0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:2066
namespace ns_GameScript_CombatEventHandler_HandleChanged {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* ptr)
    {
        if (ptr) ptr->IncRef();
        return ptr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer, 8 bytes: the object)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther);

    operator bool() const { return pObject != 0; }

    T* pObject;
};

template <class T, template <class> class RefManager>
BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    T* pOld = pObject;
    if (pOld != arOther.pObject)
    {
        pObject = RefManager<T>::Acquire(arOther.pObject);
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }
    return *this;
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    void Clear();

    Key key;                       // 0x00
    Value value;                   // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

template <class Key, class Storage>
struct BSTScatterTableEntry<Key, Key, Storage>
{
    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class EntryAllocator, unsigned int BucketCount>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(const value_type&) const { return true; }
    };

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, Functor& arFunctor);
    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, Functor& arFunctor);

    static unsigned int Hash(const key_type& akKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }

    entry_type* GetNewEntry();

    unsigned int uiUnk00;      // 0x00
    unsigned int uiSize;       // 0x04
    unsigned int uiFree;       // 0x08
    unsigned int uiLastFree;   // 0x0C
    entry_type* pTerminator;   // 0x10
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, Functor& arFunctor)
{
    bool bRemoved = false;
    if (apEntries)
    {
        entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
        if (pEntry->pNext)
        {
            entry_type* pPrev = 0;
            while (pEntry->key != akKey)
            {
                pPrev = pEntry;
                pEntry = pEntry->pNext;
                if (pEntry == pTerminator)
                    return bRemoved;
            }
            if (arFunctor(pEntry->value))
            {
                bRemoved = true;
                entry_type* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrev)
                        pPrev->pNext = pTerminator;
                    pEntry->Clear();
                }
                else
                {
                    pEntry->Clear();
                    memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                    pNext->pNext = 0;
                }
                ++uiFree;
            }
        }
    }
    return bRemoved;
}

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;

    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = akKey;
        new (&pEntry->value) value_type(akValue);
        pEntry->pNext = pTerminator;
        --uiFree;
        return true;
    }

    entry_type* pSearch = pEntry;
    do
    {
        if (pSearch->key == akKey)
        {
            pSearch->value = akValue;
            return true;
        }
        pSearch = pSearch->pNext;
    } while (pSearch != pTerminator);

    entry_type* pNew = GetNewEntry();
    if (!pNew)
        return false;

    entry_type* pHome = &apEntries[Hash(pEntry->key) & (uiSize - 1)];
    if (pHome == pEntry)
    {
        pNew->key = akKey;
        new (&pNew->value) value_type(akValue);
        pNew->pNext = pEntry->pNext;
        pEntry->pNext = pNew;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
        pHome->pNext = pNew;
        pEntry->key = akKey;
        new (&pEntry->value) value_type(akValue);
        pEntry->pNext = pTerminator;
    }
    return true;
}

// Out-of-line specializations without unique shared-map bindings.
void BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(void* apTable);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    ~BSTScatterTableBase();

    entry_type* FindEntry(unsigned int auiHash, const key_type& akKey) const
    {
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const key_type& akKey, value_type& arValue) const
    {
        entry_type* pFound = FindEntry(this->Hash(akKey), akKey);
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    bool Remove(const key_type& akKey)
    {
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return this->ConditionalRemoveAt(pTable, this->Hash(akKey), akKey, kMatch);
    }

    __forceinline void Insert(const key_type& akKey, const value_type& akValue)
    {
        unsigned int raw;
        BSCRC32::GenerateCRC(raw, akKey, 0);
        const unsigned int uiHash = raw;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kNoOp))
            Rehash();
    }

    void Rehash() { BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(this); }
    template <class Functor>
    void KillTable(Functor& arFunctor, bool abFreeMemory);

    uint64_t uiUnk18;     // 0x18
    entry_type* pTable;   // 0x20
};

// src: PC_PDB_2019 (class name: the table's policy)
struct BSTDefaultScatterTable
{
};

// The word in front of a hash map's scatter table (8 bytes)
struct BSTHashMapHead
{
    uint64_t uiUnk00;
};

// src: PC_PDB_2019 (BSTHashMap, 48 bytes: 8-byte head, then the scatter table)
template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapHead, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace BSScript
{
class Object;
class IVirtualMachine;
}

typedef BSTSmartPointer<BSScript::Object> ObjectPointer;
typedef BSTScatterTableTraits<ObjectPointer, ObjectPointer, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPointer>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPointer, ObjectPointer, BSTSetKeyValuePolicy> >, 8>
    ObjectSetTraits;

// the entry callback the object sets' tables are killed with
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const ObjectPointer& arKey, const ObjectPointer& arValue);

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* apTable, void (&arCallback)(const ObjectPointer&, const ObjectPointer&), bool abFreeMemory);

template <>
inline BSTScatterTableBase<ObjectSetTraits>::~BSTScatterTableBase()
{
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(this, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
}

// src: PC_PDB_2019 (class name)
class BSTObjectSet : public BSTScatterTableBase<ObjectSetTraits>
{
};

class TESHitEvent;
class TESMagicEffectApplyEvent;
class BGSRadiationDamageEvent;

namespace GameScript
{
namespace Internal
{
class HitRegistrationList;
class MagicEffectApplyRegistrationList;

// src: PC_PDB_2019 (class name); the reference count, then the registered scripts
class RadiationDamageRegistrationList
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;   // 0x00
    uint64_t uiUnk08;          // 0x08
    BSTObjectSet ObjectsS;     // 0x10
};
}

template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& arMap);

class CombatEventHandler : public BSTEventSink<TESHitEvent>,
                           public BSTEventSink<TESMagicEffectApplyEvent>,
                           public BSTEventSink<BGSRadiationDamageEvent>,
                           public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);

    BSTSmartPointer<BSScript::IVirtualMachine> pVM;                                                               // 0x20
    BSSpinLock HitLock;                                                                                           // 0x28
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::HitRegistrationList>, BSTDefaultScatterTable> HitEvents;  // 0x30
    BSSpinLock MagicEffectApplyLock;                                                                              // 0x60
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyEvents;  // 0x68
    BSSpinLock RadiationDamageLock;                                                                               // 0x98
    BSTHashMap<unsigned __int64, BSTSmartPointer<Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadiationDamageEvents;  // 0xA0
};

// src: PC_PDB_2019 0x1412ebfa0
void CombatEventHandler::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle)
{
    {
        BSAutoLock<BSSpinLock> lock(HitLock);
        HandleChangedMap(aOldHandle, aNewHandle, HitEvents);
    }
    {
        BSAutoLock<BSSpinLock> lock(MagicEffectApplyLock);
        HandleChangedMap(aOldHandle, aNewHandle, MagicEffectApplyEvents);
    }
    {
        BSAutoLock<BSSpinLock> lock(RadiationDamageLock);
        BSTSmartPointer<Internal::RadiationDamageRegistrationList> splist;
        if (RadiationDamageEvents.GetAt(aOldHandle, splist))
        {
            RadiationDamageEvents.Remove(aOldHandle);
            if (splist)
                RadiationDamageEvents.Insert(aNewHandle, splist);
        }
    }
}
}
}   // namespace ns_GameScript_CombatEventHandler_HandleChanged

// @f4 0x1412ec5b0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:147
namespace ns_GameScript_FormPassesFilter_uint64 {
class TESObjectREFR;

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes; AsReference in virtual slots 0x32 and 0x33)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Virtual05(); virtual void Virtual06(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void IsMagicItem();
    virtual void IsWater();
    virtual TESObjectREFR* AsReference();               // the overloads sit in reverse order: const at 0x32
    virtual const TESObjectREFR* AsReference() const;   // 0x32

    static TESForm* GetFormByNumericID(uint32_t auiFormID);  // src: PC_PDB_2019 0x140152c90

    TESFileArray* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};


// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >: the object
// a handle names, looked up when it is built)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType>& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

class TESQuest;

// src: PC_PDB_2019 (BGSBaseAlias: the owning quest at 10 and the alias ID at 18)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    // src: reasoned name (the quest that owns the alias)
    TESQuest* GetOwningQuest() const { return pOwningQuest; }

    uint64_t uiUnknown08;
    TESQuest* pOwningQuest;     // 10
    uint32_t uiAliasID;         // 18
};

class BGSRefAlias : public BGSBaseAlias
{
};

class BGSRefCollectionAlias : public BGSBaseAlias
{
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t auiAliasID) const;                                // 0x1405dcf60
    uint32_t FindRefInCollectionAlias(const BGSRefCollectionAlias& arAlias, TESObjectREFR& arRef);      // 0x1405db690
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiType, uint64_t ahHandle) const;
        virtual bool GetHandleType(uint64_t ahHandle, uint32_t& aeType) const;           // 02
        virtual bool IsHandleObjectAvailable(uint64_t ahHandle) const;
        virtual bool ShouldAttemptToCleanHandle(uint64_t ahHandle) const;
        virtual void Virtual05() const;
        virtual uint64_t EmptyHandle() const;                                           // 06
        virtual void InitializeData() const; virtual void ClearData() const; virtual void Load() const;
        virtual void Virtual0A() const; virtual void Virtual0B() const;
        virtual void* GetObjectForHandle(uint32_t auiType, uint64_t ahHandle) const;    // 0c
    };
}

// GameScript::`anonymous namespace'::FormPassesFilter(const TESForm*, const TESForm*) (its anonymous-namespace name
// cannot be written in another unit)
bool GameScript_FormPassesFilter_BGSGameScriptCombatEventHandler(const TESForm* apFormToCheck, const TESForm* apFormToCheckAgainst);

namespace GameScript
{
    // src: PC_PDB_2019 0x1412ec5b0 (in an anonymous namespace in the game)
    bool FormPassesFilter(const TESForm* apFormToCheck, uint64_t ahFormToCheckAgainst, const BSScript::IObjectHandlePolicy& aHandlePolicy)
    {
        bool bPasses = ahFormToCheckAgainst == aHandlePolicy.EmptyHandle();
        if (!bPasses && apFormToCheck)
        {
            const TESForm* pFilterForm = static_cast<const TESForm*>(aHandlePolicy.GetObjectForHandle(0, ahFormToCheckAgainst));
            if (pFilterForm)
            {
                bPasses = GameScript_FormPassesFilter_BGSGameScriptCombatEventHandler(apFormToCheck, pFilterForm);
            }
            else
            {
                const TESObjectREFR* pRef = apFormToCheck->AsReference();
                if (pRef)
                {
                    uint32_t ehandleType = 0;
                    if (aHandlePolicy.GetHandleType(ahFormToCheckAgainst, ehandleType))
                    {
                        if (ehandleType == 0xa1)
                        {
                            const BGSRefAlias* pAlias = static_cast<const BGSRefAlias*>(aHandlePolicy.GetObjectForHandle(0xa1, ahFormToCheckAgainst));
                            TESQuest* pQuest = pAlias ? pAlias->GetOwningQuest() : 0;
                            if (pQuest)
                            {
                                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > paliasedObj(pQuest->GetAliasedRef(pAlias->uiAliasID));
                                if (paliasedObj)
                                    bPasses = paliasedObj->uiFormID == pRef->uiFormID;
                            }
                        }
                        else if (ehandleType == 0xa5)
                        {
                            const BGSRefCollectionAlias* pCollection = static_cast<const BGSRefCollectionAlias*>(aHandlePolicy.GetObjectForHandle(0xa5, ahFormToCheckAgainst));
                            TESQuest* pQuest = pCollection ? pCollection->GetOwningQuest() : 0;
                            if (pQuest)
                                bPasses = pQuest->FindRefInCollectionAlias(*pCollection, *TESForm::GetFormByNumericID(pRef->uiFormID)->AsReference()) != 0xffffffff;
                        }
                    }
                }
            }
        }
        return bPasses;
    }
}
}   // namespace ns_GameScript_FormPassesFilter_uint64

// @f4 0x1412ed270  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:553
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_HitFilterSet_Load {
// src: PC_PDB_2019 0x1412ed270
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSScript
{
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface() {}
    };

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter() {}
    };

    struct IObjectHandlePolicy
    {
        virtual void vfunc00() = 0;
        virtual void GetSize() = 0;
        virtual void GetPosition() = 0;
        virtual void Seek() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void* GetEmptyHandle() = 0;
    };

    class VirtualMachine
    {
    public:
        virtual void Release(int flags) = 0;
        long refCount;
        virtual void GetSize() = 0;
        virtual void GetPosition() = 0;
        virtual void Seek() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void vfunc30() = 0;
        virtual void vfunc38() = 0;
        virtual void vfunc40() = 0;
        virtual void vfunc48() = 0;
        virtual void vfunc50() = 0;
        virtual void vfunc58() = 0;
        virtual void vfunc60() = 0;
        virtual void vfunc68() = 0;
        virtual void vfunc70() = 0;
        virtual void vfunc78() = 0;
        virtual void vfunc80() = 0;
        virtual void vfunc88() = 0;
        virtual void vfunc90() = 0;
        virtual void vfunc98() = 0;
        virtual void vfunca0() = 0;
        virtual void vfunca8() = 0;
        virtual void vfuncb0() = 0;
        virtual void vfuncb8() = 0;
        virtual void vfuncc0() = 0;
        virtual void vfuncc8() = 0;
        virtual void vfuncd0() = 0;
        virtual void vfuncd8() = 0;
        virtual void vfunce0() = 0;
        virtual void vfunce8() = 0;
        virtual void vfuncf0() = 0;
        virtual void vfuncf8() = 0;
        virtual void vfunc100() = 0;
        virtual void vfunc108() = 0;
        virtual void vfunc110() = 0;
        virtual void vfunc118() = 0;
        virtual void vfunc120() = 0;
        virtual void vfunc128() = 0;
        virtual void vfunc130() = 0;
        virtual void vfunc138() = 0;
        virtual void vfunc140() = 0;
        virtual void vfunc148() = 0;
        virtual void vfunc150() = 0;
        virtual void vfunc158() = 0;
        virtual void vfunc160() = 0;
        virtual void vfunc168() = 0;
        virtual void vfunc170() = 0;
        virtual void vfunc178() = 0;
        virtual void vfunc180() = 0;
        virtual void vfunc188() = 0;
        virtual void vfunc190() = 0;
        virtual IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
    };
}

class GameVM
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t pSinksA_pBuffer;
    uint64_t field68;
    uint64_t field70;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field80;
    uint64_t field88;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    BSScript::VirtualMachine* vm;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

class BSStorage
{
public:
    virtual void vfunc00() = 0;
    virtual void GetSize() = 0;
    virtual void GetPosition() = 0;
    virtual void Seek() = 0;
    virtual int Read(int size, uint32_t* out) const = 0;
};

template <class T>
class VMSmartPtr
{
public:
    T* pObject;

    VMSmartPtr(T* ptr) : pObject(0)
    {
        if (ptr)
        {
            pObject = ptr;
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~VMSmartPtr()
    {
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->refCount) == 0)
            {
                pObject->Release(1);
            }
        }
    }

    T* operator->() const { return pObject; }
};

namespace GameScript
{
    namespace
    {
        struct HitFilter
        {
            void* handlePolicy;
            uint64_t sourceHandle;
            uint64_t projectileHandle;
            uint64_t targetHandle;
            bool active;

            HitFilter()
                : sourceHandle(0)
                , projectileHandle(0)
                , targetHandle(0)
                , active(true)
            {
                VMSmartPtr<BSScript::VirtualMachine> vm(BSTSingletonSDMBase_pinstanceS_GameVM->vm);
                handlePolicy = vm->GetObjectHandlePolicy()->GetEmptyHandle();
            }
        };

        struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase
        {
            void Clear()
            {
                if (data)
                {
                    Deallocate();
                    size = 0;
                }
            }

            void PushBack(const HitFilter& element)
            {
                uint32_t position = AddUninitialized(
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                    capacity,
                    sizeof(HitFilter));
                if (position != 0xFFFFFFFF)
                {
                    HitFilter* dest = static_cast<HitFilter*>(data) + position;
                    if (dest)
                    {
                        *dest = element;
                    }
                }
            }
        };

        class HitFilterSet
        {
        public:
            uint64_t refCount;
            FilterArray filters;

            bool Load(const BSScript::IVMSaveLoadInterface& saveLoad,
                      const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                      const BSStorage& aStorage,
                      bool& newFilter);
        };
    }
}

bool GameScript_HitFilter_Load(void* element, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage);

// src: PC_PDB_2019 0x1412ed270
bool GameScript::HitFilterSet::Load(
    const BSScript::IVMSaveLoadInterface&,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage,
    bool&)
{
    uint32_t count = 0;
    uint32_t out;
    int status = aStorage.Read(4, &out);
    if (status == 0)
    {
        count = out;
    }
    bool ok = (status == 0);

    filters.Clear();

    uint32_t index = 0;
    while (ok && index < count)
    {
        HitFilter newFilter;
        ok = GameScript_HitFilter_Load(&newFilter, aHandleReaderWriter, aStorage);
        if (ok)
        {
            filters.PushBack(newFilter);
        }
        ++index;
    }
    return ok;
}
}   // namespace ns_GameScript_HitFilterSet_Load
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412ed410  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:573
namespace ns_GameScript_HitFilterSet_ForceReleaseObject {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            unsigned __int64 uiObject;
            char cFilter08[0x20];
        };

        // src: PC_PDB_2019 (HitFilterSet: its filters at 0x08)
        class HitFilterSet
        {
        public:
            void ForceReleaseObject(unsigned __int64 aObject);

            char cData00[0x8];
            BSTArray<HitFilter> Filters;   // 0x08
        };

        // Drops every hit filter registered for the object.
        // src: PC_PDB_2019 0x1412ed410
        void HitFilterSet::ForceReleaseObject(unsigned __int64 aObject)
        {
            Filters.ConditionalRemove([aObject](const HitFilter& arFilter, bool& rbRemove) -> BSContainer::ForEachResult
            {
                rbRemove = arFilter.uiObject == aObject;
                return BSContainer::Continue;
            }, false);
        }
    }
}
}   // namespace ns_GameScript_HitFilterSet_ForceReleaseObject

// @f4 0x1412edb50  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:752
namespace ns_GameScript_MagicEffectApplyFilterSet_RemoveFilter {
// src: PC_PDB_2019 0x1412edb50


struct MagicEffectApplyFilter {
    uint64_t hCasterFilter;
    uint32_t uiEffectFormID;
    bool bMatchFilter;
    uint8_t pad0D;
    uint16_t pad0E;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apPtr) : pCurrent(apPtr) {}
        ~iterator() {}

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T* operator->() const {
            return pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        T* pCurrent;
    };

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }

    iterator erase(iterator aIter) {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<T*>(data));
        uint32_t uiTail = size - uiIndex - 1;
        uint32_t uiMoveCount = uiTail < 1 ? uiTail : 1;
        MoveItems(data, uiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        --size;
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + uiIndex);
    }
};

enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

class MagicEffectApplyFilterSet {
public:
    void RemoveFilter(uint64_t ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter);

    uint64_t unk00;
    BSTArray<MagicEffectApplyFilter> kFilters;
};

void MagicEffectApplyFilterSet::RemoveFilter(uint64_t ahCasterFilter, const TESForm* apEffectFilter, bool abMatchFilter) {
    MagicEffectApplyFilter kTarget;
    kTarget.hCasterFilter = ahCasterFilter;
    kTarget.uiEffectFormID = apEffectFilter ? apEffectFilter->iFormID : 0;
    kTarget.bMatchFilter = abMatchFilter;

    BSTArray<MagicEffectApplyFilter>::iterator kIter = kFilters.begin();
    ForEachResult eResult = kContinue;

    while (kIter != kFilters.end() && eResult == kContinue) {
        bool bMatch = kIter->hCasterFilter == kTarget.hCasterFilter &&
                      kIter->uiEffectFormID == kTarget.uiEffectFormID &&
                      kIter->bMatchFilter == kTarget.bMatchFilter;
        eResult = bMatch ? kAbort : kContinue;
        if (bMatch) {
            kIter = kFilters.erase(kIter);
        } else {
            ++kIter;
        }
    }
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_RemoveFilter

// @f4 0x1412edc80  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:768
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_GameScript_MagicEffectApplyFilterSet_CheckFilterAndRemove {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412edc80 (function name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, lambda parameter and capture names, and layouts of the stand-in types)


namespace BSScript
{
    struct IObjectHandlePolicy;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, RemoveAt, RemoveFast, Remove, Clear, ConditionalRemove, private GetIndex)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        unsigned int uiMove = size - aiIndex - aiHowMany;
        uiMove = uiMove < aiHowMany ? uiMove : aiHowMany;
        MoveItems(this->QBuffer(), aiIndex, size - uiMove, uiMove, sizeof(T));
        size -= aiHowMany;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            Clear(false);
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> iter = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (iter != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*iter, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    iter = RemoveFast(iter);
                else
                    iter = RemoveAt(iter);
            }
            else
            {
                ++iter;
            }
        }
    }

private:
    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};

namespace GameScript
{
    namespace
    {
        // src: PDB 1.10.155 (class MagicEffectApplyFilter: members, PassesFilter; size 0x10)
        class MagicEffectApplyFilter
        {
        public:
            // src: PC_PDB_2019 0x1412ed870
            bool PassesFilter(const TESObjectREFR& aCaster,
                              const EffectSetting* apEffect,
                              const BSScript::IObjectHandlePolicy& aHandlePolicy) const;

            unsigned __int64 hCasterHandle;  // 00
            unsigned int uiEffectFormID;     // 08
            bool bMatchFilter;               // 0c
        };

        // src: PDB 1.10.155 (class MagicEffectApplyFilterSet: base, member, CheckFilterAndRemove; size 0x20)
        class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
        {
        public:
            bool CheckFilterAndRemove(const TESObjectREFR& aCaster,
                                      const EffectSetting* apEffect,
                                      const BSScript::IObjectHandlePolicy& aHandlePolicy);

            BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator> Filters;  // 08
        };

        // src: PC_PDB_2019 0x1412edc80
        bool MagicEffectApplyFilterSet::CheckFilterAndRemove(const TESObjectREFR& aCaster,
                                                             const EffectSetting* apEffect,
                                                             const BSScript::IObjectHandlePolicy& aHandlePolicy)
        {
            bool bretVal = false;
            Filters.ConditionalRemove(
                [&bretVal, &aCaster, &apEffect, &aHandlePolicy](const MagicEffectApplyFilter& aFilter, bool& arbRemove) -> BSContainer::ForEachResult
                {
                    const bool bFound = aFilter.PassesFilter(aCaster, apEffect, aHandlePolicy);
                    bretVal = bFound;
                    arbRemove = bFound;
                    return bFound ? BSContainer::Stop : BSContainer::Continue;
                },
                true);
            return bretVal;
        }
    }
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_CheckFilterAndRemove
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1412edf00  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:816
namespace ns_GameScript_MagicEffectApplyFilterSet_Load {
// A saved-game stream.  src: PC_PDB_2019 0x1412edf00 (parameter type BSStorage)
class BSStorage {
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    // Reads auiSize bytes into apBuffer; 0 on success.
    virtual int32_t Read(uint32_t auiSize, void* apBuffer) const;
};

namespace GameScript {
// src: f4decomp_symbols.json
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& auiFormID);
}

namespace BSScript {

class IVMSaveLoadInterface;

// Reads and writes object handles.  src: PC_PDB_2019 0x1412edf00 (parameter type)
struct IHandleReaderWriter {
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aHandle) const;
};

// Makes object handles.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint64_t EmptyHandle();
};

// The script virtual machine.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();

    uint32_t refCount;
};

} // namespace BSScript

// A counted reference to the virtual machine.
class Unknown_VMPtr {
public:
    Unknown_VMPtr(const Unknown_VMPtr& other) : pObject(nullptr)
    {
        if (other.pObject) {
            pObject = other.pObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&other.pObject->refCount));
        }
    }
    ~Unknown_VMPtr()
    {
        BSScript::IVirtualMachine* object = pObject;
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    BSScript::IVirtualMachine* operator->() const { return pObject; }

    BSScript::IVirtualMachine* pObject;
};

// The game's script machine holder; only its machine at 0xb0 is used here.
struct Unknown_GameVM {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    Unknown_VMPtr vm;
};

// The game's script machine holder.
extern Unknown_GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// One magic effect filter: the object it watches, the effect form and whether the effect must match.
struct Unknown_Filter {
    uint64_t handle;
    uint32_t formID;
    bool match;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<Unknown_Filter> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const Unknown_Filter& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Filter));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Filter*>(data) + index) Unknown_Filter(item);
        }
    }
};

// The magic effect filters of a script event registration.  src: PC_PDB_2019 0x1412edf00 (MagicEffectApplyFilterSet)
class MagicEffectApplyFilterSet {
public:
    bool GameScript_MagicEffectApplyFilterSet_Load(const BSScript::IVMSaveLoadInterface& __formal, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& newFilter);

    uint64_t unk00;
    Unknown_Array filters;
};

// Reads the filters from a saved game: the count, then for each its handle, effect form and match flag.
// src: PC_PDB_2019 0x1412edf00 (MagicEffectApplyFilterSet::Load)
bool MagicEffectApplyFilterSet::GameScript_MagicEffectApplyFilterSet_Load(const BSScript::IVMSaveLoadInterface&, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool&)
{
    uint32_t count;
    uint32_t total = 0;
    int32_t error = aStorage.Read(4, &count);
    if (error == 0) {
        total = count;
    }
    bool result = error == 0;
    filters.Clear();
    for (uint32_t i = 0; result && i < total; ++i) {
        Unknown_Filter newFilter;
        newFilter.formID = 0;
        newFilter.match = true;
        newFilter.handle = Unknown_VMPtr(BSTSingletonSDMBase_pinstanceS_GameVM->vm)->GetObjectHandlePolicy()->EmptyHandle();
        bool read = aHandleReaderWriter.ReadHandle(aStorage, newFilter.handle) && GameScript::ReadFormIDFromSave(aStorage, newFilter.formID);
        uint8_t match = 0;
        uint8_t matchByte;
        if (read && aStorage.Read(1, &matchByte) == 0) {
            match = matchByte;
            result = true;
        } else {
            result = false;
        }
        newFilter.match = match != 0;
        if (result) {
            filters.Add(newFilter);
        }
    }
    return result;
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_Load

// @f4 0x1412ee440  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:869
namespace ns_BGSGameScriptCombatEventHandler_lambda_466dd68b_operator_call {
extern const char str_empty[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 000
};

// src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : str_empty; }

    T* pString;        // 400
    uint16_t sLen;     // 408
    uint16_t sMaxLen;  // 40A
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* pData;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object)
    class Object
    {
    public:
        void CastToString(char* apBuffer, uint32_t auiBufferSize, bool abQuoteStrings) const;
    };

    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy, vtable slot 15)
    class IObjectHandlePolicy
    {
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
        virtual void Slot10();
        virtual void Slot11();
        virtual void GetTypeIDForScriptObject();
        virtual void GetScriptObjectsWithATypeID();
        virtual void GetParentNativeType();
        virtual void ConvertHandleToString(uint64_t aHandle, BSFixedString& arString) = 0;
    };
}

// The VM, only the handle policy accessor (vtable slot 52) is used here.
class IVirtualMachine
{
public:
    virtual void Slot00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
    virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void Slot22(); virtual void Slot23();
    virtual void CreateStruct(); virtual void Slot25(); virtual void Slot26(); virtual void BindNativeMethod();
    virtual void Slot28(); virtual void Slot29(); virtual void ForEachBoundObject(); virtual void FindBoundObject();
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void Slot37(); virtual void Slot38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void Slot45(); virtual void Slot46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger(); virtual void Slot51();
    virtual BSScript::IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};

// The lambda of the combat event handler that describes one registration (its captures).
// src: PC_PDB_2019 (<lambda_27609e082d300435ef7b7dfc7fa46b5e>, BGSGameScriptCombatEventHandler.cpp)
struct CombatEventRegistrationDescriber
{
    void BGSGameScriptCombatEventHandler_lambda_466dd68b_operator_call(BSFixedString& arMessage) const;

    const char* pPrefix;                 // 00
    const char* pEventName;              // 08
    uint64_t eventSourceHandle;          // 10
    BSScript::Object* const* ppObject;   // 18 (captured by reference)
    IVirtualMachine* pVM;                       // 20
};

// src: PC_PDB_2019 0x1412ee440
void CombatEventRegistrationDescriber::BGSGameScriptCombatEventHandler_lambda_466dd68b_operator_call(BSFixedString& arMessage) const
{
    char pobjName[1024];
    (*ppObject)->CastToString(pobjName, 1024, false);
    BSFixedString eventSourceName;
    pVM->GetObjectHandlePolicy()->ConvertHandleToString(eventSourceHandle, eventSourceName);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF("%s%s is registered for %s events from %s", pPrefix, pobjName, pEventName, eventSourceName.QString());
    arMessage = buffer.c_str();
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_466dd68b_operator_call

// @f4 0x1412f1330  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptCombatEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptCombatEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptCombatEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptCombatEventHandler

// @f4 0x1412f1560  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSProjectile {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_BGSProjectile(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x33 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x33, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x33, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_BGSProjectile(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSProjectile

// @f4 0x1412f1790  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_EffectSetting_BGSGameScriptCombatEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_EffectSetting_BGSGameScriptCombatEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x15 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x15, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x15, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_EffectSetting_BGSGameScriptCombatEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_EffectSetting_BGSGameScriptCombatEventHandler

// @f4 0x1412f3800  game/script/BGSGameScriptUtils.h:319
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AddToMapAndCall_HitFilterSet {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (pPtr->DecRef() == 0)
                DeleteRefCounted(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<HitFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::HitFilterSet
class HitFilterSet {
public:
    HitFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // AddFilter
    void AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_HitFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(HitFilterSet* apSet)
{
    apSet->GameScript_HitFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_HitFilterSet();

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_HitFilterSet();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of HitRegistrationList's register call
struct AddFilterFunctor {
    __forceinline void operator()(HitFilterSet& arSet) const
    {
        arSet.AddFilter(rAggressor, rSource, rProjectile, rPowerFilter, rSneakFilter, rBashFilter, rBlockFilter, rMatch);
    }

    const unsigned __int64& rAggressor;
    const TESForm* const& rSource;
    const TESForm* const& rProjectile;
    const int& rPowerFilter;
    const int& rSneakFilter;
    const int& rBashFilter;
    const int& rBlockFilter;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3800
void GameScript_AddToMapAndCall_HitFilterSet(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor)
{
    FilterSetPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new HitFilterSet;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace ns_GameScript_AddToMapAndCall_HitFilterSet
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412f3a10  game/script/BGSGameScriptUtils.h:319
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AddToMapAndCall_MagicEffectApplyFilterSet {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (pPtr->DecRef() == 0)
                DeleteRefCounted(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<MagicEffectApplyFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::MagicEffectApplyFilterSet
class MagicEffectApplyFilterSet {
public:
    MagicEffectApplyFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // AddFilter
    void AddFilter(unsigned __int64 auiCaster, const TESForm* apEffect, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(MagicEffectApplyFilterSet* apSet)
{
    apSet->GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet();

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of MagicEffectApplyRegistrationList's register call
struct AddFilterFunctor {
    void operator()(MagicEffectApplyFilterSet& arSet) const { arSet.AddFilter(rCaster, rEffect, rMatch); }

    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3a10
void GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor)
{
    FilterSetPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new MagicEffectApplyFilterSet;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace ns_GameScript_AddToMapAndCall_MagicEffectApplyFilterSet
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412f3be0  game/script/BGSGameScriptUtils.h:319
namespace ns_GameScript_AddToMapAndCall_HitRegistrationList {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char BSTScatterTableKernel_deadbeef_HitFilterSet;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&BSTScatterTableKernel_deadbeef_HitFilterSet) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>: only KillTable is called here
struct HitFilterTable
{
	HitFilterTable() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_HitFilterSet), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

namespace GameScript
{
	namespace
	{
		class HitFilterSet;
	}
}

// BSTScatterTableBase<Object -> HitFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<GameScript::HitFilterSet>& akValue);
void BSTScatterTableBase_KillTable_HitFilterSet(HitFilterTable* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<GameScript::HitFilterSet>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			HitRegistrationList() {}
			~HitRegistrationList() { BSTScatterTableBase_KillTable_HitFilterSet(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			struct
			{
				unsigned __int64 uiPad;
				HitFilterTable kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList>, BSTDefaultScatterTable> HitMap_t;

class BGSProjectile;

// The inner functor for the per-object HitFilterSet table (0x1412f3800 is
// AddToMapAndCall<BSTSmartPointer<BSScript::Object>, HitFilterSet, <inner lambda>>).
struct InnerLambda
{
	TESObjectREFR* const& rAggressor;
	TESForm* const& rSource;
	BGSProjectile* const& rProjectile;
	const unsigned int& ruiA;
	const unsigned int& ruiB;
	const unsigned int& ruiC;
	const unsigned int& ruiD;
	const bool& rbFlag;
};
struct InnerMap;
void GameScript_AddToMapAndCall_HitFilterSet(InnerMap& arMap, const BSTSmartPointer<BSScript::Object>& arKeyToAdd, const InnerLambda& aFunctor);

// <lambda_83aafc939ae9e893c9e93de736a9c81d> (by-reference captures). The game compiles its operator()
// out of line at 0x1412f06f0 in this same file; its body is bound here as the member BGSGameScriptCombatEventHandler_lambda_83aafc93_operator_call (the shared
// map has no name for it) and operator() forwards to it.
struct lambda_83aafc939ae9e893c9e93de736a9c81d
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	TESObjectREFR* const& rAggressor;
	TESForm* const& rSource;
	BGSProjectile* const& rProjectile;
	const unsigned int& ruiA;
	const unsigned int& ruiB;
	const unsigned int& ruiC;
	const unsigned int& ruiD;
	const bool& rbFlag;

	void BGSGameScriptCombatEventHandler_lambda_83aafc93_operator_call(const BSTSmartPointer<GameScript::Internal::HitRegistrationList>& apList) const
	{
		TESObjectREFR* pAggressor = rAggressor;
		TESForm* pSource = rSource;
		BGSProjectile* pProjectile = rProjectile;
		unsigned int uiA = ruiA;
		unsigned int uiB = ruiB;
		unsigned int uiC = ruiC;
		unsigned int uiD = ruiD;
		bool bFlag = rbFlag;
		InnerLambda kInner = { pAggressor, pSource, pProjectile, uiA, uiB, uiC, uiD, bFlag };
		GameScript_AddToMapAndCall_HitFilterSet(*(InnerMap*)&apList->Registrations, rObject, kInner);
	}
	void operator()(const BSTSmartPointer<GameScript::Internal::HitRegistrationList>& apList) const
	{
		BGSGameScriptCombatEventHandler_lambda_83aafc93_operator_call(apList);
	}
};

namespace GameScript
{
// Finds the key's value in the map (adding a new one when there is none) and calls the functor on it.
template <class Key, class Value, class Functor>
void AddToMapAndCall(BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& arMap,
                     const Key& arKeyToAdd, const Functor& aFunctor)
{
	BSTSmartPointer<Value> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new Value;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}

// src: PC_PDB_2019 0x1412f3be0
template void AddToMapAndCall<unsigned __int64, Internal::HitRegistrationList, lambda_83aafc939ae9e893c9e93de736a9c81d>(
	HitMap_t& arMap, const unsigned __int64& arKeyToAdd, const lambda_83aafc939ae9e893c9e93de736a9c81d& aFunctor);
}
}   // namespace ns_GameScript_AddToMapAndCall_HitRegistrationList

// @f4 0x1412f3dd0  game/script/BGSGameScriptUtils.h:319
namespace ns_GameScript_AddToMapAndCall_MagicEffectApplyRegistrationList {

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }

    void* unk00;
    table_type kTable;
};

namespace BSScript {
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

struct Unknown_Entry;
class Unknown_SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(Unknown_Entry* apEntry, Unknown_SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class Unknown_Table {
public:
    Unknown_Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown_Entry*, Unknown_SharedPtr*), bool abFree);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown_Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true); }

    void* unk00;
    Unknown_Table kTable;
};

// Q14: stand-in for the closure Register passes on
struct AddFilterFunctor {
    AddFilterFunctor(const unsigned __int64& arCaster, const TESForm* const& arEffect, const bool& arMatch) :
        rCaster(arCaster), rEffect(arEffect), rMatch(arMatch)
    {
    }

    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

void GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(FilterSetMap& arMap, const ObjectPtr& arKeyToAdd, const AddFilterFunctor& aFunctor);

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
    MagicEffectApplyRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void Register(const ObjectPtr& arObject, unsigned __int64 auiCaster, const TESForm* apEffect, bool abMatch)
    {
        GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(kMap, arObject, AddFilterFunctor(auiCaster, apEffect, abMatch));
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the closure of RegisterForMagicEffectApplyEvent
struct RegisterFunctor {
    void operator()(GameScript::Internal::MagicEffectApplyRegistrationList& arList) const
    {
        arList.Register(rObject, rCaster, rEffect, rMatch);
    }

    const ObjectPtr& rObject;
    const unsigned __int64& rCaster;
    const TESForm* const& rEffect;
    const bool& rMatch;
};

// src: PC_PDB_2019 0x1412f3dd0
void GameScript_AddToMapAndCall_MagicEffectApplyRegistrationList(BSTHashMap<unsigned __int64, ListPtr>& arMap, const unsigned __int64& arKeyToAdd, const RegisterFunctor& aFunctor)
{
    ListPtr pvalue;
    if (!arMap.GetAt(arKeyToAdd, pvalue) || !pvalue) {
        pvalue = new GameScript::Internal::MagicEffectApplyRegistrationList;
        arMap.SetAt(arKeyToAdd, pvalue);
    }
    aFunctor(*pvalue);
}
}   // namespace ns_GameScript_AddToMapAndCall_MagicEffectApplyRegistrationList

// @f4 0x1412f4020  game/script/BGSGameScriptUtils.h:319
namespace ns_GameScript_AddToMapAndCall_RadiationDamageRegistrationList {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy) {}

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// BSTSet<BSTSmartPointer<BSScript::Object>> (BSTSetKeyValuePolicy): only SetAtImpl and KillTable are called
struct ObjectSetTable
{
	ObjectSetTable() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

// BSTScatterTableBase<Object set>::SetAtImpl(const K&, const V&)
bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(ObjectSetTable* apTable, const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
// BSTScatterTableBase<Object set>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const BSTSmartPointer<BSScript::Object>& akKey, const BSTSmartPointer<BSScript::Object>& akValue);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(ObjectSetTable* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, const BSTSmartPointer<BSScript::Object>&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			RadiationDamageRegistrationList() {}
			~RadiationDamageRegistrationList() { BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddRegistration(const BSTSmartPointer<BSScript::Object>& apObject) { BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(&Registrations.kTable, apObject, apObject); }

			struct
			{
				unsigned __int64 uiPad;
				ObjectSetTable kTable;
			} Registrations;   // +0x08
		};
	}
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadMap_t;

// <lambda_1ad56a46c4ce773ff54a4e26b1a14eea>: captures the script object by reference
struct Lambda
{
	const BSTSmartPointer<BSScript::Object>& rObject;
	void operator()(const BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>& apList) const
	{
		apList->AddRegistration(rObject);
	}
};

// src: PC_PDB_2019 0x1412f4020
void GameScript_AddToMapAndCall_RadiationDamageRegistrationList(RadMap_t& arMap, const unsigned __int64& arKeyToAdd, const Lambda& aFunctor)
{
	BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList> pvalue;
	if (!arMap.kTable.GetAt(arKeyToAdd, pvalue) || !pvalue)
	{
		pvalue = new GameScript::Internal::RadiationDamageRegistrationList;
		arMap.kTable.Insert(arKeyToAdd, pvalue);
	}
	aFunctor(pvalue);
}
}   // namespace ns_GameScript_AddToMapAndCall_RadiationDamageRegistrationList

// @f4 0x1412f4350  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_378afe6a {
// src: PC_PDB_2019 (BSTTuple, BSTArrayIterator, BSTArray::RemoveAt/RemoveFast/begin/end take and return the iterator by value)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;     // 00
    T2 second;    // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        uint32_t uiMove = size - uiIndex - 1;
        uiMove = uiMove < 1 ? uiMove : 1;
        MoveItems(this->data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }
};


// Removes every tuple whose key is akKey; abFast swaps the last element in instead of keeping the order.
void BSTArray_ConditionalRemove_lambda_378afe6a(BSTArray<BSTTuple<TESForm*, uint64_t> >& arArray, TESForm* const& aFunctor, bool abRemoveFast)
{
    BSTArray<BSTTuple<TESForm*, uint64_t> >::iterator it = arArray.begin();
    // the condition's second operand is always true; its && makes the end() temporary a conditionally destroyed one
    while (it != arArray.end() && true)
    {
        if (it->first == aFunctor)
        {
            if (abRemoveFast)
                it = arArray.RemoveFast(it);
            else
                it = arArray.RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_378afe6a

// @f4 0x1412f44a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_d99059b8 {
// src: PC_PDB_2019 (BSTTuple, BSTArrayIterator, BSTArray::RemoveAt/RemoveFast/begin/end take and return the iterator by value)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;     // 00
    T2 second;    // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;    // 00
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        uint32_t uiMove = size - uiIndex - 1;
        uiMove = uiMove < 1 ? uiMove : 1;
        MoveItems(this->data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = (uint32_t)(aIter.pItem - (T*)this->data);
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : (T*)this->data + uiIndex);
    }
};


namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}


namespace GameScript
{
	namespace
	{
		// 0x28 bytes; only PassesFilter is called here
		class HitFilter
		{
		public:
			bool PassesFilter(unsigned __int64 auiTargetID, const TESForm* apSource, const TESForm* apProjectile, bool abPowerAttack,
				bool abSneakAttack, bool abBashAttack, bool abHitBlocked, const bool& arbExtra) const;   // PassesFilter

			unsigned __int64 auiData[5];
		};
	}
}

// the inlined lambda (by-reference captures): [&](const HitFilter& akFilter) { bool bFound = akFilter.PassesFilter(...); rbFound = bFound; return bFound; }
struct Lambda
{
	bool& rbFound;
	const unsigned __int64& ruiTargetID;
	const TESForm* const& rpSource;
	const TESForm* const& rpProjectile;
	const bool& rbPowerAttack;
	const bool& rbSneakAttack;
	const bool& rbBashAttack;
	const bool& rbHitBlocked;
	const bool& rbExtra;

	bool operator()(const GameScript::HitFilter& akFilter) const
	{
		bool bFound = akFilter.PassesFilter(ruiTargetID, rpSource, rpProjectile, rbPowerAttack, rbSneakAttack, rbBashAttack, rbHitBlocked, rbExtra);
		rbFound = bFound;
		return bFound;
	}
};

// Removes the first element the functor accepts (BSContainer::ForEachResult loop flag); abFast swaps the last element in instead of keeping the order.
void BSTArray_ConditionalRemove_lambda_d99059b8(BSTArray<GameScript::HitFilter>& arArray, const Lambda& aFunctor, bool abRemoveFast)
{
	BSTArray<GameScript::HitFilter>::iterator it = arArray.begin();
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	while (it != arArray.end() && eResult == BSContainer::kContinue)
	{
		bool bRemove = aFunctor(*it.pItem);
		eResult = bRemove ? BSContainer::kStop : BSContainer::kContinue;
		if (bRemove)
		{
			if (abRemoveFast)
				it = arArray.RemoveFast(it);
			else
				it = arArray.RemoveAt(it);
		}
		else
			++it;
	}
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_d99059b8

// @f4 0x1412f46a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_20562221 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            bool operator==(const HitFilter& arOther) const
            {
                return uiObject == arOther.uiObject && uiFilter08 == arOther.uiFilter08 && uiFilter0C == arOther.uiFilter0C
                    && uiFilter10 == arOther.uiFilter10 && uiFilter14 == arOther.uiFilter14 && uiFilter18 == arOther.uiFilter18
                    && uiFilter1C == arOther.uiFilter1C && bFilter20 == arOther.bFilter20;
            }

            unsigned __int64 uiObject;
            unsigned int uiFilter08;
            unsigned int uiFilter0C;
            unsigned int uiFilter10;
            unsigned int uiFilter14;
            unsigned int uiFilter18;
            unsigned int uiFilter1C;
            bool bFilter20;
        };
    }
}

using GameScript::HitFilter;

// The functor (a lambda in the source) that finds and removes the first hit filter equal to a given one.
class EqualHitFilterFinder
{
public:
    BSContainer::ForEachResult operator()(const HitFilter& arFilter, bool& rbRemove) const
    {
        const bool bEqual = arFilter == rFilter;
        rbRemove = bEqual;
        return bEqual ? BSContainer::Stop : BSContainer::Continue;
    }

    const HitFilter& rFilter;
};

// The hit filters of a script event registration.
struct HitFilterArray : public BSTArray<HitFilter>
{
    void BSTArray_ConditionalRemove_lambda_20562221(const EqualHitFilterFinder& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f46a0 (no symbol: a BSTArray ConditionalRemove instance; the type names are PC_PDB_2019)
void HitFilterArray::BSTArray_ConditionalRemove_lambda_20562221(const EqualHitFilterFinder& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<HitFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_20562221

// @f4 0x1412f48a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_e57b1db8 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace GameScript
{
    namespace
    {
        // One hit filter: the object it was registered for first (40 bytes; the rest is the filter).
        struct HitFilter
        {
            unsigned __int64 uiObject;
            char cFilter08[0x20];
        };
    }
}

using GameScript::HitFilter;

// The functor (a lambda in the source) that marks the hit filters registered for an object.
class ObjectHitFilterMatcher
{
public:
    BSContainer::ForEachResult operator()(const HitFilter& arFilter, bool& rbRemove) const
    {
        rbRemove = arFilter.uiObject == uiObject;
        return BSContainer::Continue;
    }

    unsigned __int64 uiObject;
};

// The hit filters of a script event registration.
struct HitFilterArray : public BSTArray<HitFilter>
{
    void BSTArray_ConditionalRemove_lambda_e57b1db8(const ObjectHitFilterMatcher& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f48a0 (no symbol: a BSTArray ConditionalRemove instance; the type names are PC_PDB_2019)
void HitFilterArray::BSTArray_ConditionalRemove_lambda_e57b1db8(const ObjectHitFilterMatcher& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<HitFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_e57b1db8

// @f4 0x1412f4a60  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_1fd12bb6 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};


namespace BSScript
{
    struct IObjectHandlePolicy;
}

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 (MagicEffectApplyFilter, 16 bytes)
        class MagicEffectApplyFilter
        {
        public:
            bool PassesFilter(const TESObjectREFR& arTarget, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& arPolicy) const;

            char cData[0x10];
        };
    }
}

using GameScript::MagicEffectApplyFilter;

// The functor (a lambda in the source) that finds and removes the first filter the effect passes.
class FirstPassingFilterFinder
{
public:
    BSContainer::ForEachResult operator()(const MagicEffectApplyFilter& arFilter, bool& rbRemove) const
    {
        const bool bPassed = arFilter.PassesFilter(rTarget, rpEffect, rPolicy);
        rbPassed = bPassed;
        rbRemove = bPassed;
        return bPassed ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbPassed;
    const TESObjectREFR& rTarget;
    const EffectSetting*& rpEffect;
    const BSScript::IObjectHandlePolicy& rPolicy;
};

// The magic effect apply filters of a script event registration.
struct MagicEffectApplyFilterArray : public BSTArray<MagicEffectApplyFilter>
{
    void BSTArray_ConditionalRemove_lambda_1fd12bb6(const FirstPassingFilterFinder& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor: removes the filters it marks, until it stops.
// src: reasoned 0x1412f4a60 (no symbol: a BSTArray ConditionalRemove instance; the callee and type names are PC_PDB_2019)
void MagicEffectApplyFilterArray::BSTArray_ConditionalRemove_lambda_1fd12bb6(const FirstPassingFilterFinder& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<MagicEffectApplyFilter> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1fd12bb6

// @f4 0x1412f4bf0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_bcbb4052 {
struct Entry
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t pad0d[3];

    bool operator==(const Entry& aRhs) const
    {
        return unk00 == aRhs.unk00 && unk08 == aRhs.unk08 && unk0c == aRhs.unk0c;
    }
};

struct RemoveFunctor
{
    const Entry* pTarget;

    bool operator()(const Entry& aItem, int& aeContinue) const
    {
        bool bMatch = (aItem == *pTarget);
        aeContinue = bMatch ? 0 : 1;
        return bMatch;
    }
};


template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCur;
        iterator(T* ap) : pCur(ap) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
    };

    uint32_t QSize() const { return size; }

    iterator begin()
    {
        if (!QSize())
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()));
    }

    iterator end()
    {
        T* pEnd;
        if (!size)
            pEnd = 0;
        else
            pEnd = static_cast<T*>(QBuffer()) + size;
        return iterator(pEnd);
    }

    iterator RemoveFast(iterator aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(QBuffer()));
        uint32_t uiMove = 1;
        uint32_t uiTail = size - uiIndex - 1;
        if (uiTail < uiMove)
            uiMove = uiTail;
        MoveItems(QBuffer(), uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()) + uiIndex);
    }

    iterator Remove(iterator aIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIt.pCur - static_cast<T*>(QBuffer()));
        if (size == 1)
        {
            if (QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(QBuffer()) + uiIndex);
    }

    void BSTArray_ConditionalRemove_lambda_bcbb4052(const RemoveFunctor& aFunctor, bool abFastRemove);
};

// src: reasoned name (BSTArray::ConditionalRemove)
void LocalBSTArray<Entry>::BSTArray_ConditionalRemove_lambda_bcbb4052(const RemoveFunctor& aFunctor, bool abRemoveFast)
{
    iterator it = begin();
    int eContinue = 1;
    while (it != end() && eContinue == 1)
    {
        if (aFunctor(*it, eContinue))
        {
            if (abRemoveFast)
            {
                it = RemoveFast(it);
            }
            else
            {
                it = Remove(it);
            }
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_bcbb4052

// @f4 0x1412f5f50  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663 {
class lambda_9be39663e6dd887b80267ba0fe2d5499;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        RefManager<T>::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    void ConditionalRemoveImpl(const lambda_9be39663e6dd887b80267ba0fe2d5499& aFunctor);
    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    ~Object();
    void IncRef();
    unsigned int DecRef();
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;


namespace GameScript
{
namespace
{
class HitFilter;

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet, 32 bytes: reference count, then the filters)
class HitFilterSet
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ForceReleaseObject(unsigned __int64 auiHandle);
    // src: reasoned name (no filters left)
    bool IsEmpty() const { return FiltersA.size == 0; }

    long uiRefCount;                                        // 0x00
    BSTArray<HitFilter*, BSTArrayHeapAllocator> FiltersA;   // 0x08
};
}
}

typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

// The closure of the lambda that releases one object from every hit filter set (captures the object's handle).
class lambda_9be39663e6dd887b80267ba0fe2d5499
{
public:
    BSContainer::ForEachResult operator()(const ObjectPtr&, HitFilterSetPtr& aspFilters, bool& abshouldDelete) const
    {
        if (aspFilters.pPtr)
        {
            aspFilters->ForceReleaseObject(uiHandle);
            abshouldDelete = aspFilters->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    unsigned __int64 uiHandle;
};

typedef BSTScatterTableTraits<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage> >, 8>
    HitFilterTableTraits;

// src: PC_PDB_2019 0x1412f5f50 (ConditionalRemoveImpl<lambda_9be39663e6dd887b80267ba0fe2d5499>; the lambda's per-compile
// name cannot be spelled, so the target keeps its FUN_ name)
// Runs the functor on every entry and removes the entries it marks, until it asks to stop.
template <>
void BSTScatterTableBase<HitFilterTableTraits>::ConditionalRemoveImpl(const lambda_9be39663e6dd887b80267ba0fe2d5499& aFunctor)
{
    Iterator curr = begin();
    const Iterator last = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (curr != last && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(curr->key, curr->value, bshouldDelete);
        if (bshouldDelete)
            curr = RemoveAtImpl(curr);
        else
            ++curr;
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663

// @f4 0x1412f8b50  game/script/BGSGameScriptUtils.h:335
namespace ns_GameScript_GetFromMapCallAndClear_HitRegistrationList_function {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the HitFilterSet instantiation is called here).
    void BSTScatterTableBase_KillTable_HitFilterSet(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->uiRefCount);
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class HitFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the HitFilterSet table (anonymous-namespace value type) and its entry functor.
extern void BSTScatterTableKernel_NoOpFunctor_HitFilterSet();

namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~HitRegistrationList() {
    kFilters.BSTScatterTableBase_KillTable_HitFilterSet(BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f8b50
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::HitRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::HitRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_GetFromMapCallAndClear_HitRegistrationList_function

// @f4 0x1412f9060  game/script/BGSGameScriptUtils.h:335
namespace ns_GameScript_GetFromMapCallAndClear_MagicEffectApplyRegistrationList_function {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the MagicEffectApplyFilterSet instantiation is called here).
    void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->uiRefCount);
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class MagicEffectApplyFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the MagicEffectApplyFilterSet table (anonymous-namespace value type) and its entry functor.
extern void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet();

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~MagicEffectApplyRegistrationList() {
    kFilters.BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f9060
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::MagicEffectApplyRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::MagicEffectApplyRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_GetFromMapCallAndClear_MagicEffectApplyRegistrationList_function

// @f4 0x1412f9370  game/script/BGSGameScriptUtils.h:335
namespace ns_GameScript_GetFromMapCallAndClear_lambda_dea6f23c {
// twin propagate: copied from matched 0x14133b490 (byte-identical normalised body), references renamed positionally

struct RegistrationSet {
    uint32_t setState;
    uint32_t setCapacity;
    uint32_t setFree;
    uint32_t setPad;
    uint64_t setSentinel;
    uint64_t setPad2;
    void* setEntries;

    bool IsEmpty() const { return setCapacity - setFree == 0; }
};

struct RegList {
    uint32_t refCount;
    uint32_t pad04;
    uint64_t pad08;
    RegistrationSet objects;
};

struct MapEntry {
    uint64_t key;
    RegList* value;
    MapEntry* next;
};

struct RegMap {
    uint32_t state;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0c;
    MapEntry* sentinel;
    uint64_t pad18;
    MapEntry* entries;
};


struct Owner {
    uint64_t pad;
    RegMap map;
};


struct Lambda {
    const uint64_t* pKey;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& hash, uint64_t key, uint32_t seed);
}
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(void* set, void* entries, uint32_t hash, const uint64_t* key, AlwaysMatchFunctor& match);
bool BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(void* map, void* entries, uint32_t hash, const uint64_t* key, const AlwaysMatchFunctor& match);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* set, void (*handler)(), bool flag);
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();

struct ListRef {
    RegList* ptr;
    ListRef() : ptr(0) {}
    static void Release(RegList* ptr) {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&ptr->objects, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
    ~ListRef() { Release(ptr); }
    void Assign(RegList* value) {
        if (ptr != value) {
            Release(ptr);
            ptr = value;
            if (value)
                _InterlockedIncrement(reinterpret_cast<long*>(&value->refCount));
        }
    }
};

static inline bool GetFromMap(RegMap* map, const uint64_t* arKey, ListRef& out, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, *arKey, 0);
    MapEntry* found = 0;
    if (map->entries) {
        MapEntry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *arKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool result = (found != 0);
    if (result) {
        out.Assign(found->value);
    }
    return result;
}

static inline void RemoveObject(RegistrationSet& objects, const uint64_t& key, uint32_t& hash)
{
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(&objects, objects.setEntries, hash, &key, match);
}

// GameScript::GetFromMapCallAndClear, specialized for the menu event handler lambda.
// src: PC_PDB_2019 0x14133b490
void GameScript_GetFromMapCallAndClear_lambda_dea6f23c(Owner* arMap, const uint64_t* arKeyToFind, const Lambda* aFunctor)
{
    RegMap* map = &arMap->map;
    ListRef list;
    uint32_t h[3];
    if (GetFromMap(map, arKeyToFind, list, h[0])) {
        bool empty = (list.ptr == 0);
        if (!empty) {
            RemoveObject(list.ptr->objects, *aFunctor->pKey, h[1]);
            empty = list.ptr->objects.IsEmpty();
        }
        if (empty) {
            BSCRC32::GenerateCRC(h[2], *arKeyToFind, 0);
            AlwaysMatchFunctor match;
            BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList(map, map->entries, h[2], arKeyToFind, match);
        }
    }
}
}   // namespace ns_GameScript_GetFromMapCallAndClear_lambda_dea6f23c

// @f4 0x1412f94e0  game/script/BGSGameScriptUtils.h:335
namespace ns_GameScript_GetFromMapCallAndClear_RadiationDamageRegistrationList_function {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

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

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int uiHash, const key_type& kKey, F& rFunctor);

    // KillTable<> placeholder (only the RadiationDamageFilterSet instantiation is called here).
    void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void (*apfnDestroy)(), bool abFree);

    bool RemoveAt(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        AlwaysMatchFunctor kMatch;
        return ConditionalRemoveAt(this->pEntries, uiHash, kKey, kMatch);
    }
};

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    if (pObject)
      Release(pObject);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (rhs.pObject != pObject) {
      T *pOld = pObject;
      T *pNew = rhs.pObject;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pObject = pNew;
      if (pOld)
        Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }
  T *pObject;

private:
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->uiRefCount);
    return apObject;
  }
  static __forceinline void Release(T *apObject) {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&apObject->uiRefCount)) == 0) {
      apObject->~T();
      MemoryManager::GetSingleton().Deallocate(apObject, false);
    }
  }
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace {
class RadiationDamageFilterSet;
}
} // namespace GameScript

// Placeholders: KillTable<> of the RadiationDamageFilterSet table (anonymous-namespace value type) and its entry functor.
extern void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList {
public:
  typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<RadiationDamageFilterSet>,
                     BSTDefaultScatterTable>
      FilterMap;
  ~RadiationDamageRegistrationList() {
    kFilters.BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
  }
  bool QEmpty() const { return kFilters.QSize() == 0; }
  unsigned int uiRefCount;
  FilterMap kFilters;
};
} // namespace Internal

template <class K, class T, class F>
void GetFromMapCallAndClear(
    BSTHashMap<K, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const K &arKeyToFind, const F &aFunctor);

// src: PC_PDB_2019 0x1412f94e0
template <>
void GetFromMapCallAndClear(
    BSTHashMap<unsigned __int64,
               BSTSmartPointer<Internal::RadiationDamageRegistrationList,
                               BSTSmartPointerIntrusiveRefCount>,
               BSTDefaultScatterTable> &arMap,
    const unsigned __int64 &arKeyToFind,
    const std::function<void(
        const BSTSmartPointer<Internal::RadiationDamageRegistrationList,
                              BSTSmartPointerIntrusiveRefCount> &)> &aFunctor) {
  BSTSmartPointer<Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount>
      pvalue;
  if (arMap.GetValue(arKeyToFind, pvalue)) {
    bool bRemove = !pvalue;
    if (!bRemove) {
      aFunctor(pvalue);
      bRemove = pvalue->QEmpty();
    }
    if (bRemove)
      arMap.RemoveAt(arKeyToFind);
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_GetFromMapCallAndClear_RadiationDamageRegistrationList_function

// @f4 0x1412f96a0  game/script/BGSGameScriptUtils.h:439
namespace ns_GameScript_HandleChangedMap_HitRegistrationList {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize) throw();
}

void BSTScatterTableBase_KillTable_HitFilterSet(void* apTable, void (*apFunctor)(), bool abFreeMemory) throw();
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet() throw();

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            _InterlockedIncrement(&apObject->uiRefCount);
        }
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            RefCount<T>::Acquire(pNew);
            pObject = pNew;
            RefCount<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{

class HitRegistrationList
{
public:
    ~HitRegistrationList()
    {
        BSTScatterTableBase_KillTable_HitFilterSet(kRegistrations, &BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
    }

    volatile long uiRefCount;
    uint32_t uiReserved;
    void* pOwnerOrLock;
    uint8_t kRegistrations[0x30];
};

}
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount) throw();
    void Deallocate(Entry* apEntries) throw();
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

struct HandleChangeVisitor
{
    uint64_t uiOldHandle;
    uint64_t uiNewHandle;
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> RegListPtr;

typedef BSTScatterTableTraits<
    unsigned __int64,
    RegListPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> >,
    8>
    RegListTableTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries) throw();

    const entry_type* FindEntry(const entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                }
                while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAt(key_type aKey, mapped_type& arOut) const
    {
        unsigned int uiHash = hash_policy()(aKey);
        const entry_type* pFound = BSTScatterTableKernel<Traits>::FindEntry(kAllocator.pEntries, uiHash, aKey);
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableBase<RegListTableTraits> RegListTableBase;
typedef BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> RegListEntry;

void UpdateSingleEntry(RegListPtr& arList, uint64_t aOldHandle, uint64_t aNewHandle);
void NotifyHandleChanged(RegListTableBase* apTable, uint64_t aKey, uint64_t aOldHandle, uint64_t aNewHandle);

void BSTScatterTableBase_ForEachImpl_lambda_a7731ee0(RegListTableBase* apTable, HandleChangeVisitor* apVisitor)
{
    RegListEntry* pEntries = apTable->kAllocator.pEntries;
    if (!pEntries)
        return;

    uint32_t uiCount = apTable->uiSize;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (pEntries[i].pNext != 0)
        {
            UpdateSingleEntry(pEntries[i].value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiOldHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiNewHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiNewHandle, apVisitor->uiOldHandle);
            for (RegListEntry* pChain = pEntries[i].pNext; pChain && pChain != apTable->pSentinel; pChain = pChain->pNext)
            {
                UpdateSingleEntry(pChain->value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
                if (pChain->key == apVisitor->uiOldHandle)
                    NotifyHandleChanged(apTable, pChain->key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            }
        }
    }
}

bool BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(RegListTableBase* apTable, RegListEntry* apEntries, unsigned int auiHash, const unsigned __int64* apKey, RegListTableBase::NoOpPreviousValueFunctor* apFunctor)
{
    if (!apEntries)
        return false;

    RegListEntry* pBucket = &apEntries[auiHash & (apTable->uiSize - 1)];
    if (!pBucket->pNext)
        return false;

    RegListEntry* pPrev = 0;
    for (RegListEntry* pCur = pBucket; pCur && pCur != apTable->pSentinel; pPrev = pCur, pCur = pCur->pNext)
    {
        if (pCur->key == *apKey)
        {
            (*apFunctor)(pCur->value);
            pCur->value = RegListPtr();
            if (pPrev)
            {
                pPrev->pNext = pCur->pNext;
                pCur->pNext = 0;
            }
            else if (pCur->pNext != apTable->pSentinel)
            {
                RegListEntry* pNext = pCur->pNext;
                memcpy_s(pCur, sizeof(RegListEntry), pNext, sizeof(RegListEntry));
                pNext->pNext = 0;
            }
            else
            {
                pCur->pNext = 0;
            }
            ++apTable->uiFreeCount;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
struct BSTDefaultScatterTable;

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    virtual ~BSTHashMap();
    RegListTableBase kTable;
};

namespace GameScript
{

// src: PC_PDB_2019 0x1412f96a0
template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& aMapToAdjust);

template <>
void HandleChangedMap<RegListPtr>(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, RegListPtr, BSTDefaultScatterTable>& aMapToAdjust)
{
    RegListTableBase& rTable = aMapToAdjust.kTable;
    HandleChangeVisitor kVisitor = { aOldHandle, aNewHandle };
    BSTScatterTableBase_ForEachImpl_lambda_a7731ee0(&rTable, &kVisitor);

    RegListPtr splistToMove;
    if (rTable.GetAt(aOldHandle, splistToMove))
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>()(aOldHandle);
        RegListTableBase::NoOpPreviousValueFunctor kRemoveFunctor;
        BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList(&rTable, rTable.kAllocator.pEntries, uiHash, &aOldHandle, &kRemoveFunctor);
        if (splistToMove)
        {
            rTable.SetAt(aNewHandle, splistToMove);
        }
    }
}

}
}   // namespace ns_GameScript_HandleChangedMap_HitRegistrationList

// @f4 0x1412f9850  game/script/BGSGameScriptUtils.h:439
namespace ns_GameScript_HandleChangedMap_MagicEffectApplyRegistrationList {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* apTable, void (*apFunctor)(), bool abFreeMemory);
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet();

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            _InterlockedIncrement(&apObject->uiRefCount);
        }
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pObject != arOther.pObject)
        {
            T* pOld = pObject;
            T* pNew = arOther.pObject;
            RefCount<T>::Acquire(pNew);
            pObject = pNew;
            RefCount<T>::Release(pOld);
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace GameScript
{
namespace Internal
{

class MagicEffectApplyRegistrationList
{
public:
    ~MagicEffectApplyRegistrationList()
    {
        BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(kRegistrations, &BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
    }

    volatile long uiRefCount;
    uint32_t uiReserved;
    void* pOwnerOrLock;
    uint8_t kRegistrations[0x30];
};

}
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

struct HandleChangeVisitor
{
    uint64_t uiOldHandle;
    uint64_t uiNewHandle;
};

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> RegListPtr;

typedef BSTScatterTableTraits<
    unsigned __int64,
    RegListPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> >,
    8>
    RegListTableTraits;

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    const entry_type* FindEntry(const entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                }
                while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAt(key_type aKey, mapped_type& arOut) const
    {
        unsigned int uiHash = hash_policy()(aKey);
        const entry_type* pFound = BSTScatterTableKernel<Traits>::FindEntry(kAllocator.pEntries, uiHash, aKey);
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arOut = pFound->value;
        }
        return bFound;
    }

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableBase<RegListTableTraits> RegListTableBase;
typedef BSTScatterTableEntry<unsigned __int64, RegListPtr, BSTScatterTableDefaultKVStorage> RegListEntry;

void UpdateSingleEntry(RegListPtr& arList, uint64_t aOldHandle, uint64_t aNewHandle);
void NotifyHandleChanged(RegListTableBase* apTable, uint64_t aKey, uint64_t aOldHandle, uint64_t aNewHandle);

void BSTScatterTableBase_ForEachImpl_lambda_61b0de2b(RegListTableBase* apTable, HandleChangeVisitor* apVisitor)
{
    RegListEntry* pEntries = apTable->kAllocator.pEntries;
    if (!pEntries)
        return;

    uint32_t uiCount = apTable->uiSize;
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        if (pEntries[i].pNext != 0)
        {
            UpdateSingleEntry(pEntries[i].value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiOldHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            if (pEntries[i].key == apVisitor->uiNewHandle)
                NotifyHandleChanged(apTable, pEntries[i].key, apVisitor->uiNewHandle, apVisitor->uiOldHandle);
            for (RegListEntry* pChain = pEntries[i].pNext; pChain && pChain != apTable->pSentinel; pChain = pChain->pNext)
            {
                UpdateSingleEntry(pChain->value, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
                if (pChain->key == apVisitor->uiOldHandle)
                    NotifyHandleChanged(apTable, pChain->key, apVisitor->uiOldHandle, apVisitor->uiNewHandle);
            }
        }
    }
}

bool BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(RegListTableBase* apTable, RegListEntry* apEntries, unsigned int auiHash, const unsigned __int64* apKey, RegListTableBase::NoOpPreviousValueFunctor* apFunctor)
{
    if (!apEntries)
        return false;

    RegListEntry* pBucket = &apEntries[auiHash & (apTable->uiSize - 1)];
    if (!pBucket->pNext)
        return false;

    RegListEntry* pPrev = 0;
    for (RegListEntry* pCur = pBucket; pCur && pCur != apTable->pSentinel; pPrev = pCur, pCur = pCur->pNext)
    {
        if (pCur->key == *apKey)
        {
            (*apFunctor)(pCur->value);
            pCur->value = RegListPtr();
            if (pPrev)
            {
                pPrev->pNext = pCur->pNext;
                pCur->pNext = 0;
            }
            else if (pCur->pNext != apTable->pSentinel)
            {
                RegListEntry* pNext = pCur->pNext;
                memcpy_s(pCur, sizeof(RegListEntry), pNext, sizeof(RegListEntry));
                pNext->pNext = 0;
            }
            else
            {
                pCur->pNext = 0;
            }
            ++apTable->uiFreeCount;
            return true;
        }
    }
    return false;
}

template <class Key, class Value>
class BSTDefaultScatterTable;

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    virtual ~BSTHashMap();
    RegListTableBase kTable;
};

namespace GameScript
{

// src: PC_PDB_2019 0x1412f9850
template <class T>
void HandleChangedMap(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, T, BSTDefaultScatterTable>& aMapToAdjust)
{
    RegListTableBase& rTable = aMapToAdjust.kTable;
    HandleChangeVisitor kVisitor = { aOldHandle, aNewHandle };
    BSTScatterTableBase_ForEachImpl_lambda_61b0de2b(&rTable, &kVisitor);

    T splistToMove;
    if (rTable.GetAt(aOldHandle, splistToMove))
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<unsigned __int64>()(aOldHandle);
        RegListTableBase::NoOpPreviousValueFunctor kRemoveFunctor;
        BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList(&rTable, rTable.kAllocator.pEntries, uiHash, &aOldHandle, &kRemoveFunctor);
        if (splistToMove)
        {
            rTable.SetAt(aNewHandle, splistToMove);
        }
    }
}

template void HandleChangedMap<RegListPtr>(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle, BSTHashMap<unsigned __int64, RegListPtr, BSTDefaultScatterTable>& aMapToAdjust);

}
}   // namespace ns_GameScript_HandleChangedMap_MagicEffectApplyRegistrationList

// @f4 0x1412fa1e0  game/script/BGSGameScriptUtils.h:221
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LoadMap_HitFilterSet {
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (pOld->DecRef() == 0)
                DeleteRefCounted(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<HitFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::HitFilterSet
class HitFilterSet {
public:
    HitFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // Load
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       const BSStorage& aStorage, bool& arbLoadOk);
    bool IsEmpty() const { return kFilters.size == 0; }
    // AddFilter
    void GameScript_HitFilterSet_AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_HitFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(HitFilterSet* apSet)
{
    apSet->GameScript_HitFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_HitFilterSet();
    // BSTScatterTableBase::Reserve
    void BSTScatterTableBase_ReserveImpl_HitFilterSet(uint32_t auiCount);

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *&arKey, 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_HitFilterSet();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void reserve(uint32_t auiCount) { kTable.BSTScatterTableBase_ReserveImpl_HitFilterSet(auiCount); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of the key-loading lambda
struct LoadKeyFunctor {
    // <lambda_83f71752c0811403acdf5c51a8803a42>::operator()
    bool BGSGameScriptCombatEventHandler_lambda_83f71752_operator_call(ObjectPtr& arspKey, bool& arbLoadOk) const;
    bool operator()(ObjectPtr& arspKey, bool& arbLoadOk) const { return BGSGameScriptCombatEventHandler_lambda_83f71752_operator_call(arspKey, arbLoadOk); }
};

// src: PC_PDB_2019 0x1412fa1e0
bool GameScript_LoadMap_HitFilterSet(FilterSetMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiSize = 0;
    bool bretVal = aStorage.ReadValue(uiSize) == BSStorageDefs::kSuccess;
    aMapToLoad.reserve(uiSize);
    ObjectPtr key;

    for (uint32_t i = 0; bretVal && i < uiSize; ++i)
    {
        bool entryValid = true;
        bretVal = aLoadKeyFunctor(key, entryValid);
        if (bretVal)
        {
            FilterSetPtr spnewValue(new HitFilterSet);
            bretVal = spnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bretVal && entryValid && !spnewValue->IsEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bretVal;
}
}   // namespace ns_GameScript_LoadMap_HitFilterSet
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412fa490  game/script/BGSGameScriptUtils.h:221
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LoadMap_MagicEffectApplyFilterSet {
#define BSTARRAY_SPECIAL_MEMBERS


namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

namespace BSScript {
class Object {
public:
    ~Object();
    void IncRef();
    uint32_t DecRef();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            arOther.pPtr->IncRef();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pOld) {
                if (pOld->DecRef() == 0)
                    DeleteRefCounted(pOld);
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (pOld->DecRef() == 0)
                DeleteRefCounted(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }

    T* pPtr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

inline void DeleteRefCounted(BSScript::Object* apObject)
{
    apObject->~Object();
    MemoryManager::Instance().Deallocate(apObject, false);
}

// Q14: stand-in for BSTArray<MagicEffectApplyFilter>
class FilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Q14: stand-in for GameScript::`anonymous namespace'::MagicEffectApplyFilterSet
class MagicEffectApplyFilterSet {
public:
    MagicEffectApplyFilterSet() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    // Load
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       const BSStorage& aStorage, bool& arbLoadOk);
    bool IsEmpty() const { return kFilters.size == 0; }
    // AddFilter
    void GameScript_HitFilterSet_AddFilter(unsigned __int64 auiAggressor, const TESForm* apSource, const TESForm* apProjectile, int aiPowerFilter,
                       int aiSneakFilter, int aiBashFilter, int aiBlockFilter, bool abMatch);
    // the compiler-generated scalar deleting destructor
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(uint32_t auiFlags);

    uint32_t uiRefCount;
    FilterArray kFilters;
};

inline void DeleteRefCounted(MagicEffectApplyFilterSet* apSet)
{
    apSet->GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(1);
}

typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;

extern const uint32_t BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

// The table's hash policy reads the key object itself as a 64-bit value (not the smart pointer's member): only this
// form leaves the original's unused byte slot in the caller's frame (frame 0x60, pvalue at rsp+0x30)
inline uint32_t HashKey(const ObjectPtr& arKey)
{
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
    return uiHash;
}

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class FilterSetTable {
public:
    struct Entry {
        Entry(const ObjectPtr& arKey, const FilterSetPtr& arValue, Entry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

        ObjectPtr kKey;
        FilterSetPtr kValue;
        Entry* pNext;
    };
    struct NoOpPreviousValueFunctor {
        void operator()(const FilterSetPtr&) const {}
    };

    // BSTScatterTableKernel::SetAt
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor);
    // BSTScatterTableKernel::ConstructEntry
    static void BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue);
    // BSTScatterTableKernel::GetNewEntry
    Entry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(Entry* apEntries);
    // BSTScatterTableBase::Rehash
    void BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet();
    // BSTScatterTableBase::Reserve
    void BSTScatterTableBase_ReserveImpl_MagicEffectApplyFilterSet(uint32_t auiCount);

    Entry* GetAt(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey) const
    {
        Entry* pFound = 0;
        if (apEntries) {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAtImpl(const ObjectPtr& arKey, FilterSetPtr& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, *&arKey, 0);
        const Entry* pEntry = GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(pEntries, auiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet();
    }
    __forceinline void SetAtImpl(const ObjectPtr& arKey, const FilterSetPtr& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const Entry* pSentinel;
    void* unk18;
    Entry* pEntries;
};

// @f4-second-body 0x141301e80
inline void FilterSetTable::BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(Entry* apEntry, Entry* apNext, const ObjectPtr& arKey, const FilterSetPtr& arValue)
{
    new (apEntry) Entry(arKey, arValue, apNext);
}

// @f4-second-body 0x1412fc200
inline bool FilterSetTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(Entry* apEntries, uint32_t auiHash, const ObjectPtr& arKey, const FilterSetPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    Entry* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    Entry* pNew = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->kKey.pPtr), 0);
        Entry* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->pNext = pNew;
            BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(pEntry, const_cast<Entry*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

// Q14: stand-in for that hash map, with only the two calls this function has inline
class FilterSetMap {
public:
    __forceinline bool GetAt(const ObjectPtr& arKey, FilterSetPtr& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const ObjectPtr& arKey, const FilterSetPtr& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void reserve(uint32_t auiCount) { kTable.BSTScatterTableBase_ReserveImpl_MagicEffectApplyFilterSet(auiCount); }

    void* unk00;
    FilterSetTable kTable;
};

// Q14: stand-in for the closure of the key-loading lambda
struct LoadKeyFunctor {
    // <lambda_83f71752c0811403acdf5c51a8803a42>::operator()
    bool BGSGameScriptCombatEventHandler_lambda_f271e37b_operator_call(ObjectPtr& arspKey, bool& arbLoadOk) const;
    bool operator()(ObjectPtr& arspKey, bool& arbLoadOk) const { return BGSGameScriptCombatEventHandler_lambda_f271e37b_operator_call(arspKey, arbLoadOk); }
};

// src: PC_PDB_2019 0x1412fa1e0
bool GameScript_LoadMap_MagicEffectApplyFilterSet(FilterSetMap& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid)
{
    uint32_t uiSize = 0;
    bool bretVal = aStorage.ReadValue(uiSize) == BSStorageDefs::kSuccess;
    aMapToLoad.reserve(uiSize);
    ObjectPtr key;

    for (uint32_t i = 0; bretVal && i < uiSize; ++i)
    {
        bool entryValid = true;
        bretVal = aLoadKeyFunctor(key, entryValid);
        if (bretVal)
        {
            FilterSetPtr spnewValue(new MagicEffectApplyFilterSet);
            bretVal = spnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bretVal && entryValid && !spnewValue->IsEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bretVal;
}
}   // namespace ns_GameScript_LoadMap_MagicEffectApplyFilterSet
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412fa740  game/script/BGSGameScriptUtils.h:221
namespace ns_GameScript_LoadMap_HitRegistrationList {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSStorage;


namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(&apPtr->uiRefCount);
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_HitFilterSet;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_HitFilterSet) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit (rsp+0x40)
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit (rsp+0x38)
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void GetSize();
    virtual void GetPosition();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

struct Unknown_Entry;
class Unknown_SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(Unknown_Entry* apEntry, Unknown_SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>
class Unknown_Table {
public:
    Unknown_Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_HitFilterSet), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown_Entry*, Unknown_SharedPtr*), bool abFree);
    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown_Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    Unknown_Table kTable;
};

// Q14: stand-in for the key-loading closure LoadMap is given by HitRegistrationList::Load
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

// Q14: noalias on this out-of-line callee is shaping. The game's compiler knew the callee does not keep the address of
// entryValid, so it stores entryValid = true after the key reader's vtable load, right before the call. Without it
// Visual C++ 2012 places that store before the vtable load.
__declspec(noalias) bool GameScript_LoadMap_HitFilterSet(FilterSetMap& aMapToLoad, const LoadObjectFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class HitRegistrationList {
public:
    HitRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadMap_HitFilterSet(kMap, LoadObjectFunctor(arStorage, arSaveLoadInterface), arSaveLoadInterface, arHandleReaderWriter, arStorage,
            arDataValid);
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412fa740
bool GameScript_LoadMap_HitRegistrationList(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage,
    bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    unsigned __int64 key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::HitRegistrationList* pnewValue = new GameScript::Internal::HitRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kMap.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace ns_GameScript_LoadMap_HitRegistrationList

// @f4 0x1412faa00  game/script/BGSGameScriptUtils.h:221
namespace ns_GameScript_LoadMap_MagicEffectApplyRegistrationList {
class BSStorage;


namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(&apPtr->uiRefCount);
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pPtr->uiRefCount)) == 0)
                delete pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// @f4-second-body 0x141300020
template <class T, class RefManager>
const BSTSmartPointer<T, RefManager>& BSTSmartPointer<T, RefManager>::operator=(const BSTSmartPointer& arOther)
{
    if (arOther.pPtr != pPtr) {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew)
            _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
        pPtr = pNew;
        if (pOld) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
    }
    return *this;
}

template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) : kKey(arKey), kValue(arValue), pNext(apNext) {}

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet;

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet) {}

    template <class Functor>
    bool SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue, Functor& arFunctor);
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        new (apEntry) entry_type(arKey, arValue, apNext);
    }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit (rsp+0x40)
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

// @f4-second-body 0x1412fc550
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey,
    const typename Traits::mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext) {
        ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        --uiFree;
        return true;
    }
    entry_type* pFound = pEntry;
    do {
        if (pFound->kKey == arKey) {
            arFunctor(pFound->kValue);
            pFound->kValue = arValue;
            return true;
        }
        pFound = pFound->pNext;
    } while (pFound != pSentinel);
    entry_type* pNew = GetNewEntry(apEntries);
    if (pNew) {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, pEntry->kKey, 0);
        entry_type* pHome = &apEntries[uiHash & (uiSize - 1)];
        if (pEntry == pHome) {
            ConstructEntry(pNew, pEntry->pNext, arKey, arValue);
            pEntry->pNext = pNew;
        } else {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            memcpy_s(pNew, sizeof(entry_type), pEntry, sizeof(entry_type));
            pHome->pNext = pNew;
            ConstructEntry(pEntry, const_cast<entry_type*>(pSentinel), arKey, arValue);
        }
        return true;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, auiHash, arKey, arValue, functor))
            Rehash();
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

protected:
    void ReserveImpl(uint32_t auiCount);

private:
    void Rehash();
};

// Q14: stand-in for BSTHashMap, with only the two calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit (rsp+0x38)
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void GetSize();
    virtual void GetPosition();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

struct Unknown_Entry;
class Unknown_SharedPtr;
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(Unknown_Entry* apEntry, Unknown_SharedPtr* apValue);

// Q14: stand-in for the scatter table of BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<MagicEffectApplyFilterSet>>
class Unknown_Table {
public:
    Unknown_Table() : uiSize(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_MagicEffectApplyFilterSet), pEntries(0) {}
    void Clear(void (*apFunction)(Unknown_Entry*, Unknown_SharedPtr*), bool abFree);
    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* unk18;
    Unknown_Entry* pEntries;
};

// Q14: stand-in for that hash map
class FilterSetMap {
public:
    ~FilterSetMap() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true); }
    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    Unknown_Table kTable;
};

// Q14: stand-in for the key-loading closure LoadMap is given by MagicEffectApplyRegistrationList::Load
struct LoadObjectFunctor {
    LoadObjectFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

// Q14: noalias on this out-of-line callee is shaping. The game's compiler knew the callee does not keep the address of
// entryValid, so it stores entryValid = true after the key reader's vtable load, right before the call. Without it
// Visual C++ 2012 places that store before the vtable load.
__declspec(noalias) bool GameScript_LoadMap_MagicEffectApplyFilterSet(FilterSetMap& aMapToLoad, const LoadObjectFunctor& aLoadKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage, bool& arDataValid);

namespace GameScript {
namespace Internal {
class MagicEffectApplyRegistrationList {
public:
    MagicEffectApplyRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IHandleReaderWriter& arHandleReaderWriter,
        const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadMap_MagicEffectApplyFilterSet(kMap, LoadObjectFunctor(arStorage, arSaveLoadInterface), arSaveLoadInterface, arHandleReaderWriter, arStorage,
            arDataValid);
    }

    uint32_t uiRefCount;
    FilterSetMap kMap;
};
}
}

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412faa00
bool GameScript_LoadMap_MagicEffectApplyRegistrationList(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage,
    bool& arDataValid)
{
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    unsigned __int64 key;
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::MagicEffectApplyRegistrationList* pnewValue = new GameScript::Internal::MagicEffectApplyRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->kMap.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace ns_GameScript_LoadMap_MagicEffectApplyRegistrationList

// @f4 0x1412fcbf0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:214
namespace ns_GameScript_UnregisterForAllEvents_HitRegistrationList {
void BSTScatterTableEntry_dtor_HitRegistrationList(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								BSTScatterTableEntry_dtor_HitRegistrationList(pEntry);
							}
							else
							{
								BSTScatterTableEntry_dtor_HitRegistrationList(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~HitRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> HitFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void BSTScatterTableBase_KillTable_HitFilterSet(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::HitRegistrationList::~HitRegistrationList()
{
	BSTScatterTableBase_KillTable_HitFilterSet(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList>, BSTDefaultScatterTable> HitMap_t;

struct RemoveObjectClosure
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_8c136361(HitMap_t::TableType* apTable, const RemoveObjectClosure& arFunctor);

// src: PC_PDB_2019 0x1412fcbf0
void GameScript_UnregisterForAllEvents_HitRegistrationList(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, HitMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::HitRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure kFunctor = { &apObject };
		BSTScatterTableBase_ConditionalRemoveImpl_lambda_8c136361(&arMap.kTable, kFunctor);
	}
}
}   // namespace ns_GameScript_UnregisterForAllEvents_HitRegistrationList

// @f4 0x1412fcd60  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:214
namespace ns_GameScript_UnregisterForAllEvents_MagicEffectApplyRegistrationList {
void BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(pEntry);
							}
							else
							{
								BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class MagicEffectApplyRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~MagicEffectApplyRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> MagicEffectApplyFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::MagicEffectApplyRegistrationList::~MagicEffectApplyRegistrationList()
{
	BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList>, BSTDefaultScatterTable> MagicEffectApplyMap_t;

struct RemoveObjectClosure
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_b609bfa1(MagicEffectApplyMap_t::TableType* apTable, const RemoveObjectClosure& arFunctor);

// src: PC_PDB_2019 0x1412fcd60
void GameScript_UnregisterForAllEvents_MagicEffectApplyRegistrationList(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, MagicEffectApplyMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure kFunctor = { &apObject };
		BSTScatterTableBase_ConditionalRemoveImpl_lambda_b609bfa1(&arMap.kTable, kFunctor);
	}
}
}   // namespace ns_GameScript_UnregisterForAllEvents_MagicEffectApplyRegistrationList

// @f4 0x1412fced0  game/script/eventhandlers/BGSGameScriptCombatEventHandler.cpp:214
namespace ns_GameScript_UnregisterForAllEvents_RadiationDamageRegistrationList {
void BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(void* apEntry);

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	volatile unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		T* pNew = arRHS.pPtr;
		if (pPtr != pNew)
		{
			T* pOld = pPtr;
			pPtr = pNew;
			if (pNew)
				RefManager::Acquire(pNew);
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
		virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiType) const = 0;
		virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
		virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
		virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
		virtual unsigned __int64 EmptyHandle() const = 0;
	};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Value&) const { return true; }
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor)
	{
		bool bRemoved = false;
		if (apEntries)
		{
			Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
			if (pEntry->pNext)
			{
				Entry* pPrev = 0;
				do
				{
					if (pEntry->key == akKey)
					{
						if (arFunctor(pEntry->value))
						{
							bRemoved = true;
							Entry* pNext = pEntry->pNext;
							if (pNext == pSentinel)
							{
								if (pPrev)
									pPrev->pNext = const_cast<Entry*>(pSentinel);
								BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(pEntry);
							}
							else
							{
								BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(pEntry);
								memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
								pNext->pNext = 0;
							}
							++uiFree;
						}
						break;
					}
					pPrev = pEntry;
					pEntry = pEntry->pNext;
				} while (pEntry != pSentinel);
			}
		}
		return bRemoved;
	}

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	bool Remove(const Key& akKey)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchFunctor kFunctor;
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

namespace GameScript
{
	namespace Internal
	{
		class RadiationDamageRegistrationList : public BSIntrusiveRefCounted
		{
		public:
			~RadiationDamageRegistrationList();
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void RemoveAllRegistrations(const BSTSmartPointer<BSScript::Object>& apObject);
			bool IsEmpty() const { return Registrations.kTable.QSize() == 0; }

			BSTHashMap<BSTSmartPointer<BSScript::Object>, void*, BSTDefaultScatterTable> Registrations;   // +0x08
		};
	}
}

// BSTScatterTableBase<Object -> RadiationDamageFilterSet>::KillTable<void (const K&, const V&)> and its no-op callback
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const BSTSmartPointer<BSScript::Object>& akKey, void* const& akValue);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* apTable, void (*apfnDestroy)(const BSTSmartPointer<BSScript::Object>&, void* const&), bool abFree);

inline GameScript::Internal::RadiationDamageRegistrationList::~RadiationDamageRegistrationList()
{
	BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&Registrations.kTable, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
}

typedef BSTHashMap<unsigned __int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList>, BSTDefaultScatterTable> RadiationDamageMap_t;

struct RemoveObjectClosure
{
	const BSTSmartPointer<BSScript::Object>* pObject;
};

// ConditionalRemoveImpl<lambda> (folded with the MagicEffectApplyRegistrationList copy)
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b64f462(RadiationDamageMap_t::TableType* apTable, const RemoveObjectClosure& arFunctor);

// src: PC_PDB_2019 0x1412fced0
void GameScript_UnregisterForAllEvents_RadiationDamageRegistrationList(const BSTSmartPointer<BSScript::Object>& apObject, unsigned __int64 ahTarget, const BSScript::IObjectHandlePolicy& aHandlePolicy, RadiationDamageMap_t& arMap)
{
	if (ahTarget != aHandlePolicy.EmptyHandle())
	{
		BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList> spList;
		if (arMap.kTable.GetAt(ahTarget, spList))
		{
			bool bRemove = !spList;
			if (!bRemove)
			{
				spList->RemoveAllRegistrations(apObject);
				bRemove = spList->IsEmpty();
			}
			if (bRemove)
				arMap.kTable.Remove(ahTarget);
		}
	}
	else
	{
		RemoveObjectClosure kFunctor = { &apObject };
		BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b64f462(&arMap.kTable, kFunctor);
	}
}
}   // namespace ns_GameScript_UnregisterForAllEvents_RadiationDamageRegistrationList

// @f4 0x1412ff870  game/script/BGSGameScriptUtils.h:368
namespace ns_GameScript_DispatchAndClean_dtor_RadiationDamageRegistrationList {
class TESObjectREFRDef {
public:
    class IAliasFunctor {
    public:
        __forceinline virtual ~IAliasFunctor() {}
        virtual bool operator()(void* alias) = 0;
    };
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}

template <class List>
class DispatchAndClean : public TESObjectREFRDef::IAliasFunctor {
public:
    __forceinline virtual ~DispatchAndClean() {}
    virtual bool operator()(void* alias) { return callback(), true; }

    uint64_t unk08;
    uint64_t unk10;
    std::function<void()> callback;
};
}

typedef GameScript::DispatchAndClean<GameScript::Internal::RadiationDamageRegistrationList> RadiationDispatch;

// Destroys the dispatcher (non-deleting).
void GameScript_DispatchAndClean_dtor_RadiationDamageRegistrationList(RadiationDispatch* dispatch) {
    dispatch->RadiationDispatch::~RadiationDispatch();
}
}   // namespace ns_GameScript_DispatchAndClean_dtor_RadiationDamageRegistrationList
