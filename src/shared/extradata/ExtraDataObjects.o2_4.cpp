// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "hknpCollisionTypes.h"
#include "types/ScrapHeap.h"

// @f4 0x1400c74d0  shared/extradata/ExtraDataObjects.cpp:6332
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};


class NiNode;
class NiAVObject {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual NiNode *IsNode() throw();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &) throw();
  virtual void ObjectMethod47();
  virtual void ObjectMethod48();
  virtual void ObjectMethod49();
  virtual void ObjectMethod50();
  virtual void ObjectMethod51();
  virtual void UpdateWorldData(void *) throw();
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - sizeof(NiAVObject)];
  struct Child {
    NiAVObject *ptr;
    operator NiAVObject *() const { return ptr; }
  } *children;
  unsigned short capacity, childCount;
  const Child &GetChildAt(unsigned index) const { return children[index]; }
};
extern BSFixedString DestructionNodeNameSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class hknpBSWorld;
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *target;
  hknpBodyId GetBodyId() const throw();
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T> class ArrayIterator {
  T *current;

public:
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
};
class CollisionArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit CollisionArray(unsigned reserve) throw() {
    BSTArrayBase_ctor(this);
    ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, reserve, sizeof(bhkNPCollisionObject *));
  }
  ~CollisionArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  bool empty() const { return size == 0; }
  ArrayIterator<bhkNPCollisionObject *> begin() const {
    return empty() ? 0 : static_cast<bhkNPCollisionObject **>(data);
  }
  ArrayIterator<bhkNPCollisionObject *> end() const {
    return empty() ? 0 : static_cast<bhkNPCollisionObject **>(data) + size;
  }
};
struct CollectCollision {
  CollisionArray &objects;
  explicit CollectCollision(CollisionArray &objects) : objects(objects) {}
};
struct CollectAttached {
  bhkNPCollisionObject *&root;
  hkLocalArray<hknpBodyId> &bodies;
  CollectAttached(bhkNPCollisionObject *&r, hkLocalArray<hknpBodyId> &b)
      : root(r), bodies(b) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_c0aa17bd(NiAVObject *, const CollectCollision &) throw();
extern void BSVisit_TraverseScenegraphNPCollision_lambda_164968e4(NiAVObject *, const CollectCollision &) throw();
extern void BSVisit_TraverseScenegraphNPCollision_lambda_4aba0cd2(NiAVObject *, const CollectAttached &) throw();
enum VisitResult { Continue, Stop };
struct UpdateWorldVisitor {
  VisitResult operator()(NiAVObject *object) const {
    object->UpdateWorldData(0);
    return Continue;
  }
};
extern VisitResult BSVisit_TraverseScenegraphAVObjects_lambda_d2bf2f59(NiAVObject *,
                                 const UpdateWorldVisitor &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern void bhkUtilFunctions_AttachBodies(hknpBSWorld &, hknpBodyId,
                          const hkLocalArray<hknpBodyId> &) throw();

static inline VisitResult VisitScene(NiAVObject *object,
                                     const UpdateWorldVisitor &visitor) {
  VisitResult result = Continue;
  if (object) {
    result = visitor(object);
    if (result == Stop)
      return Stop;
    NiNode *node = object->IsNode();
    if (node) {
      unsigned count = node->childCount;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = static_cast<VisitResult>(
            BSVisit_TraverseScenegraphAVObjects_lambda_d2bf2f59(node->GetChildAt(i), visitor));
    }
  }
  return result;
}
class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class HealthArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  ArrayIterator<const float> begin() const {
    return empty() ? 0 : static_cast<const float *>(data);
  }
  ArrayIterator<const float> end() const {
    return empty() ? 0 : static_cast<const float *>(data) + size;
  }
};
class ExtraObjectBreakable {
  char extraData[24];
  HealthArray BodyHealthA;
  bool AttachBodiesBasedOnHealth(NiAVObject &ar3d) const throw();
  void BreakOffBody(bhkNPCollisionObject &) const throw();
};

// src: PC_PDB_2019 0x1400c74d0
bool ExtraObjectBreakable::AttachBodiesBasedOnHealth(NiAVObject &ar3d) const
    throw() {
  NiAVObject *root = ar3d.GetObjectByName(DestructionNodeNameSC);
  bool valid;
  CollisionArray colObjA(BodyHealthA.size);
  BSVisit_TraverseScenegraphNPCollision_lambda_c0aa17bd(root, CollectCollision(colObjA));
  valid = colObjA.size == BodyHealthA.size;
  CollisionArray rootBodyA(20);
  BSVisit_TraverseScenegraphNPCollision_lambda_164968e4(root, CollectCollision(rootBodyA));
  for (bhkNPCollisionObject *prootBody : rootBodyA) {
    hkLocalArray<hknpBodyId> attachedBodyA(BodyHealthA.size);
    BSVisit_TraverseScenegraphNPCollision_lambda_4aba0cd2(prootBody->target, CollectAttached(prootBody, attachedBodyA));
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(prootBody);
    WorldLock lock(world);
    if (attachedBodyA.getSize() && world) {
      hknpBodyId firstBodyId = prootBody->GetBodyId();
      attachedBodyA.pushBack(firstBodyId);
      hknpBSWorld_detachBodies(world, attachedBodyA.begin(), attachedBodyA.getSize(), 2);
      attachedBodyA.popBack();
      bhkUtilFunctions_AttachBodies(*world, firstBodyId, attachedBodyA);
    }
  }
  if (valid) {
    unsigned index = 0;
    for (const float &health : BodyHealthA) {
      if (health <= 0.0f)
        BreakOffBody(
            *static_cast<bhkNPCollisionObject **>(colObjA.data)[index]);
      ++index;
    }
  }
  VisitScene(root, UpdateWorldVisitor());
  return valid;
}
