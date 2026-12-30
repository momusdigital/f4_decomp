// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include <new>
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "Actor.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "shared/BSTListHeapAllocator.h"
#include "shared/BGSEquipIndex.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSMaterialType.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSCollisionSoundEvent.h"

// @f4 0x140d19120  game/misc/BGSImpactManager.cpp:1082
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSImpactManager_SoundHandlePool_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};



class BGSImpactManager {
public:
    class SoundHandlePool {
    public:
        struct HandleEntry {
            BSSoundHandle handle;
            uint64_t uiUnknown08; // meaning unknown
            float fUnknown10; // meaning unknown
        };
        SoundHandlePool(unsigned int auiPoolSize);
        BSTArray<HandleEntry, BSTArrayHeapAllocator> Entries;
    };
};

// src: PC_PDB_2019 0x140d19120
BGSImpactManager::SoundHandlePool::SoundHandlePool(unsigned int auiPoolSize)
{
    Entries.InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&Entries), auiPoolSize, sizeof(HandleEntry));
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);

    for (unsigned int i = 0; i < auiPoolSize; ++i) {
        HandleEntry entry;
        entry.handle.iSoundID = ~0u;
        entry.handle.bAssumeSuccess = false;
        entry.handle.eState = 0;
        entry.uiUnknown08 = 0;
        entry.fUnknown10 = FLT_MAX;
        unsigned int index = Entries.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&Entries), Entries.capacity, sizeof(entry));
        new (static_cast<HandleEntry*>(Entries.data) + index) HandleEntry(entry);
    }
}
}   // namespace ns_BGSImpactManager_SoundHandlePool_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d19770  game/misc/BGSImpactManager.cpp:456
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSImpactManager_ProcessEvent_BGSCombatImpactEvent {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BGSObjectInstance
{
  public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && !data->DecRef())
            delete data;
    }
};
class TESObjectARMO : public TESForm
{
};
class TESObjectWEAP : public TESForm
{
  public:
    char weaponProperties[0x1f0 - sizeof(TESForm)];
    BGSImpactDataSet* impactDataSet;
    char animationProperties[0x2cf - 0x1f8];
    unsigned char weaponType;
};
class WeaponInstanceData : public TBO_InstanceData
{
  public:
    char weaponProperties[0x48];
    BGSImpactDataSet* impactDataSet;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
  public:
    BGSObjectInstanceT(T* form, TBO_InstanceData* data = nullptr) : BGSObjectInstance(form, data) {}
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
class BGSBlockBashData
{
  public:
    void* formComponent;
    BGSImpactDataSet* impactDataSet;
    BGSMaterialType* materialType;
};
extern const BGSBlockBashData* BGSBlockBashData_GetBlockBashDataForForm(TESForm*, const TBO_InstanceData*);
static inline const BGSBlockBashData* blockData(const BGSObjectInstance& item)
{
    return BGSBlockBashData_GetBlockBashDataForForm(item.object, item.instanceData);
}
static inline BGSImpactDataSet* bashImpact(const BGSObjectInstance& item)
{
    const BGSBlockBashData* data = blockData(item);
    BGSImpactDataSet* impact;
    if (data)
        impact = data->impactDataSet;
    else
        impact = 0;
    return impact;
}
static inline BGSMaterialType* blockMaterial(const BGSObjectInstance& item)
{
    const BGSBlockBashData* data = blockData(item);
    return data ? data->materialType : 0;
}
static inline BGSImpactDataSet* weaponImpact(const Weapon& weapon)
{
    return weapon.instanceData ? static_cast<WeaponInstanceData*>(weapon.instanceData)->impactDataSet
                               : static_cast<TESObjectWEAP*>(weapon.object)->impactDataSet;
}
// The shared Actor layout lacks these methods. Each returns an object through the second argument.
class ImpactActor : public Actor
{
  public:
    BGSEquipIndex Actor_GetWeaponEquipIndex(const Weapon&) const;
    Weapon Actor_GetCurrentWeapon(BGSEquipIndex) const;
    Weapon Actor_GetUnarmedWeapon() const;
    Weapon Actor_GetCurrentMeleeAttackWeapon() const;
    BGSObjectInstanceT<TESObjectARMO> Actor_GetCurrentShield() const;
};
// The race lookup is a virtual call through slot 145 on the primary Actor interface.
struct ActorDispatch
{
    void* beforeRace[145];
    TESRace* (*getRace)(Actor*);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry
{
    unsigned iHandleEntryBits;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut)
{
    const unsigned bits = handle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointerOut = static_cast<Actor*>(entry.object);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    }
    else
    {
        smartPointerOut = 0;
    }
    return smartPointerOut != 0;
}
struct ActorRef
{
    NiPointer<Actor> actor;
    explicit ActorRef(ActorHandle h) { BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(h, actor); }
    ImpactActor* get() const { return static_cast<ImpactActor*>(actor.operator->()); }
    ImpactActor* operator->() const { return get(); }
};
// Both material lookups pass the limb enum as a 32-bit integer after the receiver.
extern BGSMaterialType* TESRace_GetBloodImpactMaterial(const TESRace*, int);
extern BGSMaterialType* Actor_GetBloodImpactMaterial(Actor*, int);
class BGSImpactData
{
  public:
    char impactProperties[0x80];
    BGSSoundDescriptorForm* sound2;
};
extern BGSImpactData* BGSImpactDataSet_GetImpactData_BGSMaterialType(BGSImpactDataSet*, const BGSMaterialType*);
extern Actor* TESObjectREFR_pPlayerRefr;

class TESAmmo;
struct HitData
{
    NiPoint3 hitLocation;
    char contact[0x40 - 12];
    ActorHandle aggressor, target;
    char attack[0x10];
    Weapon weapon;
    char hitInfo[0x18];
    TESAmmo* ammo;
    char damage[0xc4 - 0x88];
    unsigned flags;
    char damageInfo[8];
    int damagedLimb;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct BGSFootstepEvent;
struct BGSCombatImpactEvent
{
    const HitData* hitData;
};

enum BSEventNotifyControl
{
    kContinue
};
// The event enters through the second base. Its virtual callback adjusts the receiver for sound playback.
struct CombatImpactSink : BSTEventSink<BGSCombatImpactEvent>
{
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent&,
                                              BSTEventSource<BGSCombatImpactEvent>*) = 0;
};
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public CombatImpactSink
{
  public:
    struct ImpactSoundData
    {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        void *pObjectToFollow, *pSoundHandle1, *pSoundHandle2;
        bool bPlaySound1, bPlaySound2, bLowPriority;
        void* pPool;

        ImpactSoundData(const BGSImpactData& data, const NiPoint3& location, bool alternate)
            : rImpactData(data), rLocation(location), pObjectToFollow(nullptr),
              pSoundHandle1(nullptr), pSoundHandle2(nullptr), bPlaySound1(!alternate),
              bPlaySound2(alternate), bLowPriority(false), pPool(nullptr)
        {
        }
    };
    struct ImpactSoundDebugData
    {
    };
    bool PlayImpactDataSounds(ImpactSoundData&, const ImpactSoundDebugData&);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent&,
                                              BSTEventSource<BGSCombatImpactEvent>*);
};

