// Functions of Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkbContext.h"
#include "types/hkbEventPayload.h"
#include "types/hkLocalFrame.h"
#include "types/hkbAttachmentSetup.h"
#include "types/hkbAttachmentInstance.h"
#include "types/hkbAttachmentManager.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkSimplePropertyValue.h"
#include "types/hkbCharacterController.h"

// @f4 0x141ecaa70  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:66
namespace ns_hkbAttachmentModifier_ctor_2 {
class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    class hkbNodeInfo* m_nodeInfo;
protected:
    hkbNode(const hkbNode&);
};
class hkbModifier : public hkbNode {
    hkBool m_enable, m_padModifier[3];
protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod), m_enable(mod.m_enable) {}
    virtual ~hkbModifier();
};

class hkbEventProperty {
public:
    int m_id;
    hkRefPtr<class hkbEventPayload> m_payload;
    hkbEventProperty() : m_id(-1) {}

};
class hkbAttachmentSetup : public hkReferencedObject {
    float m_blendInTime, m_moveAttacherFraction, m_gain, m_extrapolationTimeStep, m_fixUpGain;
    float m_maxLinearDistance, m_maxAngularDistance;
    signed char m_attachmentType;
public:
    hkbAttachmentSetup(const hkbAttachmentSetup&);
};
class hkbAttachmentModifier : public hkbModifier {
    hkbEventProperty m_sendToAttacherOnAttach, m_sendToAttacheeOnAttach, m_sendToAttacherOnDetach, m_sendToAttacheeOnDetach;
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
    class hkbHandle *m_attacherHandle, *m_attacheeHandle;
    int m_attacheeLayer;
    hkRefPtr<hkReferencedObject> m_attacheeRB;
    unsigned char m_oldMotionType;
    int m_oldFilterInfo;
    class hkbAttachmentInstance* m_attachment;
protected:
    hkbAttachmentModifier(const hkbAttachmentModifier& mod);
    virtual ~hkbAttachmentModifier();
};
extern void hkString_memCpy(void* dst, const void* src, int bytes);

// src: PC_PDB_2019 0x141ecaa70
hkbAttachmentModifier::hkbAttachmentModifier(const hkbAttachmentModifier& mod) :
    hkbModifier(mod), m_attacherHandle(0), m_attacheeHandle(0), m_oldMotionType(0xff), m_oldFilterInfo(0), m_attachment(0) {
    hkString_memCpy(&m_attachmentSetup, &mod.m_attachmentSetup, 28);
    m_sendToAttacherOnAttach.m_id=mod.m_sendToAttacherOnAttach.m_id;
    m_sendToAttacherOnAttach.m_payload=mod.m_sendToAttacherOnAttach.m_payload.val();
    m_sendToAttacheeOnAttach.m_id=mod.m_sendToAttacheeOnAttach.m_id;
    m_sendToAttacheeOnAttach.m_payload=mod.m_sendToAttacheeOnAttach.m_payload.val();
    m_sendToAttacherOnDetach.m_id=mod.m_sendToAttacherOnDetach.m_id;
    m_sendToAttacherOnDetach.m_payload=mod.m_sendToAttacherOnDetach.m_payload.val();
    m_sendToAttacheeOnDetach.m_id=mod.m_sendToAttacheeOnDetach.m_id;
    m_sendToAttacheeOnDetach.m_payload=mod.m_sendToAttacheeOnDetach.m_payload.val();
    if (mod.m_attachmentSetup) {
        mod.m_attachmentSetup->addReference();
        m_attachmentSetup.setAndDontIncrementRefCount(new hkbAttachmentSetup(*mod.m_attachmentSetup));
    }
}
}   // namespace ns_hkbAttachmentModifier_ctor_2

// @f4 0x141ecae00  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:103
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbAttachmentModifier_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;






