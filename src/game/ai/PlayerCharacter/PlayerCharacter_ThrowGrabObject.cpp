#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "types/TESCamera.h"
struct hknpBodyId {
  int value;
};
class hknpBody {
public:
  char transformAndShape[0x60];
  hknpBodyId m_id;
  char properties[0x2c];
};
class hknpWorld {
public:
  char header[0x20];
  hknpBody *bodies;
  char simulation[0x690 - 0x28];
  hknpThreadSafetyCheck safety;
  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    explicit ReadAccess(hknpThreadSafetyCheck &safetyCheck) : check(safetyCheck) {
      check.acquireReadAccess();
    }
    ~ReadAccess() { check.releaseReadAccess(); }
  };
  const hknpBody &getBody(hknpBodyId id) {
    ReadAccess access(safety);
    const hknpBody &body = bodies[id.value];
    return body;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
};
class hknpBSWorld : public hknpWorld {
public:
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
};
class bhkWorld {
public:
  char state[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class NiNode : public NiRefObject {
public:
  char state[0x70 - sizeof(NiRefObject)];
  NiTransform m_world;
};
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes a handle and an output reference without a manager
// instance.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern TESCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
struct hknpBSMouseSpringAction {
  char action[24];
  hknpBodyId m_bodyId;
};
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *Getbhk(const hknpBody &);
};
namespace TESHavokUtilities {
void SetPlayerGrabThrownObject(bhkNPCollisionObject *);
}
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern bool bPlayerGrabThrowEnable_uValue_str;
extern float fPlayerGrabThrowStrengthMult_uValue_str, fPlayerGrabThrowImpulseMax_uValue_str, fPlayerGrabThrowImpulseBase_uValue_str, fBS2HkScaleSC_PlayerCharacter;
extern const NiPoint3 NiPoint3_UNIT_Y, NiPoint3_UNIT_Z;
struct WorldAccess {
  int mode;
  hknpBSWorld *world;
  WorldAccess(bhkWorld *p) : mode(1), world(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (p) {
        world = p->spWorldNP.val();
        if (world)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~WorldAccess() {
    if (world) {
      if (!mode)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
typedef hkRefPtr<hknpBSMouseSpringAction> SpringPtr;
typedef BSTArray<SpringPtr, BSTArrayHeapAllocator> SpringArray;
struct SpringIterator {
  SpringPtr *p;
  SpringIterator(SpringPtr *ptr) : p(ptr) {}
  SpringPtr &operator*() const { return *p; }
  SpringIterator &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const SpringIterator &other) const { return p != other.p; }
};
inline SpringIterator begin(SpringArray &a) {
  SpringPtr *data = static_cast<SpringPtr *>(a.data);
  unsigned size = a.size;
  SpringPtr *p = 0;
  if (size)
    p = data;
  return p;
}
inline SpringIterator end(SpringArray &a) {
  return a.size ? static_cast<SpringPtr *>(a.data) + a.size : 0;
}
class PlayerCharacter : public Actor {
public:
  char playerState[0xb38 - sizeof(Actor)];
  BSTArray<SpringPtr, BSTArrayHeapAllocator> GrabSpringA;
  NiPoint3 GrabUserRotation;
  ObjectHandle hGrabbedObject;
  void DestroyMouseSprings();
  void ThrowGrabObject(float);
};
// src: PC_PDB_2019 0x140eadcd0
void PlayerCharacter::ThrowGrabObject(float aStrength) {
  ObjectHandle handle = hGrabbedObject;
  NiPointer<TESObjectREFR> spgrabObj;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spgrabObj);
  TESObjectREFR *grab = spgrabObj;
  if (!grab || !bPlayerGrabThrowEnable_uValue_str)
    return;
  TESObjectCELL *cell = grab->pParentCell;
  bhkWorld *pphysicsWorld = cell ? cell->GetbhkWorld() : 0;
  WorldAccess access(pphysicsWorld);
  if (!pphysicsWorld)
    return;
  hknpBSWorld *world = pphysicsWorld->spWorldNP.val();
  if (world) {
    float speed = fPlayerGrabThrowStrengthMult_uValue_str * aStrength;
    speed = (speed < fPlayerGrabThrowImpulseMax_uValue_str ? speed : fPlayerGrabThrowImpulseMax_uValue_str) + fPlayerGrabThrowImpulseBase_uValue_str;
    NiPoint3 dir = NiPoint3_UNIT_Z;
    NiPointer<NiNode> spcameraRoot;
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraRoot(spcameraRoot)) {
      dir = spcameraRoot->m_world.m_Rotate * NiPoint3_UNIT_Y;
    }
    hkVector4f throwLinVel;
    throwLinVel.m_quad.m128_f32[0] = dir.x * speed * fBS2HkScaleSC_PlayerCharacter;
    throwLinVel.m_quad.m128_f32[1] = dir.y * speed * fBS2HkScaleSC_PlayerCharacter;
    throwLinVel.m_quad.m128_f32[2] = dir.z * speed * fBS2HkScaleSC_PlayerCharacter;
    throwLinVel.m_quad.m128_f32[3] = 0;
    auto applyThrow = [&](const SpringPtr &spring) {
      const hknpBody &body = world->getBody(spring->m_bodyId);
      TESHavokUtilities::SetPlayerGrabThrownObject(
          bhkNPCollisionObject::Getbhk(body));
      hkVector4f velocity;
      velocity.setAdd(world->getBodyLinearVelocity(body.m_id), throwLinVel);
      world->setBodyLinearVelocity(body.m_id, velocity);
    };
    for (const SpringPtr &spring : GrabSpringA) {
      applyThrow(spring);
    }
    DestroyMouseSprings();
  }
}
