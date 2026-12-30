// Functions of game/ai/Actor_Magic in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include <new>
#include "BSNonReentrantSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTArrayConstIterator.h"
#include "ENUM_FORM_ID.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"
#include "types/MagicCaster.h"
#include "types/ActorCause.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/ExtraDataList.h"
#include "types/BGSAnimationSequencer.h"

// @f4 0x140e10e50  game/ai/Actor_Magic.cpp:2188
#pragma push_macro("ENGINE_LOCKS_H")
namespace ns_Actor_IsRefractive {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8





typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif


class ExtraDataList {
public:
    bool HasExtra(uint8_t acType) const {
        BSAutoReadLock lock(ExtraRWLock);
        return ExtraData.HasExtra(acType);
    }

    uint32_t refCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

class Actor {
public:
    bool IsRefractive();

    uint8_t pad0[0x100];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140e10e50
bool Actor::IsRefractive()
{
    return extraList->HasExtra(0x47);
}
}   // namespace ns_Actor_IsRefractive
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140e10f10  game/ai/Actor_Magic.cpp:508
namespace ns_Actor_GetCurrentWeaponEnchantment {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct TBO_InstanceData {
    virtual void Release(int a);
    volatile long refCount;
};

struct RefStr {
    void* str;
    TBO_InstanceData* obj;
    ~RefStr() {
        TBO_InstanceData* c = obj;
        if (c && _InterlockedDecrement(&c->refCount) == 0) {
            c->Release(1);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct ObjE10f10 {
    uint8_t unk00[0xf8];
    InnerF8* innerF8;
};

struct ArgsE10f10 {
    RefStr s;
    uint32_t id;
    uint32_t unk14;
    void* res;
    void* fn;
};

struct HandleE10f10 {
    uint32_t id;
};

extern void GetEnchantmentFromInventoryItem();
extern void Actor_GetCurrentWeapon(ObjE10f10* self, RefStr* out, HandleE10f10 a);
extern void* TESObjectREFR_GetEquipSlot(ObjE10f10* self, HandleE10f10 a);
extern uint32_t BGSEquipType_GetEquipSlotIndex(RefStr* s, void* p);
extern void BGSObjectInstance_ctor(RefStr* dst, RefStr* src);
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(void* sub58, ArgsE10f10** ppArgs);

// src: PC_PDB_2019 0x140e10f10
void* LocalFn(ObjE10f10* self, HandleE10f10 aEquipIndex) {
    RefStr s1;
    Actor_GetCurrentWeapon(self, &s1, aEquipIndex);
    void* p = TESObjectREFR_GetEquipSlot(self, aEquipIndex);
    uint32_t id = BGSEquipType_GetEquipSlotIndex(&s1, p);
    ArgsE10f10 findWeaponEnchantment;
    BGSObjectInstance_ctor(&findWeaponEnchantment.s, &s1);
    InnerF8* inner = self->innerF8;
    findWeaponEnchantment.id = id;
    findWeaponEnchantment.res = 0;
    findWeaponEnchantment.fn = (void*)&GetEnchantmentFromInventoryItem;
    if (inner) {
        ArgsE10f10* pArgs = &findWeaponEnchantment;
        ScopedReadLock guard(&inner->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(inner->sub58, &pArgs);
    }
    return findWeaponEnchantment.res;
}
}   // namespace ns_Actor_GetCurrentWeaponEnchantment

// @f4 0x140e11000  game/ai/Actor_Magic.cpp:519
namespace ns_Actor_GetCurrentWeaponPoison {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct TBO_InstanceData {
    virtual void Release(int a);
    volatile long refCount;
};

struct RefStr {
    void* str;
    TBO_InstanceData* obj;
    ~RefStr() {
        TBO_InstanceData* c = obj;
        if (c && _InterlockedDecrement(&c->refCount) == 0) {
            c->Release(1);
        }
    }
};

struct InnerF8 {
    uint8_t unk00[0x58];
    uint8_t sub58[0x20];
    BSReadWriteLock lock78;
};

struct ObjE11000 {
    uint8_t unk00[0xf8];
    InnerF8* innerF8;
};

struct ArgsE11000 {
    RefStr s;
    uint32_t id;
    uint32_t unk14;
    void* res;
    void* fn;
};

struct HandleE11000 {
    uint32_t id;
};

extern void GetPoisonFromInventoryItem();
extern void Actor_GetCurrentWeapon(ObjE11000* self, RefStr* out, HandleE11000 a);
extern void* TESObjectREFR_GetEquipSlot(ObjE11000* self, HandleE11000 a);
extern uint32_t BGSEquipType_GetEquipSlotIndex(RefStr* s, void* p);
extern void BGSObjectInstance_ctor(RefStr* dst, RefStr* src);
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(void* sub58, ArgsE11000** ppArgs);

// src: PC_PDB_2019 0x140e11000
void* LocalFn(ObjE11000* self, HandleE11000 aEquipIndex) {
    RefStr s1;
    Actor_GetCurrentWeapon(self, &s1, aEquipIndex);
    void* p = TESObjectREFR_GetEquipSlot(self, aEquipIndex);
    uint32_t id = BGSEquipType_GetEquipSlotIndex(&s1, p);
    ArgsE11000 findWeaponPoison;
    BGSObjectInstance_ctor(&findWeaponPoison.s, &s1);
    InnerF8* inner = self->innerF8;
    findWeaponPoison.id = id;
    findWeaponPoison.res = 0;
    findWeaponPoison.fn = (void*)&GetPoisonFromInventoryItem;
    if (inner) {
        ArgsE11000* pArgs = &findWeaponPoison;
        ScopedReadLock guard(&inner->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b12e2cbe(inner->sub58, &pArgs);
    }
    return findWeaponPoison.res;
}
}   // namespace ns_Actor_GetCurrentWeaponPoison

// @f4 0x140e11630  game/ai/Actor_Magic.cpp:195
namespace ns_Actor_GetMagicCaster_MagicSystem {
extern __declspec(thread) unsigned int etMemContextS;   // the thread's current work context

// Sets the thread's work context for the scope and puts the previous one back after.
class ScopedThreadContext
{
public:
    explicit ScopedThreadContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedThreadContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND = 0,
        CS_RIGHT_HAND = 1,
        CS_OTHER = 2,
        CS_INSTANT = 3,
        CS_COUNT = 4
    };
}

class Actor;

// src: PC_PDB_2019 (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();
};

// src: PC_PDB_2019 (ActorMagicCaster, 0x100 bytes)
class ActorMagicCaster : public MagicCaster
{
public:
    ActorMagicCaster(Actor* apActor, MagicSystem::CastingSource aeSource);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cData08[0x100 - 8];
};

// src: PC_PDB_2019 (Actor: its magic casters by casting source at 0x3c8)
class Actor
{
public:
    virtual ~Actor();
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);

    char cData08[0x3c8 - 8];
    MagicCaster* pMagicCastersA[MagicSystem::CS_COUNT];   // 0x3c8 (ActorMagicCaster objects)
};

// The actor's caster for the casting source, made on first use.
// src: PC_PDB_2019 0x140e11630
MagicCaster* Actor::GetMagicCaster(MagicSystem::CastingSource aeSource)
{
    ScopedThreadContext kContext(0x5c);
    MagicCaster* pCaster;
    if (aeSource != MagicSystem::CS_COUNT)
    {
        pCaster = pMagicCastersA[aeSource];
        if (!pCaster)
        {
            pCaster = new ActorMagicCaster(this, aeSource);
            pMagicCastersA[aeSource] = pCaster;
        }
    }
    else
        pCaster = pMagicCastersA[0];
    return pCaster;
}
}   // namespace ns_Actor_GetMagicCaster_MagicSystem

// @f4 0x140e11750  game/ai/Actor_Magic.cpp:271
namespace ns_Actor_ClearMagicCasters {
// addr: 0x140e11750
// src: public symbol Actor::ClearMagicCasters, PC_PDB_2019 0x140e11750

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};


class Actor {
public:
    void Actor_ClearMagicCasters();

