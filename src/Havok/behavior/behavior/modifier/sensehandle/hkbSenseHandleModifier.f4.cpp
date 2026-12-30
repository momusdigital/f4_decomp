// Functions of Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkLocalFrameCollector.h"
#include "types/hkLocalFrame.h"

// @f4 0x141ef3140  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:39
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbSenseHandleModifier_ctor {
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
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
class hkLocalFrame;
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

// Finds handles near a sensor on the character.  src: PC_PDB_2019 (class name, field names and types of 0x141ef3140)
class hkbSenseHandleModifier : public hkbModifier {
public:
    // src: reasoned
    enum SensingMode {
        SENSE_IN_NEARBY_RIGID_BODIES = 0
    };
    struct Range;

    hkbSenseHandleModifier();

    hkbHandle m_handle;                                                   // +58
    hkVector4f m_sensorLocalOffset;                                       // +90
    hkArray<Range, hkContainerHeapAllocator> m_ranges;                    // +A0
    hkRefPtr<hkbHandle> m_handleOut;                                      // +B0
    hkRefPtr<hkbHandle> m_handleIn;                                       // +B8
    hkStringPtr m_localFrameName;                                         // +C0
    hkStringPtr m_sensorLocalFrameName;                                   // +C8
    float m_minDistance;                                                  // +D0
    float m_maxDistance;                                                  // +D4
    float m_distanceOut;                                                  // +D8
    unsigned int m_collisionFilterInfo;                                   // +DC
    short m_sensorRagdollBoneIndex;                                       // +E0
    short m_sensorAnimationBoneIndex;                                     // +E2
    hkEnum<SensingMode, signed char> m_sensingMode;                       // +E4
    hkBool m_extrapolateSensorPosition;                                   // +E5
    hkBool m_keepFirstSensedHandle;                                       // +E6
    hkBool m_foundHandleOut;                                              // +E7
    float m_timeSinceLastModify;                                          // +E8
    int m_rangeIndexForEventToSendNextUpdate;                             // +EC
};

// Makes a sense-handle modifier that has found nothing.
// src: PC_PDB_2019 0x141ef3140
hkbSenseHandleModifier::hkbSenseHandleModifier() :
    hkbModifier(HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER), m_sensorLocalOffset(0.0f, 0.0f, 0.0f, 0.0f), m_handleOut(0), m_handleIn(0), m_minDistance(0.0f),
    m_maxDistance(1.0f), m_distanceOut(0.0f), m_collisionFilterInfo(0), m_sensorRagdollBoneIndex(-1),
    m_sensorAnimationBoneIndex(-1), m_sensingMode(SENSE_IN_NEARBY_RIGID_BODIES), m_extrapolateSensorPosition(false),
    m_keepFirstSensedHandle(false), m_foundHandleOut(false), m_timeSinceLastModify(0.0f),
    m_rangeIndexForEventToSendNextUpdate(-1)
{
    m_handle.clear();
}
}   // namespace ns_hkbSenseHandleModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef3270  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:47
class hkbNode : public hkReferencedObject {
protected:
  hkbNode(const hkbNode &);
  char nodeState[64];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char m_padModifier[7];
  virtual ~hkbModifier();
  hkbModifier(const hkbModifier &mod) : hkbNode(mod), m_enable(mod.m_enable) {}
};
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
  hkLocalFrame* m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter* m_character;
  short m_animationBoneIndex;
  virtual ~hkbHandle();
};
class hkbSenseHandleModifier : public hkbModifier {
public:
  struct Range {
    int m_eventId;
    hkRefPtr<hkReferencedObject> m_eventPayload;
    float m_minDistance, m_maxDistance;
    hkBool m_ignoreHandle;
    Range(const Range &);
    Range &operator=(const Range &);
  };
  hkbHandle m_handle;
  hkVector4f m_sensorLocalOffset;
  hkArray<Range> m_ranges;
  hkRefPtr<hkbHandle> m_handleOut, m_handleIn;
  hkStringPtr m_localFrameName, m_sensorLocalFrameName;
  float m_minDistance, m_maxDistance, m_distanceOut;
  unsigned m_collisionFilterInfo;
  short m_sensorRagdollBoneIndex, m_sensorAnimationBoneIndex;
  char m_sensingMode;
  hkBool m_extrapolateSensorPosition, m_keepFirstSensedHandle, m_foundHandleOut;
  float m_timeSinceLastModify;
  int m_rangeIndexForEventToSendNextUpdate;
  virtual ~hkbSenseHandleModifier();

protected:
  hkbSenseHandleModifier(const hkbSenseHandleModifier &);
};
extern void hkString_memCpy(void *, const void *, int);