// src: PC_PDB_2019 0x140d19770
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSCombatImpactEvent& aEvt,
                                                    BSTEventSource<BGSCombatImpactEvent>*)
{
    ActorRef spaggressor(aEvt.hitData->aggressor);
    ActorRef sptarget(aEvt.hitData->target);
    if (spaggressor.actor && sptarget.actor)
    {
        BGSImpactDataSet* impactSet = 0;
        BGSMaterialType* material;
        if (aEvt.hitData->HasFlag(0))
        {
            if (aEvt.hitData->HasFlag(1))
            {
                ImpactActor* target = sptarget.get();
                Weapon weapon = target->Actor_GetCurrentWeapon(target->Actor_GetWeaponEquipIndex(nullptr));
                material = blockMaterial(weapon);
            }
            else
            {
                auto shield = sptarget->Actor_GetCurrentShield();
                if (shield.object)
                    material = blockMaterial(shield);
                else if (sptarget->pRace)
                {
                    ImpactActor* target = sptarget.get();
                    int limb = aEvt.hitData->damagedLimb;
                    material =
                        TESRace_GetBloodImpactMaterial((*reinterpret_cast<ActorDispatch**>(target))->getRace(target), limb);
                }
                else
                {
                    material = 0;
                }
            }
            Weapon weapon(aEvt.hitData->weapon.object ? aEvt.hitData->weapon : spaggressor->Actor_GetUnarmedWeapon());
            if (aEvt.hitData->HasFlag(15))
            {
                auto shield = spaggressor->Actor_GetCurrentShield();
                impactSet = shield.object ? bashImpact(shield) : bashImpact(weapon);
            }
            else
                impactSet = weaponImpact(weapon);
        }
        else if (aEvt.hitData->HasFlag(15))
        {
            auto melee = sptarget->Actor_GetCurrentMeleeAttackWeapon();
            if (aEvt.hitData->HasFlag(16) && melee.object)
                material = blockMaterial(melee);
            else
                material = Actor_GetBloodImpactMaterial(sptarget.actor, aEvt.hitData->damagedLimb);
            auto shield = spaggressor->Actor_GetCurrentShield();
            if (shield.object)
            {
                const BGSBlockBashData* bash = blockData(shield);
                if (bash)
                    impactSet = bash->impactDataSet;
            }
            else
            {
                Weapon weapon(aEvt.hitData->weapon.object
                                  ? aEvt.hitData->weapon
                                  : spaggressor->Actor_GetCurrentWeapon(spaggressor->Actor_GetWeaponEquipIndex(nullptr)));
                if (weapon.object)
                {
                    const BGSBlockBashData* bash = blockData(weapon);
                    if (bash)
                        impactSet = bash->impactDataSet;
                }
            }
        }
        else
        {
            material = Actor_GetBloodImpactMaterial(sptarget.actor, aEvt.hitData->damagedLimb);
            Weapon weapon(aEvt.hitData->weapon.object ? aEvt.hitData->weapon : spaggressor->Actor_GetUnarmedWeapon());
            unsigned char type = static_cast<TESObjectWEAP*>(weapon.object)->weaponType;
            if ((type == 7 || type == 9) && !aEvt.hitData->ammo)
                impactSet = bashImpact(weapon);
            else
                impactSet = weaponImpact(weapon);
        }
        if (material && impactSet)
        {
            BGSImpactData* impact = BGSImpactDataSet_GetImpactData_BGSMaterialType(impactSet, material);
            if (impact)
            {
                bool second = sptarget.actor == TESObjectREFR_pPlayerRefr && impact->sound2;
                NiPoint3 hitLocation(aEvt.hitData->hitLocation);
                ImpactSoundDebugData debugData;
                PlayImpactDataSounds(ImpactSoundData(*impact, hitLocation, second), debugData);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BGSImpactManager_ProcessEvent_BGSCombatImpactEvent
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140d19e10  game/misc/BGSImpactManager.cpp:599
namespace ns_BGSImpactManager_ProcessEvent_BGSCollisionSoundEvent {
// Source: disassembly of 0x140d19e10 + PDB function facts (BGSImpactManager::ProcessEvent, params arEvt, __formal,
// local historyItem; BGSImpactManager::CollisionSoundPlayedRecently, params arSearchItem, auiCurrentTime)
// and PDB class layouts of BGSImpactManager, BGSCollisionSoundEvent, BGSImpactManager::CollisionSoundHistoryItem,
// BSTList, BSTListNode, BSTListConstIterator, BSTListIterator, BSTSingletonSDM bases; shared headers Setting.h, NiPoint3.h

// src: PC_PDB_2019 return type of the BSTEventSink<T>::ProcessEvent overrides (decorated W4BSEventNotifyControl)
enum BSEventNotifyControl { kContinue, kStop };   // src: reasoned (0 = keep notifying)


// src: PC_PDB_2019 BSTEventSink<T> (flag-only copy of BSTEventSink.h, with the ProcessEvent slot the overrides name)
template <class T0> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T0& arEvt, BSTEventSource<T0>* apSource) = 0;   // src: PC_PDB_2019 (overrides' declaration; apSource reasoned)
};

struct BGSFootstepEvent;
struct BGSCombatImpactEvent;

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);   // shared symbol map (parameter name: src: reasoned)
};

namespace {
    // shared symbol map (anonymous-namespace function of this unit; parameter names: src: reasoned)
    bool PlayCollisionSound(const BGSMaterialType& arMaterial, BGSMaterialType& arOther, const BGSCollisionSoundEvent& arEvt);
}

// src: PC_PDB_2019 BSTListNode<T>
template <class T> class BSTListNode {
public:
    BSTListNode* pNext;   // 0x0
    BSTListNode* pPrev;   // 0x8
    T Data;               // 0x10
};

// src: PC_PDB_2019 BSTListConstIterator<T>
template <class T> class BSTListConstIterator {
public:
    BSTListConstIterator(BSTListNode<T>* apNode) : pCurrent(apNode) {}   // src: reasoned
    ~BSTListConstIterator() {}   // src: reasoned; Q14: a declared destructor gives the zero store of the temporaries flag the game has
    bool operator!=(const BSTListConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }   // src: reasoned
    bool operator==(const BSTListConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }   // src: reasoned
    const T& operator*() const { return pCurrent->Data; }   // src: reasoned
    const T* operator->() const { return &pCurrent->Data; }   // src: reasoned
    BSTListConstIterator& operator++() { pCurrent = pCurrent->pNext; return *this; }   // src: reasoned
    BSTListNode<T>* pCurrent;   // 0x0
};

// src: PC_PDB_2019 BSTListIterator<T> (base BSTListConstIterator<T>)
template <class T> class BSTListIterator : public BSTListConstIterator<T> {
public:
    BSTListIterator(BSTListNode<T>* apNode) : BSTListConstIterator<T>(apNode) {}   // src: reasoned
};

template <class T> class BSTListHeapAllocator {};   // src: PC_PDB_2019 (empty)

// src: PC_PDB_2019 BSTList<T, Allocator> (pList 0x0: the list's end node)
template <class T, template <class> class A> class BSTList : public A<T> {
public:
    typedef BSTListIterator<T> iterator;   // src: reasoned
    iterator begin() { return iterator(pList ? pList->pNext : 0); }   // src: shared symbol map name BSTList<T>::begin (body from the disassembly)
    iterator end() { return iterator(pList); }   // src: shared symbol map name BSTList<T>::end (body from the disassembly)
    bool AddBack(const T& arItem);   // shared symbol map
    iterator Find(const T& arItem)   // src: reasoned (search loop read from the disassembly of 0x140d1b400); Q14: separate member, the inlined copy needs it
    {
        iterator it = begin();
        iterator found = end();
        for (; it != end(); ++it) {
            if (found != end()) break;
            if (*it == arItem) found = it;
        }
        return found;
    }
    BSTListNode<T>* pList;   // 0x0
};

template <class Tr, class S> struct BSTSingletonSDMBase : public Tr, public S {};

// src: PC_PDB_2019 BGSImpactManager (bases at 0x0/0x8/0x10/0x18; CollisionSoundHistory 0x20)
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>,
                         public BSTEventSink<BGSCombatImpactEvent>,
                         public BSTEventSink<BGSCollisionSoundEvent>,
                         public BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer> {
public:
    // src: PC_PDB_2019 BGSImpactManager::CollisionSoundHistoryItem
    struct CollisionSoundHistoryItem {
        CollisionSoundHistoryItem(unsigned int auiMType1, unsigned int auiMType2, unsigned __int64 auiTime)   // src: reasoned
            : MType1(auiMType1), MType2(auiMType2), uiLastCollisionTime(auiTime) {}
        bool operator==(const CollisionSoundHistoryItem& arOther) const   // src: reasoned (either material order)
        {
            return (MType1 == arOther.MType1 && MType2 == arOther.MType2) ||
                   (MType1 == arOther.MType2 && MType2 == arOther.MType1);
        }
        unsigned int MType1;                    // 0x0
        unsigned int MType2;                    // 0x4
        unsigned __int64 uiLastCollisionTime;   // 0x8
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent& arEvt, BSTEventSource<BGSFootstepEvent>* __formal);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent& arEvt, BSTEventSource<BGSCombatImpactEvent>* __formal);
    virtual BSEventNotifyControl ProcessEvent(const BGSCollisionSoundEvent& arEvt, BSTEventSource<BGSCollisionSoundEvent>* __formal);

private:
    bool CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned __int64 auiCurrentTime);

