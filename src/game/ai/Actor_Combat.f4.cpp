// Functions of game/ai/Actor_Combat in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "Setting.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/BGSEquipIndex.h"
#include "shared/NiTFlags.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "ActorState.h"
#include "shared/BGSObjectInstanceT.h"
#include "types/BGSAttackData.h"
#include "types/EquippedItem.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"
#include "types/BaseExtraList.h"
#include "types/ExtraHealth.h"
#include "types/Projectile.h"
#include "types/BGSInventoryItem.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/BGSLocation.h"
#include "types/TESPackage.h"
#include "types/BGSAction.h"
#include "types/EquippedItemData.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "shared/TESObjectWEAP.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/CastPowerItem.h"
#include "types/TESRace.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"
#include "types/CombatDialogueManager.h"
#include "types/CombatGroup.h"
#include "types/EffectItem.h"
#include "types/TESObjectCELL.h"
#include "types/TESActorBaseData.h"
#include "enums/BSContainer.h"
#include "enums/EffectArchetypes.h"
#include "enums/FALLOUT_BEHAVIORS.h"

// @f4 0x140dfd310  game/ai/Actor_Combat.cpp:2598
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_Actor_ReloadWeapon {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


class CombatController;
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT;

// The shared Actor.h has no ReloadWeapon member and no virtual table, so the class is declared here with the
// fields this function reads at their PDB offsets.
class Actor {
public:
    virtual bool ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    unsigned char pad_008[0x2f8];
    AIProcess* pCurrentProcess;           // 0x300
    unsigned char pad_308[0x20];
    CombatController* pCombatController;  // 0x328
};
class TESBoundObject : public TESForm {};

class TESAmmo : public TESBoundObject {
public:
    unsigned char pad_0020[0x148];
    unsigned int charge;
};


class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* base, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && !data->DecRef())
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

class TESObjectWEAP : public TESBoundObject {
public:
    struct InstanceData : TBO_InstanceData {
        unsigned char pad_0010[0x58];
        TESAmmo* ammo;
        unsigned char pad_0070[0xa0];
        unsigned int flags;
        unsigned char pad_0114[0x1c];
        unsigned short capacity;
    };
    unsigned char pad_0020[0x178];
    InstanceData weaponData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return static_cast<T*>(object); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(instanceData);
    }

    TESAmmo* GetAmmo() const
    {
        return GetInstanceData() ? GetInstanceData()->ammo : GetObject()->weaponData.ammo;
    }

    unsigned short GetCapacity() const
    {
        return GetInstanceData() ? GetInstanceData()->capacity : GetObject()->weaponData.capacity;
    }

    bool IsSingleReload() const
    {
        if (GetInstanceData())
            return (GetInstanceData()->flags & 8) != 0;
        return (GetObject()->weaponData.flags & 8) != 0;
    }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModifyAmmoCharge = 125 };
    static bool HandleEntryPoint(ENTRY_POINT entry, Actor* actor, ...);
};

class ActorEquipManager {
public:
    bool UnequipObject(Actor*, const BGSObjectInstance&, unsigned int, const BGSEquipSlot*,
                       unsigned int, bool, bool, bool, bool, const BGSEquipSlot*);
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int,
                     const BGSEquipSlot*, bool, bool, bool, bool, bool);
};

class CombatController {
public:
    void Disarmed(Actor*);
};

namespace ActorSounds {
    void RefreshWeaponIdleSound(const Actor&, const Weapon&, BGSEquipIndex);
}

enum BIPED_OBJECT { kWeapon = 41 };

class BipedAnim : public BSIntrusiveRefCounted {
public:
    ~BipedAnim();
    static void operator delete(void* address) { MemoryManager::Instance().Deallocate(address, false); }
    bool SetBipObjectGraphVar(BIPED_OBJECT, const BSFixedString&, int);
};

// Intrusive smart pointer: a copy retains, the destructor releases and deletes at zero.
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer()
    {
        T* target = pPtr;
        if (target && !target->DecRef())
            delete target;
    }

    T* pPtr;
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;

static inline const BipedPointer& GetBiped(const Actor* actor, bool firstPerson)
{
    typedef const BipedPointer& (*GetBipedFn)(const Actor*, bool);
    struct BipedVTable {
        void* other[161];
        GetBipedFn GetBiped;
    };
    return (*reinterpret_cast<const BipedVTable* const*>(actor))->GetBiped(actor, firstPerson);
}

// The game passes a lambda that captures these four locals by reference to
// BGSInventoryItem::ForEachStack<lambda> (PC_PDB_2019 0x140e0c3d0, parameter arFunctor). The lambda's generated
// name cannot be bound, so a struct with the same layout stands in for the closure.
struct AmmoStackVisitor {
    float& maxCharge;
    unsigned int& best;
    unsigned int& current;
    unsigned int& equipped;
};

extern "C" {
    extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
    extern const BSFixedString FixedStrings_strWeaponCharge;

    // The shared class declarations omit these members.
    TESAmmo* Actor_GetCurrentAmmo_(const Actor*, BGSEquipIndex);
    bool Actor_EquipAmmo_(Actor*, BGSEquipIndex);
    bool Actor_ShouldUseAmmo_(Actor*, const Weapon&);
    const BGSInventoryItem* TESObjectREFR_GetInventoryItem_(const Actor*, const TESBoundObject*);
    unsigned int TESObjectREFR_GetInventoryObjectCount_(const Actor*, const TESBoundObject*);
    // The unused trailing int in the original declaration is absent at this call site.
    unsigned int AIProcess_GetCurrentAmmoCount_(const AIProcess*, BGSEquipIndex);
    void AIProcess_SetCurrentAmmoCount_(AIProcess*, BGSEquipIndex, unsigned int);
    void AIProcess_SetCurrentAmmo_(AIProcess*, BGSEquipIndex, TESAmmo*);
    int BGSInventoryItem_ForEachStack_lambda_1460b8cc_(const BGSInventoryItem*, const AmmoStackVisitor&);
}

// src: PC_PDB_2019 0x140dfd310
bool Actor::ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    // One exit: the result stays false unless the weapon, its ammunition and the process all exist.
    bool loaded = false;
    if (arWeapon.GetObject() && arWeapon.GetAmmo()) {
        AIProcess* process = pCurrentProcess;
        if (process) {
            TESAmmo* ammo = Actor_GetCurrentAmmo_(this, aEquipIndex);
            if (!ammo && Actor_EquipAmmo_(this, aEquipIndex))
                ammo = arWeapon.GetAmmo();

            // Charge is tracked per stack. Switch to the fullest stack before calculating the shot count.
            float fmaxAmmoHealth = 0.0f;
            bool charged = ammo && ammo->charge > 0;
            if (charged) {
                if (const BGSInventoryItem* item = TESObjectREFR_GetInventoryItem_(this, ammo)) {
                    unsigned int uimaxHealthStackID = 0;
                    unsigned int uicurrentStackID = 0;
                    unsigned int uiequippedStackID = ~0u;
                    AmmoStackVisitor visitor = {fmaxAmmoHealth, uimaxHealthStackID, uicurrentStackID, uiequippedStackID};
                    BGSInventoryItem_ForEachStack_lambda_1460b8cc_(item, visitor);
                    if (uiequippedStackID != uimaxHealthStackID) {
                        // Q14: Release each instance before constructing the next one.
                        {
                            BGSObjectInstance oldStack(ammo, 0);
                            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(this, oldStack, 1, 0, uiequippedStackID,
                                                         false, false, true, false, 0);
                        }
                        {
                            BGSObjectInstance newStack(ammo, 0);
                            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(this, newStack, uimaxHealthStackID, 1, 0,
                                                       false, false, true, false, false);
                        }
                    }
                }
            }

            // A weapon with no capacity limit uses the available inventory count.
            const unsigned int capacity = arWeapon.GetCapacity() ? arWeapon.GetCapacity() : ~0u;
            unsigned int count = capacity;
            if (Actor_ShouldUseAmmo_(this, arWeapon)) {
                if (charged) {
                    float fammoHealthMult = 1.0f;
                    BGSObjectInstance ammoInstance(ammo, 0);
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyAmmoCharge, this, &ammoInstance, &fammoHealthMult);
                    count = static_cast<unsigned int>(fammoHealthMult * fmaxAmmoHealth * (ammo ? ammo->charge : 0.0f));
                } else {
                    count = TESObjectREFR_GetInventoryObjectCount_(this, ammo);
                }
            } else if (capacity == ~0u) {
                count = TESObjectREFR_GetInventoryObjectCount_(this, ammo);
            }

            if (arWeapon.IsSingleReload()) {
                const unsigned int next = AIProcess_GetCurrentAmmoCount_(process, aEquipIndex) + 1;
                count = next < count ? next : count;
                count = capacity < count ? capacity : count;
            } else {
                count = capacity < count ? capacity : count;
            }
            AIProcess_SetCurrentAmmoCount_(process, aEquipIndex, count);
            loaded = count != 0;

            // Publish the loaded count to the third- and first-person weapon graphs.
        BipedPointer third(GetBiped(this, false));
            BipedPointer first(GetBiped(this, true));
            if (third.pPtr)
                third.pPtr->SetBipObjectGraphVar(kWeapon, FixedStrings_strWeaponCharge, count);
            if (first.pPtr && first.pPtr != third.pPtr)
                first.pPtr->SetBipObjectGraphVar(kWeapon, FixedStrings_strWeaponCharge, count);

            if (arWeapon.IsSingleReload())
                ActorSounds::RefreshWeaponIdleSound(*this, arWeapon, aEquipIndex);

            if (!loaded) {
                {
                    BGSObjectInstance empty(ammo, 0);
                    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(this, empty, 1, 0, ~0u,
                                                 false, false, true, false, 0);
                }
                AIProcess_SetCurrentAmmo_(process, aEquipIndex, 0);
                if (pCombatController)
                    pCombatController->Disarmed(0);
            }
        }
    }
    return loaded;
}
}   // namespace ns_Actor_ReloadWeapon
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x140dfdf90  game/ai/Actor_Combat.cpp:2852
namespace ns_Actor_EquipAmmo {
class TESBoundObject;
class BGSProjectile;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
};

class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T *GetObject() const { return reinterpret_cast<T *>(pObject); }
};

struct AMMO_DATA {
  BGSProjectile *projectile;
  unsigned int health;
  char flags;
  float damage;
};
class TESAmmo {
public:
  char pad000[0x160];
  AMMO_DATA data;
};

class TESObjectWEAP {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x58];
    TESAmmo *pAmmo;
  };
  char pad000[0x198];
  InstanceData weaponData;
};

class TESObjectREFR {
public:
  const BGSInventoryItem *GetInventoryItem(const TESBoundObject *apObject) const;
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const;
};

class Actor;
class ActorEquipManager {
public:
  bool EquipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiStackID,
                   unsigned int auiNumber, const BGSEquipSlot *apSlot, bool abQueueEquip, bool abForceEquip,
                   bool abPlaySounds, bool abApplyNow, bool abLocked);
};
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

struct FindMaxHealthStack {
  FindMaxHealthStack(float &arMaxHealth, unsigned int &arEquipStackID, unsigned int &arIterStackID)
      : rMaxHealth(arMaxHealth), rEquipStackID(arEquipStackID), rIterStackID(arIterStackID) {}
  float &rMaxHealth;
  unsigned int &rEquipStackID;
  unsigned int &rIterStackID;
};
extern void BGSInventoryItem_ForEachStack_lambda_f6564e63(const BGSInventoryItem *apItem, FindMaxHealthStack &arFunctor);

class Actor : public TESObjectREFR {

public:
  TESAmmo *GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
  template <class T, int TYPE> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
  bool EquipAmmo(BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 0x140dfdf90
bool Actor::EquipAmmo(BGSEquipIndex aEquipIndex) {
  bool bEquipped = false;
  if (GetCurrentAmmo(aEquipIndex))
    bEquipped = true;
  else {
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
    if (weapon.pObject) {
      TESAmmo *pAmmo = weapon.spInstanceData
                           ? static_cast<TESObjectWEAP::InstanceData *>(weapon.spInstanceData)->pAmmo
                           : weapon.GetObject()->weaponData.pAmmo;
      if (pAmmo) {
        unsigned int uiequipStackID = 0;
        if (pAmmo->data.health > 0) {
          const BGSInventoryItem *pItem = GetInventoryItem(reinterpret_cast<TESBoundObject *>(pAmmo));
          if (pItem) {
            unsigned int uiiterStackID = 0;
            float fmaxHealth = 0.0f;
            BGSInventoryItem_ForEachStack_lambda_f6564e63(pItem, FindMaxHealthStack(fmaxHealth, uiequipStackID, uiiterStackID));
          }
        }
        BGSObjectInstance ammo(reinterpret_cast<TESForm *>(pAmmo), 0);
        ActorEquipManager *pManager = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
        bEquipped = pManager->EquipObject(this, ammo, uiequipStackID, 1, GetEquipSlot(aEquipIndex), false, false,
                                          true, false, false);
      }
    }
  }
  return bEquipped;
}
}   // namespace ns_Actor_EquipAmmo

// @f4 0x140dfe180  game/ai/Actor_Combat.cpp:3096
namespace ns_Actor_AreCombatTargetsInCombatantFaction {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

class CombatGroup;

// src: modding-community layout (MiddleHighProcessData: two words of flags at 28 and 2c; bit 3 of the first holds
// the cached answer whether the owner is in a combatant faction, bit 27 of the second says the answer is cached)
class MiddleHighProcessData
{
public:
    uint64_t unk00;                         // 00
    uint64_t InventoryEventSource_pSinksA_pBuffer;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t InventoryEventSource_pPendingRegistersA_pBuffer;                         // 20
    uint32_t uiFlags28;                     // 28
    uint32_t uiFlags2c;                     // 2c
};

// src: modding-community layout (AIProcess: the middle-high process data at 58)
class AIProcess
{
public:
    uint64_t pMiddleLow;                         // 00
    uint64_t pMiddleHigh;                         // 08
    uint64_t pHigh;                         // 10
    uint64_t unk18;                         // 18
    uint64_t CurrentPackage_pPackage;                         // 20
    uint64_t CurrentPackage_pData;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    MiddleHighProcessData* middleHigh;      // 58