// src: PC_PDB_2019 0x141ef3270
hkbSenseHandleModifier::hkbSenseHandleModifier(
    const hkbSenseHandleModifier &mod)
    : hkbModifier(mod), m_localFrameName(mod.m_localFrameName),
      m_sensorLocalFrameName(mod.m_sensorLocalFrameName) {
  m_sensorLocalOffset = mod.m_sensorLocalOffset;
  m_ranges = mod.m_ranges;
  hkString_memCpy(&m_minDistance, &mod.m_minDistance, 23);
  m_distanceOut = 0;
  m_foundHandleOut = false;
  hkbHandle &handle = m_handle;
  handle.m_frame = 0;
  handle.m_rigidBody = (hkReferencedObject *)0;
  handle.m_character = 0;
  handle.m_animationBoneIndex = -1;
}

// @f4 0x141ef3500  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:76
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbSenseHandleModifier_dtor {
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

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};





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
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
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
class hkLocalFrame;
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

// The payload an event may carry.  src: modding community (Buffout 4 PDB)
class hkbEventPayload : public hkReferencedObject {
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

// Finds handles near a sensor on the character.  src: PC_PDB_2019 (class name, field names and types of 0x141ef3140)
class hkbSenseHandleModifier : public hkbModifier {
public:
    // src: reasoned
    enum SensingMode {
        SENSE_IN_NEARBY_RIGID_BODIES = 0
    };
    // A distance band and the event sent when a handle is found in it.  src: modding community (Havok headers)
    struct Range {
        hkbEventProperty m_event;    // +00
        float m_minDistance;         // +10
        float m_maxDistance;         // +14
        hkBool m_ignoreHandle;       // +18
    };

    // src: PC_PDB_2019 (bound name)
    virtual ~hkbSenseHandleModifier();