public:
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator> CollisionSoundHistory;   // 0x20
};

extern SettingT<INISettingCollection> iCollisionSoundTimeDelta;   // shared symbol map
extern unsigned __int64 appTimer_uiLastTime;   // the current time the history items are stamped with; no map name

// src: PC_PDB_2019 0x140d19e10
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSCollisionSoundEvent& arEvt, BSTEventSource<BGSCollisionSoundEvent>* __formal)
{
    BGSMaterialType* pMaterial1 = BGSMaterialType::GetMaterialFromID(arEvt.Material1);   // src: reasoned
    BGSMaterialType* pMaterial2 = BGSMaterialType::GetMaterialFromID(arEvt.Material2);   // src: reasoned
    if (pMaterial1 && pMaterial2) {
        unsigned __int64 uiTime = appTimer_uiLastTime;   // src: reasoned; Q14: read once before the item, as the game loads it first
        CollisionSoundHistoryItem historyItem(arEvt.Material1, arEvt.Material2, uiTime);
        if (!CollisionSoundPlayedRecently(historyItem, uiTime)) {
            bool bPlayed = PlayCollisionSound(*pMaterial1, *pMaterial2, arEvt);   // src: reasoned
            if (PlayCollisionSound(*pMaterial2, *pMaterial1, arEvt) || bPlayed) {
                CollisionSoundHistory.AddBack(historyItem);
            }
        }
    }
    return kContinue;
}