    // src: reasoned name (the middle-high process data)
    MiddleHighProcessData* GetMiddleHigh() const { return middleHigh; }
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t pSinksA_pBuffer;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t pPendingUnregistersA_pBuffer;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>

    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300

    // src: modding-community layout (virtual slots 01 to f0 of TESObjectREFR and Actor, none of them used here)
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5A();
    virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E();
    virtual void Unk6F(); virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77(); virtual void Unk78();
    virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D();
    virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80(); virtual void Unk81(); virtual void Unk82();
    virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C();
    virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F(); virtual void Unk90(); virtual void Unk91();
    virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95(); virtual void Unk96();
    virtual void Unk97(); virtual void Unk98(); virtual void Unk99(); virtual void Unk9A(); virtual void Unk9B();
    virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E(); virtual void Unk9F(); virtual void UnkA0();
    virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3(); virtual void UnkA4(); virtual void UnkA5();
    virtual void UnkA6(); virtual void UnkA7(); virtual void UnkA8(); virtual void UnkA9(); virtual void UnkAA();
    virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD(); virtual void UnkAE(); virtual void UnkAF();
    virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4();
    virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7(); virtual void UnkB8(); virtual void UnkB9();
    virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC(); virtual void UnkBD(); virtual void UnkBE();
    virtual void UnkBF(); virtual void UnkC0(); virtual void UnkC1(); virtual void UnkC2(); virtual void UnkC3();
    virtual void UnkC4(); virtual void UnkC5(); virtual void UnkC6(); virtual void UnkC7(); virtual void UnkC8();
    virtual void UnkC9(); virtual void UnkCA(); virtual void UnkCB(); virtual void UnkCC(); virtual void UnkCD();
    virtual void UnkCE(); virtual void UnkCF(); virtual void UnkD0(); virtual void UnkD1(); virtual void UnkD2();
    virtual void UnkD3(); virtual void UnkD4(); virtual void UnkD5(); virtual void UnkD6(); virtual void UnkD7();
    virtual void UnkD8(); virtual void UnkD9(); virtual void UnkDA(); virtual void UnkDB(); virtual void UnkDC();
    virtual void UnkDD(); virtual void UnkDE(); virtual void UnkDF(); virtual void UnkE0(); virtual void UnkE1();
    virtual void UnkE2(); virtual void UnkE3(); virtual void UnkE4(); virtual void UnkE5(); virtual void UnkE6();
    virtual void UnkE7(); virtual void UnkE8(); virtual void UnkE9(); virtual void UnkEA(); virtual void UnkEB();
    virtual void UnkEC(); virtual void UnkED(); virtual void UnkEE(); virtual void UnkEF(); virtual void UnkF0();
    // src: PC_PDB_2019 0x140dfe2c0
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;     // f1
    // src: reasoned name (virtual slot f2: the combat group the actor belongs to)
    virtual CombatGroup* GetCombatGroup() const;                        // f2

    // src: PC_PDB_2019 0x140dfe140 (Actor::IsInCombatantFaction)
    // Uses the cached answer when the process has one, else works it out.
    // Q14: the middle-high data is read through a getter of the process; read as the member itself, the compiler
    // folds the null case of the conditional into the following test.
    // Q14: the cache bit is negated as a byte before the test; tested as a plain shift and mask, the compiler
    // tests the bit in memory directly.
    bool IsOwnerInCombatantFaction() const
    {
        MiddleHighProcessData* pMiddleHigh = pCurrentProcess ? pCurrentProcess->GetMiddleHigh() : 0;
        if (pMiddleHigh && !((uint8_t)~(uint8_t)(pMiddleHigh->uiFlags2c >> 27) & 1))
            return (uint8_t)(pMiddleHigh->uiFlags28 >> 3) & 1;
        return CalculateCachedOwnerIsInCombatantFaction();
    }

    bool AreCombatTargetsInCombatantFaction() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks an actor up by its handle)
// Q14: the handle is taken by value; taken by const reference, the lookup reads the array element in place
// instead of a copy on the stack.
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (owns a looked-up reference and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : m_spObject(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (m_spObject.m_pObject)
            m_spObject.m_pObject->DecRefCount();
    }

    operator T*() const { return m_spObject.m_pObject; }
    T* operator->() const { return m_spObject.m_pObject; }

    NiPointer<T> m_spObject;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatTarget, the element of CombatGroup::TargetArray)
// src: reasoned layout (0xd0 bytes by the stride of the array, the target's actor handle first)
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;         // 00
    uint32_t fWeightedDPS;                         // 04
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t LastKnownLocation_pSpace;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t LastDetectedLocation_pSpace;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t LastSeenLocation_pSpace;                         // 58
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t LastVisibleLocation_pSpace;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t LastAttackLocation_pSpace;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t LastDetectedEventLocation_pSpace;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatGroup; the members after TargetArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                     // 00
    uint32_t uiGroupNum;                    // 04
    BSTArray<CombatTarget> TargetArray;     // 08
};

// src: PC_PDB_2019 0x140dfe180
bool Actor::AreCombatTargetsInCombatantFaction() const
{
    // Every target of the actor's combat group must be in a combatant faction.
    // Q14: the result is declared before the group is fetched; declared after it, the release on the failing path
    // reads the virtual table into another register.
    bool bResult = false;
    CombatGroup* pGroup = GetCombatGroup();
    if (pGroup && pGroup->TargetArray.GetSize()) {
        bResult = true;
        for (uint32_t i = 0; i < pGroup->TargetArray.GetSize(); ++i) {
            // A target that is gone is skipped; one outside a combatant faction ends the search.
            BSScopedHandleRef<Actor> sptarget(LookupActorByHandle(pGroup->TargetArray[i].hTarget));
            if (sptarget && !sptarget->IsOwnerInCombatantFaction()) {
                bResult = false;
                break;
            }
        }
    }
    return bResult;
}
}   // namespace ns_Actor_AreCombatTargetsInCombatantFaction

// @f4 0x140dfe540  game/ai/Actor_Combat.cpp:4234
namespace ns_Actor_NotifyCombatStateChanged {
// src: PC_PDB_2019 0x140dfe540

enum ACTOR_COMBAT_STATE : int32_t {
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCH = 2,
};

class ActorValueInfo;

class ActorValue {
public:
    char pad00[0x250];
    ActorValueInfo* combatState;
};


class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akAV) const;
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void SetActorValue(const ActorValueInfo& akAV, float afValue);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    mutable uint32_t uiRefCount;

    void DecRef() const {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3FF) == 0) {
            const_cast<BSHandleRefObject*>(this)->DeleteThis();
        }
    }
};

class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRef();
        }
    }
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const void* apHandle, void* apOutPtr);

template <uint32_t Bits, uint32_t Pad>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public HandleT {
public:
    NiPointer<T> GetSmartPointer() const {
        NiPointer<T> spRet;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(this, &spRet);
        return spRet;
    }
};

class TESObjectREFR {
public:
    char pad00[0x20];
    BSHandleRefObject handleRefObj;
    char pad30[0x28];

    void DecRef() const {
        handleRefObj.DecRef();
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

namespace TESObjectREFR_Events {
void SendCombat(const NiPointer<TESObjectREFR>& arRef, const NiPointer<TESObjectREFR>& arTarget, ACTOR_COMBAT_STATE aeState);
}

class Actor : public TESObjectREFR {
public:
    ActorValueOwner avOwner;
    char pad60[0x320];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> combatTargetHandle;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetCombatTargetHandle() const {
        return combatTargetHandle;
    }

    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
};

void Actor::NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState) {
    if (aeState > ACTOR_COMBAT_STATE_NONE) {
        float targetVal = (aeState == ACTOR_COMBAT_STATE_COMBAT) ? 2.0f : 1.0f;
        const ActorValueInfo& av = *BSTSingletonImplicit<ActorValue>::QInstance().combatState;
        float curVal = avOwner.GetActorValue(av);
        float newVal = (curVal > targetVal) ? curVal : targetVal;
        const ActorValueInfo& av2 = *BSTSingletonImplicit<ActorValue>::QInstance().combatState;
        avOwner.SetActorValue(av2, newVal);
    }

    NiPointer<TESObjectREFR> spTarget = GetCombatTargetHandle().GetSmartPointer();
    NiPointer<TESObjectREFR> spSelf = GetHandle().GetSmartPointer();
    TESObjectREFR_Events::SendCombat(spSelf, spTarget, aeState);
}
}   // namespace ns_Actor_NotifyCombatStateChanged

// @f4 0x140dff330  game/ai/Actor_Combat.cpp:2112
namespace ns_Actor_UpdateCombat {
class Actor;
class PlayerCharacter;
class TaskQueueInterface;

extern "C" PlayerCharacter* pPlayer_2;
extern "C" uint32_t hPlayer_2;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

enum MEM_CONTEXT { kCombatUpdateContext = 0x71 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class CombatController {
public:
    void CacheActorHandles();
    void UnCacheActorHandles();
    void UpdateTarget();
    bool ShouldStopCombat();
    void Update();
    void UpdateLow();

    char beforeTargetHandle[0x6c];
    uint32_t targetHandle;
    char beforePaused[0x18b - 0x70];
    bool paused;
};


class TaskQueueInterface {
public:
    void QueueActorStopCombat(Actor& actor);
};

enum PROCESS_TYPE { kHighProcess = 0 };
extern "C" PROCESS_TYPE Actor_GetProcessLevel(const Actor* actor);

class Actor {
public:
    virtual void UpdateCombat();
    bool IsIgnoringCombat() const;
    bool IsBeingRidden() const;
    bool QMountCanEnterCombat() const;
    bool IsInSittingSleepingState(bool includeTransitions);
    void UpdateCombatData();

private:
    enum { kLifeStateMask = 0xf << 17, kRestrained = 6 << 17 };
    struct Dispatch {
        void* beforeIsDead[0x600 / sizeof(void*)];
        bool (*isDead)(const Actor*, bool);
        void* beforeInitiateGetUpPackage[(0x7c8 - 0x608) / sizeof(void*)];
        void (*initiateGetUpPackage)(Actor*);
        void* beforeIsInCombat[(0x7f0 - 0x7d0) / sizeof(void*)];
        bool (*isInCombat)(const Actor*);
    };

    const Dispatch& GetDispatch() const { return **reinterpret_cast<const Dispatch* const*>(this); }
    bool SkipsCombatUpdate() const { return (formFlags >> 21) & 1; }

