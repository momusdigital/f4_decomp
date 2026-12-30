// Functions of Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"
#include "hkbContext.h"

// @f4 0x141ecf1c0  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:32
namespace ns_hkbDetectCloseToGroundModifier_ctor {
enum hkbNodeType { HKB_NODE_TYPE_DETECT_CLOSE_TO_GROUND_MODIFIER = 0x5c };



template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};

class hkbEventBase
{
public:
    enum SystemEventIds { EVENT_ID_NULL = -1 };
    hkbEventBase() {}

    int m_id;                               // 0x00
    hkRefPtr<hkbEventPayload> m_payload;    // 0x08
};

class hkbEventProperty : public hkbEventBase
{
public:
    hkbEventProperty() { m_id = EVENT_ID_NULL; }
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody[0x48];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: RTTI
class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    hkbDetectCloseToGroundModifier();
private:
    hkbEventProperty m_closeToGroundEvent;  // 0x58
    float m_closeToGroundHeight;            // 0x68
    float m_raycastDistanceDown;            // 0x6c
    uint32_t m_collisionFilterInfo;         // 0x70
    short m_boneIndex;                      // 0x74
    short m_animBoneIndex;                  // 0x76
    hkBool m_isCloseToGround;               // 0x78
};

// src: PC_PDB_2019 0x141ecf1c0
hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier()
    : hkbModifier(HKB_NODE_TYPE_DETECT_CLOSE_TO_GROUND_MODIFIER),
      m_closeToGroundHeight(0.5f),
      m_raycastDistanceDown(0.8f),
      m_collisionFilterInfo(3),
      m_boneIndex(-1),
      m_animBoneIndex(-1),
      m_isCloseToGround(false)
{
}
}   // namespace ns_hkbDetectCloseToGroundModifier_ctor

// @f4 0x141ecf220  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:38
namespace ns_hkbDetectCloseToGroundModifier_ctor_2 {
struct hkbDetectCloseToGroundModifier;
struct Object2;
struct Object3;

struct hkbDetectCloseToGroundModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x1f];
    unsigned char m_isCloseToGround; // +0x78
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

struct Object3
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbDetectCloseToGroundModifier_vftable[];
void hkString_memCpy(Object3*, void*, int);
void hkbNode_ctor(void*, void*);

