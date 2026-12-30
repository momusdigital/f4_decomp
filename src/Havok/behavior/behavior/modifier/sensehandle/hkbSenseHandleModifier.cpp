// Functions of Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "types/hkLocalFrame.h"
#include "types/hkLocalFrameCollector.h"
#include "types/hkbEventPayload.h"
#include "types/hkbEventQueue.h"

// @f4 0x141ef3700  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:80
namespace ns_hkbSenseHandleModifier_activate {
class hkbContext;
class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    __forceinline void clear()
    {
        m_frame = 0;
        m_rigidBody = 0;
        m_character = 0;
        m_animationBoneIndex = -1;
    }
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;
};

class hkbSenseHandleModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    char m_pad0[0x50];
    hkbHandle m_handle;
    char m_pad1[0xd8 - 0x88];
    float m_distanceOut;
    char m_pad2[0xe7 - 0xdc];
    hkBool m_foundHandleOut;
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

// src: PC_PDB_2019 0x141ef3700
void hkbSenseHandleModifier::activate(const hkbContext& context)
{
    m_distanceOut = 0.0f;
    m_foundHandleOut = false;
    m_timeSinceLastModify = 0.0f;
    m_rangeIndexForEventToSendNextUpdate = -1;
    m_handle.clear();
}
}   // namespace ns_hkbSenseHandleModifier_activate

// @f4 0x141ef37a0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:92
namespace ns_hkbSenseHandleModifier_update {
struct hkbSenseHandleModifier;
struct hkbContext;
struct hkbBehaviorGraph;
struct hkbCharacter;
struct hkbSymbolIdMap;

struct hkbSenseHandleModifier
{
    uint8_t pad0[0xa0];
    void* m_ranges_m_data;
    uint8_t pada8[0x40];
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

struct hkbContext
{
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    uint8_t pad18[0x8];
    hkbEventQueue* m_eventQueue;
};

struct hkbBehaviorGraph
{
    uint8_t pad0[0xf0];
    hkbSymbolIdMap* m_eventIdMap;
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph_m_pntr;
    uint8_t pad88[0x30];
    hkbEventQueue* m_eventQueue;
};

struct hkbSymbolIdMap
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getExternal(int, void*);
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

extern "C" hkbSenseHandleModifier* hkbBehaviorGraph_getNodeTemplate(hkbSenseHandleModifier*, hkbSenseHandleModifier*);
extern "C" void hkQueue_hkbEvent_enqueue(void*, void*);

void hkbSenseHandleModifier_update(hkbSenseHandleModifier* apArg1, const hkbContext& context, float timestep)
{
    StackObj20 tmp;
    int rangeIndex = apArg1->m_rangeIndexForEventToSendNextUpdate;
    apArg1->m_timeSinceLastModify = timestep + apArg1->m_timeSinceLastModify;
    if (rangeIndex != -1)
    {
        void* ranges = apArg1->m_ranges_m_data;
        __int64 byteOffset = ((__int64)rangeIndex) << 5;
        if ((*(int*)((uint8_t*)ranges + byteOffset)) != -1)
        {
            hkbBehaviorGraph* value3 = context.m_behavior;
            hkbSymbolIdMap* value5 = value3->m_eventIdMap;
            void* value2 = context.m_rootBehavior;
            if (value2 == 0)
            {
                value2 = context.m_character->m_behaviorGraph_m_pntr;
            }
            void* value4 = context.m_eventQueue;
            if (value4 == 0)
            {
                value4 = context.m_character->m_eventQueue;
            }
            hkbSenseHandleModifier* result = hkbBehaviorGraph_getNodeTemplate((hkbSenseHandleModifier*)value2, apArg1);
            int eventId = (*(int*)((uint8_t*)ranges + byteOffset));
            void* eventData = (*(void**)((uint8_t*)ranges + byteOffset + 0x8));
            tmp.m0 = eventId;
            tmp.m8 = eventData;
            tmp.m10 = result;
            if (value5 != 0)
            {
                tmp.m0 = value5->getExternal(eventId, eventData);
            }
            hkQueue_hkbEvent_enqueue(value4, &tmp);
        }
        apArg1->m_rangeIndexForEventToSendNextUpdate = 0xffffffff;
    }
}
}   // namespace ns_hkbSenseHandleModifier_update

// @f4 0x141ef3890  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:110
namespace ns_hkbSenseHandleModifier_deactivate {
// src: PC_PDB_2019 0x141ef3890

struct hkRefPtr {
    hkRefObj* m_pntr;
    void operator=(hkRefObj* p) {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = p;
    }
};

class hkbCharacter;
struct hkbSenseHandleModifier {
    uint8_t unk00[0x68];
    hkLocalFrame* u68;
    hkRefPtr p70;
    hkbCharacter* u78;
    int16_t u80;
    uint8_t unk82[0x2E];
    hkRefPtr pB0;
    hkRefPtr pB8;
};

void target(hkbSenseHandleModifier* self, void* context) {
    self->u68 = nullptr;
    self->p70 = nullptr;
    self->u78 = nullptr;
    self->u80 = -1;
    self->pB8 = nullptr;
    self->pB0 = nullptr;
}
}   // namespace ns_hkbSenseHandleModifier_deactivate

// @f4 0x141ef3ad0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:161
namespace ns_hkbSenseHandleModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbSenseHandleModifier_ctor(uint64_t, uint64_t);

void hkbSenseHandleModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xf0));
  if (value1 == 0) {
    return;
  }
  hkbSenseHandleModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbSenseHandleModifier_cloneNode

