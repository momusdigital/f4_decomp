#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPointer.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include "shared/TESDataHandler.h"
#include "types/BGSKeyword.h"
#include "types/PackageLocation.h"
#include "types/BGSListForm.h"
#include "enums/ITEM_REMOVE_REASON.h"

class TESNPC : public TESForm {};
class PackageTarget;
class ProcessLists;
class TESPackage;
class MagicItem : public TESForm {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

// The shared reference and actor layouts stop at the form virtuals.
// These calls use slots 192 and 254 of the primary table.
#define DECLARE_SLOT(n) virtual void slot##n();
#define DECLARE_TEN(prefix) DECLARE_SLOT(prefix##0) DECLARE_SLOT(prefix##1) DECLARE_SLOT(prefix##2) DECLARE_SLOT(prefix##3) DECLARE_SLOT(prefix##4) DECLARE_SLOT(prefix##5) DECLARE_SLOT(prefix##6) DECLARE_SLOT(prefix##7) DECLARE_SLOT(prefix##8) DECLARE_SLOT(prefix##9)

template<class Base> class ReferenceVirtuals : public Base {
public:
    DECLARE_SLOT(74) DECLARE_SLOT(75) DECLARE_SLOT(76) DECLARE_SLOT(77) DECLARE_SLOT(78) DECLARE_SLOT(79)
    DECLARE_TEN(8) DECLARE_TEN(9) DECLARE_TEN(10) DECLARE_TEN(11) DECLARE_TEN(12) DECLARE_TEN(13)
    DECLARE_TEN(14) DECLARE_TEN(15) DECLARE_TEN(16) DECLARE_TEN(17) DECLARE_TEN(18)
    DECLARE_SLOT(190) DECLARE_SLOT(191)
    virtual bool IsDead(bool abNotEssential) const;
};
typedef ReferenceVirtuals<TESObjectREFR> TargetReference;
class TargetActor : public ReferenceVirtuals<Actor> {
public:
    DECLARE_SLOT(193) DECLARE_SLOT(194) DECLARE_SLOT(195) DECLARE_SLOT(196)
    DECLARE_SLOT(197) DECLARE_SLOT(198) DECLARE_SLOT(199)
    DECLARE_TEN(20) DECLARE_TEN(21) DECLARE_TEN(22) DECLARE_TEN(23) DECLARE_TEN(24)
    DECLARE_SLOT(250) DECLARE_SLOT(251) DECLARE_SLOT(252) DECLARE_SLOT(253)
    virtual bool IsInCombatOrBusy() const;
};
#undef DECLARE_TEN
#undef DECLARE_SLOT

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned char cellFlags;
  bool IsInterior() const { return (cellFlags & 1) != 0; }
};

class TESPackage : public TESForm {
public:
  unsigned packFlags;
  unsigned char packType;
  char pad25[0x13];
  PackageLocation *pPackLoc;
  NiPoint3 const GetSearchLocationCoord(Actor *apActor);
};

struct ObjectstoAcquire {
  ObjectRefHandle hObject;
  char pad04[0x1c];
  int eReason;
};

typedef BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> AcquireArray;
extern void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(AcquireArray *self, bool abFreeMemory);
struct EvaluateForAcquire_Results {
  Actor *pActor;
  AIProcess* pReserved;
  int eObjectType;
  TESForm *pObject;
  TESForm *pKeyword;
  AcquireArray objects;
  EvaluateForAcquire_Results() : pActor(0), pReserved(0), eObjectType(0), pObject(0), pKeyword(0) {}
  ~EvaluateForAcquire_Results() { BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(&objects, true); }
};

struct MiddleHighProcessData {
  char pad000[0x3a4];
  ObjectRefHandle hOccupiedFurniture;
  char pad3a8[0x28];
  MagicItem *pCurrentSpell;
  char pad3d8[0xb8];
  int eAcquireObjectType;
};