    char pad000[0x3c8];
    MagicCaster* pMagicCasters[4];
};

// Actor::ClearMagicCasters
void Actor::Actor_ClearMagicCasters() {
    ScopedMemoryContext memoryContext(0x5c);
    for (int i = 0; i < 4; ++i) {
        if (pMagicCasters[i]) {
            delete pMagicCasters[i];
            pMagicCasters[i] = nullptr;
        }
    }
}
}   // namespace ns_Actor_ClearMagicCasters

// @f4 0x140e11810  game/ai/Actor_Magic.cpp:1995
namespace ns_Actor_RemoveCastPower {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class SpellItem;

// One power the actor can cast, in a singly linked list.
struct CastPowerItem {
    SpellItem* pPower;
    unsigned char unknown8[0x8];
    CastPowerItem* pNext;   // 0x10
};

class Actor {
public:
    void RemoveCastPower(SpellItem* apPower);

    unsigned char unknown0[0x408];
    CastPowerItem* pCastPowerItems;   // 0x408
};

// src: PC_PDB_2019 0x140e11810
// Takes apPower out of the actor's castable powers and frees its list item (memory context 92).
void Actor::RemoveCastPower(SpellItem* apPower)
{
    MemoryContextScope kContext(92);
    CastPowerItem* pPrevious = 0;
    for (CastPowerItem* pItem = pCastPowerItems; pItem; pItem = pItem->pNext)
    {
        if (pItem->pPower == apPower)
        {
            if (pPrevious)
                pPrevious->pNext = pItem->pNext;
            else
                pCastPowerItems = pItem->pNext;
            MemoryManager::Instance().Deallocate(pItem, false);
            return;
        }
        pPrevious = pItem;
    }
}
}   // namespace ns_Actor_RemoveCastPower

// @f4 0x140e11ac0  game/ai/Actor_Magic.cpp:1978
namespace ns_Actor_AddCastPower_float {
// src: PC_PDB_2019 0x140e11ac0

// Scoped override of the thread's allocation context while the power is added.
struct ContextGuard {
    uint32_t old;
    ContextGuard() : old(etMemContextS) { etMemContextS = 0x5c; }
    ~ContextGuard() { etMemContextS = old; }
};

class SpellItem;

// An entry in the actor's active cast-power list.
struct CastPowerItem {
    SpellItem* pPower;
    float fTimeRemaining;
    CastPowerItem* pNext;
};

class Actor;

class MemoryManager {
    friend class Actor;
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aClear);
protected:
    static void UpdateInitState(char* aBuffer, unsigned int* aFence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class Actor {
protected:
    void AddCastPower(SpellItem* apPower, float afTimeRemaining);

    char padding[0x408];
    CastPowerItem* pCastPowerItems;
};

void Actor::AddCastPower(SpellItem* apPower, float afTimeRemaining)
{
    ContextGuard guard;

    if (apPower)
    {
        bool found = false;
        for (CastPowerItem* item = pCastPowerItems; item; item = item->pNext)
        {
            if (found)
                break;
            found = (item->pPower == apPower);
        }

        if (!found)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

            CastPowerItem* added = static_cast<CastPowerItem*>(MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false));
            CastPowerItem* entry = nullptr;
            if (added)
            {
                entry = added;
                entry->pPower = nullptr;
                entry->fTimeRemaining = 0.0f;
                entry->pNext = nullptr;
            }
            else
                entry = added;
            entry->fTimeRemaining = afTimeRemaining;
            entry->pPower = apPower;
            entry->pNext = pCastPowerItems;
            pCastPowerItems = entry;
        }
    }
}
}   // namespace ns_Actor_AddCastPower_float

// @f4 0x140e12c50  game/ai/Actor_Magic.cpp:1095
namespace ns_Actor_DispelPermanentMagic {
struct MagicData {
  unsigned cost, flags;
};
class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct ActorHandle {
  unsigned value;
  ActorHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
  ActorHandle(const ActorHandle &other) : value(other.value) {}
};
class BGSDefaultObjectManager;
class BGSInventoryItem;
class EnchantmentItem;
class ExtraDataList;
class MagicItem;
class TBO_InstanceData;
class TESActorBase;
extern class TESActorBase *Actor_GetActorBase(Actor const *self);

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BGSInventoryItem_IsEquipped_uint(BGSInventoryItem const *self,
                          unsigned int auiStackID);
extern class TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *self);
extern class EnchantmentItem *ExtraDataList_GetEnchantment(ExtraDataList const *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class TESForm {
public:
  virtual ~TESForm();
};
class MagicItem : public TESForm {
public:
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  virtual void FormMethod74();
  virtual void FormMethod75();
  virtual void FormMethod76();
  virtual void FormMethod77();
  virtual void FormMethod78();
  virtual void FormMethod79();
  virtual void FormMethod80();
  virtual void FormMethod81();
  virtual void FormMethod82();
  virtual void FormMethod83();
  virtual void FormMethod84();
  virtual void FormMethod85();
  virtual void FormMethod86();
  virtual void FormMethod87();
  virtual void FormMethod88();
  virtual void FormMethod89();
  virtual void FormMethod90();
  virtual void FormMethod91();
  virtual void FormMethod92();
  virtual void FormMethod93();
  virtual void FormMethod94();
  virtual void FormMethod95();
  virtual void FormMethod96();
  virtual void FormMethod97();
  virtual void FormMethod98();
  virtual void FormMethod99();
  virtual void FormMethod100();
  virtual void FormMethod101();
  virtual void FormMethod102();
  virtual int GetSpellType() const;
  virtual void SetSpellType(int);
  virtual int GetCastingType() const;
  virtual void SetCastingType(int);
  virtual int GetDelivery() const;
  virtual void MagicMethod108();
  virtual void MagicMethod109();
  virtual void MagicMethod110();
  virtual void MagicMethod111();
  virtual void MagicMethod112();
  virtual void MagicMethod113();
  virtual void MagicMethod114();
  virtual void MagicMethod115();
  virtual void MagicMethod116();
  virtual void MagicMethod117();
  virtual void MagicMethod118();
  virtual void MagicMethod119();
  virtual void MagicMethod120();
  virtual void MagicMethod121();
  virtual void MagicMethod122();
  virtual void MagicMethod123();
  virtual void MagicMethod124();
  virtual void MagicMethod125();
  virtual void MagicMethod126();
  virtual void MagicMethod127();
  virtual const MagicData *GetData() const;
};
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct SpellData {
  SpellItem **spells;
  void *leveledSpells;
  void *shouts;
  unsigned numSpells;
  SpellItem *GetSpell(unsigned i) const {
    return i < numSpells ? spells[i] : 0;
  }
};
class TESActorBase {
public:
  unsigned char components[0xf0];
  SpellData *spellData;
};
class TESRace {
public:
  unsigned char components[0x50];
  SpellData *spellData;
};
template <class T> struct ArrayIterator {
  T *ptr;
  ArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  ArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArrayIterator &r) const { return ptr != r.ptr; }
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator<T> begin() const {
    if (!size)
      return ArrayIterator<T>(0);
    return ArrayIterator<T>(static_cast<T *>(data));
  }
  ArrayIterator<T> end() const {
    return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size);
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual void InstanceMethod1();
  virtual void InstanceMethod2();
  virtual void InstanceMethod3();
  virtual void InstanceMethod4();
  virtual void InstanceMethod5();
  virtual void InstanceMethod6();
  virtual ItemArray<EnchantmentItem *> *GetEnchantmentArray() const;
};
class BGSInventoryItem {
public:
  struct Stack {
    unsigned char stackData[24];
    ExtraDataList *extra;
    ExtraDataList *GetExtraData() const { return extra; }
  };
  TESForm *object;
  Stack *stackData;
};
struct BSReadLockGuard {
  BSReadWriteLock *lock;
  BSReadLockGuard(BSReadWriteLock &value) : lock(&value) {
    BSReadWriteLock_LockForRead(lock);
  }
  ~BSReadLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class BGSInventoryList {
public:
  unsigned char header[0x58];
  ItemArray<BGSInventoryItem> data;
  void *inventoryState;
  BSReadWriteLock lock;
};
class BGSDefaultObjectManager {
public:
  char header[0x20];
  TESForm *objects[364];
};
class MagicTarget {
  char targetState[0x18];

public:
  bool Dispel(const MagicItem *, ActorHandle, void *) throw();
  void Dispel(TESForm *, bool) throw();
};
struct ReferenceData {
  char referenceState[0xf8];
  BGSInventoryList *inventoryList;
  ExtraDataList *extraList;
  void *referenceTail;
};
template <class T> struct SmallSpellArray {
  unsigned capacity;
  union {
    T *heap;
    T local;
  };
  unsigned size;
  const T *entries() const { return capacity & 0x80000000 ? &local : heap; }
  const T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  const T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568(ItemArray<EnchantmentItem *> *, bool **);
struct ExtraAliasInstanceArray;
extern ExtraAliasInstanceArray *ExtraDataList_GetExtraAliasInstanceArray(const ExtraDataList *);
extern void ExtraAliasInstanceArray_ForEachAlias(ExtraAliasInstanceArray *, void *);
extern const char DispelAliasSpellVisitor_vftable[];
struct DispelAliasSpellVisitor {
  const void *vtable;
  Actor *actor;
};
class Actor : public ReferenceData, public MagicTarget {
  char actorState[0x288];
  SmallSpellArray<SpellItem *> AddedSpellsA;
  char loadedState[0x50];
  TESRace *pRace;

public:
  void DispelPermanentMagic(bool abActorBase, bool abRace, bool abEvery,
                            bool abWorn, bool abNow);
};
inline bool IsPermanentSpell(SpellItem *spell) {
  unsigned type = spell->GetSpellType();
  return type == 1 || type == 4 || type == 10;
}

// src: PC_PDB_2019 0x140e12c50
void Actor::DispelPermanentMagic(bool abActorBase, bool abRace, bool abEvery,
                                 bool abWorn, bool abNow) {
  if (abActorBase)
    for (unsigned i = 0;; ++i) {
      SpellData *data = Actor_GetActorBase(this)->spellData;
      SpellItem *spell = data ? data->GetSpell(i) : 0;
      if (!spell)
        break;
      if (IsPermanentSpell(spell) && !(spell->GetData()->flags & 0x20000))
        Dispel(spell, ActorHandle(), 0);
    }
  if (abRace)
    if (TESRace *race = pRace) {
      for (unsigned i = 0;; ++i) {
        SpellData *data = race->spellData;
        SpellItem *spell = data ? data->GetSpell(i) : 0;
        if (!spell)
          break;
        if (IsPermanentSpell(spell))
          Dispel(spell, ActorHandle(), 0);
      }
    }
  if (abWorn) {
    MagicTarget *target = this;
    if (BGSInventoryList *inventory = inventoryList) {
      BSReadLockGuard guard(inventory->lock);
      for (BGSInventoryItem &item : inventory->data) {
        if (!BGSInventoryItem_IsEquipped_uint(&item, 0))
          continue;
        bool permanent = false;
        const TBO_InstanceData *original =
            ExtraDataList_GetInstanceData(item.stackData->GetExtraData());
        bool *found = &permanent;
        ExtraDataList *extra = item.stackData->GetExtraData();
        TESEnchantableForm *enchantable =
            dynamic_cast<TESEnchantableForm *>(item.object);
        if (enchantable) {
          const TBO_InstanceData *instance = original;
          if (!instance && extra)
            instance = ExtraDataList_GetInstanceData(extra);
          if (instance) {
            if (ItemArray<EnchantmentItem *> *array =
                    instance->GetEnchantmentArray()) {
              BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_91def568(array, &found);
            }
          }
          EnchantmentItem *enchantment = enchantable->formEnchanting;
          if (!enchantment && extra)
            enchantment = ExtraDataList_GetEnchantment(extra);
          if (enchantment && !enchantment->GetCastingType() &&
              !enchantment->GetDelivery())
            permanent = true;
        }
        if (permanent)
          target->Dispel(item.object, abNow);
      }
    }
  }
  for (SpellItem *spell : AddedSpellsA)
    if (spell && IsPermanentSpell(spell))
      Dispel(spell, ActorHandle(), 0);
  if (ExtraAliasInstanceArray *aliases = ExtraDataList_GetExtraAliasInstanceArray(extraList)) {
    DispelAliasSpellVisitor visitor = {DispelAliasSpellVisitor_vftable, this};
    ExtraAliasInstanceArray_ForEachAlias(aliases, &visitor);
  }
  if (abEvery)
    if (TESForm *form = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[18]) {
      SpellItem *spell = dynamic_cast<SpellItem *>(form);
      if (spell && IsPermanentSpell(spell))
        Dispel(spell, ActorHandle(), 0);
    }
}
}   // namespace ns_Actor_DispelPermanentMagic

// @f4 0x140e13090  game/ai/Actor_Magic.cpp:1168
namespace ns_Actor_PreloadPermanentMagic {
class Actor;
class BGSDefaultObjectManager;
class BGSInventoryItem;
class EnchantmentItem;
class ExtraDataList;
class MagicItem;
class TBO_InstanceData;
class TESActorBase;
extern class TESActorBase *Actor_GetActorBase(Actor const *self);
extern void MagicItem_Preload(MagicItem *self);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BGSInventoryItem_IsEquipped_uint(BGSInventoryItem const *self,
                          unsigned int auiStackID);
extern class TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *self);
extern class EnchantmentItem *ExtraDataList_GetEnchantment(ExtraDataList const *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class TESForm {
public:
  virtual ~TESForm();
};
class MagicItem : public TESForm {
public:
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  virtual void FormMethod74();
  virtual void FormMethod75();
  virtual void FormMethod76();
  virtual void FormMethod77();
  virtual void FormMethod78();
  virtual void FormMethod79();
  virtual void FormMethod80();
  virtual void FormMethod81();
  virtual void FormMethod82();
  virtual void FormMethod83();
  virtual void FormMethod84();
  virtual void FormMethod85();
  virtual void FormMethod86();
  virtual void FormMethod87();
  virtual void FormMethod88();
  virtual void FormMethod89();
  virtual void FormMethod90();
  virtual void FormMethod91();
  virtual void FormMethod92();
  virtual void FormMethod93();
  virtual void FormMethod94();
  virtual void FormMethod95();
  virtual void FormMethod96();
  virtual void FormMethod97();
  virtual void FormMethod98();
  virtual void FormMethod99();
  virtual void FormMethod100();
  virtual void FormMethod101();
  virtual void FormMethod102();
  virtual int GetSpellType() const;
  virtual void SetSpellType(int);
  virtual int GetCastingType() const;
  virtual void SetCastingType(int);
  virtual int GetDelivery() const;
};
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct SpellData {
  SpellItem **spells;
  void *leveledSpells;
  void *shouts;
  unsigned numSpells;
  SpellItem *GetSpell(unsigned i) const {
    return i < numSpells ? spells[i] : 0;
  }
};
class TESActorBase {
public:
  unsigned char components[0xf0];
  SpellData *spellData;
};
class TESRace {
public:
  unsigned char components[0x50];
  SpellData *spellData;
};
template <class T> struct ArrayIterator {
  T *ptr;
  ArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  ArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArrayIterator &r) const { return ptr != r.ptr; }
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator<T> begin() const {
    if (!size)
      return ArrayIterator<T>(0);
    return ArrayIterator<T>(static_cast<T *>(data));
  }
  ArrayIterator<T> end() const {
    return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size);
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual void InstanceMethod1();
  virtual void InstanceMethod2();
  virtual void InstanceMethod3();
  virtual void InstanceMethod4();
  virtual void InstanceMethod5();
  virtual void InstanceMethod6();
  virtual ItemArray<EnchantmentItem *> *GetEnchantmentArray() const;
};
class BGSInventoryItem {
public:
  struct Stack {
    unsigned char stackData[24];
    ExtraDataList *extra;
    ExtraDataList *GetExtraData() const { return extra; }
  };
  TESForm *object;
  Stack *stackData;
};
struct BSReadLockGuard {
  BSReadWriteLock *lock;
  BSReadLockGuard(BSReadWriteLock &value) : lock(&value) {
    BSReadWriteLock_LockForRead(lock);
  }
  ~BSReadLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class BGSInventoryList {
public:
  unsigned char header[0x58];
  ItemArray<BGSInventoryItem> data;
  void *inventoryState;
  BSReadWriteLock lock;
};
class BGSDefaultObjectManager {
public:
  char header[0x20];
  TESForm *objects[364];
};
class Actor {
  unsigned char referenceData[0xf8];
  BGSInventoryList *inventoryList;
  unsigned char actorData[0x318];
  TESRace *pRace;

public:
  void PreloadPermanentMagic();
};
inline bool IsPermanentSpell(SpellItem *spell) {
  unsigned type = spell->GetSpellType();
  return type == 1 || type == 4 || type == 10;
}

// src: PC_PDB_2019 0x140e13090
void Actor::PreloadPermanentMagic() {
  for (unsigned i = 0;; ++i) {
    SpellData *data = Actor_GetActorBase(this)->spellData;
    SpellItem *spell = data ? data->GetSpell(i) : 0;
    if (!spell)
      break;
    if (IsPermanentSpell(spell))
      MagicItem_Preload(spell);
  }
  if (TESRace *race = pRace) {
    for (unsigned i = 0;; ++i) {
      SpellData *data = race->spellData;
      SpellItem *spell = data ? data->GetSpell(i) : 0;
      if (!spell)
        break;
      if (IsPermanentSpell(spell))
        MagicItem_Preload(spell);
    }
  }
  if (BGSInventoryList *inventory = inventoryList) {
    BSReadLockGuard guard(inventory->lock);
    for (BGSInventoryItem &item : inventory->data) {
      if (!BGSInventoryItem_IsEquipped_uint(&item, 0))
        continue;
      const TBO_InstanceData *original =
          ExtraDataList_GetInstanceData(item.stackData->GetExtraData());
      ExtraDataList *extra = item.stackData->GetExtraData();
      TESEnchantableForm *enchantable =
          dynamic_cast<TESEnchantableForm *>(item.object);
      if (!enchantable)
        continue;
      const TBO_InstanceData *instance = original;
      if (!instance && extra)
        instance = ExtraDataList_GetInstanceData(extra);
      if (instance) {
        if (ItemArray<EnchantmentItem *> *array =
                instance->GetEnchantmentArray()) {
          for (EnchantmentItem *enchantment : *array) {
            if (enchantment && !enchantment->GetCastingType() &&
                !enchantment->GetDelivery())
              MagicItem_Preload(enchantment);
          }
        }
      }
      EnchantmentItem *enchantment = enchantable->formEnchanting;
      if (!enchantment && extra)
        enchantment = ExtraDataList_GetEnchantment(extra);
      if (enchantment && !enchantment->GetCastingType() &&
          !enchantment->GetDelivery())
        MagicItem_Preload(enchantment);
    }
  }
  if (TESForm *form = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[18]) {
    SpellItem *spell = dynamic_cast<SpellItem *>(form);
    if (spell && IsPermanentSpell(spell))
      MagicItem_Preload(spell);
  }
}
}   // namespace ns_Actor_PreloadPermanentMagic

// @f4 0x140e13e10  game/ai/Actor_Magic.cpp:2791
namespace ns_Actor_SetSelectedPower {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    enum FormType { kSpell = 0x19 };
    unsigned int GetFormID() const { return formID; }
    unsigned char GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

namespace MagicSystem {
enum SpellType { kPower = 2, kLesserPower = 3 };
}

class MagicItem : public TESForm {
public:
    MagicSystem::SpellType GetSpellType() const
    {
        typedef MagicSystem::SpellType (*Getter)(const MagicItem*);
        const Getter* methods = *reinterpret_cast<const Getter* const*>(this);
        return methods[0x338 / sizeof(void*)](this);
    }
    void Preload();
    void Unload(bool force);
};




class TESObjectREFR;
struct SmartPtr;
bool ResolveHandle(const unsigned int* handle, SmartPtr& result);

// The resolver fills the owning reference held by this wrapper.
struct SmartPtr {
    explicit SmartPtr(const unsigned int* handle)
    {
        ResolveHandle(handle, *this);
    }