class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_ATTACHMENT_MODIFIER = 0x40
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbNode();
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
class hkbCharacter;
class hkbRigidBody : public hkReferencedObject {
};
// Something a character can reach for: a local frame, a rigid body or a bone.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    // Points at nothing.  src: reasoned
    HK_FORCE_INLINE void clear()
    {
        m_frame = 0;
        m_rigidBody = 0;
        m_animationBoneIndex = -1;
        m_character = 0;
    }
    hkLocalFrame* m_frame;                  // +10
    hkRefPtr<hkbRigidBody> m_rigidBody;     // +18  name and type src: reasoned
    hkbCharacter* m_character;              // +20
    short m_animationBoneIndex;             // +28
};

// An event: its id and an optional payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    int m_id;                                // +00
    hkRefPtr<hkbEventPayload> m_payload;     // +08
};
// An event as a property of a node.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
};

// How a rigid body moves.  src: modding community (Havok headers)
class hkbRigidBodySetup {
public:
    enum Type {
        INVALID = -1,
        KEYFRAMED = 0,
        DYNAMIC = 1,
        FIXED = 2
    };
};

// Attaches one character or body to another when an event arrives.  src: PC_PDB_2019 (class name)
class hkbAttachmentModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkbAttachmentModifier();

    hkbEventProperty m_sendToAttacherOnAttach;        // +58
    hkbEventProperty m_sendToAttacheeOnAttach;        // +68
    hkbEventProperty m_sendToAttacherOnDetach;        // +78
    hkbEventProperty m_sendToAttacheeOnDetach;        // +88
    hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;   // +98
    hkbHandle* m_attacherHandle;                      // +A0
    hkbHandle* m_attacheeHandle;                      // +A8
    int m_attacheeLayer;                              // +B0
    hkRefPtr<hkReferencedObject> m_attacheeRB;                        // +B8
    hkEnum<hkbRigidBodySetup::Type, unsigned char> m_oldMotionType;   // +C0
    int m_oldFilterInfo;                                              // +C4
    hkbAttachmentInstance* m_attachment;                              // +C8
};

// The members release their events, setup and body.  src: PC_PDB_2019 0x141ecae00
hkbAttachmentModifier::~hkbAttachmentModifier()
{
}
}   // namespace ns_hkbAttachmentModifier_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecb280  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:173
namespace ns_hkbAttachmentModifier_attach {
class hkbSymbolIdMap;
class hkbRagdollDriver;
class hkbEventPayload;
class hkbRagdollInterface;
class hkbCharacterSetup;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbConstraintSetup;
struct hkbConstraintInstanceSetup;
struct hkbRigidBodySetup {
  enum Type : int;
};

class hkbSymbolIdMap : public hkReferencedObject {};
class hkbRagdollDriver : public hkReferencedObject {};
class hkbCharacter {
public:
  char m_characterState[0x40];
  hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
};
class hkbBehaviorGraph {
public:
  char m_graphState[0xf0];
  hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
  hkbSymbolIdMap *getEventIdMap() const { return m_eventIdMap; }
};
class hkbEventBase {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbEventBase(int id = -1, hkbEventPayload *p = 0) : m_id(id), m_payload(p) {}
  hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
  bool isValid() const { return m_id != -1; }
};
struct hkbEventProperty : public hkbEventBase {};
class hkbNode;
class hkbEvent : public hkbEventBase {
public:
  hkbNode *m_sender;
  hkbEvent(int id, hkbEventPayload *p, hkbNode *sender) : m_sender(sender) {
    m_payload = p;
    m_id = id;
  }
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph* m_nodeToIndexMap;
  hkbBehaviorGraph *m_behavior;
  hkbBehaviorGraph *getBehavior() const { return m_behavior; }
  void sendEventToCharacter(hkbEvent, hkbCharacter *, hkbSymbolIdMap *) const
      throw();
};
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  __forceinline bool isValid() const {
    return m_rigidBody != 0 || m_character != 0;
  }
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline void operator=(const hkbHandle &handle) {
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

struct hkbAttachmentTargets {
  hkbAttachmentTargets() throw();
  ~hkbAttachmentTargets() throw();
  hkbHandle m_attacherHandle;
  hkbHandle m_attacheeHandle;
};

struct hkbAttachmentInstance {
  hkbAttachmentSetup* m_setup;
  hkbAttachmentTargets m_targets;
};
class hkbAttachmentSetup : public hkReferencedObject {
public:
  char m_pad0[0x2c - 0x10];
  unsigned char m_attachmentType;
};

struct hkbSpatialQueryInterface {
  virtual ~hkbSpatialQueryInterface();
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, float &,
                         hkVector4f &) = 0;
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, unsigned int,
                         float &, hkVector4f &) = 0;
  virtual void getNearbyRigidBodies(
      hkVector4f const &, float, unsigned int,
      hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const = 0;
  virtual void lock() = 0;
  virtual void unlock() = 0;
};

class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {
public:
  virtual hkbRagdollInterface *
  createRagdollInterface(hkbCharacterSetup const *,
                         hkRootLevelContainer const &) const = 0;
  virtual hkbCharacterController *createCharacterController(
      hkbCharacterControllerSetup const &,
      hkbCharacterControllerInstanceSetup const &) const = 0;
  virtual hkbRagdollController *
  createRagdollController(hkbRagdollControllerSetup const &,
                          hkbRagdollControllerInstanceSetup const &) const = 0;
  virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame() = 0;
  virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *,
                                            hkVector4f &) const = 0;
  virtual void setRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf const &) const = 0;
  virtual void getRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf &) const = 0;
  virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float,
                                               hkQsTransformf &) const = 0;
  virtual hkLocalFrame const *
  getRigidBodyLocalFrameImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f const &) const = 0;
  virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f &) const = 0;
  virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f const &) const = 0;
  virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f &) const = 0;
  virtual hkbRigidBodySetup::Type
  getRigidBodyTypeImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyTypeImpl(hkReferencedObject *,
                                    hkbRigidBodySetup::Type,
                                    hkbRagdollInterface *) const = 0;
  virtual unsigned int
  getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *,
                                                   unsigned int) const = 0;
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *,
                                             int) const = 0;
};

