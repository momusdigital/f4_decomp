// Functions of game/ai/combat/ChainExplosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstring>
#include <math.h>
#include "Actor.h"
#include "shared/HandleManager.h"

// @f4 0x140d204c0  game/ai/combat/ChainExplosion.cpp:116
namespace ns_ChainExplosion_Update {
extern int BSUntypedPointerHandle_21_5_hNull;

extern "C" bool ChainExplosion_FindNextTarget(void*);
extern "C" bool ChainExplosion_ProcessTarget(void*, float);
extern "C" void ChainExplosion_LaunchProjectile(void*);
extern "C" void Explosion_Kill(void*);

struct ChainExplosion
{
    uint8_t pad0[0x528];
    float fAge;
    uint8_t pad52c[0x104];
    int hCurrentTarget;
    uint8_t pad634[0x2c];
    float fEffectiveness;
};

void ChainExplosion_Update(ChainExplosion* thisPtr, float afDelta)
{
    if (0.0f >= thisPtr->fEffectiveness)
        goto L_kill;

    int target = BSUntypedPointerHandle_21_5_hNull;

    if (thisPtr->fAge == 0.0f)
    {
        if (thisPtr->hCurrentTarget != target)
            goto L_process;
        if (!ChainExplosion_FindNextTarget(thisPtr))
            goto L_kill;
        ChainExplosion_LaunchProjectile(thisPtr);
        return;
    }

    if (thisPtr->hCurrentTarget != target)
        goto L_process;
    ChainExplosion_FindNextTarget(thisPtr);

L_process:
    bool failed = !ChainExplosion_ProcessTarget(thisPtr, afDelta);
    if ((&failed)[0])
    {
L_kill:
        Explosion_Kill(thisPtr);
    }
}
}   // namespace ns_ChainExplosion_Update

// @f4 0x140d20ac0  game/ai/combat/ChainExplosion.cpp:160
namespace ns_ChainExplosion_ProcessTarget {

struct NiPointerActor
{
    Actor* object;
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, NiPointerActor* out);
extern "C" bool ChainExplosion_FindNextTarget(void* obj);
extern "C" void ChainExplosion_LaunchProjectile(void* obj);

class ChainExplosion
{
public:
    bool ProcessTarget(float afDelta);

    uint8_t pad00[0x630];
    uint32_t hCurrentTarget;
    uint8_t pad634[0x28];
    float fTimer;
    float fEffectiveness;
    float fProjectilePower;
    bool bWaiting;
};

// src: PC_PDB_2019 0x140d20ac0
bool ChainExplosion::ProcessTarget(float afDelta)
{
    uint32_t handle = hCurrentTarget;
    NiPointerActor sptarget;
    bool result = false;
    sptarget.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &sptarget);

    struct { Actor* actor; } target = { sptarget.object };

    if (target.actor != 0)
    {
        if (!bWaiting)
        {
            bWaiting = false;
            if (ChainExplosion_FindNextTarget(this))
            {
                ChainExplosion_LaunchProjectile(this);
                result = true;
            }
            goto cleanup;
        }

        fTimer = fTimer - afDelta;
        if (fTimer <= 0.0f)
            bWaiting = false;
        else
            result = true;

    cleanup:
        BSHandleRefObject* ref = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(target.actor) + 0x20);
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }

    return result;
}
}   // namespace ns_ChainExplosion_ProcessTarget

// @f4 0x140d21e00  game/ai/combat/ChainExplosion.cpp:308
namespace ns_ActorTargetCheck_IsValid_ChainExplosion {
// src: PC_PDB_2019 0x140d21e00

// NiPoint3::Unitize's minimum length and 1.0f
extern "C" float real_358637bd;
extern "C" float real_3f800000;
// the fraction of an actor's height aimed at, and how far the line-of-sight origin moves toward the target
extern "C" float real_3f000000;
extern "C" float real_42000000;

__forceinline float Unitize(NiPoint3& arPoint) {
    float fLength = sqrtf(arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z);
    if (fLength > real_358637bd) {
        float fRecip = real_3f800000 / fLength;
        arPoint.x *= fRecip;
        arPoint.y *= fRecip;
        arPoint.z *= fRecip;
    } else {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
        arPoint.z = 0.0f;
    }
    return fLength;
}

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

// the null handle
extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void Unk_8B();
    virtual void* Get3D() const;                // 0x460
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
    virtual void Unk_A1();
    virtual void Unk_A2();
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
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;   // 0x600