// @f4-second-body 0x140d1b400
bool BGSImpactManager::CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned __int64 auiCurrentTime)   // src: PC_PDB_2019 0x140d1b400
{
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator>::iterator found = CollisionSoundHistory.Find(arSearchItem);
    return found != CollisionSoundHistory.end() && auiCurrentTime - found->uiLastCollisionTime <= iCollisionSoundTimeDelta.uValue.u;
}
}   // namespace ns_BGSImpactManager_ProcessEvent_BGSCollisionSoundEvent

// @f4 0x140d1a050  game/misc/BGSImpactManager.cpp:632
namespace ns_BGSImpactManager_CleanCollisionSoundHistory {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern SettingT<INISettingCollection> iCollisionSoundTimeDelta;

class MemoryManager {
public:
    void Deallocate(void* storage, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;

    void Unlink() {
        previous->next = next;
        next->previous = previous;
        previous = nullptr;
        next = nullptr;
    }
};

template <class T, class Allocator>
class BSTList {
    typedef BSTListNode<T> Node;

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        ~Iterator() {}

    private:
        friend class BSTList;
        Node* node;
    };

    Iterator begin() const { return Iterator(sentinel ? sentinel->next : nullptr); }
    Iterator end() const { return Iterator(sentinel); }

    Iterator erase(Iterator position) {
        Node* node = position.node;
        Node* next = node->next;
        node->Unlink();
        MemoryManager::GetSingleton()->Deallocate(node, false);
        return Iterator(next);
    }

private:
    Node* sentinel;
};

class BGSImpactManager {
public:
    void CleanCollisionSoundHistory(unsigned __int64 timestamp);

private:
    struct CollisionSoundHistoryItem {
        unsigned int firstMaterial;
        unsigned int secondMaterial;
        unsigned __int64 timestamp;
    };