static __forceinline bool inWorld(hkbPhysicsInterface *p,
                                  hkReferencedObject *rb) throw() {
  return p->isRigidBodyInWorld(rb);
}
static __forceinline void lockPhysics(hkbPhysicsInterface *p) throw() {
  p->lock();
}
static __forceinline void unlockPhysics(hkbPhysicsInterface *p) throw() {
  p->unlock();
}
static __forceinline hkbRigidBodySetup::Type
getType(hkbPhysicsInterface *p, hkReferencedObject *rb) throw() {
  return p->getRigidBodyTypeImpl(rb);
}
static __forceinline void setType(hkbPhysicsInterface *p,
                                  hkReferencedObject *rb,
                                  hkbRigidBodySetup::Type t) throw() {
  p->setRigidBodyTypeImpl(rb, t, 0);
}
static __forceinline unsigned int getFilter(hkbPhysicsInterface *p,
                                            hkReferencedObject *rb) throw() {
  return p->getRigidBodyCollisionFilterInfoImpl(rb);
}
static __forceinline void disableCollision(hkbPhysicsInterface *p,
                                           hkReferencedObject *a,
                                           hkReferencedObject *b,
                                           int layer) throw() {
  p->disableRigidBodyCollisionImpl(a, b, layer);
}

extern hkbPhysicsInterface *hkbContext_getPhysicsInterface(const hkbContext *self) throw();
extern void hkbRagdollDriver_addAttachedRigidBody(hkbRagdollDriver *self,
                          hkReferencedObject *rb) throw();
extern hkbAttachmentManager *hkbContext_getAttachmentManager(const hkbContext *self) throw();
extern hkbAttachmentInstance *
hkbAttachmentManager_attach(hkbAttachmentManager *self, hkbAttachmentSetup *setup,
              const hkbAttachmentTargets &targets) throw();

