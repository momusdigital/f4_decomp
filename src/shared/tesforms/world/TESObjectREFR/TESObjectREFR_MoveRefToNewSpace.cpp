#include "Actor.h"
#include "AIProcess.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BGSLocation.h"
#include "types/BGSSaveLoadGame.h"
#include "types/ExtraDataList.h"
#include "shared/ProcessLists.h"
#include "types/TaskQueueInterface.h"
#include "types/bhkCharacterController.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"

class TES;
class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
// CreateHandle fills the result address supplied before the reference argument.
extern ObjectRefHandle *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle *result, TESObjectREFR *apRef);

static inline bool IsPersistent(const TESForm *form) { return (form->iFormFlags >> 10) & 1; }
static inline bool IsInitiallyDisabled(const TESForm *form) { return (form->iFormFlags >> 11) & 1; }
static inline bool DontSave(const TESForm *form) { return (form->sInGameFormFlags >> 6) & 1; }
class TESObjectCELL : public TESForm {
  public:
    char cellData[0x20];
    unsigned char ucCellFlags;
    char cellState[3];
    unsigned char cCellState;
    char cellContents[0x83];
    TESWorldSpace *pWorldSpace;

    bool IsSkyCell() const { return (iFormFlags >> 13) & 1; }
    bool IsInterior() const { return ucCellFlags & 1; }
    bool IsAttached() const { return cCellState == 8; }
    TESWorldSpace *GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
};

struct LOADED_REF_DATA {
    char loadedData[0x20];
    unsigned char bHavokLoaded : 1;
};

// The reference uses virtual slots beyond the form interface.
struct ReferenceMethods {
    void *formAndReferenceMethods[106];
    // The virtual call passes the object first and the result buffer second.
    NiPoint3 *(*GetStartingLocation)(const TESObjectREFR *, NiPoint3 *);
    void *positionMethods[29];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelMethods[3];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *sceneMethods[49];
    TESObjectCELL *(*GetSaveParentCell)(const TESObjectREFR *);
    void (*SetParentCell)(TESObjectREFR *, TESObjectCELL *);
    bool (*IsDead)(const TESObjectREFR *, bool);
};
static inline ReferenceMethods *Methods(TESObjectREFR *ref) {
    return *reinterpret_cast<ReferenceMethods **>(ref);
}
static inline bool QHavokLoaded(const TESObjectREFR *ref) {
    if (ref->pLoadedData)
        return ref->pLoadedData->bHavokLoaded;
    return false;
}
inline Actor *AsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

extern BGSLocation *TESObjectREFR_GetCurrentLocation(const TESObjectREFR *self);
extern bool TESHavokUtilities_NotifyReferenceOfDynamicMovement(const TESObjectREFR &arRefr, bool aEnable);
extern void TESObjectREFR_SetMultiBoundRef(TESObjectREFR *self, TESObjectREFR *apRef);
extern TESObjectCELL *TESWorldSpace_GetSkyCell(TESWorldSpace *self);
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(const TESWorldSpace *self, unsigned int auiKey);
extern void TESObjectREFR_Events_SendObjectLoaded(unsigned int auiFormID, bool abLoaded);
extern bool TES_IsCellLoaded(TES *self, TESObjectCELL *apCell, bool abIgnorebuffered);
extern bool ExtraDataList_HasExtra(const ExtraDataList *self, unsigned char acType);
extern void ExtraDataList_RemoveSavedHavokData(ExtraDataList *self);
extern void TESForm_SetHavokDeath(TESForm *self, bool abDeath);
extern TESForm *ExtraDataList_GetStartingWorldOrCell(ExtraDataList *self);
extern void ExtraDataList_SetStartingWorldOrCellForRef(ExtraDataList *self, TESObjectREFR *apRef);
extern void TESWorldSpace_RemovePersistentRef(TESWorldSpace *self, TESObjectREFR *apRef);
extern void TESObjectCELL_AddReference_TESObjectCELL_Reference(TESObjectCELL *self, TESObjectREFR *apRef, bool abOnTop);
extern void TaskQueueInterface_QueueHavokMove(TaskQueueInterface *self, TESObjectREFR *apRef);
extern bhkCharacterController *Actor_GetCharController(const Actor *self);
extern void bhkCharacterController_SetPosition_NiPoint3A(bhkCharacterController *self, const NiPoint3A &arPos);
extern void TESWorldSpace_AddPersistentRef(TESWorldSpace *self, TESObjectREFR *apRef);
extern void TESWorldSpace_AddToSky(TESWorldSpace *self, TESObjectREFR *apRef);
extern void Actor_SetMovingIntoLoadedArea(Actor *self, bool abMoving);
extern void AIProcess_ComputeLastTimeProcessed(AIProcess *self);
extern void TESObjectCELL_RemoveReference(TESObjectCELL *self, TESObjectREFR *apRef);
extern void ProcessLists_AddActorToTempChangeList(ProcessLists *self, Actor *apActor);
extern void TESObjectREFR_UnregisterFromPrecomputedVisibility(const TESObjectREFR *self);
extern void TESObjectREFR_RegisterWithPrecomputedVisibility(const TESObjectREFR *self);
extern void TaskQueueInterface_QueueHavokDetach(TaskQueueInterface *self, TESObjectREFR *apRef);
extern void TaskQueueInterface_QueueHavokInit(TaskQueueInterface *self, TESObjectREFR *apRef);
extern int WorldToCellCoord(float afVal);
extern TESObjectCELL *TESWorldSpace_GetPersistentCell(const TESWorldSpace *self);
extern void BGSSaveLoadGame_UnloadForm(BGSSaveLoadGame *self, TESForm *apForm, bool abUnloadWhileLoadingSaveGame);
extern void DeferredDeleter_Add_BSPointerHandle(const ObjectRefHandle &ahRef);
extern void TESObjectREFR_Events_SendActorLocationChange(const NiPointer<TESObjectREFR> &ahRef, BGSLocation *apOldLoc,
                          BGSLocation *apNewLoc);