void* hkbDetectCloseToGroundModifier_ctor(hkbDetectCloseToGroundModifier* apArg1, Object2* mod)
{
    hkbNode_ctor(apArg1, mod);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m_enable = mod->m50;
    apArg1->m0 = hkbDetectCloseToGroundModifier_vftable;
    Object3* sub = (Object3*)&apArg1->m58;
    sub->m0 = 0xffffffff;
    sub->m8 = 0;
    apArg1->m_isCloseToGround = 0;
    hkString_memCpy(sub, &mod->m58, 0x20);
    return apArg1;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_ctor_2

// @f4 0x141ecf290  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:53
namespace ns_hkbDetectCloseToGroundModifier_activate {
class hkbDetectCloseToGroundModifier {
public:
    virtual void activate(class hkbContext const &);
};

void hkbDetectCloseToGroundModifier::activate(class hkbContext const &)
{
    *(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x78) = 0;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_activate

// @f4 0x141ecf2a0  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:130
namespace ns_hkbDetectCloseToGroundModifier_update {
class hkbNode {
public:
    virtual void v0();
};

class hkbEvent {
public:
    int32_t m_id;
    uint32_t pad04;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

struct hkbEventProperty {
    int32_t m_id;
    uint32_t pad04;
    hkbEventPayload* m_payload;
};

template <class T>
class hkQueue {
public:
    void enqueue(const T& element);
};

class hkbEventQueue {
public:
    hkQueue<hkbEvent> m_queue;
};

class hkbSymbolIdMap {
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int32_t getExternal(int32_t internalId) const;
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;

    uint64_t unk00[30];
    hkbSymbolIdMap* m_eventIdMap;
};

class hkbCharacter {
public:
    uint64_t unk00[16];
    hkbBehaviorGraph* m_behaviorGraph;
    uint64_t unk88[6];
    hkbEventQueue* m_eventQueue;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
};

class hkbModifier : public hkbNode {
public:
    virtual void v0();
    virtual void update(const hkbContext& context, float timestep);

    uint64_t unk08[10];
};

class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    virtual void update(const hkbContext& context, float timestep);

    hkbEventProperty m_closeToGroundEvent;
    float m_closeToGroundHeight;
    float m_raycastDistanceDown;
    uint32_t m_collisionFilterInfo;
    int16_t m_boneIndex;
    int16_t m_animBoneIndex;
    bool m_isCloseToGround;
};

// src: PC_PDB_2019 0x141ecf2a0
void hkbDetectCloseToGroundModifier::update(const hkbContext& context, float timestep) {
    (void)timestep;
    if (m_isCloseToGround && m_closeToGroundEvent.m_id != -1) {
        hkbSymbolIdMap* eventIdMap = context.m_behavior->m_eventIdMap;
        hkbBehaviorGraph* rootBehavior = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph;
        hkbEventQueue* eventQueue = context.m_eventQueue ? context.m_eventQueue : context.m_character->m_eventQueue;

        hkbNode* sender = rootBehavior->getNodeTemplate(this);
        hkbEvent ev;
        ev.m_id = m_closeToGroundEvent.m_id;
        ev.m_payload = m_closeToGroundEvent.m_payload;
        ev.m_sender = sender;

        if (eventIdMap) {
            ev.m_id = eventIdMap->getExternal(ev.m_id);
        }
        eventQueue->m_queue.enqueue(ev);
    }
}
}   // namespace ns_hkbDetectCloseToGroundModifier_update

// @f4 0x141ecf350  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:138
struct Resolver
{
    uint8_t unk00[0x10];
    void* holder;
    uint8_t unk18[0x5c];
    int16_t boneIndexField;
    int16_t animBoneIndexField;
};

extern const char str_boneIndex[];
extern const char str_animBoneIndex[];
extern uint8_t str_You_must_specify_a_valid_bone_index_for;
extern uint8_t str_You_cannot_specify_both_a_ragdoll_bone_a;

void* hkbVariableBindingSet_findBindingByMemberPath(void* holder, const char* name);
void hkStringPtr_operator_assign_char(void*,const char*);

bool hkbDetectCloseToGroundModifier_isValid(Resolver* object, void* unused, void* target)
{
    void* holder = object->holder;
    bool hasBone = object->boneIndexField >= 0
        || (holder != 0 && hkbVariableBindingSet_findBindingByMemberPath(holder, str_boneIndex) != 0);
    bool hasAnimBone = object->animBoneIndexField >= 0
        || (holder != 0 && hkbVariableBindingSet_findBindingByMemberPath(holder, str_animBoneIndex) != 0);

    if (!hasBone)
    {
        if (!hasAnimBone)
        {
            hkStringPtr_operator_assign_char(target, (const char*)&str_You_must_specify_a_valid_bone_index_for);
            return false;
        }
    }
    else
    {
        if (hasAnimBone)
        {
            hkStringPtr_operator_assign_char(target, (const char*)&str_You_cannot_specify_both_a_ragdoll_bone_a);
            return false;
        }
    }
    return true;
}

// @f4 0x141ecf460  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:58
namespace ns_hkbDetectCloseToGroundModifier_modify {
class hkaSkeleton;
class hkbGeneratorOutput {
public:
    enum { worldFromModelTrack = 0, poseTrack = 2, invalidTrack = 0x10 };
    // The track headers start on a 16-byte boundary.
    struct __declspec(align(16)) TrackMasterHeader {
        uint32_t numBytes;
        int numTracks;
    };
    // Track field names describe their use.
    struct TrackHeader {
        short capacity, numData, dataOffset, elementSizeBytes;
        float onFraction;
        hkUint8 flags, type;
    };
    struct Tracks {
        TrackMasterHeader masterHeader;
        TrackHeader trackHeaders[1]; // variable length
    };
    Tracks* m_tracks;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkArray<class hkaSkeletonMapper*> m_retargetingSkeletonMappers;
    hkRefPtr<hkaSkeleton> m_animationSkeleton;
};

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface* clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject* getRigidBodyOfBone(int) const;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
    virtual hkBool castRay(const hkVector4f&, const hkVector4f&, float&, hkVector4f&);
    virtual hkBool castRay(const hkVector4f&, const hkVector4f&, unsigned, float&, hkVector4f&);
    virtual void getNearbyRigidBodies(const hkVector4f&, float, unsigned, hkArray<hkReferencedObject*>&) const;
    virtual void lock();
    virtual void unlock();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup*, const class hkRootLevelContainer&) const;
    virtual class hkbCharacterController* createCharacterController(const struct hkbCharacterControllerSetup&, const struct hkbCharacterControllerInstanceSetup&) const;
    virtual class hkbRagdollController* createRagdollController(const struct hkbRagdollControllerSetup&, const struct hkbRagdollControllerInstanceSetup&) const;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject*) const;
    virtual hkBool isCollisionEnabled(unsigned, unsigned) const;
    virtual void getGravity(hkVector4f&) const;
    virtual void step(float);
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f&) const;
    virtual void setRigidBodyTransformImpl(hkReferencedObject*, const hkQsTransformf&) const;
    virtual void getRigidBodyTransformImpl(hkReferencedObject*, hkQsTransformf&) const;
};

class hkbCharacter : public hkReferencedObject {
public:
    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod, m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<class hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<class hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<class hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<class hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbPhysicsInterface* getPhysicsInterface() const;
    const hkVector4f& getWorldUpWS() const;
};
class hkbGeneratorOutputUtils {
public:
    static bool isBoneWithinRange(const hkbGeneratorOutput&, const hkaSkeleton&, short, short);
};
class hkbLodUtils {
public:
    static void transformLocalBoneToModelBone(int, const hkbGeneratorOutput&, const hkaSkeleton*, hkQsTransformf&);
};

