#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSStaticStringT.h"
#include "types/BGSKeyword.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"
#include "types/BGSEquipSlot.h"

class BGSPrimitiveBox;
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *) throw();
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRefChild(BGSKeyword *, TESObjectREFR *);
  long refCount;
  void release() {
    if (!_InterlockedDecrement(&refCount)) {
      ExtraDataList_dtor(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {
public:
  BSPointerHandle() {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long remaining = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESBoundObject : public TESForm {};
class BGSAcousticSpace : public TESBoundObject {};
class TESObjectCELL;
class TESWorldSpace;
class BGSLocation;
class TESTopicInfo;
class TESPackage;
class BGSScene;
class DialogueResponse;
class BGSOutfit;
class MagicCaster;
class MagicTarget;
class TESActorBase;
class BSFaceGenNiNode;
class NiAVObject;
class TESModel;
class TESRace;
class NiTransform;
class BGSInventoryItem {
public:
  struct Stack;
};
enum class BIPED_OBJECT : int;
enum class RESET_3D_FLAGS : unsigned int;
enum class ITEM_REMOVE_REASON : int;
enum class IO_TASK_PRIORITY : int;
namespace MagicSystem {
enum class CastingSource : int;
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Ref = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template <class T> class BSScrapArray;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct RemoveItemData;
  struct TrapEntry;
  struct TargetEntry;
  struct TrapData;
  char referenceInterfaces[0x88];
  TESObjectCELL *pParentCell;
  NiPoint3 angle;
  char locationAndLoadedData[0x34];
  ExtraDataList *extraList;
  NiPoint3 &GetObjectCenter(NiPoint3 &) const;
  TESWorldSpace *GetWorldSpace() const;
  void SetLinkedRef(TESObjectREFR *, BGSKeyword *);
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned int a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned int *a_crcs,
                                          unsigned int a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *a_actorCause);
  virtual ActorCause *GetActorCause() const;
  virtual float GetActorWidthOrRefDiameter() const;
  virtual float GetActorHeightOrRefBound() const;
  virtual NiPoint3 GetStartingAngle();
  virtual NiPoint3 GetStartingLocation();
  virtual void SetStartingPosition(const NiPoint3 &a_position);
  virtual void UpdateRefLight(float a_delta);
  virtual ObjectRefHandle RemoveItem(RemoveItemData &a_data);
  virtual void AddWornOutfitImpl(BGSOutfit *a_outfit, bool a_queueItem);
  virtual bool AddWornItem(TESBoundObject *a_object,
                           BSTSmartPointer<ExtraDataList> a_extra, int a_number,
                           bool a_forceEquip, BGSEquipIndex a_equipIndex);
  virtual void DoTrap(TrapEntry *a_trap, TargetEntry *a_target);
  virtual void DoTrap(TrapData &a_trapData);
  virtual void SetEquipStateLocked(TESBoundObject *a_object, bool a_lock);
  virtual void SendContainerChangedEvent(const TESObjectREFR *a_oldContainer,
                                         const TESObjectREFR *apNewContainer,
                                         const TESBoundObject *a_baseObject,
                                         int a_count,
                                         unsigned int a_referenceFormID,
                                         unsigned short a_uniqueID) const;
  virtual void UnequipArmorFromSlot(BIPED_OBJECT a_bipedObject,
                                    bool a_markAsReequippable);
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject(const BGSObjectInstance &a_object,
                                    const BGSEquipSlot *a_equipSlot);
  virtual void Set3DUpdateFlag(RESET_3D_FLAGS a_flag);
  virtual void ClearAll3DUpdateFlags();
  virtual float AdjustItemWeight(TESBoundObject &a_object,
                                 const BGSInventoryItem::Stack &a_stack,
                                 float a_weight,
                                 bool *a_shouldModifyWholeStackOut);
  virtual void AddObjectToContainer(TESBoundObject *a_obj,
                                    BSTSmartPointer<ExtraDataList> a_extra,
                                    int a_count, TESObjectREFR *a_oldContainer,
                                    ITEM_REMOVE_REASON a_reason);
  virtual NiPoint3 GetLookingAtLocation() const;
  virtual MagicCaster *GetMagicCaster(MagicSystem::CastingSource a_source);
  virtual MagicTarget *GetMagicTarget();
  virtual bool IsChild() const;
  virtual TESActorBase *GetTemplateActorBase();
  virtual void SetTemplateActorBase(TESActorBase *);
  virtual BSFaceGenNiNode *GetFaceNodeSkinned();
  virtual BSFaceGenNiNode *GetFaceNode();
  virtual bool ClampToGround();
  virtual bool DetachHavok(NiAVObject *a_obj3D);
  virtual void InitHavok();
  virtual NiAVObject *Load3D(bool a_backgroundLoading);
  virtual void Release3DRelatedData();
  virtual void Set3D(NiAVObject *a_object, bool a_queue3DTasks);
  virtual bool ShouldBackgroundClone() const;
  virtual bool IsReadyForAttach(const IO_TASK_PRIORITY &a_priority) const;
  virtual NiAVObject *Get3D() const;
  virtual NiAVObject *Get3D(bool a_firstPerson) const;
  virtual NiAVObject *GetFullyLoaded3D() const;
  virtual bool Is3rdPersonVisible() const;
  virtual bool PopulateGraphProjectsToLoad(
      const NiAVObject *a_obj3D,
      BSScrapArray<BSStaticStringT<260>> &a_projectFilenames) const;
  virtual TESModel *GetTESModel() const;
  virtual TESRace *GetVisualsRace() const;
  virtual void GetPhysicsTransform(NiTransform &a_outTransform) const;
  virtual NiPoint3 GetBoundMin() const;
  virtual NiPoint3 GetBoundMax() const;
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
            iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
class INSTANCE_FILTER;
class BGSObjectInstanceExtra;
struct NEW_REFR_DATA {
  NEW_REFR_DATA(const NiPoint3 &arLocation, const NiPoint3 &arDirection,
                TESBoundObject *apObject, TESObjectCELL *apInterior,
                TESWorldSpace *apWorld, BGSPrimitiveBox *primitive)
      : location(arLocation.x, arLocation.y, arLocation.z),
        direction(arDirection.x, arDirection.y, arDirection.z),
        object(apObject), interior(apInterior), world(apWorld), reference(0),
        addPrimitive(primitive), additionalData(0), instanceFilter(0),
        modExtra(0), maxLevel(0), forcePersist(false),
        clearStillLoadingFlag(true), initializeScripts(true),
        initiallyDisabled(false) {}
  virtual void HandlePre3D(TESObjectREFR *) {}
  NiPoint3 location, direction;
  TESBoundObject *object;
  TESObjectCELL *interior;
  TESWorldSpace *world;
  TESObjectREFR *reference;
  BGSPrimitiveBox *addPrimitive;
  void *additionalData;
  struct ExtraOwner {
    ExtraDataList *ptr;
    ExtraOwner() : ptr(0) {}
    ~ExtraOwner() {
      if (ptr)
        ptr->release();
    }
  } extra;
  INSTANCE_FILTER* instanceFilter;
  BGSObjectInstanceExtra* modExtra;
  unsigned short maxLevel;
  bool forcePersist, clearStillLoadingFlag, initializeScripts,
      initiallyDisabled;
};
class TESDataHandler {
public:
  ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &) throw();
};

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
class NiColorA {
public:
  float r, g, b, a;
  NiColorA(float red, float green, float blue, float alpha)
      : r(red), g(green), b(blue), a(alpha) {}
};
class BGSPrimitive {
public:
  static BGSPrimitiveBox *CreateBox(const NiPoint3 &, const NiColorA &);
};
extern TESForm *WorkshopAcousticSpaceKeyword_DO_pForm, *WorkshopAcousticSpace_DO_pForm;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
namespace SoundUtils {
void EnableAcousticSpaceForRef(TESObjectREFR &);
void PlaceAcousticSpaceAtRef(TESObjectREFR &);
} // namespace SoundUtils
// src: PC_PDB_2019 0x1402040e0
void SoundUtils::PlaceAcousticSpaceAtRef(TESObjectREFR &arRef) {
  BGSKeyword *keyword = WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->cFormType == 4
                            ? static_cast<BGSKeyword *>(WorkshopAcousticSpaceKeyword_DO_pForm)
                            : 0;
  BGSAcousticSpace *space = WorkshopAcousticSpace_DO_pForm && WorkshopAcousticSpace_DO_pForm->cFormType == 0x13
                                ? static_cast<BGSAcousticSpace *>(WorkshopAcousticSpace_DO_pForm)
                                : 0;
  if (!keyword || !space || (arRef.sInGameFormFlags & 1))
    return;
  if (arRef.extraList->GetLinkedRefChild(keyword, 0)) {
    EnableAcousticSpaceForRef(arRef);
  } else {
    NiPoint3 center;
    arRef.GetObjectCenter(center);
    NiPoint3 boundSize = arRef.GetBoundMax() - arRef.GetBoundMin();
    NiColorA color(1.0f, 0.2f, 0.9f, 0.15f);
    BGSPrimitiveBox *box = BGSPrimitive::CreateBox(boundSize, color);
    TESObjectCELL *parent = arRef.pParentCell;
    NEW_REFR_DATA refData(center, arRef.angle, space, parent,
                          arRef.GetWorldSpace(), box);

    ObjectRefHandle spaceRefHndl =
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
    NiPointer<TESObjectREFR> spspaceRef;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(spaceRefHndl,
                                                       spspaceRef);
    if (spspaceRef) {
      spspaceRef->SetLinkedRef(&arRef, keyword);
      spspaceRef->AddChange(0x40000000);
    }
  }
}
