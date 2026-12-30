// Functions of game/magic/TelekinesisEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "Actor.h"
#include "types/EffectItem.h"
#include "types/TESObjectCELL.h"
#include "types/bhkWorld.h"
#include "types/ActiveEffect.h"

// @f4 0x140c8a270  game/magic/TelekinesisEffect.cpp:101
namespace ns_TelekinesisEffect_Instantiate {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x140c8a270
class MagicItem;class ActiveEffect{public:virtual ~ActiveEffect();void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;ActiveEffect(Actor*,MagicItem*,EffectItem*);};class TelekinesisEffect:public ActiveEffect{public:float fMoveVelocity,fThrowVelocity;unsigned hTargetRef;int eState;bool bThrow,bFirstUpdate;TelekinesisEffect(Actor*c,MagicItem*s,EffectItem*e):ActiveEffect(c,s,e),fMoveVelocity(0),fThrowVelocity(0),hTargetRef(0),eState(0),bThrow(false),bFirstUpdate(false){}virtual ~TelekinesisEffect();static ActiveEffect*Instantiate(Actor*,MagicItem*,EffectItem*);};
ActiveEffect* TelekinesisEffect::Instantiate(Actor*apCaster,MagicItem*apSpell,EffectItem*apEffect){Tag tag(0x5c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(TelekinesisEffect),0,false);return memory?new(memory)TelekinesisEffect(apCaster,apSpell,apEffect):0;}
}   // namespace ns_TelekinesisEffect_Instantiate

// @f4 0x140c8a470  game/magic/TelekinesisEffect.cpp:194
namespace ns_TelekinesisEffect_Update {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};

struct GrabSpring {
  char springState[24];
  unsigned bodyId;
  bool IsActive() const { return bodyId != 0x7fffffff; }
};
template <class T> struct GrabArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class PlayerCharacter : public TESObjectREFR {
public:
  char playerState[0xb38 - 0xc0];
  GrabArray<GrabSpring *> GrabSpringA;
  float GrabUserRotation[3];
  BSPointerHandle<TESObjectREFR> hGrabbedObject;
  float fGrabObjectWeight, fGrabDistance;
  char cameraState[0xcd4 - 0xb68];
  float fTelekinesisDistance;
  char grabState[0xce8 - 0xcd8];
  unsigned eGrabType;
  void UpdateMouseSprings();
  bool HasGrabSpring() const {
    bool active = false;
    for (GrabSpring *spring : GrabSpringA) {
      active = spring->IsActive();
      if (active)
        break;
    }
    return active;
  }
};
extern PlayerCharacter *pPlayer_2;
extern float fMagicTelekinesisDistanceMin_uValue_str, fMagicTelekinesiDistanceMult_uValue_str;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR> &,
                          NiPointer<TESObjectREFR> &);
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *);
class TelekinesisEffect : public ActiveEffect {
  float fMoveVelocity, fThrowVelocity;
  BSPointerHandle<TESObjectREFR> hTargetRef;
  unsigned eState;
  bool bThrow, bFirstUpdate;

protected:
  virtual void Update(float);
  void AdjustMoveVelocity(float);
};
// src: PC_PDB_2019 0x140c8a470
void TelekinesisEffect::Update(float afSecondsElapsed) {
  bool valid = false;
  if (pPlayer_2->HasGrabSpring()) {
    BSPointerHandleSmartPointer<TESObjectREFR> spgrab(
        pPlayer_2->hGrabbedObject);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hTargetRef, spref);
    TESObjectCELL *cell = spgrab.pObject ? spgrab.pObject->parentCell : 0;
    TESObjectCELL *playerCell = pPlayer_2->parentCell;
    bhkWorld *world = cell ? TESObjectCELL_GetbhkWorld(cell) : 0;
    bhkWorld *playerWorld = playerCell ? TESObjectCELL_GetbhkWorld(playerCell) : 0;
    valid = spref.pObject == spgrab.pObject && pPlayer_2->eGrabType == 2 &&
            playerWorld && playerWorld == world;
  }
  if (!valid) {
    Dispel(false);
    return;
  }
  AdjustMoveVelocity(afSecondsElapsed);
  float distance =
      pPlayer_2->fGrabDistance - afSecondsElapsed * fMoveVelocity;
  if (!(distance >= fMagicTelekinesisDistanceMin_uValue_str)) {
    distance = fMagicTelekinesisDistanceMin_uValue_str;
    if (!eState) {
      eState = 1;
      fThrowVelocity = 0;
    }
  }
  float maxDistance = fMagicTelekinesiDistanceMult_uValue_str * pPlayer_2->fTelekinesisDistance;
  if (distance > maxDistance)
    distance = maxDistance;
  pPlayer_2->fGrabDistance = distance;
  if (!bFirstUpdate)
    pPlayer_2->UpdateMouseSprings();
  bFirstUpdate = false;
  DoStandardCustomSkillUsage(afSecondsElapsed);
}
}   // namespace ns_TelekinesisEffect_Update