    hkbHandle m_handle;                                                   // +58
    hkVector4f m_sensorLocalOffset;                                       // +90
    hkArray<Range, hkContainerHeapAllocator> m_ranges;                    // +A0
    hkRefPtr<hkbHandle> m_handleOut;                                      // +B0
    hkRefPtr<hkbHandle> m_handleIn;                                       // +B8
    hkStringPtr m_localFrameName;                                         // +C0
    hkStringPtr m_sensorLocalFrameName;                                   // +C8
    float m_minDistance;                                                  // +D0
    float m_maxDistance;                                                  // +D4
    float m_distanceOut;                                                  // +D8
    unsigned int m_collisionFilterInfo;                                   // +DC
    short m_sensorRagdollBoneIndex;                                       // +E0
    short m_sensorAnimationBoneIndex;                                     // +E2
    hkEnum<SensingMode, signed char> m_sensingMode;                       // +E4
    hkBool m_extrapolateSensorPosition;                                   // +E5
    hkBool m_keepFirstSensedHandle;                                       // +E6
    hkBool m_foundHandleOut;                                              // +E7
    float m_timeSinceLastModify;                                          // +E8
    int m_rangeIndexForEventToSendNextUpdate;                             // +EC
};

// The members release their strings, handles and range events.  src: PC_PDB_2019 0x141ef3500
hkbSenseHandleModifier::~hkbSenseHandleModifier()
{
}
}   // namespace ns_hkbSenseHandleModifier_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef4040  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:324
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbSenseHandleModifier_senseInRigidBodies {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;
class hkLocalFrameGroup;
class hkLocalFrame;


class hkLocalFrame : public hkReferencedObject {
public:
  virtual void getLocalTransform();
  virtual void setLocalTransform();
  virtual void getLocalPosition();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  __forceinline void getNearby(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const throw() {
    getNearbyFrames(target, maxDistance, collector);
  }
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline void setRigidBody(hkReferencedObject *rb) throw() {
    if (rb) rb->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = rb;
  }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *name) throw();
  virtual ~hkbClosestLocalFrameCollector() throw();
  void setMinimumDistance(float minDistance) throw();
  void setRigidBody(hkReferencedObject *rigidBody) throw();

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkbRagdollInterface;

class hkbCharacter : public hkReferencedObject {
public:
  virtual void getNearbyRigidBodies(const hkVector4f &position, float maxDistance, class hkbPhysicsInterface *physicsInterface, hkArray<hkReferencedObject *> &bodies, unsigned int collisionFilterInfo, bool a, bool b);
  __forceinline void getNearbyBodies(const hkVector4f &position, float maxDistance, class hkbPhysicsInterface *physicsInterface, hkArray<hkReferencedObject *> &bodies, unsigned int collisionFilterInfo, bool a, bool b) throw() {
    getNearbyRigidBodies(position, maxDistance, physicsInterface, bodies, collisionFilterInfo, a, b);
  }
  char m_pad[0x48 - 0x10];
  hkbRagdollInterface *m_ragdollInterface;
};

class hkbPhysicsLock {
public:
  virtual void v0();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void lock();
  virtual void unlock();
  __forceinline void lockSafe() throw() { lock(); }
  __forceinline void unlockSafe() throw() { unlock(); }
};

class hkbPhysicsInterface : public hkReferencedObject {
public:
  hkbPhysicsLock m_lock;
  virtual void createRagdollInterface();
  virtual void createCharacterController();
  virtual void createRagdollController();
  virtual void isRigidBodyInWorld();
  virtual void isCollisionEnabled();
  virtual void getGravity();
  virtual void step();
  virtual void endFrame();
  virtual void getRigidBodyCenterOfMassImpl();
  virtual void setRigidBodyTransformImpl();
  virtual void getRigidBodyTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const;
  virtual void getRigidBodyFutureTransformImpl();
  virtual const hkLocalFrame *getRigidBodyLocalFrame(hkReferencedObject *rigidBody) const;
  virtual void setRigidBodyLinearVelocityImpl();
  virtual void getRigidBodyLinearVelocityImpl();
  virtual void setRigidBodyAngularVelocityImpl();
  virtual void getRigidBodyAngularVelocityImpl();
  virtual void getRigidBodyTypeImpl();
  virtual void setRigidBodyTypeImpl();
  virtual void getRigidBodyCollisionFilterInfoImpl();
  virtual void setRigidBodyCollisionFilterInfoImpl();
  virtual void disableRigidBodyCollisionImpl();
  virtual void getCharacterOfRigidBody(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute);
  __forceinline void getTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const throw() { getRigidBodyTransform(rigidBody, transformOut); }
  __forceinline const hkLocalFrame *getFrame(hkReferencedObject *rigidBody) const throw() { return getRigidBodyLocalFrame(rigidBody); }
  __forceinline void getCharacter(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute) throw() {
    getCharacterOfRigidBody(out, rigidBody, attribute);
  }
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

class hkbRagdollUtils {
public:
  static void getRigidBodiesInRagdoll(hkbPhysicsInterface *physicsInterface, const hkbRagdollInterface *ragdollInterface, unsigned int collisionFilterInfo, hkArray<hkReferencedObject *> &rigidBodies, bool onlyIncludeBodiesInWorld) throw();
};

extern int hkString_strLen(const char *src) throw();

class hkbSenseHandleModifier {
public:
  char m_pad0[0x58];
  hkbHandle m_handle;
  char m_pad1[48];
  hkbHandle *m_handleIn;
  size_t m_localFrameName;
  char m_pad2[16];
  float m_distanceOut;
  unsigned int m_collisionFilterInfo;
  char m_pad3[4];
  signed char m_sensingMode;

  const char *name() const { return reinterpret_cast<const char *>(m_localFrameName & ~size_t(1)); }

private:
  void senseInRigidBodies(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context);
};

// src: PC_PDB_2019 0x141ef4040
void hkbSenseHandleModifier::senseInRigidBodies(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context) {
  hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
  if (physicsInterface) {
    hkArray<hkReferencedObject *> rigidBodiesArray;
    switch (m_sensingMode) {
    case 3:
      if (context.m_character) {
        const hkbRagdollInterface *ragdoll = context.m_character->m_ragdollInterface;
        if (ragdoll)
          hkbRagdollUtils::getRigidBodiesInRagdoll(physicsInterface, ragdoll, m_collisionFilterInfo, rigidBodiesArray, true);
      }
      break;
    case 4:
      if (m_handleIn && m_handleIn->m_character) {
        const hkbRagdollInterface *ragdoll = m_handleIn->m_character->m_ragdollInterface;
        if (ragdoll)
          hkbRagdollUtils::getRigidBodiesInRagdoll(physicsInterface, ragdoll, m_collisionFilterInfo, rigidBodiesArray, true);
      }
      break;
    case 5:
      if (m_handleIn) {
        hkReferencedObject *rb = m_handleIn->m_rigidBody;
        if (rb)
          rigidBodiesArray.pushBack(rb);
      }
      break;
    default:
      context.m_character->getNearbyBodies(sensorPosWS, maxDistance, physicsInterface, rigidBodiesArray, m_collisionFilterInfo, m_sensingMode == 1, m_sensingMode == 2);
      break;
    }
    if (name() && hkString_strLen(name()) > 0) {
      hkbClosestLocalFrameCollector collector(name());
      collector.setMinimumDistance(minDistance);
      for (int i = 0; i < rigidBodiesArray.getSize(); i++) {
        hkReferencedObject *rb = rigidBodiesArray[i];
        if (rb) {
          hkQsTransformf rigidBodyTransform;
          physicsInterface->getTransform(rb, rigidBodyTransform);
          const hkLocalFrame *localFrame = physicsInterface->getFrame(rb);
          hkVector4f localPos;
          localPos.setTransformedInversePos(rigidBodyTransform, sensorPosWS);
          if (localFrame) {
            collector.setRigidBody(rb);
            localFrame->getNearby(localPos, maxDistance, collector);
          }
        }
      }
      if (collector.m_handle.m_frame) {
        m_handle = collector.m_handle;
        m_distanceOut = collector.m_closestDist;
      }
    } else {
      float best = 3.40282e38f;
      hkReferencedObject *nearest = 0;
      for (int i = 0; i < rigidBodiesArray.getSize(); i++) {
        hkReferencedObject *rb = rigidBodiesArray[i];
        if (rb) {
          hkQsTransformf rigidBodyTransform;
          physicsInterface->getTransform(rb, rigidBodyTransform);
          float distance = sensorPosWS.distanceTo(rigidBodyTransform.m_translation).getReal();
          if (distance >= maxDistance || distance >= best)
            continue;
          best = distance;
          nearest = rb;
        }
      }
      if (nearest) {
        m_handle.setRigidBody(nearest);
        m_distanceOut = best;
      }
    }
    if (m_handle.m_rigidBody) {
      physicsInterface->m_lock.lockSafe();
      hkbCharacter *pv;
      physicsInterface->getCharacter(pv, m_handle.m_rigidBody, 0x1400);
      physicsInterface->m_lock.unlockSafe();
      m_handle.m_character = pv;
    }
  }
}
}   // namespace ns_hkbSenseHandleModifier_senseInRigidBodies
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ef4500  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:459
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbSenseHandleModifier_senseInSkeletons {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

struct Tracks {
  char header[20];
  short worldFromModelOffset;
  const hkVector4f &position() const {
    return *reinterpret_cast<const hkVector4f *>(
        reinterpret_cast<const char *>(this) + worldFromModelOffset);
  }
};
struct hkbGeneratorOutput {
  Tracks *tracks;
};
class hkbCharacter : public hkReferencedObject {
public:
  virtual void characterOperation();
  virtual void getNearbyCharacters(float range, hkArray<hkbCharacter *> &out);
  char characterState[32];
  hkbGeneratorOutput *output;
};
struct hkbContext {
  hkbCharacter *m_character;
};
class hkLocalFrame;
class hkbHandle : public hkReferencedObject {
public:
  hkLocalFrame* m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  void set(const hkbHandle &other) {
    m_frame = other.m_frame;
    m_rigidBody = other.m_rigidBody;
    m_character = other.m_character;
    m_animationBoneIndex = other.m_animationBoneIndex;
  }
};
class hkLocalFrameGroup;
class hkbClosestLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *);
  virtual ~hkbClosestLocalFrameCollector();
  char collectorState[8];
  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  hkLocalFrameGroup* m_group;
  void setMinimumDistance(float);
};
class hkbSenseHandleModifier {
public:
  char modifierState[88];
  hkbHandle m_handle;
  char ranges[48];
  hkbHandle *m_handleIn;
  size_t m_localFrameName;
  char configuration[16];
  float m_distanceOut;
  char boneIndices[8];
  signed char m_sensingMode;
  const char *name() const {
    return reinterpret_cast<const char *>(m_localFrameName & ~size_t(1));
  }

private:
  friend void hkbSenseHandleModifier_senseInSkeletons(hkbSenseHandleModifier *, const hkVector4f &, float,
                            float, const hkbContext &);
  void senseInSkeleton(const hkVector4f &, float, hkbCharacter &,
                       hkbClosestLocalFrameCollector &);
};
extern int hkString_strLen(const char *);

void hkbSenseHandleModifier_senseInSkeletons(hkbSenseHandleModifier *modifier, const hkVector4f &sensorPosWS,
                   float minDistance, float maxDistance,
                   const hkbContext &context) {
  hkArray<hkbCharacter *> characters;
  switch (modifier->m_sensingMode) {
  case 6:
    context.m_character->getNearbyCharacters(maxDistance, characters);
    break;
  case 7: {
    hkbCharacter *character = context.m_character;
    characters.pushBack(character);
    break;
  }
  case 8:
    if (modifier->m_handleIn && modifier->m_handleIn->m_character)
      characters.pushBack(modifier->m_handleIn->m_character);
    break;
  }
  if (modifier->name() && hkString_strLen(modifier->name()) > 0) {
    hkbClosestLocalFrameCollector collector(modifier->name());
    collector.setMinimumDistance(minDistance);
    for (int i = 0; i < characters.getSize(); ++i)
      modifier->senseInSkeleton(sensorPosWS, maxDistance, *characters[i], collector);
    if (collector.m_handle.m_frame) {
      hkbHandle &out = modifier->m_handle;
      const hkbHandle &src = collector.m_handle;
      out.m_frame = src.m_frame;
      out.m_rigidBody = src.m_rigidBody;
      out.m_character = src.m_character;
      out.m_animationBoneIndex = src.m_animationBoneIndex;
      modifier->m_distanceOut = collector.m_closestDist;
    }
  } else {
    float best = 3.40282e38f;
    hkbCharacter *nearest = 0;
    for (int i = 0; i < characters.getSize(); ++i) {
      hkbCharacter *c = characters[i];
      float distance =
          sensorPosWS.distanceTo(c->output->tracks->position()).getReal();
      if (distance >= best)
        continue;
      best = distance;
      nearest = c;
    }
    modifier->m_distanceOut = best;
    modifier->m_handle.m_character = nearest;
  }
}
}   // namespace ns_hkbSenseHandleModifier_senseInSkeletons
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ef48a0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:541
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbSenseHandleModifier_senseInGroup {
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;
class hkLocalFrameGroup;
class hkLocalFrame;


class hkLocalFrame : public hkReferencedObject {
public:
  virtual void getLocalTransform();
  virtual void setLocalTransform();
  virtual void getLocalPosition();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  virtual const char *getName() const;
  virtual void getParentFrame();
  virtual void setParentFrame();
  virtual void getNumChildFrames();
  virtual void getChildFrame();
  virtual const hkLocalFrameGroup *getGroup() const;
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *name);
  virtual ~hkbClosestLocalFrameCollector();
  void setMinimumDistance(float minDistance);
  void setGroup(const hkLocalFrameGroup *group);
  void setRigidBody(hkReferencedObject *rigidBody);

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkaSkeleton : public hkReferencedObject {
public:
  char m_pad[0x28 - 0x10];
  hkArray<char> m_bones;
};

class hkbRagdollInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void isInWorld();
  virtual void clone();
  virtual void scaleBy();
  virtual hkReferencedObject *getRigidBodyOfBone(int index) const;
  virtual void getConstraintOfBone();
  virtual void updateConstraints();
  virtual const hkaSkeleton *getSkeleton() const;
};

