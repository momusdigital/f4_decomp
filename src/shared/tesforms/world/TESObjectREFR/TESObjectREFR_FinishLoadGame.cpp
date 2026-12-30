#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include <float.h>
#include "types/TESObjectCELL.h"
#include "types/NiCamera.h"
#include "types/NavMeshObstacleManager.h"
#include "types/BaseExtraList.h"

class BGSLoadFormBuffer
{
  public:
    char loadState[0x40];
    unsigned iChangeFlags;
    bool HasChange(unsigned bit) const { return ((iChangeFlags >> bit) & 1) != 0; }
};
class TESBoundObject : public TESForm
{
};
class TESFurniture : public TESBoundObject
{
  public:
    char furnitureData[0x17f - sizeof(TESBoundObject)];
    unsigned char flags;
    void HandleMultiActorFurnitureFullOnLoad(TESObjectREFR&) const;
};
class DoorTeleportData
{
  public:
    TESObjectCELL* pTeleportData;
};
class NiUpdateData
{
  public:
    float fTime;
    NiCamera* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData(unsigned flags = 0)
        : fTime(0), pCamera(0), uiFlags(flags), uiRenderObjects(0), uiFadeNodeDepth(0)
    {
    }
};
class NiControllerManager
{
  public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET*);
};
class BGSInventoryList
{
  public:
    void FinishLoadGame(BGSLoadFormBuffer*);
};
enum OBJECT_ACTION
{
    OpenAction = 4
};
class BGSOpenCloseForm
{
  public:
    enum OPEN_STATE : int;
    static bool IsAnimating(const TESObjectREFR&);
    static void SnapHavokTo3D(TESObjectREFR*);
    static bool SetOpenState(TESObjectREFR*, bool, bool);
};
class TESObjectDOOR
{
  public:
    static void AttachTransitionCell(TESObjectREFR&);
};
namespace BSPrecomputedVisibility
{
namespace DoorStateData
{
void SetDoorIDOpen(unsigned, bool);
}
}
namespace AnimationUtils
{
bool CullBoneHelper(TESObjectREFR&, const BSFixedString&, bool, BSFixedString&);
}

struct ReadGuard
{
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& rw) : lock(&rw) { lock->LockForRead(); }
    ~ReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }
};
struct CulledBone
{
    BSFixedString boneName, parentBoneName;
};
class ExtraCulledBones : public BSExtraData
{
  public:
    BSTArray<CulledBone, BSTArrayHeapAllocator> bones;
    bool empty() const { return bones.size == 0; }
    CulledBone* begin() { return empty() ? 0 : static_cast<CulledBone*>(bones.data); }
    CulledBone* end() { return empty() ? 0 : static_cast<CulledBone*>(bones.data) + bones.size; }
};
class ExtraDataList : public BSIntrusiveRefCounted
{
  public:
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    void FinishLoadGame(BGSLoadFormBuffer*);
    void SetLastFinishedSequence(const char*);
    void RemoveSavedAnimation();
    void RemoveSavedHavokData();
    bool HasExtra(unsigned char type)
    {
        ReadGuard guard(ExtraRWLock);
        return ExtraData.HasExtra(type);
    }
    BSExtraData* GetExtraData(unsigned char type)
    {
        ReadGuard guard(ExtraRWLock);
        return ExtraData.GetExtraData(type);
    }
};
class TES;
enum IO_TASK_PRIORITY : int;
class ModelLoader
{
  public:
    void QueueReference(TESObjectREFR*, IO_TASK_PRIORITY, bool);
};
struct GameSettingsFlags
{
    char settings[0x360];
    unsigned uiFlags;
    bool StoreAttachPos() const { return ((uiFlags >> 1) & 1) != 0; }
};
extern GameSettingsFlags* pSaveLoadGame;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern TES* tes_2;
extern BSFixedString BGSOpenCloseForm_OpenStringSC, BGSOpenCloseForm_CloseStringSC;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// The handle calls take the address of the caller's copy. CreateHandle receives its result slot first.
extern void ExtraDataList_SetOpenCloseActivateRef(ExtraDataList*, const ObjectRefHandle&);
extern ObjectRefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle*, TESObjectREFR*);
extern void TESObjectCELL_AddActivatingRef(TESObjectCELL*, const ObjectRefHandle&);
// GetAttachRef writes a single owning pointer. Its release uses the handle reference count.
struct AttachParent
{
    TESObjectREFR* m_pObject;
    AttachParent() : m_pObject(0) {}
    ~AttachParent()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
struct CheckAttachGraph
{
    bool& animGraphInAttachHier;
};
struct UpdateAttachedChild
{
    TESObjectREFR* parent;
    NiUpdateData& update;
};
// Each visitor is passed by reference after the root. The first captures a flag and the second captures two
// pointers.
namespace BSVisit
{
enum BSVisitControl : int;
}
extern BSVisit::BSVisitControl TraverseAttachReferences_lambda_df62b8da(TESObjectREFR*, const CheckAttachGraph&);
extern BSVisit::BSVisitControl TraverseAttachReferences_lambda_175eca6d(TESObjectREFR*, const UpdateAttachedChild&);

// These virtual calls follow the shared form slots.
struct ReferenceMethods
{
    void* formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR*, NiAVObject*, bool);
    void* sceneMethods[3];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
    void* animationMethods[17];
    bool (*CanRevertAnimation)(TESObjectREFR*);
};
static inline const ReferenceMethods& Methods(TESObjectREFR* ref)
{
    return **reinterpret_cast<const ReferenceMethods* const*>(ref);
}
static inline TESObjectREFR* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? ref : 0;
}
static inline bool TestFlag(const TESForm* form, unsigned bit)
{
    return ((form->iFormFlags >> bit) & 1) != 0;
}