    char beforeFormFlags[0x10 - sizeof(void*)];
    uint32_t formFlags;
    char beforeLifeState[0x130 - 0x14];
    uint32_t lifeState;
    char beforeProcess[0x300 - 0x134];
    AIProcess* currentProcess;
    char beforeController[0x328 - 0x308];
    CombatController* combatController;
};

class PlayerCharacter : public Actor {};

// src: PC_PDB_2019 0x140dff330
void Actor::UpdateCombat()
{
    if (SkipsCombatUpdate())
        return;

    CombatController* controller = combatController;
    bool stopCombat = true;
    if (!GetDispatch().isDead(this, true) && currentProcess && (!IsBeingRidden() || QMountCanEnterCombat())) {
        if (controller) {
            AutoMemContext context(kCombatUpdateContext);
            controller->CacheActorHandles();
            controller->UpdateTarget();
            stopCombat = controller->ShouldStopCombat();
            if (!stopCombat && (lifeState & kLifeStateMask) != kRestrained &&
                (controller->targetHandle != hPlayer_2 || !pPlayer_2->IsIgnoringCombat())) {
                if (IsInSittingSleepingState(true) && GetDispatch().isInCombat(this) && !controller->paused &&
                    !currentProcess->IsInCombatFurniture()) {
                    GetDispatch().initiateGetUpPackage(this);
                }
                if (Actor_GetProcessLevel(this) == kHighProcess)
                    controller->Update();
                else
                    controller->UpdateLow();
            }
            controller->UnCacheActorHandles();
        }
    }

    if (stopCombat && controller)
        TaskQueueInterface_pInstance->QueueActorStopCombat(*this);
    UpdateCombatData();
}
}   // namespace ns_Actor_UpdateCombat

// @f4 0x140dff4d0  game/ai/Actor_Combat.cpp:2199
namespace ns_Actor_StopCombat {
extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { MEM_CONTEXT_COMBAT = 0x71 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS;
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

enum ACTOR_COMBAT_STATE { ACTOR_COMBAT_STATE_NONE = 0 };

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

class TESObjectREFR;
class Actor;
class ActorValueInfo;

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
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(uint32_t auiHandle) { this->uiHandle = auiHandle; return *this; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    template <class U> bool operator==(U* apObject) const { return m_pObject == apObject; }

    T* m_pObject;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, spResult);
    return spResult;
}


class ActorValue
{
public:
    char pad000[0xd8];
    ActorValueInfo* pHealth;
};

class BGSDefaultObjectManager
{
public:
    char pad000[0x4d0];
    BGSAction* pActionIdle;
};

class TESForm
{
public:
    virtual void Unk_000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_005();
    virtual void Unk_006();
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
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_04c();
    virtual void Unk_04d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void* GetMountedFurniture() const;
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_08b();
    virtual void Unk_08c();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk_0a1();
    virtual void Unk_0a2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk_0b3();
    virtual void Unk_0b4();
    virtual void Unk_0b5();
    virtual void Unk_0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool GetIsCommandable(bool abCheck);
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool GetIsGuard() const;
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetInCombatState(bool abInCombat);

    char pad08[0x18];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad030[0x110 - 0x30];
};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> AIProcess_GetTarget() const;
    BSPointerHandle<TESObjectREFR> GetIdleTarget() const { return AIProcess_GetTarget(); }
    void AIProcess_ModNumberGuardsArresting(int aiDelta);
    void SetNumberGuardsArresting(int aiDelta) { AIProcess_ModNumberGuardsArresting(aiDelta); }
    bool AIProcess_GetAlert() const;
    bool GetPackageIdleDone() const { return AIProcess_GetAlert(); }
    void AIProcess_SetAlert(bool abAlert);
    void SetAlert(bool abAlert) { AIProcess_SetAlert(abAlert); }
    void AIProcess_SetEssentialDownTimer(float afTimer);
    void SetEssentialDownTimer(float afTimer) { AIProcess_SetEssentialDownTimer(afTimer); }
    void AIProcess_SetIsAggressor(bool abAggressor);
    void SetIsAggressor(bool abAggressor) { AIProcess_SetIsAggressor(abAggressor); }
    void SetRegenDelay(const ActorValueInfo& arInfo, float afDelay);
    void ClearCombatHeadTrackTarget(Actor* apActor);
};

class CombatController
{
public:
    ~CombatController();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class CombatManager
{
public:
    void RemoveCombatant(Actor* apActor);
};

class bhkCharacterController
{
public:
    char pad000[0x300];
    uint32_t uiFlags;
    bool GetFlag28() const { return (uiFlags >> 28) & 1; }
    void ClearFlag14() { uiFlags &= ~0x4000; }

};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern float fAITeammateKeepWeaponDrawnAfterCombatTimer_uValue_str;

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;


int TESPackage_QInterruptOverrideType(TESPackage* apPackage);

class Actor : public TESObjectREFR
{
public:
    void StopCombat();
    bool IsPlayerResistingArrest();
    bool GetCanDoFavor(bool abCheck) const;
    bool GetEssential(bool abCheck) const;
    void RestoreFullHealthAndConditions();
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
    bool PerformAction(BGSAction* apAction, TESObjectREFR* apTarget);
    TESPackage* GetCurrentPackage() const;
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void ResetRegenDelay(const ActorValueInfo& arInfo, const ActorValueInfo& arDamagedInfo) { pCurrentProcess->SetRegenDelay(arInfo, GetDamagedActorValueRegenDelay(arDamagedInfo)); }
    void SetFaceToArchetypeExpression();
    bhkCharacterController* GetCharController() const;

    bool GetIgnoreEssential() const { return (uiFlags >> 5) & 1; }

    bool GetArrestFlag() const { return (uiActorFlags2d0 >> 30) & 1; }
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)((uiStateFlags >> 17) & 0xf); }
    bool IsBleedingOut() const { return GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN || GetLifeState() == ACTOR_LIFE_STATE_BLEEDOUT; }

    char pad110[0x130 - 0x110];
    uint32_t uiStateFlags;
    char pad134[0x2d0 - 0x134];
    uint32_t uiActorFlags2d0;
    char pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
    char pad308[0x328 - 0x308];
    CombatController* pCombatController;
    char pad330[0x380 - 0x330];
    BSPointerHandle<Actor> hCurrentCombatTarget;

    char pad384[0x43c - 0x384];
    uint32_t uiFlags;
    uint32_t uiMoreFlags;

protected:
    float GetDamagedActorValueRegenDelay(const ActorValueInfo& arInfo) const;
};

class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton() { return pPlayer_2; }
    void RemoveActorFromPlayercombatList(Actor* apActor);
};

// src: PC_PDB_2019 0x140dff4d0
void Actor::StopCombat()
{
    AutoMemContext context(MEM_CONTEXT_COMBAT);
    if (GetArrestFlag() && IsPlayerResistingArrest() && GetIsGuard() && pCurrentProcess &&
        GetRefSmartPointer(pCurrentProcess->AIProcess_GetTarget()) == PlayerCharacter::GetSingleton())
        PlayerCharacter::GetSingleton()->pCurrentProcess->SetNumberGuardsArresting(-1);
    if (GetIsGuard()) {
        if (GetMountedFurniture())
            uiMoreFlags |= 0x4000;
        if (pCurrentProcess && GetCanDoFavor(true) && !IsBleedingOut() && !pCurrentProcess->GetPackageIdleDone()) {
            pCurrentProcess->SetAlert(true);
            pCurrentProcess->SetEssentialDownTimer(fAITeammateKeepWeaponDrawnAfterCombatTimer_uValue_str);
        }
    }
    PlayerCharacter::GetSingleton()->RemoveActorFromPlayercombatList(this);
    SetInCombatState(false);
    if (pCombatController) {
        BSTSingletonSDMBase_pinstanceS_CombatManager->RemoveCombatant(this);
        delete pCombatController;
        pCombatController = 0;
        hCurrentCombatTarget = 0;

        if (!GetIgnoreEssential() && GetEssential(true) && !GetIsCommandable(false))
            RestoreFullHealthAndConditions();
        NiPointer<TESObjectREFR> spself = GetRefSmartPointer(GetHandle());
        if (spself) {
            NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
            PerformAction(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pActionIdle, 0);
            TESPackage* pPackage = GetCurrentPackage();
            if (pPackage && TESPackage_QInterruptOverrideType(pPackage) == 4)
                EvaluatePackage(false, false);
        }
        if (pCurrentProcess)
            ResetRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth, *BSTSingletonImplicit<ActorValue>::QInstance().pHealth);
    }
    if (pCurrentProcess) {
        if (!GetIsCommandable(false) && GetLifeState() != ACTOR_LIFE_STATE_DYING)
            pCurrentProcess->SetIsAggressor(false);
        pCurrentProcess->ClearCombatHeadTrackTarget(this);
        SetFaceToArchetypeExpression();
    }
    bhkCharacterController* pController = GetCharController();
    if (pController && !pController->GetFlag28())
        pController->ClearFlag14();
}
}   // namespace ns_Actor_StopCombat

// @f4 0x140dff9a0  game/ai/Actor_Combat.cpp:2510
namespace ns_Actor_GetEquippedItem {


class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object = nullptr, TBO_InstanceData* data = nullptr);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};




class BGSEquipIndex {
public:
    BGSEquipIndex() : index(uint32_t(-1)) {}

private:
    uint32_t index;
};

class EquippedItem {
public:
    EquippedItem() : item(), equipSlot(nullptr), equipIndex(), equippedData() {}

    BGSObjectInstance item;

private:
    BGSEquipSlot* equipSlot;
    BGSEquipIndex equipIndex;
    NiPointer<EquippedItemData> equippedData;
};

class AIProcess {
public:
    bool GetEquippedItem(BGSEquipIndex index, EquippedItem& item) const;
};

class Actor {
public:
    BGSObjectInstance GetEquippedItem(BGSEquipIndex index) const;

private:
    uint8_t actorData[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dff9a0
BGSObjectInstance Actor::GetEquippedItem(BGSEquipIndex aEquipIndex) const {
    EquippedItem equipped;
    return pCurrentProcess && pCurrentProcess->GetEquippedItem(aEquipIndex, equipped) ? equipped.item : BGSObjectInstance();
}
}   // namespace ns_Actor_GetEquippedItem

// @f4 0x140dffdd0  game/ai/Actor_Combat.cpp:2352
namespace ns_Actor_GetWeaponEquipIndex {
class TESForm
{
public:
    virtual ~TESForm();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};



class BGSEquipType : public BaseFormComponent
{
public:
    // slot 7 (the name of the static GetEquipSlot that takes a BGSObjectInstance)
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;
};

class TESObjectWEAP : public TESForm
{
public:
    // The BGSEquipType component (+0xf0).
    BGSEquipType* QEquipType() { return reinterpret_cast<BGSEquipType*>(reinterpret_cast<char*>(this) + 0xf0); }
};


extern const BGSEquipIndex BGSEquipIndex_INVALID; // no equip index

class TESRace
{
public:
    // The race's unarmed weapon (+0x5f8).
    TESObjectWEAP* QUnarmedWeapon() const { return *reinterpret_cast<TESObjectWEAP* const*>(reinterpret_cast<const char*>(this) + 0x5f8); }
};

// Closure of the lambda GetWeaponEquipIndex passes to AIProcess::ForEachEquippedWeapon
// (<lambda_442f7f95844615465a3f1b47637b287b>): the result and the weapon, by reference.
struct WeaponEquipIndexLambda
{
    WeaponEquipIndexLambda(BGSEquipIndex& arkIndex, const BGSObjectInstanceT<TESObjectWEAP>& arkWeapon) : rkIndex(arkIndex), rkWeapon(arkWeapon) {}

    BGSEquipIndex& rkIndex;
    const BGSObjectInstanceT<TESObjectWEAP>& rkWeapon;
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
    // AIProcess::ForEachEquippedWeapon<lambda> (the map has no name for this instance)
    void AIProcess_ForEachEquippedWeapon_lambda_442f7f95(const WeaponEquipIndexLambda& akFunctor);
};

class TESObjectREFR : public TESForm
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    // Slots 1 to 144 are not called here.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual TESRace* Actor_GetVisualsRace() const; // slot 145: the race (the power armor race when there is one)

    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

// src: PC_PDB_2019 0x140dffdd0
BGSEquipIndex Actor::GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const
{
    BGSEquipIndex kIndex = BGSEquipIndex_INVALID;
    if (QCurrentProcess())
    {
        BGSObjectInstanceT<TESObjectWEAP> kUnarmed(Actor_GetVisualsRace()->QUnarmedWeapon(), 0);
        bool bUnarmed = kUnarmed.pObject &&
                        (!arWeapon.pObject || (kUnarmed.pObject == arWeapon.pObject && kUnarmed.spInstanceData.pObject == arWeapon.spInstanceData.pObject)) &&
                        QCurrentProcess()->GetEquippedItem(static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject)).pObject == 0;
        if (bUnarmed)
            kIndex = GetEquipIndex(static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject));
        else
            QCurrentProcess()->AIProcess_ForEachEquippedWeapon_lambda_442f7f95(WeaponEquipIndexLambda(kIndex, arWeapon));
    }
    return kIndex;
}
}   // namespace ns_Actor_GetWeaponEquipIndex

// @f4 0x140dfff60  game/ai/Actor_Combat.cpp:2369
namespace ns_Actor_GetRangedWeaponEquipIndex {
// src: PC_PDB_2019 0x140dfff60

extern uint32_t BGSEquipIndex_INVALID;

struct LockGuard_140dfff60 {
    explicit LockGuard_140dfff60(BSSpinLock* l) : target(l) {
        if (target) {
            target->Lock();
        }
    }
    ~LockGuard_140dfff60() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Pair_140dfff60 {
    uint8_t* m_tag;
    uint32_t*** m_ptr;
};

class Sub_140dfff60 {
public:
    void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(Pair_140dfff60& pair);
};

class Inner_140dfff60 {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    Sub_140dfff60* AIProcess_GetEquippedItemArray();
};

class Host_140dfff60 {
public:
    uint32_t* Get_140dfff60(uint32_t* a_out);

