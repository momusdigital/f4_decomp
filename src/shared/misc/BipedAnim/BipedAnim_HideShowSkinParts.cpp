#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "types/BSGeometrySegmentData.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TESModel.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
template <class T> class NiPointer {
public:
  NiPointer() : ptr(nullptr) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    if (ptr != object) {
      T *old = ptr;
      if (object)
        object->IncRefCount();
      ptr = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *ptr;
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Both lookup arguments are mutable references so a stale handle can be
// cleared.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.ptr);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.ptr != nullptr;
}

enum BIPED_OBJECT { BIPED_NONE = -1 };


class BSTriShape {
public:
  struct Dispatch {
    void *preceding[59];
    BSGeometrySegmentData *(*GetSegmentData)(BSTriShape *);
  } *dispatch;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
  virtual bool FillsBipedSlot(BIPED_OBJECT) const;
};

class TESRace {
public:
  char raceComponents[0x68];
  BGSBipedObjectForm firstPersonSlots;
  char raceData[0x1b4 - 0x70];
  BIPED_OBJECT eHairObject, eBeardObject;
};

class TESBoundObject : public TESForm {};

class TESNPC : public TESBoundObject {
public:
  char actorBaseComponents[0x1b8 - sizeof(TESBoundObject)];
  TESRace *pRace;
};

class ExtraDismemberedLimbs {
public:
  char extraData[0x1a];
  unsigned short dismembered;
};


class TESObjectARMA : public TESForm {};

struct BIPOBJECT {
  TESForm *parentObject;
  TBO_InstanceData* instanceData;
  BGSObjectInstanceExtra* pModExtra;
  TESObjectARMA *pArmorAddon;
  TESModel *pPart;
  char remaining[0x30];
};

class BipedAnim : public BSIntrusiveRefCounted {
public:
  class NiNode *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  ObjectRefHandle hActorRef;
  void HideHeadExtraGeometry(BIPED_OBJECT);
  void HideShowSkinParts(BSTriShape *, BIPED_OBJECT, bool);
};

// GetPipboyObject takes the resolved reference as its only argument.
extern BIPED_OBJECT TESObjectREFR_GetPipboyObject(TESObjectREFR *self);
// The count call receives segment data and returns an unsigned loop bound.
extern unsigned BSGeometrySegmentData_GetNumSegments(BSGeometrySegmentData *segments);
// The lookup takes the actor's extra data list and returns the limb flags.
extern ExtraDismemberedLimbs *ExtraDataList_GetDismembermentExtra(ExtraDataList *self);
// The limb query receives the actor and the low byte of the segment index.
extern bool Actor_IsSkinnedToDismemberedLimb(Actor *self, unsigned char segment);

// src: PC_PDB_2019 0x1401c3530
void BipedAnim::HideShowSkinParts(BSTriShape *apTri, BIPED_OBJECT aeBipedObject,
                                  bool abFirstPerson) {
  if (!apTri)
    return;
  BSGeometrySegmentData *segments = apTri->dispatch->GetSegmentData(apTri);
  NiPointer<TESObjectREFR> spactorRef;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hActorRef, spactorRef);
  TESObjectREFR *ref = spactorRef.ptr;
  TESRace *race = 0;
  BIPED_OBJECT pipboy = BIPED_NONE;
  bool hasPipboy = false;
  if (ref) {
    race = static_cast<TESNPC *>(ref->data.pObjectReference)->pRace;
    pipboy = TESObjectREFR_GetPipboyObject(ref);
    if (pipboy != BIPED_NONE &&
        object[pipboy].pArmorAddon != object[pipboy].parentObject)
      hasPipboy = true;
  }

  if (segments) {
    for (unsigned i = 0; i < BSGeometrySegmentData_GetNumSegments(segments); ++i) {
      unsigned count = segments->GetSubSegmentCount(i);
      for (unsigned j = 0; j < count; ++j) {
        unsigned user = segments->GetUserIndex(i, j);
        unsigned slot = user - 30;
        if (slot <= 31) {
          bool visible = false;
          if (pipboy != BIPED_NONE && user == unsigned(pipboy + 30))
            visible = !hasPipboy;
          else if (abFirstPerson && race &&
                   !race->firstPersonSlots.FillsBipedSlot(
                       BIPED_OBJECT(int(user) - 30)))
            visible = false;
          else if (user == unsigned(aeBipedObject + 30))
            visible = true;
          else if (object[slot].pPart && object[aeBipedObject].pPart) {
            const char *equippedModel = object[aeBipedObject].pPart->GetModel();
            if (!_stricmp(object[slot].pPart->GetModel(), equippedModel))
              visible = true;
          }

          Actor *actor = 0;
          if (ref)
            actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
          ExtraDismemberedLimbs *limbs =
              actor ? ExtraDataList_GetDismembermentExtra(actor->spExtraList.pPtr) : 0;
          bool dismembered = false;
          if (limbs)
            dismembered = limbs->dismembered != 0;
          if (visible && dismembered &&
              Actor_IsSkinnedToDismemberedLimb(actor, static_cast<unsigned char>(i)))
            visible = false;
          segments->SetSegmentDisableCount(i, j, 0);
          if (visible)
            segments->EnableSegment(i, j, false);
          else
            segments->DisableSegment(i, j, false);
        } else if (user >= 100 && user <= 102) {
          segments->SetSegmentDisableCount(i, j, 0);
          segments->DisableSegment(i, j, false);
        }
      }

      if (pipboy != BIPED_NONE) {
        unsigned sub = segments->GetSubSegmentIndex(i, pipboy + 130);
        if (sub != 255) {
          segments->SetSegmentDisableCount(i, sub, 0);
          if (hasPipboy)
            segments->EnableSegment(i, sub, false);
          else
            segments->DisableSegment(i, sub, false);
        }
      }
    }
  }

  if (race && (race->eHairObject == aeBipedObject ||
               race->eBeardObject == aeBipedObject)) {
    for (int i = 0; i < 32; ++i)
      if (i != aeBipedObject &&
          object[i].pArmorAddon == object[aeBipedObject].pArmorAddon)
        HideHeadExtraGeometry(BIPED_OBJECT(i));
  }
}
