// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "enums/PLAYER_ACTION.h"

// @f4 0x140eaff80  game/ai/PlayerCharacter.cpp:10081
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};
struct hknpBodyId {
  unsigned value;
};
struct hknpCollisionFlags : hkFlags<void, int> {
  hknpCollisionFlags(int bits) : hkFlags<void, int>(bits) {}
};
class hknpAction : public hkReferencedObject {};
struct hknpBSMouseSpringAction : hknpAction {
  char actionState[8];
  hknpBodyId m_bodyId;
};
class hknpWorld {
public:
  enum RebuildCachesMode { RebuildCaches, KeepCaches };
  void disableBodyFlags(hknpBodyId, hknpCollisionFlags, RebuildCachesMode) throw();
};
class hknpBSWorld : public hknpWorld {};
class hknpActionManager {
public:
  hkResult removeAction(hknpAction *) throw();
};
struct bhkWorld {
  char state[96];
  hknpBSWorld *spWorldNP;
};
struct TESObjectCELL;
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL *);
extern void hknpBSWorld_markForWrite(hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld *) throw();
extern void hknpBSWorld_activateBody(hknpBSWorld *, hknpBodyId) throw();
extern hknpActionManager *hknpBSWorld_getActionManager(hknpBSWorld *) throw();
struct WorldWriteLock {
  hknpBSWorld *world;
  int mode;
  WorldWriteLock(hknpBSWorld *active) : world(active), mode(1) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~WorldWriteLock() {
    if (world) {
      if (mode == 0)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
struct SpringArray : BSTArrayHeapAllocator, BSTArrayBase {
  hknpBSMouseSpringAction *&operator[](unsigned index) {
    return static_cast<hknpBSMouseSpringAction **>(data)[index];
  }
  __forceinline void clear() {
    hknpBSMouseSpringAction **springs = static_cast<hknpBSMouseSpringAction **>(data);
    if (springs) {
      unsigned n = size;
      if (n) {
        size_t remaining = n;
        do {
          if (*springs)
            (*springs)->removeReference();
          *springs++ = 0;
        } while (--remaining);
      }
      Deallocate();
      size = 0;
    }
  }
};
struct BSHandleRefObject : NiRefObject {
  void Release() {
    long n = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
struct TESObjectREFR {
  struct Interface {
    void *formMethods[51];
    void *(*IsReference)(TESObjectREFR *);
  } *functions;
  char formData[24];
  BSHandleRefObject refObject;
};
struct RefPtr {
  TESObjectREFR *ptr;
  RefPtr() : ptr(0) {}
  ~RefPtr() {
    if (ptr)
      ptr->refObject.Release();
  }
};
struct PlayerCharacter {
  char actorState[184];
  TESObjectCELL *parentCell;
  char playerState[0xb38 - 0xc0];
  SpringArray GrabSpringA;
  NiPoint3 GrabUserRotation;
  unsigned hGrabbedObject;
  float fGrabObjectWeight;
  char grabState[0xce8 - 0xb64];
  unsigned grabType;
  void DestroyMouseSprings();
};
struct PickRefStateChangedEvent {
  bool changed, success;
  PickRefStateChangedEvent(bool value) : changed(value), success(true) {}
};
struct EventSource {
  char globalState[16];
  char listeners;
};
struct GlobalEvents {
  char eventState[16];
  char shutdown;
};
extern GlobalEvents *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventSource *BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern EventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern void PlayerCharacter_RemovePlayerAction(PlayerCharacter *, int, TESObjectREFR *) throw();
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const unsigned &, RefPtr &) throw();
extern void TESObjectREFR_Events_SendGrabReleaseEvent(const RefPtr &, bool) throw();
extern EventSource *BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(EventSource *, void *) throw();
extern void BSTEventSource_PickRefStateChangedEvent_Notify(void *, const PickRefStateChangedEvent &) throw();
extern void Actor_ForceUpdateCachedMovementType(PlayerCharacter *) throw();

inline void NotifyPickChanged(const PickRefStateChangedEvent &event) {
  if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdown);
  BSTEventSource_PickRefStateChangedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->listeners, event);
}
// src: PC_PDB_2019 0x140eaff80
void PlayerCharacter::DestroyMouseSprings() {
  MemoryContext context(52);
  if (parentCell) {
    hknpBSWorld *world = TESObjectCELL_GetbhkWorld(parentCell)->spWorldNP;
    WorldWriteLock lock(world);
    for (unsigned i = 0; i < GrabSpringA.size; ++i) {
      if (GrabSpringA[i] && GrabSpringA[i]->m_bodyId.value != 0x7fffffff) {
        hknpBSWorld_activateBody(world, GrabSpringA[i]->m_bodyId);
        hknpBSMouseSpringAction *spring = GrabSpringA[i];
        hknpBSWorld_getActionManager(world)->removeAction(spring);
        world->disableBodyFlags(GrabSpringA[i]->m_bodyId, 0x08000000, hknpWorld::KeepCaches);
      }
    }
  }
  GrabSpringA.clear();
  PlayerCharacter_RemovePlayerAction(this, PLAYER_ACTION_Z_KEY_OBJECT, 0);
  grabType = 0;
  fGrabObjectWeight = 0;
  RefPtr spgrab;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hGrabbedObject, spgrab);
  if (spgrab.ptr && spgrab.ptr->functions->IsReference(spgrab.ptr))
    TESObjectREFR_Events_SendGrabReleaseEvent(spgrab, false);
  hGrabbedObject = BSUntypedPointerHandle_21_5_hNull;
  NotifyPickChanged(PickRefStateChangedEvent(true));
  Actor_ForceUpdateCachedMovementType(this);
}