    uint8_t m_unk00[0x300];
    Inner_140dfff60* m_inner;
};

uint32_t* Host_140dfff60::Get_140dfff60(uint32_t* a_out) {
    *a_out = BGSEquipIndex_INVALID;
    Inner_140dfff60* inner = m_inner;
    if (inner) {
        uint32_t* val = a_out;
        uint32_t** localPtr = &val;
        uint8_t tag = 0x2b;
        LockGuard_140dfff60 guard(inner->AIProcess_GetEquippedItemArrayLock());
        Sub_140dfff60* sub = inner->AIProcess_GetEquippedItemArray();
        if (sub) {
            Pair_140dfff60 p;
            p.m_tag = &tag;
            p.m_ptr = &localPtr;
            sub->BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6d3f1e98(p);
        }
    }
    return a_out;
}
}   // namespace ns_Actor_GetRangedWeaponEquipIndex

// @f4 0x140e003b0  game/ai/Actor_Combat.cpp:4290
namespace ns_Actor_WeaponSwingCallBack {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class SpellItem;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);

    template <class T, int FormType>
    BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
    void ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource);

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
    ActorMover* pActorMover;                 // +308
    BGSKeyword* pSpeakingAnimArchType;       // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // +318
    TESPackage* pInitialPackage;             // +320
    CombatController* pCombatController;     // +328
    TESFaction* pVendorFaction;              // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;     // +370
    uint32_t eCriticalStage;                 // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;  // +37C
    BSPointerHandle<Actor> hCurrentCombatTarget;         // +380
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kApplyWeaponSwingSpell = 0x43   // name is a guess
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// src: PC_PDB_2019 0x140e003b0
void Actor::WeaponSwingCallBack(BGSEquipIndex aEquipIndex)
{
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hCurrentCombatTarget), sptarget);
    if (sptarget)
    {
        BGSObjectInstanceT<TESObjectWEAP> instance = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
        SpellItem* pspell = 0;
        BGSObjectInstance attacker(this, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kApplyWeaponSwingSpell, sptarget, &attacker, &instance, &pspell);
        if (pspell)
            sptarget->ApplySpell(pspell, this, static_cast<TESBoundObject*>(instance.pObject));
    }
}
}   // namespace ns_Actor_WeaponSwingCallBack

// @f4 0x140e00590  game/ai/Actor_Combat.cpp:1220
namespace ns_Actor_AnticipateHit {

class TESIdleForm;
class Actor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer {
    T* object;
};

namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
    struct Data {
        explicit Data(float value = 0.0f) : value(value) {}
        union {
            float value;
            uint32_t bits;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data);

public:
    virtual ~ActionInput();

private:
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    ActionOutput() : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0) {}

private:
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence };
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    uint32_t sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0) {}

public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

private:
    uint32_t flags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, subject, action, target, data) {}
    virtual bool DoIt();
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

enum DEFAULT_OBJECT { kActionBlockAnticipate = 0x41, kTotalDefaultObjects = 0x18a };


class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    char formFields[0x20];
    TESForm* objects[kTotalDefaultObjects];
};

class CombatUtilities {
public:
    static bool IsTargetWithinStrikeAngle(Actor* actor, TESObjectREFR* target, BGSAttackData* attackData, float angleMultiplier,
                                          float* angle, bool checkHeading);
};

extern "C" const float real_3f800000;

class Actor : public TESObjectREFR {
public:
    bool GetBlocking() const;
    void AnticipateHit(Actor* attacker);
};

// src: PC_PDB_2019 0x140e00590
void Actor::AnticipateHit(Actor* apAttacker)
{
    if (apAttacker && GetBlocking() &&
        CombatUtilities::IsTargetWithinStrikeAngle(this, apAttacker, nullptr, real_3f800000, nullptr, false)) {
        const BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
        const TESActionData::Data data;
        BGSAction* action = static_cast<BGSAction*>(defaults.objects[kActionBlockAnticipate]);
        TESActionData actionData(TESActionData::kTry, this, action, nullptr, data);
        actionData.DoIt();
    }
}
}   // namespace ns_Actor_AnticipateHit

// @f4 0x140e014e0  game/ai/Actor_Combat.cpp:853
namespace ns_Actor_FindMeleeTarget {
class Actor;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t GetHandleEntryIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESForm {
public:
    virtual ~TESForm();
    enum { kActorReference = 0x41 };
    bool IsActorReference() const { return formType == kActorReference; }

protected:
    struct VTable {
        void* precedingIsInCombat[0x7f0 / sizeof(void*)];
        bool (*isInCombat)(const Actor*);
    };
    const VTable& GetVTable() const { return **reinterpret_cast<const VTable* const*>(this); }

private:
    uint8_t precedingFormType[0x1a - sizeof(void*)];
    uint8_t formType;
    uint8_t remainingFormData[5];
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    uint32_t Age() const { return value & (((1u << AgeBits) - 1) << IndexBits); }
    bool IsNull() const { return value == 0; }

private:
    uint32_t value;
};
template <class T> class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    NiPointer<T> get() const;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    NiPointer(NiPointer&& other) : ptr(other.ptr) { other.ptr = nullptr; }
    NiPointer& operator=(T* object) {
        if (ptr != object) {
            if (object)
                object->IncRefCount();
            T* previous = ptr;
            ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != nullptr; }

private:
    T* ptr;
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

class TESObjectREFR;

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetForcedTarget();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
protected:
    uint8_t precedingExtraList[0x100 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
    ExtraDataList* extraList;
};

struct HandleEntry {
    uint32_t flags;
    BSHandleRefObject* object;
};
extern const HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle,
                                                                        NiPointer<T>& result) {
    if (handle.IsNull()) {
        result = nullptr;
    } else {
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[handle.Index()];
        result = static_cast<T*>(entry.object);
        if (!(entry.flags & (1u << 26)) || (entry.flags & (31u << 21)) != handle.Age() ||
            result->GetHandleEntryIndex() != handle.Index()) {
            result = nullptr;
        }
    }
    return result.get() != nullptr;
}

class AIProcess {
public:
    const NiPointer<BGSAttackData>& GetAttackData();
};
class Actor : public TESObjectREFR {
public:
    Actor* FindMeleeTarget(const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;

private:
    bool IsInCombat() const { return GetVTable().isInCombat(this); }

    uint8_t precedingCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
};

namespace ActorUtils {
Actor* GetSynchronizedAnimationPartner(Actor& actor);
}

class CombatUtilities {
public:
    static Actor* GetFacingTarget(Actor* actor, float reach, BGSAttackData* attackData);
};

extern const NiPointer<BGSAttackData> BGSAttackData_spNull;

// src: PC_PDB_2019 0x140e014e0
Actor* Actor::FindMeleeTarget(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) {
    const NiPointer<TESObjectREFR>& forcedTarget = extraList->GetForcedTarget().get();
    Actor* target = !IsInCombat() && forcedTarget
                        ? (forcedTarget->IsActorReference() ? static_cast<Actor*>(forcedTarget.get()) : nullptr)
                        : ActorUtils::GetSynchronizedAnimationPartner(*this);
    if (!target) {
        BGSAttackData* attackData = (currentProcess ? currentProcess->GetAttackData() : BGSAttackData_spNull).get();
        target = CombatUtilities::GetFacingTarget(this, GetAttackReach(arWeapon), attackData);
    }
    return target;
}
}   // namespace ns_Actor_FindMeleeTarget

// @f4 0x140e03d80  game/ai/Actor_Combat.cpp:4170
namespace ns_Actor_EndKillMove {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};



template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    NiPointer(NiPointer&& arPointer) : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = nullptr; }
    NiPointer& operator=(NiPointer&& arPointer) {
        if (this != &arPointer) {
            T* pOld = m_pObject;
            m_pObject = arPointer.m_pObject;
            arPointer.m_pObject = nullptr;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};



class Actor;
class AIProcess {
public:
    void EndDeferredKill(bool abUnknown, Actor& arActor);
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

class MovementControllerNPC;
class Actor : public TESObjectREFR {
public:
    void EndKillMove();
    void Kill(Actor* apKiller, float afDamage, bool abSendEvent, bool abRagdollInstant);

    BSPointerHandle<Actor> GetMyKiller() const { return hMyKiller; }

    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    TESForm* pUnknown2F0;
    BGSLocation* pUnknown2F8;
    AIProcess* pCurrentProcess;
    ActorMover* pUnknown308;
    BGSKeyword* pUnknown310;
    MovementControllerNPC* pUnknown318;
    TESPackage* pUnknown320;
    CombatController* pUnknown328;
    TESFaction* pUnknown330;
    void* pUnknown338;
    void* pUnknown340;
    void* pUnknown348;
    void* pUnknown350;
    void* pUnknown358;
    void* pUnknown360;
    void* pUnknown368;
    BGSDialogueBranch* pUnknown370;
    uint32_t eCriticalStage;
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;
    BSPointerHandle<Actor> hCurrentCombatTarget;
    BSPointerHandle<Actor> hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    void* pUnknown390;
    void* pUnknown398;
    void* pUnknown3A0;
    void* pUnknown3A8;
    void* pUnknown3B0;
    void* pUnknown3B8;
    void* pUnknown3C0;
    void* pUnknown3C8;
    void* pUnknown3D0;
    void* pUnknown3D8;
    void* pUnknown3E0;
    void* pUnknown3E8;
    void* pUnknown3F0;
    void* pUnknown3F8;
    void* pUnknown400;
    CastPowerItem* pUnknown408;
    TESForm* pUnknown410;
    TESRace* pUnknown418;
    Perks* pUnknown420;
    BipedAnim* pUnknown428;
    void* pUnknown430;
    uint32_t uiUnknown438;
    uint32_t uiFlags;
};

// Looks up the object a handle refers to; the result holds a reference.
template <class T>
NiPointer<T> GetHandleSmartPointer(const BSPointerHandle<T>& ahHandle) {
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    return spObject;
}

// src: PC_PDB_2019 0x140e03d80
void Actor::EndKillMove() {
    NiPointer<Actor> spmyKiller;
    spmyKiller = GetHandleSmartPointer(GetMyKiller());
    if (spmyKiller) {
        Kill(spmyKiller, 0.0f, true, false);
    }
    if (pCurrentProcess) {
        pCurrentProcess->EndDeferredKill(false, *this);
    }
    uiFlags &= ~0x4000;
}
}   // namespace ns_Actor_EndKillMove

// @f4 0x140e04190  game/ai/Actor_Combat.cpp:4370
namespace ns_Actor_EnterCover {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
    Data(unsigned value) : u(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
};

class MovementTweenerInterface {
public:
  virtual void Method0();
  virtual void RegisterInterface();
  virtual void Method2();
  virtual void Method3();
  virtual bool IsTweenerActive() throw();
};
class MovementControllerNPC {
public:
  char controllerData[0x128];
  MovementTweenerInterface tweener;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
  T *operator->() const { return pObject; }
  T *pObject;
};

enum ACTOR_STANCE { ACTOR_STANCE_NONE = 0 };

class ActorState {
public:
  virtual ~ActorState();
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
  unsigned knockState : 4;
  unsigned meleeAttackState : 3;
  unsigned talkingToPlayer : 1;
  unsigned forceRun : 1;
  unsigned forceSneak : 1;
  unsigned headTracking : 1;
  unsigned reanimating : 1;
  unsigned weaponState : 3;
  unsigned wantBlocking : 1;
  unsigned flightBlocked : 1;
  unsigned recoil : 2;
  unsigned allowFlying : 1;
  unsigned staggered : 1;
  unsigned inWrongProcessLevel : 1;
  unsigned stance : 3;
  unsigned gunState : 4;
  unsigned interactingState : 2;
  ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(stance); }
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  bool EnterCover(ACTOR_STANCE aeCoverStance, bool abDirection, const NiPoint3 &arCoverLocation, float afCoverDirection);
  bool IsMirrored() const throw();
  bool SetupTweenerForNextIdleTargetLocAndOrient(const TESIdleForm &arIdle, const NiPoint3 &arTargetLocation, const NiPoint3 &arTargetOrient) throw();
  const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &QMovementControllerNPC() const throw();
  void InitTweeningCorrection() throw();
  void ClearTweenerData() throw();
  void SetStance(ACTOR_STANCE aeStance) throw();
};

// src: PC_PDB_2019 0x140e04190
bool Actor::EnterCover(ACTOR_STANCE aeCoverStance, bool abDirection, const NiPoint3 &arCoverLocation, float afCoverDirection) {
  bool bresult = true;
  if (GetStance() != aeCoverStance || abDirection != IsMirrored()) {
    TESActionData actionData(ActionInput::Normal, this, BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[119], 0,
                             ActionInput::Data(static_cast<unsigned>(aeCoverStance | (abDirection << 8))));
    actionData.uiFlags = 1;
    bresult = false;
    if (actionData.DoIt()) {
      if (afCoverDirection > -FLT_MAX) {
        SetupTweenerForNextIdleTargetLocAndOrient(*actionData.pAnimObjIdle, arCoverLocation, NiPoint3(0.0f, 0.0f, afCoverDirection));
        bresult = actionData.DoIt();
        if (bresult && !QMovementControllerNPC()->tweener.IsTweenerActive())
          InitTweeningCorrection();
        else if (!bresult)
          ClearTweenerData();
      } else {
        bresult = actionData.DoIt();
      }
      if (bresult)
        SetStance(aeCoverStance);
    }
  }
  return bresult;
}
}   // namespace ns_Actor_EnterCover