    unsigned char managerState[0x20];
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator> collisionSoundHistory;
};

// src: PC_PDB_2019 0x140d1a050
void BGSImpactManager::CleanCollisionSoundHistory(unsigned __int64 auiCurrentTime) {
    auto item = collisionSoundHistory.begin();
    while (item != collisionSoundHistory.end() &&
           auiCurrentTime - (*item).timestamp > static_cast<unsigned int>(iCollisionSoundTimeDelta.uValue.i))
        item = collisionSoundHistory.erase(item);
}
}   // namespace ns_BGSImpactManager_CleanCollisionSoundHistory

// @f4 0x140d1a130  game/misc/BGSImpactManager.cpp:718
namespace ns_BGSImpactManager_PlayImpactEffect_char {
class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};





struct ImpactDataSetArray
{
    class Iterator
    {
    public:
        Iterator(BGSImpactDataSet** apItem) : item(apItem) {}
        BGSImpactDataSet* operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& arOther) const { return item != arOther.item; }
        BGSImpactDataSet** item;
    };

    Iterator begin()
    {
        BGSImpactDataSet** first = 0;
        if (base.size)
            first = (BGSImpactDataSet**)allocator.data;
        return Iterator(first);
    }
    Iterator end()
    {
        BGSImpactDataSet** last;
        if (!base.size)
            last = 0;
        else
            last = (BGSImpactDataSet**)allocator.data + base.size;
        return Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandler
{
public:
    uint8_t unk00[0xa28];
    ImpactDataSetArray impactDataSets;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSImpactManager
{
public:
    bool PlayImpactEffect(TESObjectREFR* apRefObject, const char* apString, const char* apNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    bool PlayImpactEffect(TESObjectREFR* apRefObject, BGSImpactDataSet* apImpactDataSet, const BSFixedString& arNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
};

struct FindImpactDataSetByName
{
    FindImpactDataSetByName(const char* apString) : name(apString), result(0) {}
    bool operator()(BGSImpactDataSet* apImpactDataSet)
    {
        if (!apImpactDataSet)
            return false;
        const char* pSearchName = name.QString();
        if (_stricmp(pSearchName, apImpactDataSet->GetFormEditorID()))
            return false;
        result = apImpactDataSet;
        return true;
    }

    BSFixedString name;
    BGSImpactDataSet* result;
};

template <class Functor>
__forceinline void ForEachImpactDataSet(Functor& func)
{
    for (BGSImpactDataSet* pCurrent : BSTSingletonSDMBase_pinstanceS_TESDataHandler->impactDataSets)
    {
        if (func(pCurrent))
            break;
    }
}

// src: PC_PDB_2019 0x140d1a130
bool BGSImpactManager::PlayImpactEffect(TESObjectREFR* apRefObject, const char* apString, const char* apNodeString,
                                        const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation)
{
    FindImpactDataSetByName func(apString);
    ForEachImpactDataSet(func);
    return PlayImpactEffect(apRefObject, func.result, BSFixedString(apNodeString), aPickDir, afPickLength,
                            abApplyNodeRotation, abUseNodeLocalRotation);
}
}   // namespace ns_BGSImpactManager_PlayImpactEffect_char

// @f4 0x140d1ae30  game/misc/BGSImpactManager.cpp:943
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSImpactManager_KnockAreaEffect {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, arSmartPointer);
    }
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

class ProcessLists {
public:
    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandlesA;   // 0x40
};

class PlayerCharacter : public Actor {
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;       // ProcessLists singleton
extern PlayerCharacter* pPlayer_2;    // PlayerCharacter singleton

class BGSImpactManager {
public:
    void KnockAreaEffect(TESObjectREFR* apRefObject, float afMagnitude, float afRadius);

private:
    void ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSquared);
};

// src: PC_PDB_2019 0x140d1ae30
void BGSImpactManager::KnockAreaEffect(TESObjectREFR* apRefObject, float afMagnitude, float afRadius)
{
    const NiPoint3 sourceLocation = apRefObject->data.Location;
    const float fRadiusSquared = afRadius * afRadius;
    for (uint32_t i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandlesA.size; ++i) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ArrayAt(BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandlesA, i), spactor);
        if (spactor && spactor != apRefObject)
            ApplyActorKnockEffect(spactor, sourceLocation, afMagnitude, fRadiusSquared);
    }
    PlayerCharacter* pPlayer = pPlayer_2;
    if (pPlayer && apRefObject != pPlayer)
        ApplyActorKnockEffect(pPlayer, sourceLocation, afMagnitude, fRadiusSquared);
}
}   // namespace ns_BGSImpactManager_KnockAreaEffect
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140d1b020  game/misc/BGSImpactManager.cpp:1048
namespace ns_BGSImpactManager_ImpactDebugDataManager_Disable {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BGSImpactManagerDebugDatum;

namespace BGSImpactManager {
class ImpactDebugDataManager
{
public:
    void Disable();