// The form and animation calls receive their base subobject as the first argument.
extern bool TESForm_IsCreated(TESForm const* self); // TESForm::IsCreated
extern bool TESObjectREFR_GetOriginalOpenByDefaultState(TESObjectREFR* self); // TESObjectREFR::GetOriginalOpenByDefaultState
extern void TESObjectREFR_ClearAction(TESObjectREFR* self, OBJECT_ACTION type); // TESObjectREFR::ClearAction
extern class NiAVObject* TESObjectREFR_Get3D(TESObjectREFR const* self);  // TESObjectREFR::Get3D
extern bool TESObjectREFR_SetSequencePosition(TESObjectREFR* self, class NiControllerManager* apManager, char const* apSequence,
                          float afPosition);                             // TESObjectREFR::SetSequencePosition
extern void TESObjectREFR_SetAction(TESObjectREFR* self, OBJECT_ACTION type);      // TESObjectREFR::SetAction
extern class DoorTeleportData* TESObjectREFR_GetTeleport(TESObjectREFR const* self); // TESObjectREFR::GetTeleport
extern BGSOpenCloseForm::OPEN_STATE BGSOpenCloseForm_GetOpenState(
    class TESObjectREFR const* apRef); // BGSOpenCloseForm::GetOpenState
// The second argument addresses the owning reference slot.
extern void ExtraDataList_GetAttachRef(ExtraDataList const* self, AttachParent& arspOutRef); // ExtraDataList::GetAttachRef
extern BSSimpleList<ObjectRefHandle>* ExtraDataList_GetAttachRefChildren(
    ExtraDataList const* self); // ExtraDataList::GetAttachRefChildren
extern void NiAVObject_Update(NiAVObject* self, class NiUpdateData& arData); // NiAVObject::Update
extern IO_TASK_PRIORITY TES_GetCellPriority(TES* self, class TESObjectCELL const* apCell,
                                      class NiPoint3* apPos); // TES::GetCellPriority
extern bool IAnimationGraphManagerHolder_HasAnimationGraphManager(
    IAnimationGraphManagerHolder const* self); // IAnimationGraphManagerHolder::HasAnimationGraphManager
extern void TESForm_ForceChange(TESForm* self, int aiChangeFlags); // TESForm::ForceChange
extern bool IAnimationGraphManagerHolder_RevertAnimationGraphManager(
    IAnimationGraphManagerHolder* self,
    bool abPerformModifyInitialAnimationStateC); // IAnimationGraphManagerHolder::RevertAnimationGraphManager
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const* self); // TESObjectREFR::IsFurniture
extern bool TESObjectREFR_AllMarkerUsersInteracting(TESObjectREFR* self);       // TESObjectREFR::AllMarkerUsersInteracting