class PackageTarget {
public:
  ObjectRefHandle GetTargReference() const;
};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abArg);
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern TESObjectREFR *PackageLocation_GetLocReference(PackageLocation const *self);
extern int PackageTarget_GetTargType(PackageTarget const *self);
extern bool TESPackage_GetIsCreated(TESPackage *self);
extern void TESPackage_SetNeverRun(TESPackage *self, TESObjectREFR *pref, bool abVal);
extern TESObjectREFR *TESObjectREFR_GetLinkedRef(TESObjectREFR *self, BGSKeyword *apKeyword);
extern TESForm *PackageTarget_GetTargObject(PackageTarget const *self);
extern TESForm *BGSListForm_GetItemAtFormListIndex(BGSListForm *self, unsigned int auiIndex);
extern int PackageTarget_GetTargObjectType(PackageTarget const *self);
extern void Actor_FindASpellToUse(Actor *self, int aeSpellType, bool abDualCast, void *apReason);
extern void AIProcess_BuildMultiTargetObjectList(AIProcess *self, Actor *apActor, TESObjectREFR *pref, int eType);
extern PackageLocation *TESPackage_GetPackageSearchLocation(TESPackage *self);
extern unsigned int TESPackage_GetSearchLocationRadius(TESPackage *self, Actor *apActor);
extern TESObjectCELL *TESPackage_GetSearchLocationCell(TESPackage *self, Actor *apActor);
extern void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(TESDataHandler *self, TESObjectCELL *apPoint1Cell, NiPoint3 const &aPoint1,
                          float afRadius1, NiPoint3 const &aPoint2, float afRadius2,
                          bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
extern bool TESPackage_GetAcquireRadius(TESPackage *self, Actor *apActor, float &afResult);
extern void AIProcess_EvaluateOrderAcquireList_MiddleHigh(AIProcess *self, EvaluateForAcquire_Results &arResults);
extern int TESPackage_GetInitialTargetCount(TESPackage *self);
extern bool TESPackage_GetShouldReserveTarget(TESPackage const *self);
extern void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire *> *self, ObjectstoAcquire *const &item,
                          void *apDeallocateFn, void *apArg);
extern TESForm *TESObjectREFR_GetOwner(TESObjectREFR const *self);
extern unsigned int TESObjectREFR_GetFirstFreeMarkerIndex(TESObjectREFR *self, Actor const *apActorC, bool abIgnoreReservations);

namespace AIProcessPriv {
bool EvaluateReferenceforAcquire(TESObjectREFR *apRef, __int64 aiData);
}

extern Actor *pPlayer_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fAIAcquireObjectDistance_uValue_str;

static inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
static __forceinline NiPointer<Actor> GetOwnerActor(const ActorHandle &handle) {
  NiPointer<Actor> owner;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, owner);
  return owner;
}
static inline bool IsListEmpty(const BSSimpleList<ObjectstoAcquire *> &arList) {
  return !arList.m_pkNext && !arList.m_item;
}
static inline NiPointer<TESObjectREFR> GetReference(const ObjectRefHandle &arHandle) {
  NiPointer<TESObjectREFR> spResult;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spResult);
  return spResult;
}
static inline NiPointer<TESObjectREFR> GetReference(ObjectRefHandle &arHandle) {
  NiPointer<TESObjectREFR> spResult;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arHandle, spResult);
  return spResult;
}

// AIProcess::SetTargetData receives the process first. Its shared class declares data only.
// src: PC_PDB_2019 0x140e7c120
TESObjectREFR *SetTargetData(AIProcess *self, Actor *apActor, TESPackage *apPackage,
                             PackageTarget *ptarg) {
  TESObjectREFR *pref = 0;
  if (self->pMiddleHigh && apPackage && ptarg) {
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
    TESObjectREFR *plocationRef;
    if (apPackage->packType != 2 && apPackage->pPackLoc)
      plocationRef = PackageLocation_GetLocReference(apPackage->pPackLoc);
    else
      plocationRef = apActor;
    if (PackageTarget_GetTargType(ptarg) == 0) {
      NiPointer<TESObjectREFR> spref(GetReference(ptarg->GetTargReference()));
      TESObjectREFR *ptargetRef = spref;
      if (ptargetRef && static_cast<TargetReference *>(ptargetRef)->IsDead(true) &&
          !TESPackage_GetIsCreated(apPackage))
        TESPackage_SetNeverRun(apPackage, ptargetRef, true);
      else
        pref = ptargetRef;
      return pref;
    } else if (PackageTarget_GetTargType(ptarg) == 3) {
      TESObjectREFR *plinked = TESObjectREFR_GetLinkedRef(apActor, 0);
      if (plinked && static_cast<TargetReference *>(plinked)->IsDead(true) && !TESPackage_GetIsCreated(apPackage))
        TESPackage_SetNeverRun(apPackage, plinked, true);
      else
        pref = plinked;
      return pref;
    } else {
      bool bsearched = false;
      do {
        if (IsListEmpty(self->ObjectList)) {
          TESObjectCELL *pcell = apActor->pParentCell;
          const NiPoint3 &pointA = apActor->data.Location;
          NiPoint3 pointB(pointA);
          bsearched = true;
          int etargType = PackageTarget_GetTargType(ptarg);
          EvaluateForAcquire_Results results;
          results.pActor = apActor;
          if (etargType == 1) {
            TESForm *pobject = PackageTarget_GetTargObject(ptarg);
            if (pobject->cFormType == 0x5e) {
              if (!self->pTargetFormList) {
                self->pTargetFormList = static_cast<BGSListForm *>(pobject);
                self->sFormListNumb = 0;
              } else {
                ++self->sFormListNumb;
              }
              TESForm *pitem = BGSListForm_GetItemAtFormListIndex(self->pTargetFormList, self->sFormListNumb);
              results.eObjectType = 0;
              results.pObject = pitem ? pitem : results.pObject;
            } else if (pobject->cFormType == 0xe) {
              results.pKeyword = pobject;
              results.eObjectType = 0x19;
            } else if (PackageTarget_GetTargObject(ptarg) && PackageTarget_GetTargObject(ptarg)->IsBoundObject()) {
              results.pObject = PackageTarget_GetTargObject(ptarg);
              results.eObjectType = 0;
            }
          } else if (etargType == 2) {
            results.pObject = 0;
            results.eObjectType = PackageTarget_GetTargObjectType(ptarg);
            self->pMiddleHigh->eAcquireObjectType = results.eObjectType;
          }
          bool bsearch = true;
          if (!results.pObject) {
            switch (results.eObjectType) {
            case 21:
            case 22:
            case 23:
            case 24:
              Actor_FindASpellToUse(apActor, results.eObjectType, false, 0);
              self->pMiddleHigh->eAcquireObjectType = results.eObjectType;
              bsearch = false;
              break;
            case 0: {
              MagicItem *pspell = dynamic_cast<MagicItem *>(PackageTarget_GetTargObject(ptarg));
              if (pspell)
                self->pMiddleHigh->pCurrentSpell = pspell;
              bsearch = false;
              break;
            }
            case 2:
            case 11:
            case 16:
            case 17:
            case 19:
            case 20:
              if (!static_cast<TargetActor *>(apActor)->IsInCombatOrBusy()) {
                AIProcess_BuildMultiTargetObjectList(self, apActor, plocationRef, results.eObjectType);
                self->pMiddleHigh->eAcquireObjectType = results.eObjectType;
                bsearch = false;
              }
              break;
            }
          }
          if (bsearch) {
            float facquireDist = 0.0f;
            if (TESPackage_GetPackageSearchLocation(apPackage)) {
              unsigned int uiradius = TESPackage_GetSearchLocationRadius(apPackage, apActor);
              TESObjectCELL *psearchCell = TESPackage_GetSearchLocationCell(apPackage, apActor);
              if (psearchCell)
                pcell = psearchCell;
              pointB = apPackage->GetSearchLocationCoord(apActor);
              if (uiradius)
                facquireDist = static_cast<float>(uiradius);
              else if (pcell && pcell->IsInterior())
                facquireDist = FLT_MAX;
              else
                facquireDist = fAIAcquireObjectDistance_uValue_str;
              TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pcell, pointB, facquireDist, pointB, facquireDist,
                            AIProcessPriv::EvaluateReferenceforAcquire,
                            reinterpret_cast<__int64>(&results));
            } else {
              if (!self->CurrentPackage.pPackage ||
                  !TESPackage_GetAcquireRadius(self->CurrentPackage.pPackage, apActor, facquireDist))
                facquireDist = fAIAcquireObjectDistance_uValue_str;
              TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pcell, pointB, facquireDist, pointA, facquireDist,
                            AIProcessPriv::EvaluateReferenceforAcquire,
                            reinterpret_cast<__int64>(&results));
            }
            results.eObjectType = 0;
            results.pObject = 0;
            results.pKeyword = 0;
            AIProcess_EvaluateOrderAcquireList_MiddleHigh(self, results);
          }
          self->iNumberItemsActivate = TESPackage_GetInitialTargetCount(apPackage);
        }
        bool breserve = apActor != pPlayer_2 && TESPackage_GetShouldReserveTarget(apPackage);
        while (!IsListEmpty(self->ObjectList)) {
          self->pAcquireObject = self->ObjectList.m_item;
          BSSimpleList_ObjectstoAcquire_Remove(&self->ObjectList, self->pAcquireObject, 0, 0);
          NiPointer<TESObjectREFR> spacquireReference;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pAcquireObject->hObject, spacquireReference);
          if (spacquireReference && self->pAcquireObject->eReason == IRR_DROPPING) {
            Actor *pactor = AsActor(spacquireReference);
            if (!pactor) {
              TESForm *powner = TESObjectREFR_GetOwner(spacquireReference);
              if (!powner || powner->cFormType != 0x2d)
                continue;
              NiPointer<Actor> spowner =
                  GetOwnerActor(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(static_cast<TESNPC *>(powner), false));
              spacquireReference = spowner;
            }
          }
          bool boccupied = breserve && spacquireReference &&
                           GetReference(self->pMiddleHigh->hOccupiedFurniture) != spacquireReference;
          if (!boccupied || !breserve || !spacquireReference || sptarget == spacquireReference ||
              static_cast<int>(TESObjectREFR_GetFirstFreeMarkerIndex(spacquireReference, apActor, false)) >= 0)
            return spacquireReference;
        }
      } while (!sptarget && !bsearched);
    }
  }
  return 0;
}
