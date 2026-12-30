#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <math.h>
#include "types/BGSObjectInstanceExtra.h"

class NiNode;
class TESModel;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;

struct NiRTTI {
  const char *pName;
  const NiRTTI *pBaseRTTI;
};
extern const NiRTTI NiStringExtraData_ms_RTTI;

class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  __forceinline bool IsKindOf(const NiRTTI *apRTTI) const {
    for (const NiRTTI *pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI) {
      if (pRTTI == apRTTI)
        return true;
    }
    return false;
  }
  virtual void ObjectSlot003();
  virtual void ObjectSlot004();
  virtual void ObjectSlot005();
  virtual void ObjectSlot006();
  virtual void ObjectSlot007();
  virtual void ObjectSlot008();
  virtual void ObjectSlot009();
  virtual void ObjectSlot010();
  virtual void ObjectSlot011();
  virtual void ObjectSlot012();
  virtual void ObjectSlot013();
  virtual void ObjectSlot014();
  virtual void ObjectSlot015();
  virtual void ObjectSlot016();
  virtual void ObjectSlot017();
  virtual void ObjectSlot018();
  virtual void ObjectSlot019();
  virtual void ObjectSlot020();
  virtual void ObjectSlot021();
  virtual void ObjectSlot022();
  virtual void ObjectSlot023();
  virtual void ObjectSlot024();
  virtual void ObjectSlot025();
  virtual void ObjectSlot026();
  virtual void ObjectSlot027();
  virtual void ObjectSlot028();
  virtual void ObjectSlot029();
  virtual void ObjectSlot030();
  virtual void ObjectSlot031();
  virtual void ObjectSlot032();
  virtual void ObjectSlot033();
  virtual void ObjectSlot034();
  virtual void ObjectSlot035();
  virtual void ObjectSlot036();
  virtual void ObjectSlot037();
  virtual void ObjectSlot038();
  virtual void ObjectSlot039();
};
class NiExtraData : public NiObject {};
class NiStringExtraData : public NiExtraData {
public:
  static __forceinline NiStringExtraData *DynamicCast(NiExtraData *apObject) {
    return apObject->IsKindOf(&NiStringExtraData_ms_RTTI) ? static_cast<NiStringExtraData *>(apObject) : 0;
  }
  BSFixedString name;
  BSFixedString value;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      if (apObject)
        apObject->IncRefCount();
      T *pOld = m_pObject;
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  bool operator!=(const NiPointer &aRhs) const { return m_pObject != aRhs.m_pObject; }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class NiObjectNET : public NiObject {
public:
  NiExtraData *GetExtraData(const BSFixedString &kKey) const;
  char netData[0x18];
};
class NiAVObject : public NiObjectNET {
public:
  virtual void AVObjectSlot040();
  virtual void AVObjectSlot041();
  virtual void AVObjectSlot042();
  virtual void AVObjectSlot043();
  virtual void AVObjectSlot044();
  virtual void SetAppCulled(bool abCulled);
  virtual void AVObjectSlot046();
  virtual void AVObjectSlot047();
  virtual void AVObjectSlot048();
  virtual void AVObjectSlot049();
  virtual void AVObjectSlot050();
  virtual void AVObjectSlot051();
  virtual void AVObjectSlot052();
  virtual void AVObjectSlot053();
  virtual void AVObjectSlot054();
  virtual void AVObjectSlot055();
  virtual void AVObjectSlot056();
  virtual void AVObjectSlot057();
  NiNode *GetParent() const { return m_pParent; }
  NiNode *m_pParent;
  char transform[0x6c - 0x30];
  float fLocalScale;
  char avData[0x120 - 0x70];
};
template <class T> class NiTNewInterface {};
template <class T, class TAlloc> class NiTArray {
public:
  virtual ~NiTArray();
  void Compact();
  void UpdateSize() {
    while (m_usSize > 0) {
      if (m_pBase[m_usSize - 1] != T(0))
        break;
      m_usSize--;
    }
  }
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
};
class NiNode : public NiAVObject {
public:
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  virtual void NodeSlot059();
  virtual void NodeSlot060();
  virtual void DetachChild(NiAVObject *apChild);
  NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > children;
};
class BSFlattenedBoneTree : public NiNode {
public:
  NiNode *GetOrCreateBoneNode(int aiBone, bool &arDefer);
};
class BSFlattenedBoneRef {
public:
  BSFlattenedBoneRef() : iBone(-1) {}
  NiAVObject *GetNode() const {
    NiAVObject *pNode = spTree;
    if (iBone >= 0 && spTree) {
      bool bDefer = false;
      pNode = spTree->GetOrCreateBoneNode(iBone, bDefer);
    }
    return pNode;
  }
  NiPointer<BSFlattenedBoneTree> spTree;
  int iBone;
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The resolver takes the handle and output by reference. Keep the object adjustment in the downcast.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    auto &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    TESObjectREFR *pNew = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    TESObjectREFR *pOld = spSmartPointerOut.m_pObject;
    if (pOld != pNew) {
      if (pNew) pNew->IncRefCount();
      spSmartPointerOut.m_pObject = pNew;
      if (pOld) pOld->DecRefCount();
    }
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class RefSmartPointer : public NiPointer<TESObjectREFR> {
public:
  RefSmartPointer() {
    ObjectRefHandle handle;
    handle.iBits = BSUntypedPointerHandle_21_5_hNull;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
  }
  RefSmartPointer(const ObjectRefHandle &aHandle) {
    ObjectRefHandle rHandle = aHandle;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(rHandle, *this);
  }
  RefSmartPointer &operator=(const ObjectRefHandle &aHandle) {
    ObjectRefHandle rHandle = aHandle;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(rHandle, *this);
    return *this;
  }
};
class TESRace {
public:
  char raceData[0x1d8];
  unsigned int uiFlags2;
};
class PlayerCharacter : public Actor {
public:
  virtual void RefSlot074();
  virtual void RefSlot075();
  virtual void RefSlot076();
  virtual void RefSlot077();
  virtual void RefSlot078();
  virtual void RefSlot079();
  virtual void RefSlot080();
  virtual void RefSlot081();
  virtual void RefSlot082();
  virtual void RefSlot083();
  virtual void RefSlot084();
  virtual void RefSlot085();
  virtual void RefSlot086();
  virtual void RefSlot087();
  virtual void RefSlot088();
  virtual void RefSlot089();
  virtual void RefSlot090();
  virtual void RefSlot091();
  virtual void RefSlot092();
  virtual void RefSlot093();
  virtual void RefSlot094();
  virtual void RefSlot095();
  virtual void RefSlot096();
  virtual void RefSlot097();
  virtual void RefSlot098();
  virtual void RefSlot099();
  virtual void RefSlot100();
  virtual void RefSlot101();
  virtual void RefSlot102();
  virtual void RefSlot103();
  virtual void RefSlot104();
  virtual void RefSlot105();
  virtual void RefSlot106();
  virtual void RefSlot107();
  virtual void RefSlot108();
  virtual void RefSlot109();
  virtual void RefSlot110();
  virtual void RefSlot111();
  virtual void RefSlot112();
  virtual void RefSlot113();
  virtual void RefSlot114();
  virtual void RefSlot115();
  virtual void RefSlot116();
  virtual void RefSlot117();
  virtual void RefSlot118();
  virtual void RefSlot119();
  virtual void RefSlot120();
  virtual void RefSlot121();
  virtual void RefSlot122();
  virtual void RefSlot123();
  virtual void RefSlot124();
  virtual void RefSlot125();
  virtual void RefSlot126();
  virtual void RefSlot127();
  virtual void RefSlot128();
  virtual void RefSlot129();
  virtual void RefSlot130();
  virtual void RefSlot131();
  virtual void RefSlot132();
  virtual void RefSlot133();
  virtual void RefSlot134();
  virtual void RefSlot135();
  virtual void RefSlot136();
  virtual void RefSlot137();
  virtual void RefSlot138();
  virtual NiAVObject *Get3D(bool abFirstPerson) const;
  virtual void RefSlot140();
  virtual void RefSlot141();
  virtual void RefSlot142();
  virtual void RefSlot143();
  virtual void RefSlot144();
  virtual void RefSlot145();
  virtual void RefSlot146();
  virtual void RefSlot147();
  virtual void RefSlot148();
  virtual void RefSlot149();
  virtual void RefSlot150();
  virtual void RefSlot151();
  virtual void RefSlot152();
  virtual void RefSlot153();
  virtual void RefSlot154();
  virtual void RefSlot155();
  virtual void RefSlot156();
  virtual void RefSlot157();
  virtual void RefSlot158();
  virtual void RefSlot159();
  virtual void RefSlot160();
  virtual const BipedPointer &GetBiped(bool abFirstPerson) const;
};
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;

class TESModel {
public:
  void *vftable;
  BSFixedString cModel;
};
class TESObjectWEAP : public TESForm {
public:
  char weaponData[0x2cf - 0x20];
  signed char cAnimationType;
};
class TBO_InstanceData;
class TESObjectARMA;
struct BIPOBJECT {
  TESForm *pParent;
  TBO_InstanceData* pInstanceData;
  BGSObjectInstanceExtra* pModExtra;
  TESObjectARMA* pArmorAddon;
  TESModel *pPart;
  char tail[0x58 - 0x28];
};
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };
struct ExtraDataFinder {
  NiExtraData **ppResult;
};
struct Unculler {
  NiAVObject *pRoot;
};
class NiCamera;
class NiUpdateData {
public:
  NiUpdateData(float afTime, unsigned auiFlags)
      : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
};

enum WEAPON_TYPE {};
extern const BSFixedString &WeaponUtils_GetWeaponBoneName(WEAPON_TYPE aeType);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer);
extern BIPED_OBJECT TESObjectREFR_GetShieldObject(TESObjectREFR *self);
extern bool BSFlattenedBoneTree_GetBoneByName(NiAVObject *apRoot, const BSFixedString &arName, BSFlattenedBoneRef &arOutRef);
extern void Unculler_operator_call(const Unculler *self, NiAVObject *apParent);
extern bool AIProcess_GetShouldWeaponsBeCulled(AIProcess const *self);
extern BIPED_OBJECT TESObjectREFR_GetPipboyObject(TESObjectREFR *self);
extern bool bhkWorld_KillHavok(NiAVObject *apObject, bool abForce);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern bool bhkWorld_EnableCollision(NiAVObject *apObject, bool abEnable, bool abRecurse, bool abForce);
extern int BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(NiAVObject *apAVObject, const ExtraDataFinder &visitor);
extern void BipedAnim_InitHavok(BipedPointer &apBiped, BIPED_OBJECT aeBipedObject, NiAVObject *ap3d);
extern BSFixedString FixedStrings_strWeapon;
extern BSFixedString FixedStrings_strWeaponLeft;
extern BSFixedString FixedStrings_strScb;
extern BSFixedString FixedStrings_strBackpack;
extern unsigned __int64 appTimer_uiLastTime;

static inline void UncullParents(NiAVObject *apObject, NiAVObject *apRoot) {
  if (apObject) {
    Unculler uc = {apRoot};
    if (apObject != apRoot) {
      apObject->SetAppCulled(false);
      Unculler_operator_call(&uc, apObject->GetParent());
    }
  }
}
static inline NiExtraData *FindParentExtraData(NiAVObject *apObject) {
  NiExtraData *pResult = 0;
  ExtraDataFinder finder = {&pResult};
  BSVisit_TraverseScenegraphAVObjects_lambda_170789d2(apObject, finder);
  return pResult;
}

class BipedAnim : public BSIntrusiveRefCounted {
public:
  static void AttachToParent(NiNode *apSkeleton, NiNode *apNode, NiNode *apClonedFromNode,
                             BipedPointer &apBiped, BIPED_OBJECT aeBipedObject);
  NiNode *pRoot;
  BIPOBJECT object[44];
  BIPOBJECT bufferedObjects[44];
  ObjectRefHandle hActorRef;
};

// src: PC_PDB_2019 0x1401c26e0
void BipedAnim::AttachToParent(NiNode *apSkeleton, NiNode *apNode, NiNode *apClonedFromNode,
                               BipedPointer &apBiped, BIPED_OBJECT aeBipedObject) {
  BSFixedString parentFixedString;
  NiAVObject *pParent = 0;
  bool bFirstPerson = false;
  bool bPipboyAttached = false;
  bool bWeapon = false;
  switch (aeBipedObject) {
  case 32:
  case 33:
  case 34:
  case 35:
  case 36:
  case 37:
  case 38:
  case 39:
  case 41:
  case 42:
  case 43:
    bWeapon = true;
    break;
  }
  if (apBiped.pPtr == pPlayer_2->GetBiped(true).pPtr)
    bFirstPerson = true;

  NiExtraData *pExtra = FindParentExtraData(apClonedFromNode);
  if (!pExtra) {
    pExtra = FindParentExtraData(apNode);
    if (!pExtra && bWeapon && apBiped.pPtr) {
      TESForm *pForm = apBiped.pPtr->object[aeBipedObject].pParent;
      if (pForm && pForm->cFormType == 0x2b)
        parentFixedString = WeaponUtils_GetWeaponBoneName(static_cast<WEAPON_TYPE>(static_cast<TESObjectWEAP *>(pForm)->cAnimationType));
    }
  }

  Actor *pActor = 0;
  if (apBiped.pPtr) {
    RefSmartPointer spref(apBiped.pPtr->hActorRef);
    pActor = spref ? (spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0) : 0;
  }

  NiAVObject *pFound = 0;
  if (aeBipedObject == 32 && apBiped.pPtr->object[aeBipedObject].pParent &&
      apBiped.pPtr->object[aeBipedObject].pParent->cFormType == 0x22) {
    pFound = BSUtilities_GetObjectByName(apSkeleton, FixedStrings_strWeapon, true, true);
  } else if (pActor) {
    if (aeBipedObject != BIPED_OBJECT_NONE && aeBipedObject == TESObjectREFR_GetShieldObject(pActor) && apBiped.pPtr->object[aeBipedObject].pParent &&
        apBiped.pPtr->object[aeBipedObject].pParent->cFormType == 0x2b) {
      pFound = BSUtilities_GetObjectByName(apSkeleton, FixedStrings_strWeaponLeft, true, true);
      apNode->SetAppCulled(static_cast<WEAPON_STATE>(pActor->nWeaponState) < 3);
      bPipboyAttached = true;
    } else if (aeBipedObject == 39) {
      pFound = BSUtilities_GetObjectByName(apSkeleton, FixedStrings_strWeapon, true, true);
      apNode->SetAppCulled(static_cast<WEAPON_STATE>(pActor->nWeaponState) < 3);
    }
  }
  if (!pFound) {
    if (pExtra || parentFixedString.QLength() != 0) {
      if (parentFixedString.QLength() == 0 && pExtra) {
        NiStringExtraData *pString = NiStringExtraData::DynamicCast(pExtra);
        if (pString)
          parentFixedString = pString->value;
      }
      if (parentFixedString.QLength() != 0) {
        BSFlattenedBoneRef foundBone;
        if (BSFlattenedBoneTree_GetBoneByName(apSkeleton, parentFixedString, foundBone))
          pFound = foundBone.GetNode();
        else
          pFound = BSUtilities_GetObjectByName(apSkeleton, parentFixedString, true, true);
      }
    }
  }
  if (pFound) {
    pParent = pFound;
    UncullParents(pFound, apSkeleton);
  } else if (aeBipedObject != BIPED_OBJECT_NONE) {
    if (apBiped.pPtr && apBiped.pPtr->object[aeBipedObject].pPart) {
      BIPOBJECT *pObject = &apBiped.pPtr->object[aeBipedObject];
      if (pObject && pObject->pPart && pObject->pPart->cModel.QLength() != 0 && pObject->pParent)
        pObject->pParent->GetFormEditorIDLength();
    }
  }

  float fScale = 1.0f;
  if (pParent) {
    fScale = pParent->fLocalScale;
    if (bWeapon) {
      if (!pActor || (!(static_cast<unsigned char>(pActor->pRace->uiFlags2 >> 16) & 1) &&
                      (!pActor->pCurrentProcess || AIProcess_GetShouldWeaponsBeCulled(pActor->pCurrentProcess))))
        pParent->SetAppCulled(true);
    }
    static_cast<NiNode *>(pParent)->AttachChild(apNode, true);
    if (bFirstPerson) {
      if (aeBipedObject != TESObjectREFR_GetPipboyObject(pPlayer_2))
        bhkWorld_KillHavok(apNode, true);
    } else if (aeBipedObject == TESObjectREFR_GetPipboyObject(pPlayer_2))
      bhkWorld_KillHavok(apNode, true);
    NiUpdateData updatedate(static_cast<float>(appTimer_uiLastTime), 0x200);
    NiAVObject_Update(apNode, updatedate);
    NiAVObject *pChild = BSUtilities_GetObjectByName(apNode, FixedStrings_strScb, true, true);
    if (pChild) {
      NiPointer<NiAVObject> spObject(pChild);
      if (!bFirstPerson && !bPipboyAttached) {
        static_cast<NiNode *>(pParent)->AttachChild(spObject, true);
        bhkWorld_EnableCollision(pParent, true, true, false);
      } else {
        spObject->GetParent()->DetachChild(spObject);
      }
      apNode->children.Compact();
      apNode->children.UpdateSize();
    }
  }

  NiAVObject *pAttach = BSUtilities_GetObjectByName(apNode, FixedStrings_strBackpack, true, true);
  if (pAttach) {
    if (apSkeleton == pPlayer_2->Get3D(true)) {
      pAttach->SetAppCulled(true);
    } else {
      pAttach->fLocalScale = fabsf(fScale);
      NiExtraData *pTarget = pAttach->GetExtraData(BSFixedString("UPB"));
      if (pTarget) {
        NiAVObject *pTargetNode =
            BSUtilities_GetObjectByName(apSkeleton, static_cast<NiStringExtraData *>(pTarget)->value, true, true);
        if (pTargetNode)
          static_cast<NiNode *>(pTargetNode)->AttachChild(pAttach, true);
      }
    }
  }
  if (aeBipedObject == 40)
    bhkWorld_KillHavok(apNode, true);

  RefSmartPointer spactorRef;
  spactorRef = apBiped.pPtr->hActorRef;
  if (!bFirstPerson && spactorRef.m_pObject != TESObjectREFR_pBackgroundLoadingRef)
    BipedAnim_InitHavok(apBiped, aeBipedObject, apNode);
}