// @f4 0x141ef3c70  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:213
namespace ns_hkbSenseHandleModifier_computeSensorPosWS {
struct hkaSkeleton {
  uint8_t pad00[0x30];
  int32_t m_bones_m_size;
};

struct hkbCharacterSetup {
  uint8_t pad00[0x20];
  hkaSkeleton *m_animationSkeleton;
};

struct Tracks {
  uint8_t pad00[0x14];
  int16_t worldFromModelOffset;
};

struct hkbGeneratorOutput {
  Tracks *m_tracks;
};

struct hkbRagdollInterface {
  virtual void v00();
  virtual void v08();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void isInWorld();
  virtual void clone();
  virtual void scaleBy();
  virtual void *getRigidBodyOfBone(int boneIndex);
  virtual void getConstraintOfBone();
  virtual void updateConstraints();
  virtual hkaSkeleton *getSkeleton();
};

struct hkLocalFrame {
  virtual void v00();
  virtual void v08();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void getLocalTransform();
  virtual void setLocalTransform();
  virtual void getLocalPosition();
  virtual void getNearbyFrames(const __m128 *target, float maxDist, void *collector);
};

struct hkbPhysicsInterface {
  virtual void v00();
  virtual void v08();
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
  virtual void getRigidBodyTransform(void *rb, void *transformOut);
  virtual void getRigidBodyFutureTransformImpl();
  virtual hkLocalFrame *getLocalFrame(void *rb);
  virtual void setRigidBodyLinearVelocityImpl();
  virtual void getRigidBodyLinearVelocity(void *rb, __m128 *velOut);
};

struct hkbCharacter {
  uint8_t pad00[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  uint8_t pad38[0x10];
  hkbRagdollInterface *ragdollInterface;
  uint8_t pad50[0x28];
  hkbCharacterSetup *m_setup;
};

struct hkbContext {
  hkbCharacter *character;
  inline hkbRagdollInterface *getRagdollInterface() const {
    return character ? character->ragdollInterface : 0;
  }
};

struct hkbSenseHandleModifier {
  uint8_t pad00[0x90];
  __m128 sensorLocalOffset;
  uint8_t padA0[0x28];
  uint64_t m_sensorLocalFrameName;
  uint8_t padD0[0x10];
  int16_t m_sensorRagdollBoneIndex;
  int16_t m_sensorAnimationBoneIndex;
  uint8_t m_sensingMode;
  uint8_t m_extrapolateSensorPosition;
  uint8_t padE6[2];
  float m_timeSinceLastModify;
    void computeSensorPosWS(const hkbContext& context, hkbGeneratorOutput& genOutput, __m128 *sensorPosWSOut);
};

struct __declspec(align(16)) hkQsTransform_s {
  __m128 m[3];
};

struct __declspec(align(16)) hkTransform_s {
  __m128 m[4];
};

struct __declspec(align(16)) hkbClosestLocalFrameCollector_s {
  uint8_t pad00[0x20];
  void *closestLocalFrame;
  uint8_t pad28[0x68];
};

extern float real_7f7fffee;
extern void hkVector4f_setTransformedPos_hkTransformf(__m128 *, const hkTransform_s *, const __m128 *);
extern void hkVector4f_setTransformedPos_hkQsTransformf(__m128 *, const void *, const __m128 *);
extern hkbPhysicsInterface *hkbContext_getPhysicsInterface(const hkbContext *);
extern void hkbLodUtils_transformLocalBoneToModelBone(int, const hkbGeneratorOutput *, const hkaSkeleton *, hkQsTransform_s *);
extern void hkLocalFrame_getTransformToRoot(void *, hkTransform_s *);
extern void hkbClosestLocalFrameCollector_dtor(hkbClosestLocalFrameCollector_s *);
extern void hkbClosestLocalFrameCollector_ctor(hkbClosestLocalFrameCollector_s *, const char *);
extern void hkbClosestLocalFrameCollector_setRigidBody(hkbClosestLocalFrameCollector_s *, void *);

void hkbSenseHandleModifier::computeSensorPosWS(const hkbContext& context, hkbGeneratorOutput& inOut, __m128 *sensorPosWS)
{
  hkaSkeleton *skeleton = context.character->m_setup->m_animationSkeleton;
  int16_t animBoneIndex = m_sensorAnimationBoneIndex;
  hkQsTransform_s transform;
  if ((animBoneIndex >= 0) && ((int)animBoneIndex < skeleton->m_bones_m_size)) {
    hkbLodUtils_transformLocalBoneToModelBone((int)animBoneIndex, &inOut, skeleton, &transform);
    hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWS, &transform, &sensorLocalOffset);
    Tracks *hdr = inOut.m_tracks;
    hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWS, (const uint8_t *)hdr + hdr->worldFromModelOffset, sensorPosWS);
  }
  else {
    if (m_sensorRagdollBoneIndex >= 0) {
      hkbRagdollInterface *ragdoll = context.getRagdollInterface();
      hkbPhysicsInterface *physics = hkbContext_getPhysicsInterface(&context);
      if (physics && ragdoll) {
        hkaSkeleton *ragdollSkel = ragdoll->getSkeleton();
        if ((m_sensorRagdollBoneIndex < (int16_t)ragdollSkel->m_bones_m_size) &&
            (ragdoll->getRigidBodyOfBone(m_sensorRagdollBoneIndex) != 0)) {
          void *rb = ragdoll->getRigidBodyOfBone(m_sensorRagdollBoneIndex);
          physics->getRigidBodyTransform(rb, &transform);
          hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWS, &transform, &sensorLocalOffset);
          if ((m_sensorLocalFrameName & 0xfffffffffffffffeULL) != 0) {
            hkLocalFrame *localFrame = physics->getLocalFrame(rb);
            if (localFrame != 0) {
              hkbClosestLocalFrameCollector_s collector;
              hkbClosestLocalFrameCollector_ctor(&collector, (const char *)(m_sensorLocalFrameName & 0xfffffffffffffffeULL));
              hkbClosestLocalFrameCollector_setRigidBody(&collector, rb);
              localFrame->getNearbyFrames(&sensorLocalOffset, real_7f7fffee, &collector);
              if (collector.closestLocalFrame != 0) {
                hkTransform_s frameTransform;
                hkLocalFrame_getTransformToRoot(collector.closestLocalFrame, &frameTransform);
                hkVector4f_setTransformedPos_hkTransformf(sensorPosWS, &frameTransform, &sensorLocalOffset);
                hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWS, &transform, sensorPosWS);
              }
              hkbClosestLocalFrameCollector_dtor(&collector);
            }
          }
          if (m_extrapolateSensorPosition != 0) {
            __m128 rigidBodyVelocity;
            physics->getRigidBodyLinearVelocity(rb, &rigidBodyVelocity);
            *sensorPosWS = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(m_timeSinceLastModify), rigidBodyVelocity), *sensorPosWS);
          }
          return;
        }
      }
    }
    Tracks *hdr = context.character->m_generatorOutput->m_tracks;
    hkVector4f_setTransformedPos_hkQsTransformf(sensorPosWS, (const uint8_t *)hdr + hdr->worldFromModelOffset, &sensorLocalOffset);
  }
}
}   // namespace ns_hkbSenseHandleModifier_computeSensorPosWS

