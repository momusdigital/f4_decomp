// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hknpCharacterRigidBodyListener.h"
#include "types/hknpCharacterProxyListener.h"

// @f4 0x141dcb6a0  bshavok/bhkCharRigidBodyController.cpp:415
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct hknpBodyManager {
  char bodyPoolState[0x10];
  hkArray<hknpBody> m_bodies;
};
class hknpWorld : public hkReferencedObject {
public:
  hknpBodyManager m_bodyManager;
  char simulationState[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    __forceinline ReadAccess(hknpThreadSafetyCheck &c) : check(c) {
      check.acquireReadAccess();
    }
    __forceinline ~ReadAccess() { check.releaseReadAccess(); }
  };
  __forceinline const hknpBody &getBody(hknpBodyId aBodyId) const {
    ReadAccess access(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[int(aBodyId.value())];
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
  hknpWorld *GetWorldNP() const { return spWorldNP.val(); }
};



template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;

public:
  BSScrapArray() { InitialReserve(Functor(this), 20, sizeof(T)); }
  ~BSScrapArray() {
    if (data) {
      T *p = static_cast<T *>(data);
      unsigned count = size;
      if (count) {
        size_t left = count;
        do {
          p->~T();
          ++p;
        } while (--left);
      }
      Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() {
    T *first = items();
    if (!size)
      first = 0;
    return Iterator(first);
  }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
  T *items() { return static_cast<T *>(data); }
  void reserve(unsigned n) {
    if (n > capacity)
      SetAllocSize(Functor(this), capacity, n, sizeof(T));
  }
  void add(T item) {
    unsigned i;
    {
      Functor functor(this);
      i = AddUninitialized(functor, capacity, sizeof(T));
    }
    new (items() + i) T(item);
  }
  bool contains(T item) {
    unsigned found = ~0u;
    unsigned count = size;
    T *start = items();
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (start[i] == item)
        found = i;
    return found != ~0u;
  }
};
class bhkCharacterController : public NiRefObject {
public:
  virtual class NiRTTI const *GetRTTI() const;
  virtual class NiNode const *IsNode() const;
  virtual class NiNode *IsNode();
  virtual class NiSwitchNode *IsSwitchNode();
  virtual class BSFadeNode *IsFadeNode();
  virtual class BSMultiBoundNode *IsMultiBoundNode();
  virtual class BSGeometry *IsGeometry();
  virtual class NiTriStrips *IsTriStrips();
  virtual class BSTriShape *IsTriShape();
  virtual class BSDynamicTriShape *IsDynamicTriShape();
  virtual class BSSegmentedTriShape *IsSegmentedTriShape();
  virtual class BSSubIndexTriShape *IsSubIndexTriShape();
  virtual class NiGeometry *IsNiGeometry();
  virtual class NiTriBasedGeom *IsNiTriBasedGeom();
  virtual class NiTriShape *IsNiTriShape();
  virtual class NiParticles *IsParticlesGeom();
  virtual class NiParticleSystem *IsParticleSystem();
  virtual class BSLines *IsLinesGeom();
  virtual class NiLight *IsLight();
  virtual class bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual class bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual class bhkRigidBody *IsBhkRigidBody() const;
  virtual class bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual class bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual class NiObject *CreateClone(class NiCloningProcess &);
  virtual void LoadBinary(class NiStream &);
  virtual void LinkObject(class NiStream &);
  virtual bool RegisterStreamables(class NiStream &);
  virtual void SaveBinary(class NiStream &);
  virtual bool IsEqual(class NiObject *);
  virtual void ProcessClone(class NiCloningProcess &);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(class NiStream &);
  virtual class NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(class NiObjectGroup *);
  virtual class NiObjectGroup *GetGroup() const;
  virtual class NiControllerManager *IsNiControllerManager();
  virtual void unresolvedSlot39();
  virtual void SetSceneGraphObject(class NiAVObject *);
  virtual void UpdateWorldData(class NiUpdateData &);
  virtual void unresolvedSlot42();
  virtual void Convert(unsigned int, void *);
  virtual void LockMotionImpl();
  virtual void CreateInstance(class bhkWorld &);
  virtual void AddToWorld(class bhkWorld &);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(class CFilter);
  virtual float GetKeepDistanceImpl() const;
  virtual void InitPhysicsSystemImpl(class bhkCharacterControllerCinfo const &);
  virtual void GetPositionImpl(class hkVector4f &, bool) const;
  virtual void SetPositionImpl(class hkVector4f const &, bool, bool);
  virtual void GetPredictedPositionImpl(class hkVector4f &, bool) const;
  virtual void ClearPreviousStepCachedDataImpl();
  virtual void GetTransformImpl(class hkTransformf &) const;
  virtual void SetTransformImpl(class hkTransformf const &);
  virtual void GetLinearVelocityImpl(class hkVector4f &) const;
  virtual void SetLinearVelocityImpl(class hkVector4f const &);
  virtual bool CheckPenetrationImpl();
  virtual bool IntegrateStepImpl(
      BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *);
  virtual void FinishMoveImpl(struct MoveData const &);
  virtual void CheckSupportImpl();
  virtual void SetWorldImpl(class bhkWorld *);
  virtual class bhkWorld *GetWorldImpl() const;
  virtual struct hknpBodyId GetBodyIdImpl() const;
  virtual struct hknpBody const *GetBodyImpl() const;

  virtual void unresolvedSlot67();
  virtual void unresolvedSlot68();
  virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody *> &arColA);
  char controllerState[0x450 - sizeof(NiRefObject)];
};
struct hknpCharacterRigidBody : hkReferencedObject {
  struct ContactPointInfo {
    char point[0x20];
    hknpBodyId bodyId;
    char contactProperties[0x1c];
  };
  char characterState[0x68 - sizeof(hkReferencedObject)];
  hkArray<hknpCharacterRigidBody::ContactPointInfo> m_manifold;
};
struct bhkCharacterRigidBody {
  char referenceState[16];
  hkRefPtr<hkReferencedObject> spCharRigidObject;
  const hknpCharacterRigidBody &GetRigidBody() const {
    return *static_cast<const hknpCharacterRigidBody *>(spCharRigidObject.val());
  }
};
class bhkCharRigidBodyController : public bhkCharacterController,
                                   public hknpCharacterRigidBodyListener {
  bhkCharacterRigidBody CharRigidBody;
  virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody *> &);
};
class bhkCharProxyController : public hknpCharacterProxyListener,
                               public bhkCharacterController {
public:
  static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController>> &);
};