    NiPointer<TESObjectREFR> reference;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    const unsigned int* GetValue() const { return &value; }

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    const unsigned int* GetValue() const { return handle.GetValue(); }

private:
    Handle handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESObjectREFR_Events {
void SendEquip(const NiPointer<TESObjectREFR>& reference, unsigned int formID, unsigned short uniqueID,
               unsigned int ownerID, bool equipped);
}

class Actor : public TESObjectREFR {
public:
    void SetSelectedPower(TESForm* power);

private:
    char precedingSelectedPower[0x410 - sizeof(TESObjectREFR)];
    TESForm* selectedPower;
};

// src: PC_PDB_2019 0x140e13e10
void Actor::SetSelectedPower(TESForm* apPower)
{
    if (selectedPower && selectedPower != apPower) {
        unsigned int formID = selectedPower->GetFormID();
        SmartPtr reference(GetHandle().GetValue());
        TESObjectREFR_Events::SendEquip(reference.reference, formID, 0, 0, false);
    }

    if (apPower && apPower != selectedPower) {
        if (apPower->GetFormType() != TESForm::kSpell)
            return;
        MagicItem* spell = static_cast<MagicItem*>(apPower);
        bool isPower = spell->GetSpellType() == MagicSystem::kPower || spell->GetSpellType() == MagicSystem::kLesserPower;
        spell->Preload();
        if (!isPower)
            return;
    }

    if (selectedPower && !apPower && selectedPower->GetFormType() == TESForm::kSpell)
        static_cast<MagicItem*>(selectedPower)->Unload(true);
    selectedPower = apPower;
    if (apPower) {
        unsigned int formID = apPower->GetFormID();
        SmartPtr reference(GetHandle().GetValue());
        TESObjectREFR_Events::SendEquip(reference.reference, formID, 0, 0, true);
    }
}
}   // namespace ns_Actor_SetSelectedPower

// @f4 0x140e14fa0  game/ai/Actor_Magic.cpp:2311
namespace ns_Actor_UpdateCommandedActor {
class Actor;
class ActiveEffect;
class AIProcess;
class EffectItem;
class MagicItem;
class TESPackage;

template <int IndexBits, int CountBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    uint32_t m_uiHandle;
};

template <class T>
class NiPointer;

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    NiPointer<T> Get() const;
};

template <class T>
class NiPointer
{
public:
    struct AdoptTag {};

    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(T* apObject, AdoptTag) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, Actor*& arOut);
int Actor_GetProcessLevel(Actor* apActor);
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);

static inline NiPointer<Actor> GetActorSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    Actor* pRef = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, pRef);
    return NiPointer<Actor>(pRef, NiPointer<Actor>::AdoptTag());
}