// The door handle travels by address in the second argument.
extern void AIProcess_SetDoorActivated(AIProcess *self, const ObjectRefHandle &ahDoor, bool abWithoutAnimation);

// Finds the nodes of a moved actor's 3D that need new parents.
struct FixupRootNode {
    Actor *&rpActor;
    NiNode *&rpRootNode;
    FixupRootNode(Actor *&arpActor, NiNode *&arpRootNode) : rpActor(arpActor), rpRootNode(arpRootNode) {}
};
extern void NiNode_ForEachChild_lambda_a0a352cc(NiNode *apRoot, FixupRootNode &arFunctor);

extern TES *tes_2;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESObjectREFR *pPlayer_2;
extern BGSSaveLoadGame *pSaveLoadGame;
extern __declspec(thread) int etMemContextS;

// Sets the thread's memory context for a scope.
class BSAutoMemoryContext {
  public:
    int iOldContext;
    BSAutoMemoryContext(int aiContext) : iOldContext(etMemContextS) { etMemContextS = aiContext; }
    ~BSAutoMemoryContext() { etMemContextS = iOldContext; }
};

inline float Floor(float afValue) {
    float ftruncated = static_cast<float>(static_cast<int>(afValue));
    if (!(afValue - ftruncated >= 0.0f))
        ftruncated -= 1.0f;
    return ftruncated;
}
inline unsigned int MakeCellKey(int aiX, int aiY) {
    return (static_cast<unsigned int>(static_cast<short>(aiX)) << 16) | static_cast<unsigned short>(aiY);
}