    bool GetGhost() const;
    bool CanAttackActor(Actor* apTarget);
    float GetHeight() const;
    bool IsCommandedActor() const { return ((unsigned char)(uiActorFlags >> 26) & 1) != 0; }

    char pad08[0x20];
    unsigned int uiRefCountAndHandleBits;       // 0x28 (BSHandleRefObject)
    char pad2C[0xa4];
    NiPoint3 Location;                          // 0xd0
    char padDC[0x1f4];
    unsigned int uiActorFlags;                  // 0x2d0
};

// the player
extern "C" Actor* TESObjectREFR_pPlayerRefr;

class MagicCaster {
public:
    static bool RunExplosionLOSPick(const NiPoint3& arOrigin, Actor* apTarget);
};

struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSPointerHandle<Actor> Handle;
    static const unsigned int NotFound = 0xFFFFFFFF;

    unsigned int find(const Handle& arHandle) const {
        unsigned int uiFoundIndex = NotFound;
        unsigned int uiIndex = 0;
        const unsigned int uiCount = size;
        if (uiCount != 0) {
            size_t byteOffset;
            std::memset(&byteOffset, 0, sizeof(byteOffset));
            do {
                if (uiFoundIndex != NotFound) {
                    break;
                }
                const unsigned char* pBytes = static_cast<const unsigned char*>(data);
                const Handle& rElement = *reinterpret_cast<const Handle*>(pBytes + byteOffset);
                if (rElement.uiHandle == arHandle.uiHandle) {
                    uiFoundIndex = uiIndex;
                }
                ++uiIndex;
                byteOffset += sizeof(Handle);
            } while (uiIndex < uiCount);
        }
        return uiFoundIndex;
    }
};

namespace {
    class ActorTargetCheck {
    public:
        virtual bool IsValid(Actor* apActor);

        const NiPoint3* pOrigin;                // 0x08
        Actor* pSource;                         // 0x10
        const ActorHandleArray* pExcluded;      // 0x18
    };

    bool ActorTargetCheck::IsValid(Actor* apActor) {
        NiPoint3 origin = *pOrigin;
        if (apActor) {
            NiPoint3 direction = apActor->Location;
            direction.z += apActor->GetHeight() * real_3f000000;
            direction.x -= origin.x;
            direction.y -= origin.y;
            direction.z -= origin.z;
            Unitize(direction);
            float fDistance = real_42000000;
            direction.x *= fDistance;
            direction.y *= fDistance;
            direction.z *= fDistance;
            origin.x += direction.x;
            origin.y += direction.y;
            origin.z += direction.z;
        }
        BSPointerHandle<Actor> hactor;
        if (apActor && !(apActor->uiRefCountAndHandleBits & 0x3FF)) {
            hactor.uiHandle = BSUntypedPointerHandle_21_5_hNull.uiHandle;
        } else {
            BSPointerHandle<Actor> hnew = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
            hactor = hnew;
        }
        bool bSourceIsPlayer = pSource && pSource == TESObjectREFR_pPlayerRefr;
        if (!apActor || !apActor->Get3D() || apActor->GetGhost() || apActor->IsDead(false) || apActor == pSource) return false;
        if (bSourceIsPlayer) {
            if (apActor->IsCommandedActor()) return false;
        } else if (!pSource || !pSource->CanAttackActor(apActor)) {
            return false;
        }
        if (pExcluded->find(hactor) != ActorHandleArray::NotFound || !MagicCaster::RunExplosionLOSPick(origin, apActor)) return false;
        return true;
    }
}
}   // namespace ns_ActorTargetCheck_IsValid_ChainExplosion