template <class T, class HandleT>
inline NiPointer<T> BSPointerHandle<T, HandleT>::Get() const
{
    NiPointer<T> spRef;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spRef);
    return spRef;
}



class MagicItem : public TESForm
{
public:
    struct SkillUsageData
    {
        EffectItem* pEffect;
        void* pSkill;
        float fMagnitude;
        bool bCustom;
    };

    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vfunc_78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vfunc_82();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual void IsFood();
    virtual void GetNoAbsorb();
    virtual void GetNoDualCastModifications();
    virtual bool GetSkillUsageData(SkillUsageData& arData) const;
};

class AIProcess
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
};

class NiNode;
class MagicTarget;
class TESBoundObject;
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCaster() const
    {
        return hCaster;
    }

    bool IsSkillUseAwarded() const
    {
        return (uiFlags >> 19) & 1;
    }

    uint32_t uiRefCount;
    uint32_t pad_000C;
    uint8_t HitEffectController[0x20];
    uint64_t PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    uint32_t pad_003C;
    NiNode* spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad_0110[0x1F0];
    AIProcess* pCurrentProcess;

    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void vfunc_139();
    virtual void vfunc_140();
    virtual void vfunc_141();
    virtual void vfunc_142();
    virtual void vfunc_143();
    virtual void vfunc_144();
    virtual void vfunc_145();
    virtual void vfunc_146();
    virtual void vfunc_147();
    virtual void vfunc_148();
    virtual void vfunc_149();
    virtual void vfunc_150();
    virtual void vfunc_151();
    virtual void vfunc_152();
    virtual void vfunc_153();
    virtual void vfunc_154();
    virtual void vfunc_155();
    virtual void vfunc_156();
    virtual void vfunc_157();
    virtual void vfunc_158();
    virtual void vfunc_159();
    virtual void vfunc_160();
    virtual void vfunc_161();
    virtual void vfunc_162();
    virtual void vfunc_163();
    virtual void vfunc_164();
    virtual void vfunc_165();
    virtual void vfunc_166();
    virtual void vfunc_167();
    virtual void vfunc_168();
    virtual void vfunc_169();
    virtual void vfunc_170();
    virtual void vfunc_171();
    virtual void vfunc_172();
    virtual void vfunc_173();
    virtual void vfunc_174();
    virtual void vfunc_175();
    virtual void vfunc_176();
    virtual void vfunc_177();
    virtual void vfunc_178();
    virtual void vfunc_179();
    virtual void vfunc_180();
    virtual void vfunc_181();
    virtual void vfunc_182();
    virtual void vfunc_183();
    virtual void vfunc_184();
    virtual void vfunc_185();
    virtual void vfunc_186();
    virtual void vfunc_187();
    virtual void vfunc_188();
    virtual void vfunc_189();
    virtual void vfunc_190();
    virtual void vfunc_191();
    virtual void vfunc_192();
    virtual void vfunc_193();
    virtual void vfunc_194();
    virtual void vfunc_195();
    virtual void vfunc_196();
    virtual void vfunc_197();
    virtual void vfunc_198();
    virtual void vfunc_199();
    virtual void vfunc_200();
    virtual void vfunc_201();
    virtual void vfunc_202();
    virtual void vfunc_203();
    virtual void vfunc_204();
    virtual void vfunc_205();
    virtual void vfunc_206();
    virtual void vfunc_207();
    virtual void vfunc_208();
    virtual void vfunc_209();
    virtual void vfunc_210();
    virtual void vfunc_211();
    virtual void vfunc_212();
    virtual void vfunc_213();
    virtual void vfunc_214();
    virtual void vfunc_215();
    virtual void vfunc_216();
    virtual void vfunc_217();
    virtual void vfunc_218();
    virtual void vfunc_219();
    virtual void vfunc_220();
    virtual void vfunc_221();
    virtual void vfunc_222();
    virtual void vfunc_223();
    virtual void vfunc_224();
    virtual void vfunc_225();
    virtual void vfunc_226();
    virtual void vfunc_227();
    virtual void vfunc_228();
    virtual void vfunc_229();
    virtual void vfunc_230();
    virtual void vfunc_231();
    virtual void vfunc_232();
    virtual void vfunc_233();
    virtual void vfunc_234();
    virtual void vfunc_235();
    virtual void vfunc_236();
    virtual void vfunc_237();
    virtual void vfunc_238();
    virtual void vfunc_239();
    virtual void vfunc_240();
    virtual void vfunc_241();
    virtual void vfunc_242();
    virtual void vfunc_243();
    virtual void vfunc_244();
    virtual void vfunc_245();
    virtual void vfunc_246();
    virtual void vfunc_247();
    virtual void vfunc_248();
    virtual void vfunc_249();
    virtual void vfunc_250();
    virtual void vfunc_251();
    virtual void vfunc_252();
    virtual void vfunc_253();
    virtual bool IsDead();
    virtual void vfunc_255();
    virtual void vfunc_256();
    virtual void vfunc_257();
    virtual void vfunc_258();
    virtual void vfunc_259();
    virtual void vfunc_260();
    virtual void vfunc_261();
    virtual void vfunc_262();
    virtual void vfunc_263();
    virtual void AddSkillUsage(void* apSkill, float afAmount, MagicItem* apMagicItem);

    void InitCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect);
    bool IsFollowing(Actor* apActor);
    void InitiateSummonCreatureDefendPackage(Actor* apActor);
    void UpdateCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect);
};

