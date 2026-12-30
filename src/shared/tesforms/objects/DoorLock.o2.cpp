// Functions of shared/tesforms/objects/DoorLock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14030a610  shared/tesforms/objects/DoorLock.cpp:187
class TESForm;
class TESBoundObject;

enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_TYPE_NONE = 0 };

class TESObjectCELL {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(class TESObjectREFR* apActor);
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsPublicArea() const { return ((sCellFlags >> 5) & 1) != 0; }
    uint16_t sCellFlags;   // 40
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;   // b8
};

class Actor : public TESObjectREFR {
public:
    bool IsAlarmed();
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, uint32_t auiFlags, PACKAGE_OBJECT_TYPE& aeFoundType) const;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    bool IsMovementBlocked() const { return ((m_uFlags >> 30) & 1) != 0; }
    bool IsInCombatMode() const { return ((uiFlags >> 12) & 1) != 0; }
    uint32_t m_uFlags;    // 2d0
    uint32_t fUpdateTargetTimer;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint32_t PerkArrayLock_uiLock;
    uint32_t uiFlags;     // 43c
};

extern Actor* pPlayer_2;            // PlayerCharacter::pinstanceS
extern int iLockLevelMaxImpossible_uValue_str;               // highest lock level an alarmed actor may open
extern TESBoundObject* pLockpick;   // the lockpick item

enum LOCK_LEVEL { LOCK_LEVEL_REQUIRES_KEY = 4 };

struct REFR_LOCK {
    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const;
    bool IsLocked() const { return (cFlags & 1) != 0; }
    uint8_t cBaseLevel;      // 00
    TESBoundObject* pKey;    // 08
    uint8_t cFlags;          // 10
};

class TESGlobal;
class DoorLock {
public:
    bool CanActorUnlockDoorLock(Actor* apActor, TESObjectREFR* apDoorRef, bool& abOutMustPick) const;
    bool IsAnOwner(Actor* apActor, bool abCheckFaction) const;

    REFR_LOCK LockData;               // 00
    TESObjectCELL* pDoorCell;         // 18
    TESObjectCELL* pTeleportDoorCell; // 20
    TESForm* pOwnershipForm;          // 28
    int iOwnershipRank;               // 30
    TESGlobal* pOwnershipGlobal;           // 38
};

// src: PC_PDB_2019 0x14030a610
bool DoorLock::CanActorUnlockDoorLock(Actor* apActor, TESObjectREFR* apDoorRef, bool& abOutMustPick) const {
    PACKAGE_OBJECT_TYPE eUseItem = PACKAGE_OBJECT_TYPE_NONE;
    abOutMustPick = false;
    if (apActor) {
        if (!LockData.IsLocked())
            return true;
        if (apActor != pPlayer_2 && IsAnOwner(apActor, true))
            return true;
        if (apActor->IsMovementBlocked() && apActor->IsAlarmed() && LockData.cBaseLevel < iLockLevelMaxImpossible_uValue_str)
            return true;
        if (apActor != pPlayer_2 &&
            ((!pTeleportDoorCell && IsAnOwner(apActor, true)) ||
             ((!pOwnershipForm || pTeleportDoorCell) && apActor->pParentCell && apActor->pParentCell->GetOwner() && apActor->pParentCell->IsActorCellOwner(apActor)))) {
            if (!pTeleportDoorCell || !pTeleportDoorCell->GetOwner())
                return true;
            if (pTeleportDoorCell->IsActorCellOwner(apActor))
                goto return_true;
        } else if (apActor == pPlayer_2 && pPlayer_2->IsInCombatMode()) {
            TESObjectCELL* pCell = pTeleportDoorCell;
            if (pCell && LockData.cBaseLevel != 100) {
                if (!pCell->IsInterior() || pCell->IsPublicArea())
                    return true;
            }
        }
        if (!LockData.IsLocked())
            return true;
        if (LockData.pKey && apActor->HasObjects(LockData.pKey, PACKAGE_OBJECT_TYPE_NONE, 1, 0, eUseItem))
            return true;
        if (LockData.GetLockLevel(apDoorRef) != LOCK_LEVEL_REQUIRES_KEY && apActor->HasObjects(pLockpick, PACKAGE_OBJECT_TYPE_NONE, 1, 0, eUseItem)) {
            abOutMustPick = true;
            return true;
        }
    }
    return false;
return_true:
    return true;
}
