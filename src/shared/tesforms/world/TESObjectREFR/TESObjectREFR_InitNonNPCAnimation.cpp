#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "NiObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <float.h>
#include "NiObjectNET.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTArray.h"
#include "shared/NiTObjectArray.h"
#include "shared/BGSChangeFlags.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "MagicTarget.h"
#include "shared/TESModel.h"
#include "NiTransform.h"
#include "shared/BSStaticStringT.h"
#include "types/BGSSaveLoadGame.h"
#include "types/BGSLocation.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSScene.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"
#include "types/BGSOutfit.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSBehaviorRootData.h"
#include "types/DialogueResponse.h"

class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() {}
  void Set(float time, unsigned flags) {
    fTime = time;
    pCamera = 0;
    Flags = flags;
    RenderObjects = 0;
    FadeNodeDepth = 0;
  }
};

class NiTimeController : public NiObject {
public:
  unsigned short m_uFlags;
  float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
  float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
  NiObjectNET *m_pkTarget;
  NiPointer<NiTimeController> m_spNext;
};
class NiAVObject : public NiObjectNET {
public:
  void Update(NiUpdateData &arData);
};
class NiNode : public NiAVObject {};
class NiControllerManager;
class NiControllerSequence : public NiObject {
public:
  char interpolationData[0x30];
  int m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  NiControllerManager *m_pkOwner;
  int m_eState;
  float m_fOffset;
  bool Activate(char, bool, float, float, NiControllerSequence *, bool);
};

class NiControllerManager : public NiTimeController {
public:
  NiTObjectArray<NiPointer<NiControllerSequence> > m_kSequenceArray;
  static NiControllerManager *GetNiControllerManager(const NiObjectNET *);
  NiControllerSequence *GetSequenceByName(const BSFixedString &);
  void DeactivateAll(float);
};
class TESBoundObject : public TESForm {};
extern BGSSaveLoadGame *pSaveLoadGame;
extern const char *animGroupInfo, *animGroupInfo_2_pName;
extern float fCellAppTime;
namespace BSRandom {
unsigned UnsignedInt(unsigned);
}
struct BGSOpenCloseForm {
  static bool IsOpenCloseForm(TESForm *);
  static bool SetOpenState(TESObjectREFR *, bool, bool);
};
enum OBJECT_ACTION { OPEN_BY_DEFAULT = 8 };
class ExtraDataList {
public:
  bool GetAction(OBJECT_ACTION) const;
  bool HasExtra(unsigned char) const;
};
class TESWaterForm;
namespace BSModelDB {
class HandleListHead {
  class HandleList;
  HandleList *pHead;
};
}
struct LOADED_REF_DATA {
  BSModelDB::HandleListHead HandleList;
  NiPointer<NiAVObject> m_spData3D;
  TESWaterForm *pCurrentWaterType;
  float fRelevantWaterHeight;
  float fCachedRadius;
  unsigned short iFlags;
  bool Animated() const { return ((iFlags >> 6) & 1) != 0; }
};
class TESObjectCELL {
public:
  static void QueueAnimatedRefOperation(TESObjectREFR *, bool);
};
// Both calls take the reference as their sole argument. Its shared layout
// omits GetOriginalOpenByDefaultState and StoreRefAttachNodeInitialPosition.
extern bool TESObjectREFR_GetOriginalOpenByDefaultState(TESObjectREFR *self);
extern void TESObjectREFR_StoreRefAttachNodeInitialPosition(TESObjectREFR *self);

class TESTopicInfo;
class TESPackage;
class TrapData;
class BGSInventoryItem {
public:
  class Stack;
};
enum BIPED_OBJECT : int;
enum ITEM_REMOVE_REASON : int;
enum IO_TASK_PRIORITY : int;
namespace MagicSystem { enum CastingSource : int; }
class MagicCaster;
class TESActorBase;
class BSFaceGenNiNode;
class TESRace;