extern Actor* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x140e14fa0
void Actor::UpdateCommandedActor(Actor* apCommander, ActiveEffect* apActiveEffect)
{
    if (pCurrentProcess && Actor_GetProcessLevel(this) <= 1)
    {
        if (pCurrentProcess->GetCommandingActor().Get() != apCommander)
            InitCommandedActor(apCommander, apActiveEffect);

        if (!IsDead())
        {
            TESPackage* pCommanderPkg = 0;
            if (apCommander && apCommander != TESObjectREFR_pPlayerRefr && apCommander->pCurrentProcess)
                pCommanderPkg = AIProcess_GetPackageThatIsRunning_2(apCommander->pCurrentProcess);

            TESPackage* pMyPkg = AIProcess_GetPackageThatIsRunning_2(pCurrentProcess);
            if ((!pCommanderPkg || apCommander->IsDead()) && (!pMyPkg || !IsFollowing(apCommander)))
                InitiateSummonCreatureDefendPackage(apCommander);
        }
    }

    if (apActiveEffect && !apActiveEffect->IsSkillUseAwarded() && IsDead())
    {
        NiPointer<Actor> spcaster = GetActorSmartPointer(apActiveEffect->GetCaster());

        if (spcaster && apActiveEffect->pSpell)
        {
            MagicItem::SkillUsageData data;
            data.pEffect = apActiveEffect->pEffect;
            data.pSkill = 0;
            data.fMagnitude = 0.0f;
            data.bCustom = false;
            if (apActiveEffect->pSpell->GetSkillUsageData(data) && data.bCustom)
                spcaster->AddSkillUsage(data.pSkill, data.fMagnitude, apActiveEffect->pSpell);
        }

        apActiveEffect->uiFlags |= 0x80000;
    }
}
}   // namespace ns_Actor_UpdateCommandedActor