class hkbCharacter {
public:
  char m_pad[0x48];
  hkbRagdollInterface *m_ragdollInterface;
};

class hkbPhysicsInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void createRagdollInterface();
  virtual void createCharacterController();
  virtual void createRagdollController();
  virtual void isRigidBodyInWorld();
  virtual void isCollisionEnabled();
  virtual void getGravity();
  virtual void step();
  virtual void endFrame();
  virtual void getRigidBodyCenterOfMassImpl();
  virtual void setRigidBodyTransformImpl();
  virtual void getRigidBodyTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const;
  virtual void getRigidBodyFutureTransformImpl();
  virtual const hkLocalFrame *getRigidBodyLocalFrame(hkReferencedObject *rigidBody) const;
};

class hkbContext {
public:
  hkbPhysicsInterface *getPhysicsInterface() const;
};

class hkbSenseHandleModifier {
public:
  char m_pad0[88];
  hkbHandle m_handle;
  char m_pad1[48];
  hkbHandle *m_handleIn;
  size_t m_localFrameName;
  char m_pad2[16];
  float m_distanceOut;

private:
  void senseInGroup(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context);
  void senseInSkeleton(const hkVector4f &sensorPosWS, float maxDistance, hkbCharacter &c, hkbClosestLocalFrameCollector &collector);
  static __forceinline void senseInRigidBody(hkbPhysicsInterface *physicsInterface, const hkVector4f &sensorPosWS, float maxDistance, hkReferencedObject *rb, hkbClosestLocalFrameCollector &collector) {
    hkQsTransformf transform;
    physicsInterface->getRigidBodyTransform(rb, transform);
    const hkLocalFrame *localFrame = physicsInterface->getRigidBodyLocalFrame(rb);
    hkVector4f localPos;
    localPos.setTransformedInversePos(transform, sensorPosWS);
    if (localFrame) {
      collector.setRigidBody(rb);
      localFrame->getNearbyFrames(localPos, maxDistance, collector);
    }
  }
};