// @f4 0x140e04340  game/ai/Actor_Combat.cpp:4409
namespace ns_Actor_ExitCover {
class TESObjectREFR {};
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
    struct Data {
        Data() : weight(0.0f) {}
        union {
            float weight;
            uint32_t equipIndex;
        };
    };
    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

private:
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    ActionOutput() : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0) {}

private:
    enum SequenceType { kNoSequence };
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    uint32_t sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    ~BGSActionData() override {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* actor, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, actor, action, target, data), flags(0) {}

private:
    uint32_t flags;
};

class __declspec(align(16)) TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* actor, BGSAction* action, TESObjectREFR* target = nullptr,
        Data data = Data()) : BGSActionData(priority, actor, action, target, data) {}
    BGSActionData* CreateCopy() const override;
    bool DoIt() override;
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");


enum DEFAULT_OBJECT { kActionGunDown = 0x6f, kActionExitCover = 0x78 };

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    char formFields[0x20];
    TESForm* objects[0x18a];
};

enum ACTOR_STANCE { kStanding = 0, kFirstCoverStance = 2, kLastCoverStance = 5 };
enum GUN_STATE { kGunRaised = 6, kGunRaisedAlternate = 8 };

class Actor : public TESObjectREFR {
public:
    bool ExitCover();
    void SetStance(ACTOR_STANCE);

private:
    char precedingState[0x134];
    uint32_t : 11;
    uint32_t stance : 3;
    uint32_t gunState : 4;
};

// src: PC_PDB_2019 0x140e04340
bool Actor::ExitCover()
{
    if (stance < kFirstCoverStance || stance > kLastCoverStance)
        return true;

    if (gunState == kGunRaised || gunState == kGunRaisedAlternate) {
        TESActionData gunDown(ActionInput::kTry, this,
            static_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().objects[kActionGunDown]));
        gunDown.DoIt();
    }

    TESActionData exitCover(ActionInput::kTry, this,
        static_cast<BGSAction*>(BGSDefaultObjectManager::QInstance().objects[kActionExitCover]));
    const bool result = exitCover.DoIt();
    SetStance(kStanding);
    return result;
}
}   // namespace ns_Actor_ExitCover

// @f4 0x140e04fb0  game/ai/Actor_Combat.cpp:4652
namespace ns_Actor_PerformAction_BGSAction {
class BSFixedString {public:const char* data;BSFixedString();~BSFixedString();};
class ActionInput {
public:
 enum ACTIONPRIORITY {kNormal=2};
 struct Data {union{float floatValue;unsigned int intValue;};explicit Data(float value=0):floatValue(value){}};
 virtual ~ActionInput();
 void* spRef;void* spTargetRef;BGSAction* pAction;ACTIONPRIORITY ePriority;Data ActionData;
protected:ActionInput(ACTIONPRIORITY,TESObjectREFR*,BGSAction*,TESObjectREFR*,Data);
};
class TESIdleForm;
class ActionOutput {
public:BSFixedString AnimEvent,TargetAnimEvent;int iResult;TESIdleForm* pSequence;const TESIdleForm* pAnimObjIdle;unsigned int uiSequenceIndex;
 ActionOutput():iResult(0),pSequence(0),pAnimObjIdle(0),uiSequenceIndex(0){}
};
class BGSActionData:public ActionInput,public ActionOutput {
public:unsigned int uiFlags;
 BGSActionData(ACTIONPRIORITY priority,TESObjectREFR* ref,BGSAction* action,TESObjectREFR* target,Data data):ActionInput(priority,ref,action,target,data),uiFlags(0){}
 virtual ~BGSActionData(){}
 virtual bool DoIt()=0;
};
class TESActionData:public BGSActionData {
public:TESActionData(ACTIONPRIORITY priority,TESObjectREFR* ref,BGSAction* action,TESObjectREFR* target,Data data):BGSActionData(priority,ref,action,target,data){}
 virtual ~TESActionData(){}
 virtual bool DoIt();
};
class Actor:public TESObjectREFR {public:bool PerformAction(BGSAction*,TESObjectREFR*);};
// src: PC_PDB_2019 0x140e04fb0
bool Actor::PerformAction(BGSAction* apAction,TESObjectREFR* apTarget) {
 TESActionData actionData(ActionInput::kNormal,this,apAction,apTarget,ActionInput::Data());
 return actionData.DoIt();
}
}   // namespace ns_Actor_PerformAction_BGSAction

// @f4 0x140e05300  game/ai/Actor_Combat.cpp:594
namespace ns_Actor_AttackedBy {
class Actor;
class ExtraDataList;
class PlayerCharacter;
class ProcessLists;
class TESActorBase;
class TESFaction;
class TESForm;
class TESNPC;
class TESObjectREFR;
template <class T> class NiPointer;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
  BSPointerHandle();
  BSPointerHandle(const BSPointerHandle &h) { hHandle.uiHandle = h.hHandle.uiHandle; }
  bool operator==(const BSPointerHandle &h) const {
    return hHandle.uiHandle == h.hHandle.uiHandle;
  }
  inline NiPointer<T> get() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle() {
  hHandle.uiHandle = BSUntypedPointerHandle_21_5_hNull.hHandle.uiHandle;
}
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESFaction *apFaction, bool abDetection,
                                bool abClosetoPlayer);
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abDetection);
};
extern bool Actor_GetGhost(Actor const *self);
extern void MagicTarget_Dispel_EffectArchetypes(MagicTarget *self, int aeID, Actor *apCaster);
extern bool AIProcess_GetIsAggressor(AIProcess const *self);
extern bool CombatGroup_IsTarget(CombatGroup const *self, Actor *apActor);
extern bool CombatController_IsActoraCombatTarget(CombatController const *self, Actor *apActor);
extern bool Actor_IsAngryWithPlayer(Actor *self);
extern int Actor_GetFactionFightReaction(Actor *self, Actor *apActor);
extern void ExtraDataList_RemoveFriendHitsExtra(ExtraDataList *self);
extern int ExtraDataList_AddFriendHit(ExtraDataList *self);
extern bool Actor_ShouldSkipFallOutBehavior(Actor *self, int aeFalloutType);
extern bool CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(CombatDialogueManager const *self, Actor *apSpeaker,
                          TESObjectREFR *apTarget, int aiDialogueType,
                          int aiDialogueTopic, bool abInterrupt,
                          float afOverrideTimer);
extern TESForm *TESObjectREFR_GetOwner(TESObjectREFR const *self);
extern void Actor_TrespassAlarm(Actor *self, TESObjectREFR *apRef,
                          TESForm *apOwnership, int aiCrime);
extern void Actor_AttackAlarm(Actor *self, Actor *apAttacker, bool abMinor);
extern bool ActorUtils_InCanUseForCombatFurniture(Actor const &arActor);
extern bool Actor_IsOnMount(Actor const *self);
extern bool PowerArmor_OccupiedFurnitureIsPowerArmor(Actor &arActor);
extern bool Actor_IsOnFlyingMount(Actor const *self);
extern void Actor_StopInteractingQuick(Actor *self, bool abInstant, bool abMoveActor,
                          bool abUpdate3d);
extern bool Actor_CanAttackActor(Actor *self, Actor *apActor);
extern bool Actor_GetCommandState(Actor *self);
extern bool Actor_IsFleeing(Actor *self);
extern bool AIProcess_EnterCombat(AIProcess *self, Actor *apActor, Actor *apTarget,
                          Actor *apAlly);
extern void PlayerCharacter_AddActorToPlayerCombatList(PlayerCharacter *self, Actor *apActor);
extern TESActorBase *Actor_GetActorBase(Actor const *self);
extern void TESActorBaseData_SetPCFactionFlags(TESActorBaseData *self, int aeflag);
extern void CombatController_TakeHit(CombatController *self, Actor *apAttacker,
                          EffectItem *apEffectItem);