// The reference layout omits the virtuals. Get3D dispatches through slot 140.
class TESObjectREFRAnimation : public TESObjectREFR {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
  virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo *);
  virtual void AddDynamicIdleCRC(unsigned);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *, unsigned) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *);
  virtual bool UpdateInDialogue(DialogueResponse *, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *);
  virtual void StopCurrentDialogue(bool);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *);
  virtual ActorCause *GetActorCause() const;
  virtual float GetActorWidthOrRefDiameter() const;
  virtual float GetActorHeightOrRefBound() const;
  virtual NiPoint3 GetStartingAngle();
  virtual NiPoint3 GetStartingLocation();
  virtual void SetStartingPosition(const NiPoint3 &);
  virtual void UpdateRefLight(float);
  struct RemoveItemData;
  typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraListPtr;
  virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
      RemoveItem(RemoveItemData &);
  virtual void AddWornOutfitImpl(BGSOutfit *, bool);
  virtual bool AddWornItem(TESBoundObject *, ExtraListPtr, int, bool, BGSEquipIndex);
  virtual void DoTrap(TrapData &);
  // Folded or unidentified entries retain their slot numbers.
  virtual void ReservedSlot113();
  virtual void SetEquipStateLocked(TESBoundObject *, bool);
  virtual void SendContainerChangedEvent(const TESObjectREFR *, const TESObjectREFR *,
                                         const TESBoundObject *, int, unsigned, unsigned short) const;
  virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject(const BGSObjectInstance &, const BGSEquipSlot *);
  virtual void ClearAll3DUpdateFlags();
  virtual void ReservedSlot120();
  virtual float AdjustItemWeight(TESBoundObject &, const BGSInventoryItem::Stack &, float, bool *);
  virtual void AddObjecttoContainer(TESBoundObject *, ExtraListPtr, int, TESObjectREFR *, ITEM_REMOVE_REASON);
  virtual NiPoint3 GetLookingAtLocation() const;
  virtual MagicCaster *GetMagicCaster(MagicSystem::CastingSource);
  virtual MagicTarget *GetMagicTarget();
  virtual bool IsChild() const;
  virtual TESActorBase *GetTemplateActorBase();
  virtual void SetTemplateActorBase(TESActorBase *);
  virtual BSFaceGenNiNode *GetFaceNodeSkinned();
  virtual void ReservedSlot130();
  virtual bool ClampToGround();
  virtual bool DetachHavok(NiAVObject *);
  virtual void InitHavok();
  virtual NiAVObject *Load3D(bool);
  virtual void Release3DRelatedData();
  virtual void Set3D(NiAVObject *, bool);
  virtual bool ShouldBackgroundClone() const;
  virtual bool IsReadyForAttach(const IO_TASK_PRIORITY &) const;
  virtual NiAVObject *Get3D() const;
  virtual NiAVObject *Get3D(bool) const;
  virtual NiAVObject *GetFullyLoaded3D() const;
  virtual void ReservedSlot142();
  virtual bool PopulateGraphProjectsToLoad(const NiAVObject *, BSScrapArray<BSStaticStringT<260> > &) const;
  virtual TESModel *GetTESModel() const;
  virtual TESRace *GetVisualsRace() const;
  virtual void GetPhysicsTransform(NiTransform &) const;
  virtual NiPoint3 GetBoundMin() const;
  virtual NiPoint3 GetBoundMax() const;
  virtual bool GetBehaviorRootNameReplacement(BSFixedString &) const;
  virtual void ReservedSlot150();
  virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData> &) const;
  virtual void OnHeadInitialized();

  bool IsAnimated() const {
    if (pLoadedData)
      return pLoadedData->Animated();
    return false;
  }
  bool HasOpenStateChange() {
    BGSChangeFlags changes = {0x800000};
    return pSaveLoadGame->GetChange(this, changes) != 0;
  }

protected:
  virtual bool InitNonNPCAnimation(NiNode &arNodeForAnim);
};
static inline bool GetBit(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}

// TESObjectREFR::InitNonNPCAnimation occupies slot 153. The derived declaration
// adds the missing virtuals without changing the reference data layout.
// src: PC_PDB_2019 0x1404090b0
bool TESObjectREFRAnimation::InitNonNPCAnimation(NiNode &arNodeForAnim) {
  bool success = false;
  NiUpdateData UpdateData;
  if (arNodeForAnim.m_spControllers) {
    NiControllerManager *manager =
        NiControllerManager::GetNiControllerManager(&arNodeForAnim);
    if (manager) {
      bool handled = false;
      success = true;
      if (BGSOpenCloseForm::IsOpenCloseForm(data.pObjectReference) &&
          !GetBit(pSaveLoadGame->iGlobalFlags, 1)) {
        spExtraList.pPtr->GetAction(OPEN_BY_DEFAULT);
        bool originalOpen = TESObjectREFR_GetOriginalOpenByDefaultState(this);
        bool open = originalOpen != HasOpenStateChange();
        bool snapInitial = Get3D() && GetBit(sInGameFormFlags, 2) &&
                           spExtraList.pPtr->HasExtra(0xad);
        if (snapInitial) {
          handled = BGSOpenCloseForm::SetOpenState(this, originalOpen, true);
          TESObjectREFR_StoreRefAttachNodeInitialPosition(this);
        }
        if (!snapInitial || open != originalOpen)
          handled = BGSOpenCloseForm::SetOpenState(this, open, true);
      }
      NiControllerSequence *idle =
          manager->GetSequenceByName(BSFixedString(animGroupInfo));
      NiControllerSequence *special =
          manager->GetSequenceByName(BSFixedString(animGroupInfo_2_pName));
      if (!idle && !special) {
        if (!handled) {
          manager->m_uFlags |= 8;
          manager->DeactivateAll(0);
          NiControllerSequence *first =
              manager->m_kSequenceArray.m_pBase[0];
          first->Activate(0, false, 1, 0, 0, false);
          first->m_fOffset = -FLT_MAX;
          UpdateData.Set(first->m_fBeginKeyTime, 1);
          arNodeForAnim.Update(UpdateData);
        }
        manager->DeactivateAll(0);
        manager->m_uFlags &= ~8;
        if (IsAnimated())
          TESObjectCELL::QueueAnimatedRefOperation(this, false);
      } else {
        float time = 0;
        if (idle && !idle->m_eCycleType) {
          idle->Activate(0, false, 1, 0, 0, false);
          idle->m_fOffset = -FLT_MAX;
          time = idle->m_fBeginKeyTime;
        }
        if (special) {
          special->Activate(0, false, 1, 0, 0, false);
          special->m_fOffset = -FLT_MAX;
          time = special->m_fBeginKeyTime;
        }
        if (GetRandomAnim())
          time += (BSRandom::UnsignedInt(~0u) % 1000) * 0.01f;
        UpdateData.Set(fCellAppTime + time, 1);
        arNodeForAnim.Update(UpdateData);
      }
    } else {
      UpdateData.Set(0, 0x200);
      arNodeForAnim.Update(UpdateData);
    }
  } else {
    UpdateData.Set(0, 0x200);
    arNodeForAnim.Update(UpdateData);
  }
  return success;
}