// src: PC_PDB_2019 0x141ef48a0
void hkbSenseHandleModifier::senseInGroup(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context) {
  if (m_handleIn && m_handleIn->m_frame && m_handleIn->m_frame->getGroup()) {
    hkbClosestLocalFrameCollector collector(reinterpret_cast<const char *>(m_localFrameName & ~size_t(1)));
    collector.setMinimumDistance(minDistance);
    collector.setGroup(m_handleIn->m_frame->getGroup());
    hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
    if (physicsInterface && m_handleIn->m_rigidBody) {
      if (m_handleIn->m_character == 0) {
        senseInRigidBody(physicsInterface, sensorPosWS, maxDistance, m_handleIn->m_rigidBody, collector);
      } else {
        hkbRagdollInterface *ragdoll = m_handleIn->m_character->m_ragdollInterface;
        for (int i = 0; i < (hkInt16)ragdoll->getSkeleton()->m_bones.getSize(); i++) {
          hkReferencedObject *rb = ragdoll->getRigidBodyOfBone(i);
          if (rb) {
            senseInRigidBody(physicsInterface, sensorPosWS, maxDistance, rb, collector);
          }
        }
      }
    } else {
      senseInSkeleton(sensorPosWS, maxDistance, *m_handleIn->m_character, collector);
    }
    if (collector.m_handle.m_frame) {
      m_handle = collector.m_handle;
      m_distanceOut = collector.m_closestDist;
    }
  }
}
}   // namespace ns_hkbSenseHandleModifier_senseInGroup
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ef5020  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:67
namespace ns_hkbSenseHandleModifier_ctor_hkFinishLoadedObjectFlag {




class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();
    char pad08[0x43 - 0x8];
    uint8_t m_type;                 // 0x43
    char pad44[0x58 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbCharacter;

// src: RTTI (vtable ??_7hkbHandle@@6B@)
class hkbHandle
{
public:
    hkbHandle() : m_referenceCount(1), m_memSizeAndFlags(0xffff), m_character(0) {}
    virtual ~hkbHandle();
    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0a
    char pad0c[0x18 - 0x0c];
    hkbCharacter* m_character;          // 0x18
    char pad20[0x38 - 0x20];
};

// src: RTTI (vtable ??_7hkbSenseHandleModifier@@6B@)
class hkbSenseHandleModifier : public hkbModifier
{
public:
    hkbSenseHandleModifier(hkFinishLoadedObjectFlag flag);
    virtual ~hkbSenseHandleModifier();

    hkbHandle m_handle;                 // 0x58
    char pad90[0xc0 - 0x90];
    hkStringPtr m_localFrameName;       // 0xc0
    hkStringPtr m_sensorLocalFrameName; // 0xc8
};

// src: PC_PDB_2019 0x141ef5020
hkbSenseHandleModifier::hkbSenseHandleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), m_localFrameName(flag), m_sensorLocalFrameName(flag)
{
    if (flag.m_finishing)
        m_type = 0x61;
}
}   // namespace ns_hkbSenseHandleModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef54c0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbSenseHandleModifier {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return p;
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};