class TESForm {
public:
  virtual void Form0(); virtual void Form1(); virtual void Form2(); virtual void Form3();
  virtual void Form4(); virtual void Form5(); virtual void Form6(); virtual void Form7();
  virtual void Form8(); virtual void Form9(); virtual void Form10(); virtual void Form11();
  virtual void Form12();
  virtual bool AddChange(unsigned auiChangeFlags);
  virtual void Form14(); virtual void Form15(); virtual void Form16(); virtual void Form17();
  virtual void Form18(); virtual void Form19(); virtual void Form20(); virtual void Form21();
  virtual void Form22(); virtual void Form23(); virtual void Form24(); virtual void Form25();
  virtual void Form26(); virtual void Form27(); virtual void Form28(); virtual void Form29();
  virtual void Form30(); virtual void Form31(); virtual void Form32(); virtual void Form33();
  virtual void Form34(); virtual void Form35(); virtual void Form36(); virtual void Form37();
  virtual void Form38(); virtual void Form39(); virtual void Form40(); virtual void Form41();
  virtual void Form42(); virtual void Form43(); virtual void Form44(); virtual void Form45();
  virtual void Form46(); virtual void Form47(); virtual void Form48(); virtual void Form49();
  virtual void Form50(); virtual void Form51(); virtual void Form52(); virtual void Form53();
  virtual void Form54(); virtual void Form55(); virtual void Form56(); virtual void Form57();
  virtual void Form58(); virtual void Form59(); virtual void Form60(); virtual void Form61();
  virtual void Form62(); virtual void Form63(); virtual void Form64(); virtual void Form65();
  virtual void Form66(); virtual void Form67(); virtual void Form68(); virtual void Form69();
  virtual void Form70(); virtual void Form71(); virtual void Form72(); virtual void Form73();
  virtual void Form74(); virtual void Form75(); virtual void Form76(); virtual void Form77();
  virtual void Form78(); virtual void Form79(); virtual void Form80(); virtual void Form81();
  virtual void Form82(); virtual void Form83(); virtual void Form84(); virtual void Form85();
  virtual void Form86(); virtual void Form87(); virtual void Form88(); virtual void Form89();
  virtual void Form90(); virtual void Form91(); virtual void Form92(); virtual void Form93();
  virtual void Form94(); virtual void Form95(); virtual void Form96();
  virtual void StopCurrentDialogue(bool abForce);
  virtual void Form98(); virtual void Form99(); virtual void Form100(); virtual void Form101();
  virtual void Form102(); virtual void Form103(); virtual void Form104(); virtual void Form105();
  virtual void Form106(); virtual void Form107(); virtual void Form108(); virtual void Form109();
  virtual void Form110(); virtual void Form111(); virtual void Form112(); virtual void Form113();
  virtual void Form114(); virtual void Form115(); virtual void Form116(); virtual void Form117();
  virtual void Form118(); virtual void Form119(); virtual void Form120(); virtual void Form121();
  virtual void Form122(); virtual void Form123(); virtual void Form124(); virtual void Form125();
  virtual void Form126(); virtual void Form127(); virtual void Form128(); virtual void Form129();
  virtual void Form130(); virtual void Form131(); virtual void Form132(); virtual void Form133();
  virtual void Form134(); virtual void Form135(); virtual void Form136(); virtual void Form137();
  virtual void Form138(); virtual void Form139(); virtual void Form140(); virtual void Form141();
  virtual void Form142(); virtual void Form143(); virtual void Form144(); virtual void Form145();
  virtual void Form146(); virtual void Form147(); virtual void Form148(); virtual void Form149();
  virtual void Form150(); virtual void Form151(); virtual void Form152(); virtual void Form153();
  virtual void Form154(); virtual void Form155(); virtual void Form156(); virtual void Form157();
  virtual void Form158(); virtual void Form159(); virtual void Form160(); virtual void Form161();
  virtual void Form162(); virtual void Form163(); virtual void Form164(); virtual void Form165();
  virtual void Form166(); virtual void Form167(); virtual void Form168(); virtual void Form169();
  virtual void Form170(); virtual void Form171(); virtual void Form172(); virtual void Form173();
  virtual void Form174(); virtual void Form175(); virtual void Form176(); virtual void Form177();
  virtual void Form178(); virtual void Form179(); virtual void Form180(); virtual void Form181();
  virtual void Form182(); virtual void Form183(); virtual void Form184(); virtual void Form185();
  virtual void Form186(); virtual void Form187(); virtual void Form188(); virtual void Form189();
  virtual void Form190(); virtual void Form191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void Form193(); virtual void Form194(); virtual void Form195(); virtual void Form196();
  virtual void Form197(); virtual void Form198(); virtual void Form199(); virtual void Form200();
  virtual void Form201(); virtual void Form202(); virtual void Form203(); virtual void Form204();
  virtual void Form205(); virtual void Form206(); virtual void Form207(); virtual void Form208();
  virtual void Form209(); virtual void Form210(); virtual void Form211(); virtual void Form212();
  virtual void Form213(); virtual void Form214(); virtual void Form215(); virtual void Form216();
  virtual void Form217(); virtual void Form218(); virtual void Form219(); virtual void Form220();
  virtual void Form221(); virtual void Form222(); virtual void Form223(); virtual void Form224();
  virtual void Form225(); virtual void Form226(); virtual void Form227(); virtual void Form228();
  virtual void Form229(); virtual void Form230(); virtual void Form231(); virtual void Form232();
  virtual void Form233(); virtual void Form234(); virtual void Form235(); virtual void Form236();
  virtual void Form237(); virtual void Form238(); virtual void Form239(); virtual void Form240();
  virtual void Form241();
  virtual CombatGroup *GetCombatGroup() const;
  virtual void Form243(); virtual void Form244(); virtual void Form245(); virtual void Form246();
  virtual void Form247(); virtual void Form248(); virtual void Form249(); virtual void Form250();
  virtual void Form251(); virtual void Form252(); virtual void Form253();
  virtual bool IsInCombat() const;
  virtual void Form255(); virtual void Form256(); virtual void Form257(); virtual void Form258();
  virtual void Form259(); virtual void Form260(); virtual void Form261(); virtual void Form262();
  virtual void SetBeenAttacked(bool abFlag);
  char formData8[8];
  unsigned iFormFlags;
  unsigned iFormID;
  char formData18[2];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handleRef;
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  char refData108[8];
};
class ActorState {
public:
  virtual void State0(); virtual void State1(); virtual void State2(); virtual void State3();
  virtual void State4(); virtual void State5(); virtual void State6(); virtual void State7();
  virtual void State8(); virtual void State9(); virtual void State10(); virtual void State11();
  virtual void State12(); virtual void State13(); virtual void State14(); virtual void State15();
  virtual void State16(); virtual void State17(); virtual void State18(); virtual void State19();
  virtual void State20(); virtual void State21(); virtual void State22(); virtual void State23();
  virtual void State24(); virtual void State25(); virtual void State26(); virtual void State27();
  virtual void State28(); virtual void State29(); virtual void State30(); virtual void State31();
  virtual void State32(); virtual void State33(); virtual void State34(); virtual void State35();
  virtual int DoGetSitSleepState() const;
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
  unsigned knockState : 4;
  unsigned meleeAttackState : 3;
  unsigned talkingToPlayer : 1;
  unsigned forceRun : 1;
  unsigned forceSneak : 1;
  unsigned headTracking : 1;
  unsigned moreState;
};
class TESRace {
public:
  char raceData[0x1d8];
  unsigned flags;
  bool GetFlag(unsigned auiBit) const { return (flags >> auiBit) & 1; }
};
class TESActorBase {
public:
  char baseData[0x68];
  char actorData[8];
  TESActorBaseData *GetActorBaseData() { return (TESActorBaseData *)actorData; }
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  char actorData138[0x2d0 - 0x138];
  unsigned m_uFlags;
  char actorData2d4[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char actorData308[0x328 - 0x308];
  CombatController *pCombatController;
  char actorData330[0x418 - 0x330];
  TESRace *pRace;
  char actorData420[0x43c - 0x420];
  unsigned uiFlags;
  unsigned uiMoreFlags;
  bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
  bool GetActorFlag(unsigned auiBit) const { return (m_uFlags >> auiBit) & 1; }
  bool GetMoreFlag(unsigned auiBit) const { return (uiMoreFlags >> auiBit) & 1; }
  bool GetFormFlag(unsigned auiBit) const { return (iFormFlags >> auiBit) & 1; }
  ActorHandle GetCommandingActor() const;
  void AttackedBy(Actor *apAttacker,
                  const struct BGSObjectInstanceWEAP &arWeapon,
                  EffectItem *apEffectItem);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->handleRef.DecRefCount();
  }
  NiPointer<T> &operator=(const NiPointer<T> &arOther) {
    if (m_pObject != arOther.m_pObject) {
      T *pOld = m_pObject;
      if (arOther.m_pObject)
        arOther.m_pObject->handleRef.IncRefCount();
      m_pObject = arOther.m_pObject;
      if (pOld)
        pOld->handleRef.DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->handleRef.IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->handleRef.DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
};
struct BSHandleEntry {
  unsigned uiEntryData;
  BSHandleRefObject *pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  unsigned uiHandle = aHandle.hHandle.uiHandle;
  if (uiHandle) {
    unsigned uiIndex = uiHandle & 0x1fffff;
    unsigned uiAge = uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    spSmartPointerOut =
        rEntry.pPointer ? (T *)(rEntry.pPointer - 0x20) : 0;
    unsigned uiEntryData = rEntry.uiEntryData;
    if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
        ((unsigned)spSmartPointerOut.m_pObject->handleRef.m_uiRefCount >> 11) !=
            uiIndex)
      spSmartPointerOut = 0;
  } else
    spSmartPointerOut = 0;
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
  NiPointer<T> spResult;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     spResult);
  return spResult;
}
struct WeaponInstanceData {
  char data[0x110];
  unsigned flags;
  bool GetFlag(unsigned auiBit) const { return (flags >> auiBit) & 1; }
};
struct TESObjectWEAP {
  char formData[0x198];
  WeaponInstanceData weaponData;
};
struct BGSObjectInstanceWEAP {
  TESObjectWEAP *pObject;
  WeaponInstanceData *spInstanceData;
  bool GetFlag(unsigned auiBit) const {
    return spInstanceData ? spInstanceData->GetFlag(auiBit)
                          : pObject->weaponData.GetFlag(auiBit);
  }
};
struct GameplayState {
  char data[0x4c];
  bool bFriendHitsLimited;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern ActorHandle hPlayer_2;
extern GameplayState *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern int iFriendHitNonCombatAllowed_uValue_str;
extern int iFriendHitCombatAllowed_uValue_str;
extern int iAllyHitNonCombatAllowed_uValue_str;
extern int iAllyHitCombatAllowed_uValue_str;
// src: PC_PDB_2019 0x140e05300
void Actor::AttackedBy(Actor *apAttacker, const BGSObjectInstanceWEAP &arWeapon,
                       EffectItem *apEffectItem) {
  bool bAlarmSent = false;
  if (IsDead(true) || Actor_GetGhost(this))
    return;
  if (apAttacker == this || !apAttacker || !apAttacker->pCurrentProcess)
    return;
  if (IsPlayerTeammate() && apAttacker->IsPlayerTeammate())
    return;
  if (arWeapon.pObject && arWeapon.GetFlag(12))
    return;
  MagicTarget_Dispel_EffectArchetypes(this, EffectArchetypes::CALM, 0);
  bool bIgnoreCombat = (uiFlags >> 14) & 1;
  CombatController *pController = pCombatController;
  bool bMinor = false;
  AIProcess *pProcess = pCurrentProcess;
  if (arWeapon.pObject && arWeapon.GetFlag(4))
    bMinor = true;
  bool bAttack;
  CombatGroup *pGroup;
  if (!AIProcess_GetIsAggressor(apAttacker->pCurrentProcess) &&
      (pGroup = GetCombatGroup()) != 0 && CombatGroup_IsTarget(pGroup, apAttacker))
    bAttack = false;
  else
    bAttack = true;
  if (!pController || !CombatController_IsActoraCombatTarget(pController, apAttacker)) {
    if (apAttacker == TESObjectREFR_pPlayerRefr ||
        (this != TESObjectREFR_pPlayerRefr && apAttacker->IsPlayerTeammate() &&
         !Actor_IsAngryWithPlayer(apAttacker))) {
      if (!pController || !CombatController_IsActoraCombatTarget(pController, apAttacker)) {
        int iReaction = Actor_GetFactionFightReaction(this, (Actor *)pPlayer_2);
        if (iReaction == 2 || iReaction == 3 ||
            GetCommandingActor() == hPlayer_2 ||
            (GetMoreFlag(3) && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bFriendHitsLimited)) {
          int iAllowed;
          if (GetFormFlag(20))
            iAllowed = 1000;
          else if (iReaction == 3)
            iAllowed = pController ? iFriendHitCombatAllowed_uValue_str : iFriendHitNonCombatAllowed_uValue_str;
          else
            iAllowed = pController ? iAllyHitCombatAllowed_uValue_str : iAllyHitNonCombatAllowed_uValue_str;
          if (iAllowed > 0) {
            if (iAllowed >= 1000)
              ExtraDataList_RemoveFriendHitsExtra(spExtraList);
            int iHits = ExtraDataList_AddFriendHit(spExtraList);
            AddChange(0x80000000);
            if (iHits <= iAllowed &&
                (!GetMoreFlag(3) || iHits <= 1)) {
              if (!Actor_ShouldSkipFallOutBehavior(this, FALLOUT_BEHAVIORS_FRIENDLY_FIRE_COMMENTS)) {
                StopCurrentDialogue(false);
                CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, this, apAttacker, 3, 0x1c, true,
                              -1.0f);
              }
              return;
            }
          }
        }
        if (TESObjectREFR_GetOwner(this)) {
          ActorHandle hact;
          NiPointer<Actor> spact = hact.get();
          TESForm *pOwner = TESObjectREFR_GetOwner(this);
          if (pOwner->cFormType == 0xe)
            spact = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh((TESFaction *)pOwner, false, true).get();
          else
            spact = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh((TESNPC *)pOwner, false).get();
          if (spact) {
            Actor_TrespassAlarm(apAttacker, this, pOwner, -1);
            bAttack = true;
          }
        } else if (bAttack) {
          Actor_AttackAlarm(this, apAttacker, bMinor);
          bAlarmSent = true;
        }
      }
    }
    if (DoGetSitSleepState() != 0 && !ActorUtils_InCanUseForCombatFurniture(*this) && lifeState != 6 &&
        lifeState != 3 && !(this == TESObjectREFR_pPlayerRefr && Actor_IsOnMount(this)) &&
        !PowerArmor_OccupiedFurnitureIsPowerArmor(*this) && !Actor_IsOnFlyingMount(this))
      Actor_StopInteractingQuick(this, false, true, true);
    if (bAttack) {
      if (apAttacker != (Actor *)pPlayer_2 && GetActorFlag(30) &&
          !pController && apAttacker->pRace) {
        if (!bAlarmSent)
          Actor_AttackAlarm(this, apAttacker, bMinor);
        return;
      }
      if (Actor_CanAttackActor(this, apAttacker) || Actor_GetCommandState(apAttacker)) {
        if (this != (Actor *)pPlayer_2) {
          if (!pController && !apAttacker->GetActorFlag(30)) {
            if (!IsInCombat() && !Actor_IsFleeing(this) && !bAlarmSent)
              Actor_AttackAlarm(this, apAttacker, bMinor);
            else
              bAttack = true;
          }
          if (!bIgnoreCombat) {
            AIProcess_EnterCombat(pProcess, this, apAttacker, 0);
            if (apAttacker == TESObjectREFR_pPlayerRefr && pRace->GetFlag(1) &&
                !IsInCombat() && Actor_IsFleeing(this))
              PlayerCharacter_AddActorToPlayerCombatList(pPlayer_2, this);
          }
        }
      }
    }
    if (this != (Actor *)pPlayer_2)
      SetBeenAttacked(true);
    else if (apAttacker->IsInCombat())
      SetBeenAttacked(true);
    TESActorBase *pBase = Actor_GetActorBase(this);
    if (pBase && apAttacker == (Actor *)pPlayer_2)
      TESActorBaseData_SetPCFactionFlags(pBase->GetActorBaseData(), 1);
  }
  if (!bAlarmSent && bAttack && !IsInCombat() &&
      apAttacker != (Actor *)pPlayer_2)
    Actor_AttackAlarm(this, apAttacker, bMinor);
  if (!bIgnoreCombat && pCombatController)
    CombatController_TakeHit(pCombatController, apAttacker, apEffectItem);
}
}   // namespace ns_Actor_AttackedBy

// @f4 0x140e073d0  game/ai/Actor_Combat.cpp:3287
namespace ns_Actor_DoWeaponKillForce_Actor_Combat {
// src: PC_PDB_2019 0x140e073d0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR;
class Actor;

// Reference owner query at vtable slot 0xB6.
class TESObjectREFRVirtuals {
public:
    virtual void VFunc000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void VFunc005();
    virtual void VFunc006();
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
    virtual void VFunc032();
    virtual void VFunc033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void VFunc04C();
    virtual void VFunc04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void VFunc066();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void VFunc070();
    virtual void VFunc071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void VFunc08B();
    virtual void VFunc08C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void VFunc0A1();
    virtual void VFunc0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void VFunc0B3();
    virtual void VFunc0B4();
    virtual void VFunc0B5();
    virtual TESObjectREFR* GetActorCause();
};

class TESObjectREFR : public TESObjectREFRVirtuals {
public:
    uint8_t TESFormData[0x18];
    BSHandleRefObject HandleRefObject;
};

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->HandleRefObject.DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->HandleRefObject.IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->HandleRefObject.DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};


// One slot of the reference handle table: the handle bits issued for it and the object's ref count block.
struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->HandleRefObject.uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

// Position and direction of the hit.
class DamageImpactData {
public:
    NiPoint3 kLocation;
    float fLocationW;
    NiPoint3 kNormal;
    float fNormalW;
    uint8_t ImpactInfo[0x20];
};