// src: PC_PDB_2019 0x141dcb6a0
bool bhkCharRigidBodyController::GetCurrentCollisionsImpl(
    BSScrapArray<const hknpBody *> &arColA) {
  hknpWorld *world = GetWorldImpl() ? GetWorldImpl()->GetWorldNP() : nullptr;
  if (world) {
    const auto &contacts = CharRigidBody.GetRigidBody().m_manifold;
    auto &collisions = arColA;
    collisions.reserve(collisions.size + contacts.getSize());
    for (int i = 0; i < contacts.getSize(); ++i)
      collisions.add(&world->getBody(contacts[i].bodyId));

    BSScrapArray<NiPointer<bhkCharProxyController>> proxyA;
    BSScrapArray<const hknpBody *> charControlColA;
    bhkCharProxyController::GetProxies(proxyA);

    const hknpBody *body = GetBodyImpl();
    for (NiPointer<bhkCharProxyController> &proxy : proxyA) {
      if (proxy && world == (proxy->GetWorldImpl()
                                 ? proxy->GetWorldImpl()->GetWorldNP()
                                 : nullptr)) {
        if (charControlColA.data)
          charControlColA.size = 0;
        proxy->GetCurrentCollisionsImpl(charControlColA);
        if (charControlColA.contains(body))
          collisions.add(proxy->GetBodyImpl());
      }
    }
  }
  return true;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