// @f4 0x140e15250  game/ai/Actor_Magic.cpp:2380
namespace ns_Actor_TransferCommandedActor {
class ActiveEffect;



template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arRhs) { this->uiHandle = arRhs.uiHandle; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class Actor;
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
class TESObjectREFR;

class AIProcess
{
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    void TransferEffect(ActiveEffect* apEffect, MagicTarget* apTarget);
    char pad08[0x18 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    char pad30[0x110 - 0x30];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    virtual void StopCombatAlarmAndMusic();

    BSPointerHandle<TESObjectREFR> QCommandingActor() const
    {
        return pCurrentProcess ? BSPointerHandle<TESObjectREFR>(pCurrentProcess->GetCommandingActor()) : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
    }
    ActiveEffect* CheckSummonedActor(bool abRemove);
    void InitCommandedActor(Actor* apCommander, ActiveEffect* apEffect);
    void TransferCommandedActor(Actor* apNewCommander);

    char pad128[0x300 - 0x128];
    AIProcess* pCurrentProcess;
};

class ProcessLists
{
public:
    void StopCombatandAlarmonActor(Actor* apActor, bool abNotAlarm);
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void Actor::TransferCommandedActor(Actor* apNewCommander)
{
    if (apNewCommander)
    {
        BSPointerHandle<Actor> hCommander(QCommandingActor());
        NiPointer<Actor> spoldCommander;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCommander, spoldCommander);
        if (spoldCommander && spoldCommander != apNewCommander)
        {
            StopCombatAlarmAndMusic();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->StopCombatandAlarmonActor(this, false);
            ActiveEffect* pEffect = CheckSummonedActor(false);
            if (pEffect)
                spoldCommander->TransferEffect(pEffect, apNewCommander);
            InitCommandedActor(apNewCommander, pEffect);
        }
    }
}
}   // namespace ns_Actor_TransferCommandedActor

// @f4 0x140e16230  game/ai/Actor_Magic.cpp:629
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DrinkPotionSuccessCallback {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e16230 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

class ActorValueInfo;
class BGSDialogueBranch;
class BGSInventoryItem;
class BGSInventoryList;
class BGSLocation;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class ExtraDataList;
class MagicTarget;
class NiAVObject;
class TESActorBase;
class TESContainer;
class TESPackage;
class TESTopicInfo;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct DialogueResponse;
struct TrapData;
struct TrapEntry;
struct TargetEntry;
enum BIPED_OBJECT {};
enum EQUIP_TYPE {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0
};

namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (members, the constructor and the destructor)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, operator[],
// AddUninitialized, Add and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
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
};

// src: PDB 1.10.155 (the base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    // TESForm::IsCreated (src: PDB 1.10.155): the shared map names the game's copy at this address.
    bool TESForm_IsCreated() const;

    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESFullName : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, the virtual destructor and the first virtual functions in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const class ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const class ActorValueInfo&) const;
    virtual float GetBaseActorValue(const class ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class, the first bases, the new virtual functions up to RemoveItem in the PDB's order, the nested
// struct RemoveItemData declared, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    // src: PDB 1.10.155 (members, the constructor with its parameters)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                       TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
            : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
              pRotate(apRotate)
        {
            if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
        }

        BSTSmallArray<unsigned int, 4> StackDataA;  // 00
        TESBoundObject* pObject;                     // 20
        int iNumber;                                 // 28
        ITEM_REMOVE_REASON eReason;                  // 2c
        TESObjectREFR* pOtherContainer;              // 30
        const NiPoint3* pDropLoc;                    // 38
        const NiPoint3* pRotate;                     // 40
    };

    virtual float GetBaseActorValue(const class ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual class BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual class BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(class ActorCause*);
    virtual class ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);

protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown060[0x98];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (base; the size, 0xd0)
class MagicItem : public TESBoundObject
{
public:
    uint8_t unknown068[0x68];
};

// src: PDB 1.10.155 (base)
class AlchemyItem : public MagicItem
{
};


// src: PC_PDB_2019 0x140ec2130, 0x140ec2180; src: PDB 1.10.155 (class, the first base, the nested struct
// ScopedInventoryChangeMessageContext with its members, the constructor and the destructor)
class PlayerCharacter : public Actor
{
public:
    struct ScopedInventoryChangeMessageContext
    {
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio);
        ~ScopedInventoryChangeMessageContext();

        const bool SuppressMessages;
        const bool SuppressAudio;
    };
};

// src: PDB 1.10.155 (class; the member DecrementRef with its parameter)
class BGSCreatedObjectManager
{
public:
    void DecrementRef(AlchemyItem* apItem);
};

// a .data global with no name in the shared map
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// a .data global with no name in the shared map
extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

namespace
{

// src: PC_PDB_2019 0x140e16230
void DrinkPotionSuccessCallback(MagicItem& arSpell, TESObjectREFR* apTarget, unsigned int aPayload)
{
    MagicItem* pSpell = &arSpell;
    if (!apTarget) return;
    TESObjectREFR* pTarget = apTarget->cFormType == 0x41 ? apTarget : 0;
    if (pTarget)
    {
        PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(pTarget == TESObjectREFR_pPlayerRefr, false);
        TESObjectREFR::RemoveItemData data(pSpell, 1, IRR_NONE, aPayload, 0, 0, 0);
        pTarget->RemoveItem(data);
    }
    if (pTarget && pSpell->TESForm_IsCreated())
        BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->DecrementRef(static_cast<AlchemyItem*>(pSpell));
}

}  // namespace
}   // namespace ns_DrinkPotionSuccessCallback
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e187c0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_f9a0de36 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
    const BGSEquipSlot* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    EquippedItemData* pData;
};

// src: PC_PDB_2019 (class name)
class Actor {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
    virtual void VirtualFunction67();
    virtual void VirtualFunction68();
    virtual void VirtualFunction69();
    virtual void VirtualFunction6A();
    virtual void VirtualFunction6B();
    virtual void VirtualFunction6C();
    virtual void VirtualFunction6D();
    virtual void VirtualFunction6E();
    virtual void VirtualFunction6F();
    virtual void VirtualFunction70();
    virtual void VirtualFunction71();
    virtual void VirtualFunction72();
    virtual void VirtualFunction73();
    virtual void VirtualFunction74();
    virtual void VirtualFunction75();
    virtual void VirtualFunction76();
    virtual void VirtualFunction77();
    virtual void VirtualFunction78();
    virtual void VirtualFunction79();
    virtual void VirtualFunction7A();
    virtual void VirtualFunction7B();
    virtual void VirtualFunction7C();
    virtual void VirtualFunction7D();
    virtual void VirtualFunction7E();
    virtual void VirtualFunction7F();
    virtual void VirtualFunction80();
    virtual void VirtualFunction81();
    virtual void VirtualFunction82();
    virtual void VirtualFunction83();
    virtual void VirtualFunction84();
    virtual void VirtualFunction85();
    virtual void VirtualFunction86();
    virtual void VirtualFunction87();
    virtual void VirtualFunction88();
    virtual void VirtualFunction89();
    virtual void VirtualFunction8A();
    virtual void VirtualFunction8B();
    virtual void VirtualFunction8C();
    virtual void VirtualFunction8D();
    virtual void VirtualFunction8E();
    virtual void VirtualFunction8F();
    virtual void VirtualFunction90();
    virtual void VirtualFunction91();
    virtual void VirtualFunction92();
    virtual void VirtualFunction93();
    virtual void VirtualFunction94();
    virtual void VirtualFunction95();
    virtual void VirtualFunction96();
    virtual void VirtualFunction97();
    virtual void VirtualFunction98();
    virtual void VirtualFunction99();
    virtual void VirtualFunction9A();
    virtual void VirtualFunction9B();
    virtual void VirtualFunction9C();
    virtual void VirtualFunction9D();
    virtual void VirtualFunction9E();
    virtual void VirtualFunction9F();
    virtual void VirtualFunctionA0();
    virtual void VirtualFunctionA1();
    virtual void VirtualFunctionA2();
    virtual void VirtualFunctionA3();
    virtual void VirtualFunctionA4();
    virtual void VirtualFunctionA5();
    virtual void VirtualFunctionA6();
    virtual void VirtualFunctionA7();
    virtual void VirtualFunctionA8();
    virtual void VirtualFunctionA9();
    virtual void VirtualFunctionAA();
    virtual void VirtualFunctionAB();
    virtual void VirtualFunctionAC();
    virtual void VirtualFunctionAD();
    virtual void VirtualFunctionAE();
    virtual void VirtualFunctionAF();
    virtual void VirtualFunctionB0();
    virtual void VirtualFunctionB1();
    virtual void VirtualFunctionB2();
    virtual void VirtualFunctionB3();
    virtual void VirtualFunctionB4();
    virtual void VirtualFunctionB5();
    virtual void VirtualFunctionB6();
    virtual void VirtualFunctionB7();
    virtual void VirtualFunctionB8();
    virtual void VirtualFunctionB9();
    virtual void VirtualFunctionBA();
    virtual void VirtualFunctionBB();
    virtual void VirtualFunctionBC();
    virtual void VirtualFunctionBD();
    virtual void VirtualFunctionBE();
    virtual void VirtualFunctionBF();
    virtual void VirtualFunctionC0();
    virtual void VirtualFunctionC1();
    virtual void VirtualFunctionC2();
    virtual void VirtualFunctionC3();
    virtual void VirtualFunctionC4();
    virtual void VirtualFunctionC5();
    virtual void VirtualFunctionC6();
    virtual void VirtualFunctionC7();
    virtual void VirtualFunctionC8();
    virtual void VirtualFunctionC9();
    virtual void VirtualFunctionCA();
    virtual void VirtualFunctionCB();
    virtual void VirtualFunctionCC();
    virtual void VirtualFunctionCD();
    virtual void VirtualFunctionCE();
    virtual void VirtualFunctionCF();
    virtual void VirtualFunctionD0();
    virtual void VirtualFunctionD1();
    virtual void VirtualFunctionD2();
    virtual void VirtualFunctionD3();
    virtual void VirtualFunctionD4();
    virtual void VirtualFunctionD5();
    virtual void VirtualFunctionD6();
    virtual void VirtualFunctionD7();
    virtual void VirtualFunctionD8();
    virtual void VirtualFunctionD9();
    virtual void VirtualFunctionDA();
    virtual void VirtualFunctionDB();
    virtual void VirtualFunctionDC();
    virtual void VirtualFunctionDD();
    virtual void VirtualFunctionDE();
    virtual void VirtualFunctionDF();
    virtual void VirtualFunctionE0();
    virtual void VirtualFunctionE1();
    virtual void VirtualFunctionE2();
    virtual void VirtualFunctionE3();
    virtual void VirtualFunctionE4();
    virtual void VirtualFunctionE5();
    virtual void VirtualFunctionE6();
    virtual void VirtualFunctionE7();
    virtual void VirtualFunctionE8();
    virtual void VirtualFunctionE9();
    virtual void VirtualFunctionEA();
    virtual void VirtualFunctionEB();
    virtual void VirtualFunctionEC();
    virtual void VirtualFunctionED();
    virtual void VirtualFunctionEE();
    virtual void HandleEquippedItem(const EquippedItem& arItem, unsigned int auiEquipIndex);
};