static inline TESBoundObject* GetObjectReference(const TESObjectREFR* ref)
{
    return ref->data.pObjectReference;
}
static inline TESFurniture* GetFurniture(const TESObjectREFR* ref)
{
    return TESObjectREFR_IsFurniture(ref) ? static_cast<TESFurniture*>(GetObjectReference(ref)) : 0;
}
// The receiver is explicit because the shared reference class inherits only the base declaration.
// src: PC_PDB_2019 0x1403ef9b0
void FinishLoadGame(TESObjectREFR* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    self->TESForm::FinishLoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->iChangeFlags & (AsActor(self) ? 0xa6061b40 : 0xa6021f40))
        self->spExtraList.pPtr->FinishLoadGame(apLoadGameBuffer);

    if (!AsActor(self))
    {
        bool openStateChanged = apLoadGameBuffer->HasChange(23);
        if ((TESForm_IsCreated(self) || openStateChanged) && !BGSOpenCloseForm::IsAnimating(*self))
        {
            bool close = TESObjectREFR_GetOriginalOpenByDefaultState(self);
            if (!openStateChanged)
                close = !close;
            if (close)
            {
                TESObjectREFR_ClearAction(self, OpenAction);
                self->spExtraList.pPtr->SetLastFinishedSequence(BGSOpenCloseForm_CloseStringSC.QString());
                if (NiControllerManager* manager =
                        NiControllerManager::GetNiControllerManager(TESObjectREFR_Get3D(self)))
                    TESObjectREFR_SetSequencePosition(self, manager, BGSOpenCloseForm_OpenStringSC.QString(), -FLT_MAX);
                BGSOpenCloseForm::SnapHavokTo3D(self);
                if (self->data.pObjectReference && self->data.pObjectReference->cFormType == 0x20)
                {
                    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorClose(self);
                    BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(self->GetFormID(), false);
                }
            }
            else
            {
                TESObjectREFR_SetAction(self, OpenAction);
                self->spExtraList.pPtr->SetLastFinishedSequence(BGSOpenCloseForm_OpenStringSC.QString());
                if (NiControllerManager* manager =
                        NiControllerManager::GetNiControllerManager(TESObjectREFR_Get3D(self)))
                    TESObjectREFR_SetSequencePosition(self, manager, BGSOpenCloseForm_CloseStringSC.QString(), -FLT_MAX);
                BGSOpenCloseForm::SnapHavokTo3D(self);
                if (self->data.pObjectReference && self->data.pObjectReference->cFormType == 0x20)
                {
                    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorOpen(self);
                    BSPrecomputedVisibility::DoorStateData::SetDoorIDOpen(self->GetFormID(), true);
                }
            }
            ExtraDataList_SetOpenCloseActivateRef(self->spExtraList.pPtr, ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull));
        }

        if (DoorTeleportData* teleport = TESObjectREFR_GetTeleport(self))
        {
            if (!teleport->pTeleportData)
            {
                BGSOpenCloseForm::SetOpenState(self, false, true);
                self->spExtraList.pPtr->SetLastFinishedSequence(0);
                self->spExtraList.pPtr->RemoveSavedAnimation();
                self->spExtraList.pPtr->RemoveSavedHavokData();
            }
            else if (Methods(self).Get3D(self) && BGSOpenCloseForm_GetOpenState(self) != 3)
            {
                TESObjectDOOR::AttachTransitionCell(*self);
            }
        }

        AttachParent spattachParent;
        ExtraDataList_GetAttachRef(self->spExtraList.pPtr, spattachParent);
        BSSimpleList<ObjectRefHandle>* children = ExtraDataList_GetAttachRefChildren(self->spExtraList.pPtr);
        NiAVObject* root = Methods(self).Get3D(self);
        if (root && !spattachParent.m_pObject && children)
        {
            bool animGraphInAttachHier = false;
            CheckAttachGraph check = {animGraphInAttachHier};
            TraverseAttachReferences_lambda_df62b8da(self, check);
            if (animGraphInAttachHier)
            {
                NiUpdateData parentUpdateData;
                NiAVObject_Update(root, parentUpdateData);
                NiUpdateData childUpdateData(1);
                UpdateAttachedChild update = {self, childUpdateData};
                TraverseAttachReferences_lambda_175eca6d(self, update);
            }
        }
    }

    if (self->pParentCell && apLoadGameBuffer->HasChange(26))
    {
        ObjectRefHandle handle;
        if ((self->m_uiRefCount & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, self);
        TESObjectCELL_AddActivatingRef(self->pParentCell, handle);
    }

    if (!pSaveLoadGame->StoreAttachPos())
    {
        if (TestFlag(self, 11) || TestFlag(self, 5))
            Methods(self).Set3D(self, 0, true);
        else if (!Methods(self).Get3D(self) && self->pParentCell && self->pParentCell->cCellState == 8)
        {
            ModelLoader* loader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
            loader->QueueReference(self, TES_GetCellPriority(tes_2, self->pParentCell, 0), true);
        }
    }
    if (pSaveLoadGame->StoreAttachPos() && IAnimationGraphManagerHolder_HasAnimationGraphManager(self) && !apLoadGameBuffer->HasChange(28))
    {
        TESForm_ForceChange(self, 0x10000000);
        if (Methods(self).CanRevertAnimation(self))
            IAnimationGraphManagerHolder_RevertAnimationGraphManager(self, true);
    }

    if (self->spExtraList.pPtr->HasExtra(0xc1))
    {
        if (ExtraCulledBones* bones =
                static_cast<ExtraCulledBones*>(self->spExtraList.pPtr->GetExtraData(0xc1)))
        {
            for (auto& bone : *bones)
            {
                BSFixedString parentBone;
                AnimationUtils::CullBoneHelper(*self, bone.boneName, true, parentBone);
                bone.parentBoneName = parentBone;
            }
        }
    }

    TESFurniture* furniture = GetFurniture(self);
    if (furniture && (furniture->flags & 1) && TESObjectREFR_AllMarkerUsersInteracting(self))
        furniture->HandleMultiActorFurnitureFullOnLoad(*self);
    if ((apLoadGameBuffer->iChangeFlags & 0x08000020) && self->pInventoryList)
        self->pInventoryList->FinishLoadGame(apLoadGameBuffer);
}