// The static TESObjectREFR entry takes the reference first, with no implicit object.
// src: PC_PDB_2019 0x14040d170
void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior, TESWorldSpace *apWorld) {
    Actor *pactor = AsActor(apRef);
    BGSLocation *poldlocation = 0;
    if (pactor)
        poldlocation = TESObjectREFR_GetCurrentLocation(pactor);

    bool bnotify = TESHavokUtilities_NotifyReferenceOfDynamicMovement(*apRef, false);
    TESObjectREFR_SetMultiBoundRef(apRef, 0);
    if (apInterior && !apInterior->IsInterior())
        apInterior = 0;
    if (apInterior || apWorld) {

        bool bremove = false;
        bool bsamecell = false;
        // The save parent supplies the world when the reference has no live cell.
        TESObjectCELL *parent = apRef->pParentCell;
        bool battach = false;
        bool bdetach = false;
        TESWorldSpace *poldworld = 0;
        if (!parent)
            parent = Methods(apRef)->GetSaveParentCell(apRef);
        if (parent)
            poldworld = parent->GetWorldSpace();
        TESObjectCELL *poldcell = apRef->pParentCell;
        TESObjectCELL *pnewcell;
        if (apWorld) {
            if (poldcell && poldcell->IsSkyCell())
                pnewcell = TESWorldSpace_GetSkyCell(apWorld);
            else {
                int ix = static_cast<int>(Floor(apRef->data.Location.x)) >> 12;
                int iy = static_cast<int>(Floor(apRef->data.Location.y)) >> 12;
                pnewcell = TESWorldSpace_GetCellFromKey(apWorld, MakeCellKey(ix, iy));
            }
        } else {
            pnewcell = apInterior;
        }

        if (pnewcell && pnewcell->IsAttached()) {
            if (!(poldcell && poldcell->IsAttached())) {
                if (Methods(apRef)->Get3D(apRef) || IsInitiallyDisabled(apRef))
                    TESObjectREFR_Events_SendObjectLoaded(apRef->iFormID, true);
            }
        } else {
            if (poldcell && poldcell->IsAttached())
                TESObjectREFR_Events_SendObjectLoaded(apRef->iFormID, false);
            if (!pnewcell || !TES_IsCellLoaded(tes_2, pnewcell, false))
                Methods(apRef)->Set3D(apRef, 0, true);
        }
        if (pnewcell && poldcell && Methods(apRef)->Get3D(apRef) &&
            (pnewcell->IsInterior() || poldcell->IsInterior()) &&
            ExtraDataList_HasExtra(apRef->spExtraList.pPtr, 0x5c)) {
            NiNode *prootnode = Methods(apRef)->Get3D(apRef)->IsNode();
            if (prootnode) {
                FixupRootNode kfunctor(pactor, prootnode);
                NiNode_ForEachChild_lambda_a0a352cc(prootnode, kfunctor);
            }
        }
        if (Methods(apRef)->IsDead(apRef, false)) {
            ExtraDataList_RemoveSavedHavokData(apRef->spExtraList.pPtr);
            TESForm_SetHavokDeath(apRef, false);
        }

        if (apInterior) {
            {
                BSAutoMemoryContext kcontext(100);
                if (poldcell != apInterior) {
                    bdetach = true;
                    if (!AsActor(apRef)) {
                        if (!ExtraDataList_GetStartingWorldOrCell(apRef->spExtraList.pPtr))
                            ExtraDataList_SetStartingWorldOrCellForRef(apRef->spExtraList.pPtr, apRef);
                    }
                    if (poldworld && IsPersistent(apRef))
                        TESWorldSpace_RemovePersistentRef(poldworld, apRef);
                    if (!TES_IsCellLoaded(tes_2, apInterior, false) && !IsPersistent(apRef) &&
                        !AsActor(apRef)) {
                        bremove = true;
                    } else {
                        bool bhadhavok = QHavokLoaded(apRef);
                        TESObjectCELL_AddReference_TESObjectCELL_Reference(apInterior, apRef, false);
                        if (!bhadhavok && QHavokLoaded(apRef))
                            bdetach = false;
                    }
                } else {
                    bsamecell = true;
                }
                if (TES_IsCellLoaded(tes_2, apInterior, true))
                    battach = true;
            }
            if (bsamecell && battach)
                TaskQueueInterface_QueueHavokMove(TaskQueueInterface_pInstance, apRef);
        } else {
            if (poldcell && poldcell->IsInterior())
                bdetach = true;
            if (poldworld != apWorld) {
                if (!AsActor(apRef)) {
                    if (!ExtraDataList_GetStartingWorldOrCell(apRef->spExtraList.pPtr))
                        ExtraDataList_SetStartingWorldOrCellForRef(apRef->spExtraList.pPtr, apRef);
                }
            }
            if (IsPersistent(apRef) && poldworld != apWorld && !(pnewcell == poldcell && poldcell)) {
                if (poldworld)
                    TESWorldSpace_RemovePersistentRef(poldworld, apRef);
                TESWorldSpace_AddPersistentRef(apWorld, apRef);
            }
            if (pnewcell) {
                if (pnewcell == poldcell) {
                    bsamecell = true;
                } else {
                    if (!TES_IsCellLoaded(tes_2, pnewcell, false) && !IsPersistent(apRef) &&
                        !AsActor(apRef)) {
                        bremove = true;
                    } else if (pnewcell->IsSkyCell()) {
                        TESWorldSpace_AddToSky(pnewcell->GetWorldSpace(), apRef);
                    } else {
                        TESObjectCELL_AddReference_TESObjectCELL_Reference(pnewcell, apRef, false);
                    }
                    if (TES_IsCellLoaded(tes_2, pnewcell, true)) {
                        if (poldworld != apWorld) {
                            battach = true;
                            bdetach = true;
                            if (pactor) {
                                Actor_SetMovingIntoLoadedArea(pactor, true);
                                if (pactor->pCurrentProcess)
                                    AIProcess_ComputeLastTimeProcessed(pactor->pCurrentProcess);
                            }
                        } else if (bdetach && poldcell && TES_IsCellLoaded(tes_2, poldcell, true)) {
                            TaskQueueInterface_QueueHavokMove(TaskQueueInterface_pInstance, apRef);
                        }
                    }
                }
            } else {
                if (poldcell)
                    TESObjectCELL_RemoveReference(poldcell, apRef);
                if (!IsPersistent(apRef) && !AsActor(apRef))
                    bremove = true;
            }
        }

        if (bsamecell && pactor) {
            bhkCharacterController *pcontroller = Actor_GetCharController(pactor);
            if (pcontroller)
                bhkCharacterController_SetPosition_NiPoint3A(pcontroller, pactor->data.Location);
        }
        if (pactor && !battach && !(apRef->pParentCell == poldcell && poldcell)) {
            if (pnewcell || IsPersistent(pactor))
                ProcessLists_AddActorToTempChangeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, pactor);
            else
                bremove = true;
        }
        if (Methods(apRef)->Get3D(apRef) && pnewcell) {
            if (pnewcell->cCellState == 7 || pnewcell->cCellState == 8)
                TESObjectREFR_RegisterWithPrecomputedVisibility(apRef);
            else
                TESObjectREFR_UnregisterFromPrecomputedVisibility(apRef);
        }

        bool bdetached;
        if (bdetach && Methods(apRef)->Get3D(apRef)) {
            bdetached = true;
            TaskQueueInterface_QueueHavokDetach(TaskQueueInterface_pInstance, apRef);
        } else {
            bdetached = false;
        }
        if (battach) {
            const bool binit =
                (!QHavokLoaded(apRef) && pactor && Methods(apRef)->Get3D(apRef) && pnewcell->IsAttached() &&
                 pactor->pCurrentProcess && pactor->pCurrentProcess->ucProcessLevel < 2) ||
                bdetached;
            if (!binit)
                TaskQueueInterface_QueueHavokMove(TaskQueueInterface_pInstance, apRef);
            else
                TaskQueueInterface_QueueHavokInit(TaskQueueInterface_pInstance, apRef);
        }

        if (!DontSave(apRef) && apRef != pPlayer_2) {
            if (apRef->pParentCell != poldcell) {
                apRef->AddChange(8);
            } else if (!poldcell) {
                NiPoint3 startingLocation;
                Methods(apRef)->GetStartingLocation(apRef, &startingLocation);
                const int ix = WorldToCellCoord(apRef->data.Location.x);
                if (WorldToCellCoord(startingLocation.x) != ix)
                    apRef->AddChange(8);
                else {
                    const int iy = WorldToCellCoord(apRef->data.Location.y);
                    if (WorldToCellCoord(startingLocation.y) != iy)
                        apRef->AddChange(8);
                }
            }
        }

        if (bremove) {
            if (Methods(apRef)->Get3D(apRef) || apRef->eModelState == 1)
                Methods(apRef)->Set3D(apRef, 0, true);
            TESObjectCELL *persistentCell = apWorld ? TESWorldSpace_GetPersistentCell(apWorld) : poldcell;
            Methods(apRef)->SetParentCell(apRef, persistentCell);
            if (pactor && pactor->pCurrentProcess)
                AIProcess_SetDoorActivated(pactor->pCurrentProcess, ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull), false);
            apRef->AddChange(8);
            BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apRef, false);
            Methods(apRef)->SetParentCell(apRef, 0);
            ObjectRefHandle handle;
            if (!(apRef->m_uiRefCount & 0x3ff))
                handle = BSUntypedPointerHandle_21_5_hNull;
            else
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apRef);
            DeferredDeleter_Add_BSPointerHandle(handle);
        }
    }

    if (bnotify && Methods(apRef)->Get3D(apRef))
        TESHavokUtilities_NotifyReferenceOfDynamicMovement(*apRef, true);
    if (pactor) {
        BGSLocation *pnewlocation = TESObjectREFR_GetCurrentLocation(pactor);
        if (poldlocation != pnewlocation) {
            NiPointer<TESObjectREFR> spref(apRef);
            TESObjectREFR_Events_SendActorLocationChange(spref, poldlocation, pnewlocation);
        }
    }
}