template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x141ef54c0
    hkArray& operator=(const hkArray& a)
    {
        const int oldSize = this->m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        this->_reserve(Allocator::get(this), newSize);
        hkArrayBase<T>::destruct(this->m_data + newSize, oldSize - newSize);
        hkArrayBase<T>::copy(this->m_data, a.m_data, copiedSize);
        hkArrayBase<T>::constructWithArray(this->m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        this->m_size = newSize;
        return *this;
    }
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};





class hkUFloat8
{
public:
    hkUint8 m_value;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};
class hkbSenseHandleModifier
{
public:
    struct Range
    {
        Range(const Range& other);
        Range& operator=(const Range& other);

        hkbEventProperty m_event;
        float m_minDistance;
        float m_maxDistance;
        hkBool m_ignoreHandle;
    };
};

template hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>& hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::operator=(const hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_operator_assign_hkbSenseHandleModifier

// @f4 0x141ef5b00  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_copyFromArray {






namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hkbSenseHandleModifier {
public:
    struct Range {
        uint64_t unk00;
        hkRefPtr<hkReferencedObject> m_eventPayload;
        uint8_t unk10[0x10];
        Range(const Range& other);
        Range& operator=(const Range& other);
    };
};

// src: PC_PDB_2019 0x141ef5b00
template <>
hkArrayBase<hkbSenseHandleModifier::Range>&
hkArrayBase<hkbSenseHandleModifier::Range>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbSenseHandleModifier::Range>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbSenseHandleModifier::Range));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_copyFromArray
