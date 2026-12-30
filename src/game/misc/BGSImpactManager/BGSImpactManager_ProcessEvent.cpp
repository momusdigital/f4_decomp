#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#define NIPOINT3A_SPECIAL_MEMBERS
#include "Actor.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSource.h"

class TESObjectCELL;
class BipedAnim {
public:
  long refCount;
  ~BipedAnim();
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
class Actor;
class NiAVObject;
struct ActorMethods {
  void *before3D[140];
  NiAVObject *(*Get3D)(Actor *);
  void *beforeBiped[20];
  BipedAnim *const &(*GetBiped)(Actor *, bool);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template<class T> class NiPointer {
public:
    T* m_pObject;
};
template<> class NiPointer<Actor> {
public:
    Actor* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    NiPointer& operator=(Actor* actor) {
        Actor* previous = m_pObject;
        if (previous != actor) {
            if (actor) actor->BSHandleRefObject::IncRefCount();
            m_pObject = actor;
            if (previous) previous->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    void Reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut) {
    const unsigned bits = handle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointerOut = static_cast<Actor*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    } else {
        smartPointerOut.Reset();
    }
    return smartPointerOut.m_pObject != 0;
}
class BGSFootstepSet;
struct FootstepArray : BSScrapArrayAllocator, BSTArrayBase {
  typedef BSTArrayIterator<BGSFootstepSet *> iterator;
  void Append(BGSFootstepSet *set) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    unsigned index = AddUninitialized(alloc, capacity, 8);
    if (index != -1)
      new (static_cast<BGSFootstepSet **>(data) + index) BGSFootstepSet *(set);
  }
};
class BGSDefaultObjectManager {
public:
  char defaultObjects[0xc8];
  BGSFootstepSet *footstepSet;
};
class BGSImpactDataSet;
class BGSSoundDescriptorForm;
class BGSImpactData : public TESForm {
public:
  char impactState[0x60];
  BGSSoundDescriptorForm* pSound2;
};
class BGSFootstep : public TESForm {
public:
  BSFixedString TagString;
  BGSImpactDataSet *pImpactSet;
  BGSImpactDataSet *GetImpactSet() const { return pImpactSet; }
};
class BGSMaterialType;
class TES;
extern TES *tes_2;
extern Actor *pPlayer_2;
extern bool bFootstepSoundsEnabled_uValue_str;
extern char NPCFootPool;
class BGSImpactManager;
struct BGSActorEvent {
  ActorHandle hActor;
};
struct BGSFootstepEvent : BGSActorEvent {
  BSFixedString Tag;
};
enum BSEventNotifyControl { kContinue };
class BGSImpactManager {
public:
  struct ImpactSoundData {
    const BGSImpactData &rImpactData;
    const NiPoint3 &rLocation;
    NiAVObject *object;
    void *sound1, *sound2;
    bool playSound1, playSound2, useNode;
    void *output;
  };
  struct ImpactSoundDebugData {};
  virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent &,
                                            BSTEventSource<BGSFootstepEvent> *);
};
extern bool TES_IsCellLoaded(TES *, TESObjectCELL *, bool);
extern void GetFootstepLocationDetails(const Actor &, unsigned &, NiPoint3 &);
extern BGSMaterialType *BGSMaterialType_GetMaterialFromID(unsigned);
struct GatherFootsteps {
  FootstepArray *sets;
};
extern void BipedAnim_ForEachBipedObject_lambda_63bfefe3(BipedAnim *, const GatherFootsteps &);
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern unsigned DetermineMovementMode(const Actor &);
extern BGSFootstep *BGSFootstepSet_FindFootstep(const BGSFootstepSet *, unsigned, const BSFixedString &);
extern BGSImpactData *BGSImpactDataSet_GetImpactData_BGSMaterialType(BGSImpactDataSet *, const BGSMaterialType *);
extern bool BGSImpactManager_PlayImpactDataSounds(BGSImpactManager *, BGSImpactManager::ImpactSoundData &,
                          const BGSImpactManager::ImpactSoundDebugData &);
extern void BGSImpactManager_DoFootstepFX(BGSImpactManager *, const BGSImpactData &, Actor &, const char *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

// src: PC_PDB_2019 0x140d193e0
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSFootstepEvent &aEvt,
                                                    BSTEventSource<BGSFootstepEvent> *) {
  NiPointer<Actor> spstepper;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(aEvt.hActor, spstepper);
  if (!spstepper.m_pObject)
    return kContinue;
  if (TES_IsCellLoaded(tes_2, spstepper.m_pObject->pParentCell, true)) {
    BipedAnim *biped = (*reinterpret_cast<ActorMethods **>(spstepper.m_pObject))->GetBiped(spstepper.m_pObject, false);
    if (biped)
      _InterlockedIncrement(&biped->refCount);
    __declspec(align(16)) NiPoint3A loc;
    loc = spstepper.m_pObject->data.Location;
    unsigned supportMatID = 0;
    GetFootstepLocationDetails(*spstepper.m_pObject, supportMatID, loc);
    BGSMaterialType *material = BGSMaterialType_GetMaterialFromID(supportMatID);
    if (material && biped) {
      FootstepArray footstepSetA;
      BSTArrayBase_ctor(&footstepSetA);
      GatherFootsteps gather = {&footstepSetA};
      BipedAnim_ForEachBipedObject_lambda_63bfefe3(biped, gather);
      if (!footstepSetA.size) {
        if (BGSFootstepSet *fallback = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().footstepSet)
          footstepSetA.Append(fallback);
      }
      if (footstepSetA.size) {
        unsigned mode = DetermineMovementMode(*spstepper.m_pObject);
        {
          typedef FootstepArray::iterator It;
          BGSFootstepSet **start = static_cast<BGSFootstepSet **>(footstepSetA.data);
          if (!footstepSetA.size)
            start = 0;
          It it(start);
          It end(!footstepSetA.size
                     ? 0
                     : static_cast<BGSFootstepSet **>(footstepSetA.data) + footstepSetA.size);
          for (; it != end; ++it) {
            BGSFootstepSet *footset = *it;
            BGSFootstep *foot = BGSFootstepSet_FindFootstep(footset, mode, aEvt.Tag);
            BGSImpactDataSet *set = foot ? foot->GetImpactSet() : 0;
            if (!set)
              continue;
            BGSImpactData *impact = BGSImpactDataSet_GetImpactData_BGSMaterialType(set, material);
            if (!impact)
              continue;
            if (bFootstepSoundsEnabled_uValue_str) {
              bool player = spstepper.m_pObject == pPlayer_2;
              bool alternate = player && impact->pSound2;
              NiAVObject *node = player ? (*reinterpret_cast<ActorMethods **>(pPlayer_2))->Get3D(pPlayer_2) : 0;
              ImpactSoundData soundData = {
                  *impact, loc, node, 0, 0, !alternate, alternate, !player, player ? 0 : &NPCFootPool};
              ImpactSoundDebugData debugData;
              BGSImpactManager_PlayImpactDataSounds(this, soundData, debugData);
            }
            BGSImpactManager_DoFootstepFX(this, *impact, *spstepper.m_pObject, aEvt.Tag.QString());
          }
        }
      }
      if (footstepSetA.data) {
        footstepSetA.Deallocate();
        footstepSetA.size = 0;
      }
      BSTArrayBase_dtor(&footstepSetA);
    }
    if (biped && !_InterlockedDecrement(&biped->refCount)) {
      delete biped;
    }
  }
  return kContinue;
}