// @f4 0x141ef4bc0  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:620
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbSenseHandleModifier_senseInSkeleton {
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;



class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    void setCharacterAndBone(hkbCharacter* character, short animationBoneIndex);
};

struct hkaLocalFrameOnBone
{
    hkLocalFrame* m_localFrame;
    short m_boneIndex;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    char m_pad0[0x18 - 0x10];
    hkArray<short> m_parentIndices;
    char m_pad1[0x68 - 0x28];
    hkArray<hkaLocalFrameOnBone> m_localFrames;
};

class hkaSkeletonUtils
{
public:
    static void transformLocalBoneToModelBone(int boneIndex, const short* parentIndices, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelOut);
};

struct TrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
    char m_pad[2];
};

struct Tracks
{
    int m_masterHeader_m_numBytes;
    int m_masterHeader_m_numTracks;
    char m_unused[8];
    TrackHeader m_trackHeaders[1];
};

class hkbGeneratorOutput
{
public:
    Tracks* m_tracks;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x20];
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter
{
public:
    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
};

class hkbSenseHandleModifier
{
private:
    void senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector);
};

// src: PC_PDB_2019 0x141ef4bc0
void hkbSenseHandleModifier::senseInSkeleton(const hkVector4f& sensorPosWS, float maxDistance, hkbCharacter& c, hkbClosestLocalFrameCollector& collector)
{
    const hkaSkeleton* skeleton = c.m_setup->m_animationSkeleton;
    if (skeleton && c.m_generatorOutput->m_tracks->m_masterHeader_m_numTracks > 2 && !(c.m_generatorOutput->m_tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        for (int i = 0; i < skeleton->m_localFrames.getSize(); ++i)
        {
            hkQsTransformf modelFromBone;
            const Tracks* tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* poseLocal = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[2].m_dataOffset);
            hkaSkeletonUtils::transformLocalBoneToModelBone(skeleton->m_localFrames[i].m_boneIndex, skeleton->m_parentIndices.begin(), poseLocal, modelFromBone);

            tracks = c.m_generatorOutput->m_tracks;
            const hkQsTransformf* worldFromModel = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(tracks) + tracks->m_trackHeaders[0].m_dataOffset);
            hkQsTransformf worldFromBone;
            worldFromBone.setMul(*worldFromModel, modelFromBone);

            hkVector4f sensorPosBS;
            sensorPosBS.setTransformedInversePos(worldFromBone, sensorPosWS);
            collector.setCharacterAndBone(&c, skeleton->m_localFrames[i].m_boneIndex);
            skeleton->m_localFrames[i].m_localFrame->getNearbyFrames(sensorPosBS, maxDistance, collector);
        }
    }
}
}   // namespace ns_hkbSenseHandleModifier_senseInSkeleton
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ef5190  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbSenseHandleModifier_Range {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141ef5190
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad[8];
	RefHolder m_ref;
	char m_tail[0x10];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbSenseHandleModifier_Range

// @f4 0x141ef52a0
namespace ns_hkbSenseHandleModifier_Range_ctor {
struct Range;
struct Object2;

struct Range
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

Object2* hkbSenseHandleModifier_Range_ctor(Object2* apArg1, Range* apArg2)
{
    int value = apArg2->m0;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    void* value3 = apArg2->m8;
    if (apArg2->m8 != 0)
    {
        void* value2 = apArg2->m8;
        HkAddReference(apArg2->m8);
        value3 = value2;
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = value3;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_hkbSenseHandleModifier_Range_ctor

// @f4 0x141ef5360  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbSenseHandleModifier_Range_hkContainerHeapAllocator_dtor {

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    __forceinline void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    __forceinline void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbEventBase {
public:
    int m_id;                               // 00
    hkRefPtr<hkbEventPayload> m_payload;    // 08
};
class hkbEventProperty : public hkbEventBase {};
class hkbSenseHandleModifier {
public:
    struct Range {
        hkbEventProperty m_event;   // 00
        float m_minDistance;        // 10
        float m_maxDistance;        // 14
        bool m_ignoreHandle;        // 18
    };
};

// src: PC_PDB_2019 0x141ef5360
template <>
hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkbSenseHandleModifier_Range_hkContainerHeapAllocator_dtor

// @f4 0x141ef5440  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.h:28
namespace ns_hkbSenseHandleModifier_operator_new {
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

void hkbSenseHandleModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbSenseHandleModifier_operator_new

// @f4 0x141ef5470  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbSenseHandleModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef5610
namespace ns_hkbSenseHandleModifier_Range_operator_assign {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        *this = rp.m_pntr;
    }

    T* m_pntr;
};


class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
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
        Range& operator=(const Range& __that);

        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x141ef5610
hkbSenseHandleModifier::Range& hkbSenseHandleModifier::Range::operator=(const Range& __that)
{
    m_event.m_id = __that.m_event.m_id;
    m_event.m_payload = __that.m_event.m_payload;
    m_minDistance = __that.m_minDistance;
    m_maxDistance = __that.m_maxDistance;
    m_ignoreHandle = __that.m_ignoreHandle;
    return *this;
}
}   // namespace ns_hkbSenseHandleModifier_Range_operator_assign

// @f4 0x141ef5700
namespace ns_hkbSenseHandleModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSenseHandleModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbSenseHandleModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSenseHandleModifier_scalar_deleting_dtor

// @f4 0x141ef5760  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clearAndDeallocate {



class hkbSenseHandleModifier {
public:
    struct Range {
        uint64_t m_unk00;
        hkRefPtr<hkReferencedObject> m_event;   // 08
        uint64_t m_unk10;
        uint64_t m_unk18;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ef5760
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkbSenseHandleModifier::Range));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clearAndDeallocate

// @f4 0x141ef5840  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbSenseHandleModifier_Range_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141ef5890  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141ef5890
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141ef5890
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};




class hkbEventBase
{
public:
    int                       m_id;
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
        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

template void hkArrayBase<hkbSenseHandleModifier::Range>::clear();
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_clear

// @f4 0x141ef5940  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbSenseHandleModifier {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkxMaterial : public hkReferencedObject
{
};

struct Range
{
    ~Range()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    char pad00[8];
    hkxMaterial* m_pntr;    // 0x08
    char pad10[0x20 - 0x10];
};

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_clearAndDeallocate_hkbSenseHandleModifier();

    Range* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray::hkArray_clearAndDeallocate_hkbSenseHandleModifier()
{
    Range* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Range();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_s_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 32);
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbSenseHandleModifier

// @f4 0x141ef5a10  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_copy {


class hkbEventPayload : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    void operator=(const hkRefPtr<T>& p)
    {
        T* e = p.m_pntr;
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};


class hkbEventBase
{
public:
    int m_id;                               // 0x00
    hkRefPtr<hkbEventPayload> m_payload;    // 0x08
};

class hkbEventProperty : public hkbEventBase
{
};

namespace hkbSenseHandleModifier
{
    struct Range
    {
        hkbEventProperty m_event;   // 0x00
        float m_minDistance;        // 0x10
        float m_maxDistance;        // 0x14
        hkBool m_ignoreHandle;      // 0x18
    };
}

template <class T>
struct hkArrayBase
{
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ef5a10
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::copy(hkbSenseHandleModifier::Range* dst, const hkbSenseHandleModifier::Range* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i].m_event.m_id = src[i].m_event.m_id;
        dst[i].m_event.m_payload = src[i].m_event.m_payload.m_pntr;
        dst[i].m_minDistance = src[i].m_minDistance;
        dst[i].m_maxDistance = src[i].m_maxDistance;
        dst[i].m_ignoreHandle = src[i].m_ignoreHandle;
    }
}
}   // namespace ns_hkArrayBase_hkbSenseHandleModifier_Range_copy

// @f4 0x141ef5c70  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.cpp:592
namespace ns_hkbSenseHandleModifier_senseInRigidBody {
class hkbSenseHandleModifier;
struct hkVector4f {
    uint64_t unk00;
    uint64_t unk08;
};

struct hkQsTransformf {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct hkLocalFrame;
struct Arg6;

struct hkbPhysicsInterface {
    virtual void unk00();
    virtual void unk08();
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
    virtual void getRigidBodyTransformImpl(void* arg, hkQsTransformf* out);
    virtual void getRigidBodyFutureTransformImpl();
    virtual hkLocalFrame* getRigidBodyLocalFrameImpl(void* arg);
};

struct hkLocalFrame {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getLocalTransform();
    virtual void setLocalTransform();
    virtual void getLocalPosition();
    virtual void getNearbyFrames(hkVector4f* out, float value, Arg6* extra);
};

void hkVector4f_setTransformedInversePos_hkQsTransformf(hkVector4f* out, hkQsTransformf* in, void* context);
void hkbClosestLocalFrameCollector_setRigidBody(Arg6* extra, void* target);

void hkbSenseHandleModifier_senseInRigidBody(hkbSenseHandleModifier* self, hkbPhysicsInterface* physicsInterface, void* sensorPosWS, float maxDistance, hkReferencedObject* rb, Arg6* collector)
{
    hkVector4f sensorPosLS;
    hkQsTransformf transform;
    if (rb != 0) {
        physicsInterface->getRigidBodyTransformImpl(rb, &transform);
        hkLocalFrame* result = physicsInterface->getRigidBodyLocalFrameImpl(rb);
        hkVector4f_setTransformedInversePos_hkQsTransformf(&sensorPosLS, &transform, sensorPosWS);
        if (result != 0) {
            hkbClosestLocalFrameCollector_setRigidBody(collector, rb);
            result->getNearbyFrames(&sensorPosLS, maxDistance, collector);
        }
    }
}
}   // namespace ns_hkbSenseHandleModifier_senseInRigidBody