    BSTArrayHeapAllocator DebugDataAlloc;  // 0
    uint32_t DebugDataSize;                // 0x10 (BSTArray size)
    uint32_t pad14;
    BSSpinLock DebugDataLock;              // 0x18
    uint32_t uiTrackerIndex;               // 0x20
    uint32_t eCurrentLogLevel;             // 0x24
    bool bDebugEnabled;                    // 0x28
    bool bDataChanged;                     // 0x29
};
}

// src: PC_PDB_2019 0x140d1b020
void BGSImpactManager::ImpactDebugDataManager::Disable()
{
    DebugDataLock.Lock();
    if (bDebugEnabled)
    {
        ScopedMemoryContext scope(8);
        bDebugEnabled = false;
        if (DebugDataAlloc.data)
        {
            DebugDataAlloc.Deallocate();
            DebugDataSize = 0;
        }
    }
    DebugDataLock.Unlock();
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_Disable

// @f4 0x142a9e740  game/misc/BGSImpactManager.cpp:40
namespace ns_init_iCollisionSoundTimeDelta {
// src: PC_PDB_2019 0x142a9e740: iCollisionSoundTimeDelta. One definition, two functions: its dynamic initializer 0x142a9e740 and its atexit
// destructor 0x142bd9040.
SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
}   // namespace ns_init_iCollisionSoundTimeDelta

// @f4 0x142bd9000
// src: PC_PDB_2019 0x142a9e670: fCollisionSoundHeavyThreshold. One definition, two functions: its dynamic initializer 0x142a9e670 and its atexit
// destructor 0x142bd9000.
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);

// @f4 0x142bd9040
namespace ns_atexit_iCollisionSoundTimeDelta {
// src: PC_PDB_2019 0x142a9e740: iCollisionSoundTimeDelta. One definition, two functions: its dynamic initializer 0x142a9e740 and its atexit
// destructor 0x142bd9040.
SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
}   // namespace ns_atexit_iCollisionSoundTimeDelta
