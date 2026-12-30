// Functions of shared/tesforms/objects/TESObjectDOOR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "TESForm.h"
#include "types/DoorLock.h"

// @f4 0x14033dd80  shared/tesforms/objects/TESObjectDOOR.cpp:1569
class TESActorBase;
class TESWorldSpace;
class TESObjectCELL;
class DoorTeleportData;
class Actor;

class TESObjectDOOR {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unka0;
    uint64_t pSwapForm;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t pData;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t pKeywordsA;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t pTerminal;
    uint64_t unk100;
    uint64_t AltOpenText_StringData_pData;
    uint64_t AltCloseText_StringData_pData;
    uint64_t pOpenSound;
    uint64_t pCloseSound;
    uint64_t pLoopSound;
    uint8_t cFlags;  // +0x130
    static bool CanActorIgnoreLock(class DoorLock* apDoorLock, Actor* apActor, class TESObjectREFR* apDoorRef,
                                   bool abactivate, bool abmovement);
};

class TESObjectCELL {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cCellFlags;  // +0x40
    bool IsActorTrespassing(class TESObjectREFR* apActor);
    TESForm* GetOwner() const;
    static bool CheckOwnership(TESActorBase* apActorBase, TESForm* apOwner, int aiRank);
};

class DoorTeleportData {
public:
    TESObjectCELL* GetTeleportCell();
    TESWorldSpace* GetTeleportWorldSpace();
};

struct OBJ_REFR {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    TESObjectDOOR* pObjectReference;  // +0x20
};

class TESObjectREFR {
public:
    uint64_t unk0;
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
    TESObjectCELL* pParentCell;  // +0xb8
    OBJ_REFR data;               // +0xc0
    DoorTeleportData* GetTeleport() const;
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad_e8[0x354];  // +0xe8 .. +0x43c
    uint32_t uiFlags;  // +0x43c
    bool IsFollowing(Actor* apLeader);
    TESActorBase* GetActorBase() const;
};


struct WorldSpaceOwnerData {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    TESForm* pOwner;  // +0x20
};

void* ResolveCachedOrCreatedData(void* apData);

extern Actor* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x14033dd80
bool TESObjectDOOR::CanActorIgnoreLock(DoorLock* apDoorLock, Actor* apActor, TESObjectREFR* apDoorRef, bool abactivate,
                                       bool abmovement)
{
    if (apDoorRef->data.pObjectReference->cFlags & 2)
        return true;
    if (!apActor || !apDoorLock)
        return false;

    DoorTeleportData* pTeleport = apDoorRef->GetTeleport();
    if (pTeleport) {
        if (apActor->IsFollowing(pPlayer_2))
            return true;

        if ((uint8_t)(apActor->uiFlags >> 12) & 1) {
            TESObjectCELL* pCell = pTeleport->GetTeleportCell();
            if (pCell) {
                if (!pCell->IsActorTrespassing(apActor))
                    return true;
            } else {
                TESWorldSpace* pWorld = pTeleport->GetTeleportWorldSpace();
                if (!pWorld)
                    return true;
                WorldSpaceOwnerData* pData = (WorldSpaceOwnerData*)ResolveCachedOrCreatedData(pWorld);
                if (!pData)
                    return true;
                TESForm* pOwner = pData->pOwner;
                if (!pOwner || TESObjectCELL::CheckOwnership(apActor->GetActorBase(), pOwner, -1))
                    return true;
            }
        } else if (apActor == TESObjectREFR_pPlayerRefr && pTeleport->GetTeleportWorldSpace()) {
            TESObjectCELL* pParent = apDoorRef->pParentCell;
            if (pParent && (pParent->cCellFlags & 1)) {
                if (TESObjectCELL::CheckOwnership(apActor->GetActorBase(), pParent->GetOwner(), -1))
                    return true;
            }
        }
    }
    return apDoorLock->CanActorIgnoreDoorLock(apActor, abactivate, abmovement);
}
