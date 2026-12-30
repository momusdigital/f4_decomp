#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiTransform.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BGSSoundDescriptorForm.h"

class BGSTerrainManager;
class TESWorldSpace;

class TESObjectCELL {
public:
    unsigned char pad_0000[0x40];
    unsigned short sCellFlags;   // 0x40

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

class BGSTerrainManager {
public:
    enum UPDATE_TYPE { UT_0, UT_1, UT_2 };
    void Update(const NiPoint3 &aViewPos, const UPDATE_TYPE &aeUpdateType, bool abExteriorPreload);
};

class DoorTeleportData {
public:
    unsigned char pad_0000[0x24];
    unsigned char cFlags;   // 0x24

    bool GetNoAutosave() const { return ((cFlags >> 1) & 1) != 0; }
};

class PlayerCharacter : public Actor {};

class TESObjectDOOR {
public:
    unsigned char pad_0000[0x120];
    BGSSoundDescriptorForm *pCloseSound;   // 0x120

    static void DoorTeleportPlayerArrivalCallback(__int64 aiArrivalData);
};




class BSSceneGraph {
public:
    unsigned char pad_0000[0x140];
    NiPointer<NiAVObject> spCamera;   // 0x140 (NiPointer<NiCamera>; only the NiAVObject part is read)
};

class ProcessLists {
public:
    unsigned char pad_0000[0x217];
    bool bUpdateActorsInPlayerCell;   // 0x217
};

extern PlayerCharacter *pPlayer_2;
extern BSSceneGraph *Main_spWorldRoot;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *apThis);
extern bool Actor_AdjustTeleportLocationForFollowers(Actor *apThis, TESObjectCELL *apCell, TESWorldSpace *apWorld, float afHeading, NiPoint3 &arInOutLocation);
extern void Actor_WarpTo(Actor *apThis, const NiPoint3 &arPos, float fHeading, float fPitch, TESObjectCELL *apInterior, TESWorldSpace *apWorld, bool abUpdateData, bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
extern void TESObjectDOOR_PlayerPullFollower();
extern void UIUtils_PlayMenuSound_BGSSoundDescriptorForm(const BGSSoundDescriptorForm *apSoundForm, bool abOverrideToUIOutputModel);
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *apThis);
extern void TESObjectCELL_SkipVisibleDistantFadeForLoadedCells();
extern BGSTerrainManager *TESWorldSpace_GetTerrainManager(TESWorldSpace *apThis, bool abAllowCreate);
extern void TESObjectCELL_ProcessActorsAnimPose(TESObjectCELL *apThis);
extern void PlayerCharacter_RequestQueueDoorAutosave(PlayerCharacter *apThis);

// TESObjectREFR::GetLocation returns the point by value; the shared header carries no methods.
static inline NiPoint3 GetLocation(const TESObjectREFR *apRef) { return apRef->data.Location; }

// src: PC_PDB_2019 0x14033d9c0
void TESObjectDOOR::DoorTeleportPlayerArrivalCallback(__int64 aiArrivalData)
{
    TESObjectREFR *pDoor = reinterpret_cast<TESObjectREFR *>(aiArrivalData);
    TESObjectCELL *pCell = pPlayer_2->pParentCell;
    TESWorldSpace *pWorld = TESObjectREFR_GetWorldSpace(pPlayer_2);
    float fHeading = pPlayer_2->data.Angle.z;
    float fPitch = pPlayer_2->data.Angle.x;
    NiPoint3 moveAheadLoc;
    moveAheadLoc = GetLocation(pPlayer_2);
    Actor_AdjustTeleportLocationForFollowers(pPlayer_2, pCell, pWorld, fHeading, moveAheadLoc);
    Actor_WarpTo(pPlayer_2, moveAheadLoc, fHeading, fPitch, pCell, pWorld, false, false, false);

    bool bAutosave = true;
    if (pDoor) {
        TESObjectDOOR_PlayerPullFollower();
        BGSSoundDescriptorForm *pSound = reinterpret_cast<TESObjectDOOR *>(pDoor->data.pObjectReference)->pCloseSound;
        if (pSound)
            UIUtils_PlayMenuSound_BGSSoundDescriptorForm(pSound, true);
        if (TESObjectREFR_GetTeleport(pDoor))
            bAutosave = !TESObjectREFR_GetTeleport(pDoor)->GetNoAutosave();
    }

    if (pCell) {
        if (!pCell->IsInterior() && TESObjectREFR_GetWorldSpace(pPlayer_2)) {
            TESObjectCELL_SkipVisibleDistantFadeForLoadedCells();
            TESWorldSpace_GetTerrainManager(TESObjectREFR_GetWorldSpace(pPlayer_2), false)->Update(
                Main_spWorldRoot->spCamera->m_kWorld.m_Translate, BGSTerrainManager::UT_2, false);
        } else if (pCell->IsInterior() && BSTSingletonSDMBase_pinstanceS_ProcessLists->bUpdateActorsInPlayerCell) {
            TESObjectCELL_ProcessActorsAnimPose(pPlayer_2->pParentCell);
        }
        if (bAutosave)
            PlayerCharacter_RequestQueueDoorAutosave(pPlayer_2);
    }
}