static __forceinline void sendIfValid(const hkbContext &context,
                                      const hkbEventProperty &e,
                                      hkbCharacter *character,
                                      hkbSymbolIdMap *eventIdMap) throw() {
  if (e.isValid() && character) {
    context.sendEventToCharacter(hkbEvent(e.m_id, e.m_payload, 0), character,
                                 eventIdMap);
  }
}

class hkbAttachmentModifier {
private:
  void attach(const hkbContext &context);

  char m_pad0[0x58];
  hkbEventProperty m_sendToAttacherOnAttach;
  hkbEventProperty m_sendToAttacheeOnAttach;
  hkbEventProperty m_sendToAttacherOnDetach;
  hkbEventProperty m_sendToAttacheeOnDetach;
  hkRefPtr<hkbAttachmentSetup> m_attachmentSetup;
  hkbHandle *m_attacherHandle;
  hkbHandle *m_attacheeHandle;
  int m_attacheeLayer;
  hkRefPtr<hkReferencedObject> m_attacheeRB;
  unsigned char m_oldMotionType;
  unsigned int m_oldFilterInfo;
  hkbAttachmentInstance *m_attachment;
};

// src: PC_PDB_2019 0x141ecb280
void hkbAttachmentModifier::attach(const hkbContext &context) {
  if (!m_attacherHandle || !m_attacheeHandle) {
    return;
  }
  if (!m_attacherHandle->isValid() || !m_attacheeHandle->isValid()) {
    return;
  }
  unsigned char type = m_attachmentSetup->m_attachmentType;
  if (type == 1 || type == 2) {
    if (!m_attacherHandle->m_rigidBody || !m_attacheeHandle->m_rigidBody) {
      return;
    }
  }
  if (type == 3) {
    if (!m_attacherHandle->m_character || !m_attacheeHandle->m_character) {
      return;
    }
  }

  hkbPhysicsInterface *physics = hkbContext_getPhysicsInterface(&context);
  m_attacheeRB = m_attacheeHandle->m_rigidBody;
  if (physics && m_attacheeRB) {
    if (!inWorld(physics, m_attacheeRB)) {
      m_attacheeRB = 0;
      return;
    }
    hkReferencedObject *attacherRB = m_attacherHandle->m_rigidBody;
    if (attacherRB && !inWorld(physics, attacherRB)) {
      return;
    }
    lockPhysics(physics);
    if (m_attachmentSetup->m_attachmentType == 0) {
      hkbRigidBodySetup::Type oldType = getType(physics, m_attacheeRB);
      if (oldType) {
        m_oldMotionType = (unsigned char)oldType;
        setType(physics, m_attacheeRB, (hkbRigidBodySetup::Type)0);
      }
    }
    if (m_attacheeHandle->m_character &&
        m_attacheeHandle->m_character->m_ragdollDriver) {
      hkbRagdollDriver_addAttachedRigidBody(m_attacheeHandle->m_character->m_ragdollDriver,
                    m_attacheeRB);
    }
    m_oldFilterInfo = getFilter(physics, m_attacheeRB);
    disableCollision(physics, m_attacheeRB, m_attacherHandle->m_rigidBody,
                     m_attacheeLayer);
    unlockPhysics(physics);
  }

  {
    hkbAttachmentTargets targets;
    targets.m_attacherHandle = *m_attacherHandle;
    targets.m_attacheeHandle = *m_attacheeHandle;
    m_attachment =
        hkbAttachmentManager_attach(hkbContext_getAttachmentManager(&context), m_attachmentSetup, targets);
  }

  hkbSymbolIdMap *eventIdMap = context.getBehavior()->getEventIdMap();
  hkbAttachmentInstance *attachment = m_attachment;
  sendIfValid(context, m_sendToAttacheeOnAttach,
              attachment->m_targets.m_attacheeHandle.m_character, eventIdMap);
  sendIfValid(context, m_sendToAttacherOnAttach,
              attachment->m_targets.m_attacherHandle.m_character, eventIdMap);
}
}   // namespace ns_hkbAttachmentModifier_attach