// Base-class member names follow the reflected class members.
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    class hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
    hkBool m_enable;
};
class hkbDetectCloseToGroundModifier : public hkbModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    hkbEventProperty m_closeToGroundEvent;
    float m_closeToGroundHeight, m_raycastDistanceDown;
    unsigned m_collisionFilterInfo;
    short m_boneIndex, m_animBoneIndex;
    hkBool m_isCloseToGround;
};

// src: PC_PDB_2019 0x141ecf460
void hkbDetectCloseToGroundModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbSpatialQueryInterface* __restrict query = context.m_character->getSpatialQueryInterface();
    if (!query || inOut.m_tracks->masterHeader.numTracks <= hkbGeneratorOutput::poseTrack ||
        ((&inOut.m_tracks)[0]->trackHeaders[hkbGeneratorOutput::poseTrack].flags & hkbGeneratorOutput::invalidTrack))
        return;

    const hkaSkeleton* skeleton = context.m_character->m_setup->m_animationSkeleton;
    if (!hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *skeleton, m_animBoneIndex, 0))
        return;

    float hitFraction = 3.40282e38f;
    hkVector4f fromWS;
    if (m_boneIndex != -1) {
        hkbRagdollInterface* ragdoll = context.m_character ? context.m_character->m_ragdollInterface.val() : 0;
        hkbPhysicsInterface* __restrict physics = context.getPhysicsInterface();
        if (!ragdoll || !ragdoll->getRigidBodyOfBone(m_boneIndex) || !physics) {
            m_isCloseToGround = false;
            return;
        }
        hkQsTransformf transform;
        hkReferencedObject* body = ragdoll->getRigidBodyOfBone(m_boneIndex);
        physics->getRigidBodyTransformImpl(body, transform);
        fromWS = transform.getTranslation();
    } else {
        hkQsTransformf boneMS;
        hkbLodUtils::transformLocalBoneToModelBone(m_animBoneIndex, inOut, skeleton, boneMS);
        const hkQsTransformf* worldFromModel = reinterpret_cast<const hkQsTransformf*>(
            hkAddByteOffsetConst(inOut.m_tracks, inOut.m_tracks->trackHeaders[hkbGeneratorOutput::worldFromModelTrack].dataOffset));
        fromWS.setTransformedPos(*worldFromModel, boneMS.getTranslation());
    }
    hkVector4f toWS = fromWS;
    float distance = -m_raycastDistanceDown;
    const hkVector4f& up = context.getWorldUpWS();
    toWS.m_quad = _mm_add_ps(_mm_mul_ps(up.m_quad, _mm_set1_ps(distance)), toWS.m_quad);
    hkVector4f surfaceNormalWS;
    query->lock();
    bool hit = query->castRay(fromWS, toWS, m_collisionFilterInfo, hitFraction, surfaceNormalWS);
    query->unlock();
    m_isCloseToGround = false;
    if (hit && !(hitFraction * m_raycastDistanceDown >= m_closeToGroundHeight))
        m_isCloseToGround = true;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_modify

// @f4 0x141ecf660  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:45
namespace ns_hkbDetectCloseToGroundModifier_ctor_hkFinishLoadedObjectFlag {

class hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbNode_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

// src: RTTI.
class hkbModifier : public hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) throw() : hkbNode_ctor_hkFinishLoadedObjectFlag_(flag) {}
    virtual void Update();
protected:
    unsigned char modifierData[0x58 - 0x50];
};

// src: RTTI.
class hkbDetectCloseToGroundModifier : public hkbModifier
{
public:
    hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char fields[0x80 - 0x58];
};

// src: PC_PDB_2019 0x141ecf660
hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag) throw()
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0x5c;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecf690
namespace ns_hkbDetectCloseToGroundModifier_dtor {
struct hkbDetectCloseToGroundModifier;

struct hkbDetectCloseToGroundModifier
{
    uint8_t pad0[0x60];
    hkbEventPayload* m_closeToGroundEvent_m_payload; // +0x60
};

void hkbNode_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbDetectCloseToGroundModifier_dtor(hkbDetectCloseToGroundModifier* apArg1)
{
    if (apArg1->m_closeToGroundEvent_m_payload != 0)
    {
        HkRemoveReference(apArg1->m_closeToGroundEvent_m_payload);
    }
    apArg1->m_closeToGroundEvent_m_payload = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbDetectCloseToGroundModifier_dtor

// @f4 0x141ecf6f0  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.h:22
namespace ns_hkbDetectCloseToGroundModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbDetectCloseToGroundModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDetectCloseToGroundModifier_operator_new

// @f4 0x141ecf720  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDetectCloseToGroundModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