class SpellItem;
class VATSCommand;
class TESAmmo;
class HitData {
public:
    DamageImpactData ImpactData;
    BSPointerHandle<Actor> hAggressor;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<TESObjectREFR> hSourceRef;
    BGSAttackData* spAttackData;
    uint8_t Weapon[0x10];
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    VATSCommand* spVATSCommand;
    const TESAmmo* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
};


class Actor : public TESObjectREFR {
protected:
    void DoWeaponKillForce(Actor* apAttacker, float afDamage, float afForceScale, const NiPoint3& arDirection, const NiPoint3& arPosition, bool abRanged, const HitData* apData);
    void DoWeaponKillForce(const HitData& arData, bool abRanged);
};

void Actor::DoWeaponKillForce(const HitData& arData, bool abRanged)
{
    BSPointerHandle<Actor> hTarget = arData.hTarget;
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
        BSPointerHandle<TESObjectREFR> hSource = arData.hSourceRef;
        NiPointer<TESObjectREFR> spsourceRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSource, spsourceRef);
        sptarget->DoWeaponKillForce(this, arData.fHealthDamage, 1.0f, arData.ImpactData.kNormal, arData.ImpactData.kLocation,
                                    (spsourceRef && spsourceRef->GetActorCause()) || abRanged, &arData);
    }
}
}   // namespace ns_Actor_DoWeaponKillForce_Actor_Combat

// @f4 0x140e081c0  game/ai/Actor_Combat.cpp:2620
namespace ns_Actor_Combat_lambda_1460b8cc_operator_call {
// <lambda_1460b8ccd97678ce942612c6fb71eeca>::operator()
// src: PC_PDB_2019 0x140e081c0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }


class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    char pad08[0x10];
    float fValue; // +0x18 (ExtraHealth::fHealth)
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    char pad[0x18];
};

class ExtraDataList
{
public:
    virtual ~ExtraDataList();
    BaseExtraList kExtraData; // +0x08
    BSReadWriteLock kLock;    // +0x20
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();
        char pad08[0x10];
        ExtraDataList* pExtra; // +0x18
        unsigned int uiCount;  // +0x20
        unsigned short usFlags; // +0x24
    };
};

struct Lambda
{
    float* pfBestHealth;
    unsigned int* puiBestIndex;
    unsigned int* puiIndex;
    unsigned int* puiEquippedIndex;
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack* apStack) const;
};

BSContainer::ForEachResult Lambda::operator()(BGSInventoryItem::Stack* apStack) const
{
    ExtraDataList* pExtra = apStack->pExtra;
    BSExtraData* pHealth;
    {
        BSAutoReadLock lock(&pExtra->kLock);
        pHealth = pExtra->kExtraData.GetExtraData(0x25);
    }
    float fHealth = pHealth ? pHealth->fValue : 1.0f;
    if (fHealth > *pfBestHealth)
    {
        *pfBestHealth = fHealth;
        *puiBestIndex = *puiIndex;
    }
    if (apStack->usFlags & 7)
        *puiEquippedIndex = *puiIndex;
    ++*puiIndex;
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_Combat_lambda_1460b8cc_operator_call

// @f4 0x140e0ab30  game/ai/Actor.h:3130
namespace ns_Actor_ForEachAttackState_lambda_3ce878d4 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct TBO_InstanceData { virtual ~TBO_InstanceData(); mutable long lRefCount; };
struct BGSObjectInstance {
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->lRefCount) == 0) delete pData;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
struct EquippedItemArray;
BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* apProcess);
EquippedItemArray* AIProcess_GetEquippedItemArray(const AIProcess* apProcess);
struct AttackStateFunctor { char kPad[1]; };
struct AttackStateCheck { bool* pFoundMeleeAttackState; const AttackStateFunctor* pFunctor; };
struct EquippedItemVisitor { char* pAttackState; AttackStateCheck** ppCheck; };
struct Actor {
    char kPad0[0x130];
    unsigned int uiActorStateFlags;
    char kPad1[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    BSContainer::ForEachResult ForEachAttackState(const AttackStateFunctor& arFunctor) const;
};
BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2(EquippedItemArray* apArray, EquippedItemVisitor& arVisitor);
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* apThis, TESForm* apObject, TBO_InstanceData* apInstanceData);

// src: PC_PDB_2019 0x140e0ab30
BSContainer::ForEachResult Actor::ForEachAttackState(const AttackStateFunctor& arFunctor) const {
    bool bfoundMeleeAttackState = false;
    AIProcess* pProcess = pCurrentProcess;
    AttackStateCheck kCheck = { &bfoundMeleeAttackState, &arFunctor };
    AttackStateCheck* pCheck = &kCheck;
    char cState = 0x2b;
    BSContainer::ForEachResult eResult;
    {
        BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(pProcess);
        if (pLock) pLock->Lock();
        EquippedItemArray* pArray = AIProcess_GetEquippedItemArray(pProcess);
        if (pArray) {
            EquippedItemVisitor kVisitor = { &cState, &pCheck };
            eResult = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a2b391e2(pArray, kVisitor);
        } else
            eResult = BSContainer::kContinue;
        if (pLock) pLock->Unlock();
    }
    if (eResult == BSContainer::kContinue && !bfoundMeleeAttackState && (uiActorStateFlags & 0xE000000)) {
        BGSObjectInstance kInstance;
        BGSObjectInstance_ctor_TESForm(&kInstance, 0, 0);
        unsigned int uiState = (uiActorStateFlags >> 25) & 7;
        bool bAttack = false;
        if (uiState - 1 <= 1) bAttack = true;
        else if (uiState == 6) bAttack = true;
        else if (uiState - 8 <= 3) bAttack = true;
        else if (uiState == 15) bAttack = true;
        return bAttack ? BSContainer::kStop : BSContainer::kContinue;
    }
    return eResult;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_3ce878d4

// @f4 0x140e0add0  game/ai/Actor.h:3130
namespace ns_Actor_ForEachAttackState_lambda_96379718 {
struct TBO_InstanceData {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypeHandle_BGSObjectInstance_ctor_TESForm {
    TypeHandle_BGSObjectInstance_ctor_TESForm(void* owner, TBO_InstanceData* type);   // 0x1402f7b50
    ~TypeHandle_BGSObjectInstance_ctor_TESForm()
    {
        TBO_InstanceData* object = type;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            object->DeleteThis(1);
        }
    }
    void* owner;
    TBO_InstanceData* type;
};

struct EntryFilter {
    bool* found;
    void* target;
};

struct EntryVisitor {
    uint8_t* kind;
    EntryFilter** filter;
};

struct EntryList;
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* table);
EntryList* AIProcess_GetEquippedItemArray(void* table);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52(EntryList* list, EntryVisitor* visitor);

struct Actor {
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t flags;
    uint32_t unk134;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;
    uint32_t ForEachAttackState(void* target);
};

uint32_t Actor::ForEachAttackState(void* target)
{
    void* table = pCurrentProcess;
    bool bfoundMeleeAttackState = false;
    EntryFilter filter = { &bfoundMeleeAttackState, target };
    uint8_t kind = 0x2b;
    EntryFilter* filterRef = &filter;
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(table);
    if (lock) {
        lock->Lock();
    }
    EntryList* list = AIProcess_GetEquippedItemArray(table);
    uint32_t result;
    if (list) {
        EntryVisitor visitor = { &kind, &filterRef };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_edd8ca52(list, &visitor);
    } else {
        result = 1;
    }
    if (lock) {
        lock->Unlock();
    }
    if (result == 1 && !bfoundMeleeAttackState && (flags & 0xe000000)) {
        TypeHandle_BGSObjectInstance_ctor_TESForm handle(0, 0);
        switch ((flags >> 25) & 7) {
        case 8: case 9: case 10: case 11: case 12:
        case 13: case 14: case 15: case 16: case 17:
            return BSContainer::Stop;
        default:
            return BSContainer::Continue;
        }
    }
    return result;
}
}   // namespace ns_Actor_ForEachAttackState_lambda_96379718

// @f4 0x140e0b430  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_42b7009f {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

};



// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    bool operator==(const BGSEquipIndex& arIndex) const { return uiIndex == arIndex.uiIndex; }

    unsigned int uiIndex;
};

extern const BGSEquipIndex BGSEquipIndex_INVALID;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;

    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;                      // AIProcess::GetEquippedItemArray (its lock)
    const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray() const;    // AIProcess::GetEquippedItemArray
};

// What the enclosing lambda in Actor_Combat.cpp captures: where the equip index goes.
struct FindEquipIndexCaptures
{
    BGSEquipIndex& rEquipIndex;
};

// The lambda in Actor_Combat.cpp that keeps the equip index of an equipped item whose value is in the first range.
class lambda_42b7009fab268de6a302703614fdccf9
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        const FindEquipIndexCaptures& rCapture = rCaptures;
        if (arItem.spData->uiValue >= 1 && arItem.spData->uiValue <= 6)
            rCapture.rEquipIndex = arItem.kEquipIndex;
        return rCapture.rEquipIndex == BGSEquipIndex_INVALID ? BSContainer::Continue : BSContainer::Stop;
    }

    const FindEquipIndexCaptures& rCaptures;
};

// Hands the equipped items of one form type to the functor.
template <class F>
struct EquippedItemTypeVisitor
{
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == ucFormType)
            return rFunctor(arItem);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    unsigned char ucFormType;
};