class AIProcess;

// AIProcess::GetEquippedItemArray: its lock, then the array (bound in the shared symbol map)
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);
const BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);

// The lambda handed to ForEachEquippedItem: it captures the actor by reference.
struct EquippedItemVisitor {
    Actor*& rpActor;

    void operator()(const EquippedItem& arItem) const { rpActor->HandleEquippedItem(arItem, arItem.uiEquipIndex); }
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140e187c0
template <class F>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLocker(AIProcess_GetEquippedItemArrayLock(this));
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = AIProcess_GetEquippedItemArray(this);
    if (pItems) {
        for (auto current = pItems->begin(), last = pItems->end(); current != last; ++current) {
            const EquippedItem& rItem = *current;
            if (rItem.pObject->cFormType == aeFormType) {
                arFunctor(rItem);
            }
        }
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char, const EquippedItemVisitor&) const;
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_f9a0de36

// @f4 0x140e18950  shared/tesforms/world/TESObjectREFR.h:1058
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_ForEachEquippedItem_PreloadWornItemEnchantsVisitor {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one PreloadWornItemEnchantsVisitor's call operator (inlined here) passes to
// TESEnchantableForm::ForEachEnchantingOnForm for each worn item.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, the const begin and end and the member
// template ForEach with its parameter); the inline members with their bodies as the template defines them; an empty
// array gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


class TESBoundObject : public TESForm
{
};



// src: PDB 1.10.155 (members, the nested stack with its extra data, IsEquipped with its parameter); a private stand-in
// until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList> spExtra;  // 18
    };

    bool IsEquipped(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;  // 08
};



// src: PDB 1.10.155 (members, the member template ForEach (its overload for a const functor) with its parameter); a
// private stand-in until include/ has it
class BGSInventoryList
{
public:
    // Every item is passed to the functor under the list's lock (read).
    template <class ItemFunctor>
    void ForEach(const ItemFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    uint8_t unknown070[0x8];
    mutable BSReadWriteLock RWLock;  // 78
};

// src: PDB 1.10.155 (pInventoryList, the member template ForEachEquippedItem with its parameter); a private stand-in
// until include/ has it
class TESObjectREFR
{
public:
    template <class ItemFunctor>
    void ForEachEquippedItem(ItemFunctor& arFunctor) const;

    uint8_t unknown000[0xF8];
    BGSInventoryList* pInventoryList;  // F8
    uint8_t unknown100[0x10];
};

class EnchantmentItem;

namespace
{
// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter type; the closure's name and the
// parameter name are ours): PreloadWornItemEnchantsVisitor's lambda over the item's enchantments, passed to
// ForEachEnchantingOnForm, which calls it. With no captures, building the closure stores nothing, as the game's code
// shows; the empty constructor says so.
struct EnchantmentPreloader
{
    EnchantmentPreloader() {}

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const;
};
}

// TESEnchantableForm::ForEachEnchantingOnForm<EnchantmentPreloader> (src: PDB 1.10.155, the parameter names): an
// instance over the lambda above, which the shared map does not name, called through its placeholder
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(TESForm* apForm, const ExtraDataList* apExtra, const TBO_InstanceData* apData,
                   const EnchantmentPreloader& arFunc);

namespace
{
// src: PDB 1.10.155 (the visitor (no members), its call operator with its parameter type; the parameter name is ours):
// for each worn item, its enchantments are handed to the preloading lambda
class PreloadWornItemEnchantsVisitor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        // the item's instance data first: the game's code reads the stack's extra data again after this call
        const TBO_InstanceData* pdata = arItem.spStackData->spExtra->GetInstanceData();
        TESEnchantableForm_ForEachEnchantingOnForm_lambda_656e4340(arItem.pObject, arItem.spStackData->spExtra.GetPtr(), pdata, EnchantmentPreloader());
        return BSContainer::Continue;
    }
};
}

// The instance is written as its explicit specialization; the body is the template's: every item of the inventory
// that is equipped is passed to the functor.
template <>
void TESObjectREFR::ForEachEquippedItem<PreloadWornItemEnchantsVisitor>(PreloadWornItemEnchantsVisitor& arFunctor) const
{
    if (pInventoryList)
    {
        pInventoryList->ForEach([&arFunctor](const BGSInventoryItem& arItem) -> BSContainer::ForEachResult {
            if (arItem.IsEquipped(0))
                arFunctor(arItem);
            return BSContainer::Continue;
        });
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_PreloadWornItemEnchantsVisitor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140e18a00  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_UnloadWornItemEnchantsVisitor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}



// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;



// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    template <class F>
    void ForEachEquippedItem(F& arFunctor) const;

    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

namespace
{
    // The enchantment lambda in Actor_Magic.cpp; it captures nothing.
    struct UnloadEnchantmentFunctor
    {
    };

    struct UnloadWornItemEnchantsVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            UnloadEnchantmentFunctor kUnload;
            TBO_InstanceData* pInstanceData = arItem.pStackData->spExtra->GetInstanceData();
            TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(arItem.pObject, arItem.pStackData->spExtra.get(), pInstanceData, kUnload);
            return BSContainer::Continue;
        }

        static void TESEnchantableForm_ForEachEnchantingOnForm_lambda_d7f70a92(TESBoundObject* apObject, ExtraDataList* apExtra, TBO_InstanceData* apInstanceData,
                                  const UnloadEnchantmentFunctor& arFunctor);   // TESEnchantableForm::ForEachEnchantingOnForm<lambda>
    };
}

// Visits each equipped item under the inventory's read lock until the functor stops.
// src: PC_PDB_2019 0x140e18a00
template <class F>
void TESObjectREFR::ForEachEquippedItem(F& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            const BGSInventoryItem* pItem = &*it;
            if (HasIndexedStackActivity(pItem, 0) && arFunctor(*pItem) != BSContainer::Continue)
                break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<UnloadWornItemEnchantsVisitor>(UnloadWornItemEnchantsVisitor& arFunctor) const;
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_UnloadWornItemEnchantsVisitor

// @f4 0x140e18ad0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_FindEquippedExtraFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_FindEquippedExtraFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_8b17b3ff(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_FindEquippedExtraFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_8b17b3ff(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindEquippedExtraFunctor
