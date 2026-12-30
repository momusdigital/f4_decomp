#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "NiPointer.h"
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "shared/BGSEquipIndex.h"
#include "MagicTarget.h"
#include "shared/TESModel.h"
#include "NiObjectNET.h"
#include "shared/ProcessLists.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSLocation.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// GetSmartPointer clears an invalid handle before releasing the reference.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut =
        static_cast<TESObjectREFR *>(entry.spPointer.operator->());
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != 0;
}

class NiAVObject;
class TESTopicInfo;
class TESPackage;
class DialogueResponse;
class BGSScene;
class BGSOutfit;
class ExtraDataList;
class TrapData;
class TESBoundObject;
class BGSObjectInstance;
class MagicCaster;
class TESActorBase;
class BSFaceGenNiNode;
enum BIPED_OBJECT : int { BIPED_OBJECT_QUIVER = 40 };
enum IO_TASK_PRIORITY : int;
enum ITEM_REMOVE_REASON : int;
namespace MagicSystem {
enum CastingSource : int;
}
class BGSInventoryItem {
public:
  struct Stack;
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>
    BipedPointer;
// The shared reference class omits the virtual methods through Get3D.
class PlayerCharacter : public TESObjectREFR {
public:
  bool Is1stPersonBiped(const BipedPointer &);
  struct RemoveItemData;
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
  virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo *);
  virtual void AddDynamicIdleCRC(unsigned int);
  virtual void GetPreviousDynamicIdleCRCS(unsigned int *, unsigned int) const;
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
  virtual NiPoint3 GetStartingLocation();
  virtual void unresolved_vfunc_106();
  virtual void SetStartingPosition(NiPoint3 const &);
  virtual void UpdateRefLight(float);
  virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
  RemoveItem(RemoveItemData &);
  virtual void AddWornOutfitImpl(BGSOutfit *, bool);
  virtual bool
  AddWornItem(TESBoundObject *,
              BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
              int, bool, BGSEquipIndex);
  virtual void DoTrap(TrapData &);
  virtual void unresolved_vfunc_113();
  virtual void SetEquipStateLocked(TESBoundObject *, bool);
  virtual void SendContainerChangedEvent(TESObjectREFR const *,
                                         TESObjectREFR const *,
                                         TESBoundObject const *, int,
                                         unsigned int, unsigned short) const;
  virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject(BGSObjectInstance const &,
                                    BGSEquipSlot const *);
  virtual void ClearAll3DUpdateFlags();
  virtual void unresolved_vfunc_120();
  virtual float AdjustItemWeight(TESBoundObject &,
                                 BGSInventoryItem::Stack const &, float,
                                 bool *);
  virtual void AddObjecttoContainer(
      TESBoundObject *,
      BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int,
      TESObjectREFR *, ITEM_REMOVE_REASON);
  virtual NiPoint3 GetLookingAtLocation() const;
  virtual MagicCaster *GetMagicCaster(MagicSystem::CastingSource);
  virtual MagicTarget *GetMagicTarget();
  virtual bool IsChild() const;
  virtual TESActorBase *GetTemplateActorBase();
  virtual void SetTemplateActorBase(TESActorBase *);
  virtual BSFaceGenNiNode *GetFaceNodeSkinned();
  virtual void unresolved_vfunc_130();
  virtual bool ClampToGround();
  virtual bool DetachHavok(NiAVObject *);
  virtual void InitHavok();
  virtual NiAVObject *Load3D(bool);
  virtual void Release3DRelatedData();
  virtual void Set3D(NiAVObject *, bool);
  virtual bool ShouldBackgroundClone() const;
  virtual bool IsReadyForAttach(IO_TASK_PRIORITY const &) const;
  virtual NiAVObject *Get3D(bool) const;
};
class TESAmmo : public TESForm {
public:
  enum { FormType = 0x2c };
};
class TBO_InstanceData;
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
class NiAVObject : public NiObjectNET {};
struct BIPOBJECT {
  BGSObjectInstance Parent;
  class BGSObjectInstanceExtra *pModExtra;
  class TESObjectARMA *pArmorAddon;
  TESModel *pPart;
  class BGSTextureSet *pSkinTexture;
  NiPointer<NiAVObject> spPartClone;
  struct HandleListHead {
    class HandleListEntry *pHead;
  } HandleList;
  class WeaponAnimationGraphManagerHolder *spObjectGraphManager;
  NiPointer<class ModelReferenceEffect> spHitEffect;
  bool bSkinned;
};
class BipedAnim;
template <>
NiPointer<NiAVObject> &NiPointer<NiAVObject>::operator=(NiAVObject *);
class BipedAnim : public BSIntrusiveRefCounted {
public:
  class NiNode *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  Handle hActorRef;
  static NiAVObject *LoadAndAttachAddOn(TESModel *, BIPED_OBJECT,
                                        TESObjectREFR *, BipedPointer &,
                                        NiAVObject *);
  void SetBipedAmmo(TESAmmo *);
  void AttachBipedAmmo(TESAmmo *);
  ~BipedAnim();
  void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
// SuspendReferenceTempEffects takes an indirect copy of the handle.
extern void ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(ProcessLists *, const Handle &);
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern NiPointer<PlayerCharacter> pPlayer_2;
extern const char str_Quiver_s_08X[];
extern int BSsprintf(char *, size_t, const char *, ...);
// SetName takes the clone first and a temporary interned string second.
extern void NiObjectNET_SetName_2(NiObjectNET *, BSFixedString &&);

// src: PC_PDB_2019 0x1401c0a90
void BipedAnim::AttachBipedAmmo(TESAmmo *apAmmo) {
  if (!apAmmo || apAmmo->cFormType != TESAmmo::FormType)
    return;
  NiPointer<TESObjectREFR> spactorRef;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hActorRef, spactorRef);
  BIPOBJECT &part = object[BIPED_OBJECT_QUIVER];
  const BIPOBJECT &buffered = bufferedObjects[BIPED_OBJECT_QUIVER];
  if (part.pPart && buffered.spPartClone && part.pPart == buffered.pPart &&
      buffered.Parent.pObject == part.Parent.pObject &&
      buffered.Parent.spInstanceData == part.Parent.spInstanceData)
    return;
  SetBipedAmmo(apAmmo);
  if (part.pPart) {
    BipedPointer spthis = {this};
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
    ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(BSTSingletonSDMBase_pinstanceS_ProcessLists, Handle(hActorRef));
    TESObjectREFR *reference = spactorRef;
    const NiPointer<PlayerCharacter> &player = pPlayer_2;
    if (reference == player) {
      part.spPartClone =
          LoadAndAttachAddOn(part.pPart, BIPED_OBJECT_QUIVER, reference, spthis,
                             player->Get3D(player->Is1stPersonBiped(spthis)));
    } else {
      part.spPartClone = LoadAndAttachAddOn(part.pPart, BIPED_OBJECT_QUIVER,
                                            reference, spthis, nullptr);
    }
    if (part.spPartClone) {
      char newName[260];
      unsigned formID = part.Parent.pObject->iFormID;
      BSsprintf(newName, sizeof(newName), str_Quiver_s_08X,
                part.Parent.pObject->GetFormEditorID(), formID);
      NiAVObject *clone = part.spPartClone;
      NiObjectNET_SetName_2(clone, BSFixedString(newName));
    }
    BipedAnim *biped = spthis.pPtr;
    if (biped && !biped->DecRef())
      delete biped;
  }
}