// Calls the functor for each equipped item of the form type until it stops.
// src: PC_PDB_2019 0x140e0b430
template <class F>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLock(AIProcess_GetEquippedItemArrayLock());
    const BSTArray<EquippedItem>* pItems = AIProcess_GetEquippedItemArray();
    if (pItems)
    {
        const EquippedItemTypeVisitor<F> kVisitor = { arFunctor, aeFormType };
        return pItems->ForEach(kVisitor);
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_42b7009fab268de6a302703614fdccf9>(unsigned char aeFormType,
                                                                                                         const lambda_42b7009fab268de6a302703614fdccf9& arFunctor) const;
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_42b7009f

// @f4 0x140e0b690  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_5eaa2077 {
// AIProcess_ForEachEquippedItem_lambda_5eaa2077: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_5eaa2077(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_5eaa2077(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_5eaa2077

// @f4 0x140e0ba90  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_be16747a {
struct Flagged {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target {
    uint8_t unk00[0x38];
    uint32_t state;            // +0x38
};

struct Entry {
    Flagged* owner;  // +0x00
    uint8_t unk08[0x18];
    Target* target;  // +0x20
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    uint32_t operator()(Entry& a_entry) const
    {
        bool*& found = *flag;
        const uint32_t state = a_entry.target->state;
        *found = *found || (state - 1 <= 5);
        return state == 0;
    }
    bool** flag;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    EntryArray* AIProcess_GetEquippedItemArray();
    uint32_t ForEachEquippedItem(uint8_t a_kind, const Functor& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor notes whether any such item is in states 1-6 and stops at the first item in a state other than 0.
uint32_t AIProcess::ForEachEquippedItem(uint8_t aeFormType, const Functor& arFunctor)
{
    BSAutoLock<BSSpinLock> guard(AIProcess_GetEquippedItemArrayLock());
    EntryArray* entries = AIProcess_GetEquippedItemArray();
    uint32_t result = 1;
    if (entries) {
        for (Entry& entry : *entries) {
            if (entry.owner->kind == aeFormType && arFunctor(entry) != 1) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_be16747a

// @f4 0x140e0bc30  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_GetCurrentWeaponHealthPctFunctor {
class TESBoundObject;
class TESObjectREFR;
class TESObjectCELL;
class ExtraDataList;
class LOADED_REF_DATA;
class BGSEquipSlot;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class GetCurrentWeaponHealthPctFunctor {
public:
    TESBoundObject* pCurrentObject;
    const BGSEquipSlot* pEquipSlot;
    float fHealth;
    BSContainer::ForEachResult eResult;
};

class TESBoundObject : public TESForm {
};

class BGSInventoryItem {
public:
    bool IsEquipped(unsigned int auiStackIndex) const;

    template <class Func>
    BSContainer::ForEachResult ForEachStack(Func& arFunctor) const;

    TESBoundObject* pObject;
    void* spStackData;
};




template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<const T> const_iterator;

    bool empty() const { return this->size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + this->size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& aFunc) const {
        for (const auto& item : *this) {
            if (aFunc(item) != BSContainer::kContinue) {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    template <class Func>
    void ForEach(Func& aFunc) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
        DataA.ForEach(aFunc);
    }

    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};







class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    template <class Func>
    void ForEachEquippedItem(Func& arFunctor) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};


class EquippedWeaponHealthVisitor {
public:
    GetCurrentWeaponHealthPctFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const {
        if (arItem.IsEquipped(0)) {
            if (arItem.pObject && arItem.pObject->cFormType == 0x2b) {
                arItem.ForEachStack(rFunctor);
            }
            return rFunctor.eResult;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e0bc30
template <>
void TESObjectREFR::ForEachEquippedItem<GetCurrentWeaponHealthPctFunctor>(GetCurrentWeaponHealthPctFunctor& arFunctor) const {
    if (pInventoryList) {
        EquippedWeaponHealthVisitor visitor = { arFunctor };
        pInventoryList->ForEach(visitor);
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_GetCurrentWeaponHealthPctFunctor

// @f4 0x140e0c3d0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_1460b8cc {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class TESBoundObject;

void BSReadWriteLock_LockForRead(BSReadWriteLock* apThis);  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apThis);  // BSReadWriteLock::UnlockRead

// Locks a read-write lock for reading for the life of the scope.
struct UnkAutoReadLock
{
    BSReadWriteLock* pLock;

    explicit UnkAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~UnkAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
};



class ExtraDataList
{
public:
    float GetHealthPercent() const
    {
        const ExtraHealth* pHealth;
        {
            UnkAutoReadLock kLock(const_cast<BSReadWriteLock&>(kExtraRWLock));
            pHealth = reinterpret_cast<const ExtraHealth*>(kExtraData.GetExtraData(0x25));
        }
        return pHealth ? pHealth->fHealth : 1.0f;
    }

    void* pVtable;                 // 0x00
    BaseExtraList kExtraData;      // 0x08
    BSReadWriteLock kExtraRWLock;  // 0x20
};

// One item in an inventory: the base object and its chain of stacks.
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        bool IsEquipped() const { return (usFlags & 7) != 0; }

        void* pVtable;             // 0x00
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        ExtraDataList* pExtra;     // 0x18
        int iCount;                // 0x20
        unsigned short usFlags;    // 0x24
    };

    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_1460b8cc(const F& arFunctor) const;

    TESBoundObject* pObject;  // 0x00
    Stack* pStackData;        // 0x08
};

// Finds the healthiest stack and the equipped stack of an item, counting stacks as it goes.
struct FindBestStack
{
    float& rfBestHealth;
    int& riBestIndex;
    int& riIndex;
    int& riEquippedIndex;

    bool operator()(const BGSInventoryItem::Stack* apStack) const
    {
        const float fHealth = apStack->pExtra->GetHealthPercent();
        if (fHealth > rfBestHealth)
        {
            rfBestHealth = fHealth;
            riBestIndex = riIndex;
        }
        if (apStack->IsEquipped())
            riEquippedIndex = riIndex;
        ++riIndex;
        return true;
    }
};

// src: PC_PDB_2019 0x140e0c3d0
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_1460b8cc<FindBestStack>(const FindBestStack& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (const Stack* pStack = pStackData; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
        eResult = arFunctor(pStack) ? BSContainer::FER_CONTINUE : BSContainer::FER_STOP;
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_1460b8cc

// @f4 0x140e0c490  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_f6564e63 {
class TESBoundObject;







class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList list;
    BSReadWriteLock lock;

    // src: modding community (ExtraDataList::GetByType, out-of-line copy 0x1400436a0)
    BSExtraData* GetByType(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
        return list.GetExtraData(type);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Capture names inferred from the stack comparison.
struct lambda_f6564e63f8297b134410d9b3c3bc9223 {
    float& maxHealth;
    unsigned int& bestStackID;
    unsigned int& stackID;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        const ExtraHealth* extra = static_cast<const ExtraHealth*>(stack.spExtra.ptr->GetByType(0x25));
        const float health = extra ? extra->fHealth : 1.0f;
        if (health > maxHealth) {
            maxHealth = health;
            bestStackID = stackID;
        }
        ++stackID;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e0c490
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_f6564e63f8297b134410d9b3c3bc9223>(const lambda_f6564e63f8297b134410d9b3c3bc9223& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_f6564e63

// @f4 0x140e0c550  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}





class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEquipType {
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& object, const BGSEquipSlot* slot);
};


class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
    float GetHealthPerc() const;
    bool HasExtra(unsigned char type) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.HasExtra(type);
    }

private:
    char precedingExtraData[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        const Stack* GetNext() const { return next; }
        const ExtraDataList* GetExtraData() const { return extraData; }
        bool IsEquipped() const { return (flags & kEquipMask) != 0; }
        bool IsEquippedInSlot(unsigned int slot) const { return (flags & (1u << slot)) != 0; }

    private:
        enum { kEquipMask = 7 };
        char precedingNext[0x10];
        Stack* next;
        ExtraDataList* extraData;
        unsigned int count;
        uint16_t flags;
    };

    template <class Visitor> BSContainer::ForEachResult ForEachStack(Visitor& visitor) const;

private:
    TESForm* object;
    Stack* stacks;
};

enum { kExtraHealth = 0x25 };

inline float ClampHealth(float value, float minimum, float maximum)
{
    if (value > maximum)
        value = maximum;
    else if (!(value >= minimum))
        value = minimum;
    return value;
}

class GetCurrentWeaponHealthPctFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack)
    {
        if (stack.IsEquipped()) {
            const unsigned int slot = BGSEquipType::GetEquipSlotIndex(
                BGSObjectInstance(weapon, stack.GetExtraData()->GetInstanceData()), equipSlot);
            if (stack.IsEquippedInSlot(slot)) {
                healthPct = stack.GetExtraData()->HasExtra(kExtraHealth)
                    ? ClampHealth(stack.GetExtraData()->GetHealthPerc(), 0.0f, 1.0f) : 1.0f;
                result = BSContainer::kStop;
            }
        }
        return result;
    }

private:
    TESForm* weapon;
    const BGSEquipSlot* equipSlot;
    float healthPct;
    BSContainer::ForEachResult result;
};

// src: PC_PDB_2019 0x140e0c550
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack(GetCurrentWeaponHealthPctFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = stacks;
    do {
        if (!stack)
            break;
        result = arFunctor(*stack);
        stack = stack->GetNext();
    } while (result == BSContainer::kContinue);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetCurrentWeaponHealthPctFunctor

// @f4 0x140e0c680  game/ai/ProcessLists.h:413
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_ForHighProcessArray_SweepAttackFunctor {
#define BSTARRAY_SPECIAL_MEMBERS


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


void Actor_CombatHit(Actor* apAttacker, Actor* apTarget, BGSEquipIndex aEquipIndex, Projectile* apProjectile);   // Actor::CombatHit
float CombatUtilities_GetAttackerTargetExtents_Actor(const Actor* apAttacker, const Actor* apTarget);   // CombatUtilities::GetAttackerTargetExtents
bool CombatUtilities_IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apfAngleOut, bool abFlag);   // CombatUtilities::IsTargetWithinStrikeAngle
float CombatUtilities_CalculateMeleeDistanceSquared(const Actor* apAttacker, const Actor* apTarget);   // CombatUtilities::CalculateMeleeDistanceSquared

extern const float fMeleeSweepViewAngleMult_uValue_str;   // fMeleeSweepViewAngleMult

// src: PC_PDB_2019
class SweepAttackFunctor {
public:
    __forceinline void operator()(Actor* apTarget)
    {
        Actor* pActor = pAttacker;
        if (pActor && apTarget && apTarget != pPrimaryTarget) {
            float fReach = CombatUtilities_GetAttackerTargetExtents_Actor(pActor, apTarget);
            const float fDistanceSquared = CombatUtilities_CalculateMeleeDistanceSquared(pActor, apTarget);
            fReach += fAttackReach;
            if (fDistanceSquared > fReach * fReach)
                return;
            if (CombatUtilities_IsTargetWithinStrikeAngle(pAttacker, apTarget, pAttackData, fMeleeSweepViewAngleMult_uValue_str, 0, true))
                Actor_CombatHit(pAttacker, apTarget, EquipIndex, 0);
        }
    }

    Actor* pAttacker;             // 0x0
    Actor* pPrimaryTarget;        // 0x8
    BGSAttackData* pAttackData;   // 0x10
    BGSEquipIndex EquipIndex;     // 0x18
    float fAttackReach;           // 0x1c
};

class ProcessLists {
public:
    template <class T> void ForHighProcessArray(T& aVisitor) const;

    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;   // 0x40
};

// src: PC_PDB_2019 0x140e0c680
template <>
void ProcessLists::ForHighProcessArray<SweepAttackFunctor>(SweepAttackFunctor& aVisitor) const
{
    for (uint32_t i = 0; i < HighActorHandleArray.size; ++i) {
        const ActorHandle& hActor = ArrayAt(HighActorHandleArray, i);
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        aVisitor(spActor);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_SweepAttackFunctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e0c7a0  game/ai/Actor.h:1531
namespace ns_Actor_GetCurrentItem_TESObjectLIGH_34 {
struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct TBO_InstanceData
{
    virtual void vf0(int) throw();
    long refCount;
};

struct BGSObjectInstance;

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance*, TESForm*, TBO_InstanceData*) throw();
void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();

struct BGSObjectInstance
{
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData) throw()
    {
        BGSObjectInstance_ctor_TESForm(this, apForm, apInstanceData);
    }
    BGSObjectInstance(const BGSObjectInstance& aOther) throw()
    {
        BGSObjectInstance_ctor(this, aOther);
    }
    ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* inst = instanceData;
        if (inst != 0)
        {
            if (_InterlockedDecrement(&inst->refCount) == 0)
            {
                inst->vf0(1);
            }
        }
    }

    TESForm* form;
    TBO_InstanceData* instanceData;
};

struct Actor
{
    BGSObjectInstance GetEquippedItem(int aEquipIndex) const throw();
    BGSObjectInstance* GetCurrentItem(BGSObjectInstance* apResult, int aEquipIndex) const;
};

BGSObjectInstance* Actor::GetCurrentItem(BGSObjectInstance* apResult, int aEquipIndex) const
{
    BGSObjectInstance equippedObj = GetEquippedItem(aEquipIndex);
    BGSObjectInstance_ctor(apResult,
        (equippedObj.form != 0 && equippedObj.form->formType == 0x22)
            ? BGSObjectInstance(equippedObj.form, equippedObj.instanceData)
            : BGSObjectInstance(0, 0));
    return apResult;
}
}   // namespace ns_Actor_GetCurrentItem_TESObjectLIGH_34

// @f4 0x140e0c880  game/ai/Actor.h:1531
namespace ns_Actor_GetCurrentItem_TESObjectWEAP_43 {
enum ENUM_FORM_ID { kWeapon = 0x2b };


class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};

class BSIntrusiveRefCounted {
public:
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }

private:
    mutable volatile long refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRefCount() == 0)
            delete data;
    }

    TESForm* GetObject() const { return object; }
    TBO_InstanceData* GetInstanceData() const { return instanceData; }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* object, TBO_InstanceData* instanceData) : BGSObjectInstance(object, instanceData) {}
};


class Actor {
public:
    BGSObjectInstance GetEquippedItem(BGSEquipIndex index) const;

    template <class T, ENUM_FORM_ID FormType> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex index) const;
};

// src: shared symbol map, 0x140e0c880
template <class T, ENUM_FORM_ID FormType>
BGSObjectInstanceT<T> Actor::GetCurrentItem(BGSEquipIndex aEquipIndex) const {
    const BGSObjectInstance equippedObj = GetEquippedItem(aEquipIndex);
    TESForm* object = equippedObj.GetObject();
    return object && object->GetFormType() == FormType
               ? BGSObjectInstanceT<T>(static_cast<T*>(object), equippedObj.GetInstanceData())
               : BGSObjectInstanceT<T>(nullptr, nullptr);
}

template BGSObjectInstanceT<TESObjectWEAP> Actor::GetCurrentItem<TESObjectWEAP, kWeapon>(BGSEquipIndex) const;
}   // namespace ns_Actor_GetCurrentItem_TESObjectWEAP_43

// @f4 0x142aa6dd0  game/ai/Actor_Combat.cpp:372
namespace ns_init_bCombatDisableAmmoUsage {
// src: PC_PDB_2019 0x142aa6dd0: bCombatDisableAmmoUsage. One definition, two functions: its dynamic initializer 0x142aa6dd0 and its atexit
// destructor 0x142bdea60.
SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);
}   // namespace ns_init_bCombatDisableAmmoUsage

// @f4 0x142aa6e30  game/ai/Actor_Combat.cpp:1231
namespace ns_init_bPlayerAlwaysStaggered {
// src: PC_PDB_2019 0x142aa6e30: bPlayerAlwaysStaggered. One definition, two functions: its dynamic initializer 0x142aa6e30 and its atexit
// destructor 0x142bdeaa0.
SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);
}   // namespace ns_init_bPlayerAlwaysStaggered

// @f4 0x142bdea60
namespace ns_atexit_bCombatDisableAmmoUsage {
// src: PC_PDB_2019 0x142aa6dd0: bCombatDisableAmmoUsage. One definition, two functions: its dynamic initializer 0x142aa6dd0 and its atexit
// destructor 0x142bdea60.
SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);
}   // namespace ns_atexit_bCombatDisableAmmoUsage

// @f4 0x142bdeaa0
// src: PC_PDB_2019 0x142aa6e30: bPlayerAlwaysStaggered. One definition, two functions: its dynamic initializer 0x142aa6e30 and its atexit
// destructor 0x142bdeaa0.
SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);
