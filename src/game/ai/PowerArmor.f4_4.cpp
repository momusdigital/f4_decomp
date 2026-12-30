// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BaseExtraList.h"
#include "TESForm.h"
#include "types/TESRace.h"

// @f4 0x1409ce860  game/ai/PowerArmor.cpp:2557

class TESBoundObject : public TESForm {};





extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <int INDEX_BITS, int AGE_SHIFT> class BSUntypedPointerHandle {};

template <class T, class T_Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle() : m_handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t m_handle;
};

typedef BSPointerHandle<class TESObjectREFR> ObjectRefHandle;


template <class T, class T_Manager> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};


class BSReadLockGuard {
public:
    BSReadLockGuard(BSReadWriteLock* lock) : m_lock(lock) { m_lock->LockForRead(); }
    ~BSReadLockGuard() {
        if (m_lock) {
            m_lock->UnlockRead();
        }
    }

    BSReadWriteLock* m_lock;
};


class ExtraAnimGraphPreload : public BSExtraData {
public:
    bool IsFinishedLoading();

    char pad18[0x13e];
    bool bUse;
};


class ExtraDataList {
public:
    bool GetPowerArmorHandle(ObjectRefHandle& handle) const;
    void SetPowerArmorState(char state);
    void SetPowerArmorCollisionGroup(uint32_t group);

    BSExtraData* GetByType(uint8_t type) {
        BSReadLockGuard guard(&m_lock);
        return m_extraData.GetExtraData(type);
    }

    uint32_t refCount;
    BaseExtraList m_extraData;
    BSReadWriteLock m_lock;
};

template <class T> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }

    T* m_ptr;
};

class TESObjectCELL : public TESForm {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(TESObjectREFR* actor);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetHasOwner() const;
    void SetOwner(TESForm* owner);
    ObjectRefHandle GetHandle();

    char pad30[0x88];
    TESObjectCELL* parentCell;
    char padC0[0x20];
    TESBoundObject* objectReference;
    char padE8[0x18];
    BSTSmartPointer<ExtraDataList> extraList;
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1
};

class Actor : public TESObjectREFR {
public:
    bool GetCanDoFavor(bool checkFollower) const;
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

class PlayerCharacter : public Actor {
public:
    static PlayerCharacter* GetSingleton() { return pPlayer_2; }
    void DisablePowerArmorInteriorSounds();
    bool IsPipboyLightOn() const;
    void TogglePipboyLight();
    void SetLastUsedPowerArmor(const ObjectRefHandle& handle);
};

class PlayerCamera;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class PlayerCamera {
public:
    static PlayerCamera* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_PlayerCamera; }
    bool GetCameraTarget(NiPointer<Actor>& target) const;
    static uint32_t SetReferenceCollisionGroupToCamera(TESObjectREFR& ref);
    void StartFurnitureMode(const TESObjectREFR* furniture);
};

class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

class BGSDynamicPersistenceManager {
public:
    static BGSDynamicPersistenceManager* GetSingleton() { return BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager; }
    bool DemoteReference(TESObjectREFR* ref, TESForm* form, bool force);
};

namespace PowerArmor {
void DoActorToFurnitureSwap(Actor& actor, TESObjectREFR& furniture, PROCESS_TYPE processType);
void SwitchFromPowerArmorActorLoaded(Actor& actor, PROCESS_TYPE processType);
TESRace* GetPowerArmorRace();
void SwitchFromPowerArmorFurnitureLoaded(Actor& actor, PROCESS_TYPE processType);
}

namespace ExitPowerArmor {
void NotifyOfExitPowerArmor();
}

namespace SendHUDMessage {
void SetPowerArmorMode(bool enabled);
}

void* ResolveExtraOrBaseReferenceData(const void* object);
PROCESS_TYPE Actor_GetProcessLevel(Actor& actor);
void BSPrecomputedVisibility_EnableCameraZShift(bool enabled);

extern __declspec(thread) uint32_t etMemContextS;
extern Actor* TESObjectREFR_pPlayerRefr;

class ScopedThreadContext {
public:
    ScopedThreadContext(uint32_t context) : m_saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = m_saved; }

    uint32_t m_saved;
};

// src: PC_PDB_2019 0x1409ce860
void PowerArmor::SwitchFromPowerArmorFurnitureLoaded(Actor& actor, PROCESS_TYPE aProcessTypeOverride) {
    ObjectRefHandle furnitureHandle;
    if (actor.extraList->GetPowerArmorHandle(furnitureHandle)) {
        ScopedThreadContext context(0x65);
        PROCESS_TYPE type = aProcessTypeOverride;
        if (type == 4) {
            type = Actor_GetProcessLevel(actor);
        }
        NiPointer<TESObjectREFR> sparmorFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(furnitureHandle, sparmorFurniture);
        TESObjectREFR* furniture = sparmorFurniture;
        if (furniture) {
            ExtraAnimGraphPreload* preload = static_cast<ExtraAnimGraphPreload*>(actor.extraList->GetByType(0xce));
            if (preload && !preload->IsFinishedLoading()) {
                actor.extraList->SetPowerArmorState(4);
            } else {
                if (preload) {
                    preload->bUse = true;
                }
                DoActorToFurnitureSwap(actor, *furniture, type);
            }
            TESObjectCELL* cell = actor.parentCell;
            if (!furniture->GetHasOwner() && furniture->parentCell && cell->GetOwner()) {
                if (&actor == TESObjectREFR_pPlayerRefr || !cell->IsActorCellOwner(&actor)) {
                    if (actor.GetCanDoFavor(true)) {
                        furniture->SetOwner(PlayerCharacter::GetSingleton()->objectReference);
                    } else {
                        furniture->SetOwner(static_cast<TESForm*>(ResolveExtraOrBaseReferenceData(&actor)));
                    }
                }
            }
            if (&actor == TESObjectREFR_pPlayerRefr) {
                NiPointer<Actor> spcameraTarget;
                PlayerCamera::GetSingleton()->GetCameraTarget(spcameraTarget);
                if (spcameraTarget == &actor) {
                    actor.extraList->SetPowerArmorCollisionGroup(PlayerCamera::SetReferenceCollisionGroupToCamera(*furniture));
                    PlayerCamera::GetSingleton()->StartFurnitureMode(furniture);
                    ExitPowerArmor::NotifyOfExitPowerArmor();
                }
                SendHUDMessage::SetPowerArmorMode(false);
                BSPrecomputedVisibility_EnableCameraZShift(false);
                PlayerCharacter::GetSingleton()->DisablePowerArmorInteriorSounds();
                if (PlayerCharacter::GetSingleton()->IsPipboyLightOn()) {
                    PlayerCharacter::GetSingleton()->TogglePipboyLight();
                }
                PlayerCharacter::GetSingleton()->SetLastUsedPowerArmor(furniture->GetHandle());
            }
            if (type > 1) {
                SwitchFromPowerArmorActorLoaded(actor, static_cast<PROCESS_TYPE>(4));
            }
            BGSDynamicPersistenceManager::GetSingleton()->DemoteReference(furniture, GetPowerArmorRace(), false);
        }
    }
}
