// Functions of shared/tesforms/objects/DoorLock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer_NiTexture.h"
#include "Setting.h"
#include "TESForm.h"
#include "types/TESActorBaseData.h"
#include "types/TESFaction.h"

// @f4 0x14030a990  shared/tesforms/objects/DoorLock.cpp:301
namespace ns_DoorLock_CanActorIgnoreDoorLock_ActorLockData {
class PlayerCharacter;
class TESKey;
class TESNPC;

// src: reasoned names for the bounds and form components of a bound object.
class TESBoundObject : public TESForm {
public:
    struct BoundPoint {
        short x;
        short y;
        short z;
    };

    BoundPoint boundMin;
    BoundPoint boundMax;
    BaseFormComponent objectTemplate;
    BSTArray<void*, BSTArrayHeapAllocator> objectTemplateItems;
    BaseFormComponent previewTransform;
    TESForm* pPreviewTransform;
    BGSSoundTagComponent* pSoundTagComponent;
};


// src: reasoned layout for the actor base's form and faction data.
class TESActorBase : public TESBoundObject, public TESActorBaseData {};

// src: PC_PDB_2019 for the cell ownership queries.
class TESObjectCELL {
public:
    bool IsActorBaseCellOwner(TESActorBase* apActorBase);
    TESForm* GetOwner() const;
};

// src: reasoned name for the global's numeric value and editor identifier.
class TESGlobal : public TESForm {
public:
    char* pEditorID;
    unsigned short sEditorIDLength;
    unsigned short sEditorIDCapacity;
    char cValueType;
    float fValue;
};

// src: reasoned names for lock level, key, and state.
struct REFR_LOCK {
    enum { kLocked = 1 };

    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};

// src: PC_PDB_2019 for the actor and door lock layouts.
class ActorLockData {
public:
    TESActorBase* pActorBase;
    TESKey* pKey1;
    TESKey* pKey2;
    TESKey** pOtherKeysA;
    unsigned char cOtherKeyCount;
    bool bHasLockPick;
    bool bIsAlarmed;
    bool bIsGuard;
};

class DoorLock {
public:
    REFR_LOCK LockData;
    TESObjectCELL* pDoorCell;
    TESObjectCELL* pTeleportDoorCell;
    TESForm* pOwnershipForm;
    int iOwnershipRank;
    TESGlobal* pOwnershipGlobal;

    bool CanActorIgnoreDoorLock(const ActorLockData& arActorLockData, bool abmovement) const;
    bool IsAnOwner(const ActorLockData& arActorLockData, bool abmovement) const;
};

// src: PC_PDB_2019 for the player handle and lock level setting.
template<>
class NiPointer<PlayerCharacter> {
public:
    PlayerCharacter* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> iLockLevelMaxImpossible;
TESNPC* Actor_GetNPC(const PlayerCharacter* apPlayer);

// src: modding community form type for factions.
enum { kFactionFormType = 0x0E };

// src: PC_PDB_2019 0x14030a990
bool DoorLock::CanActorIgnoreDoorLock(const ActorLockData& arActorLockData, bool abmovement) const {
    bool canIgnoreLock = false;
    // Q14: a meaning-preserving conditional store: it keeps the flag a value the compiler reads back
    // (esi) at the two returns instead of folding them to a constant false.
    canIgnoreLock = abmovement ? false : canIgnoreLock;

    if ((LockData.cFlags & REFR_LOCK::kLocked) == 0) {
        return true;
    }
    if (!LockData.pKey && abmovement) {
        return true;
    }

    if (pDoorCell && arActorLockData.pActorBase != reinterpret_cast<TESActorBase*>(Actor_GetNPC(pPlayer.m_pObject))) {
        if (pTeleportDoorCell || !IsAnOwner(arActorLockData, true)) {
            if ((pOwnershipForm && !pTeleportDoorCell) ||
                !pDoorCell->IsActorBaseCellOwner(arActorLockData.pActorBase)) {
                goto checkOwnership;
            }
        }
        if (pTeleportDoorCell && pTeleportDoorCell->GetOwner() && !pTeleportDoorCell->IsActorBaseCellOwner(arActorLockData.pActorBase)) {
            return canIgnoreLock;
        }

        return true;
    }

checkOwnership:
    if (pOwnershipForm) {
        if (pOwnershipForm == arActorLockData.pActorBase) {
            return true;
        }
        if (pOwnershipForm->cFormType == kFactionFormType) {
            if (!arActorLockData.pActorBase) {
                return true;
            }
            if (arActorLockData.pActorBase->GetFactionRank(reinterpret_cast<const TESFaction*>(pOwnershipForm), false) >=
                iOwnershipRank) {
                return true;
            }
        } else if (pOwnershipGlobal && 0.0f != pOwnershipGlobal->fValue) {
            return true;
        }
    }
    if (arActorLockData.bIsGuard && arActorLockData.bIsAlarmed) {
        if (LockData.cBaseLevel < iLockLevelMaxImpossible.uValue.i) {
            canIgnoreLock = true;
        }
        return canIgnoreLock;
    }
    return canIgnoreLock;
}
}   // namespace ns_DoorLock_CanActorIgnoreDoorLock_ActorLockData

// @f4 0x14030abb0  shared/tesforms/objects/DoorLock.cpp:395
namespace ns_DoorLock_IsAnOwner_ActorLockData {



// src: PC_PDB_2019 (TESActorBase: its TESActorBaseData at 0x68)
class TESActorBase
{
public:
    char cData00[0x68];
    TESActorBaseData kActorBaseData;   // 0x68
};

// src: PC_PDB_2019 (ActorLockData: the actor's base first)
class ActorLockData
{
public:
    TESActorBase* pActorBase;   // 0x00
};

// src: PC_PDB_2019 (TESGlobal: its value at 0x30; layout from its use)
class TESGlobal
{
public:
    char cData00[0x30];
    float fValue;   // 0x30
};

// src: PC_PDB_2019 (DoorLock: the ownership form at 0x28, its rank at 0x30, its global at 0x38)
class DoorLock
{
public:
    bool IsAnOwner(const ActorLockData& arActorLockData, bool abUseFaction) const;

    char cData00[0x28];
    TESForm* pOwnershipForm;       // 0x28
    int iOwnershipRank;            // 0x30
    TESGlobal* pOwnershipGlobal;   // 0x38
};

// Whether the actor owns the door: the owner itself, or a member of the owning faction with enough rank; other
// owners count only while the ownership global is set.
// src: PC_PDB_2019 0x14030abb0
bool DoorLock::IsAnOwner(const ActorLockData& arActorLockData, bool abUseFaction) const
{
    bool bResult = false;
    if (pOwnershipForm)
    {
        bResult = true;
        if (pOwnershipForm != reinterpret_cast<TESForm*>(arActorLockData.pActorBase))
        {
            TESFaction* pFaction = 0;
            if (pOwnershipForm->cFormType == 0xe)
                pFaction = reinterpret_cast<TESFaction*>(pOwnershipForm);
            if (!pFaction || !abUseFaction)
            {
                if (!pOwnershipGlobal || 0.0f == pOwnershipGlobal->fValue)
                    bResult = false;
            }
            if (pFaction && arActorLockData.pActorBase && arActorLockData.pActorBase->kActorBaseData.GetFactionRank(pFaction, false) < iOwnershipRank)
                bResult = false;
        }
    }
    return bResult;
}
}   // namespace ns_DoorLock_IsAnOwner_ActorLockData
