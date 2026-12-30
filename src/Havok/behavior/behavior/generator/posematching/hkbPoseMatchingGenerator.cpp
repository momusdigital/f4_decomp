// Functions of Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include "shared/Vector4.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/AllocatorVtable.h"
#include "shared/hkArr.h"
#include "fields/hkbPoseMatchingGenerator.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbRagdollInterface.h"

// @f4 0x1419bc110  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbPoseMatchingGenerator(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x1419bc130  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkbPoseMatchingGenerator(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1419bc160  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:46
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbPoseMatchingGenerator_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Entry of Havok's vector constant table: the identity rotation (0, 0, 0, 1).  src: reasoned (value read from the
// game's data; the symbol map has no name for it)
extern __m128 g_vectorfConstants_32_m128_f32_0;
// A generator that blends its children by weight.  src: PC_PDB_2019 (class name)
class hkbBlenderGenerator : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBlenderGenerator();
    // The node, generator and blender members.  src: reasoned (0xe0 bytes)
    uint8_t pad10[0xd0];
};
class hkaPoseMatchingUtility;

// A blender that starts the child whose pose matches the character best.
// src: PC_PDB_2019 (class name, field names and types of 0x1419bc160)
class hkbPoseMatchingGenerator : public hkbBlenderGenerator {
public:
    // src: reasoned
    enum Mode { MODE_MATCH = 0, MODE_PLAY = 1 };

    hkbPoseMatchingGenerator();

    hkQuaternionf m_worldFromModelRotation;          // +E0
    float m_blendSpeed;                              // +F0
    float m_minSpeedToSwitch;                        // +F4
    float m_minSwitchTimeNoError;                    // +F8
    float m_minSwitchTimeFullError;                  // +FC
    int m_startPlayingEventId;                       // +100
    int m_startMatchingEventId;                      // +104
    short m_rootBoneIndex;                           // +108
    short m_otherBoneIndex;                          // +10A
    short m_anotherBoneIndex;                        // +10C
    short m_pelvisIndex;                             // +10E
    hkEnum<Mode, signed char> m_mode;                // +110
    int m_currentMatch;                              // +114
    int m_bestMatch;                                 // +118
    float m_timeSinceBetterMatch;                    // +11C
    float m_error;                                   // +120
    hkBool m_resetCurrentMatchLocalTime;             // +124
    hkaPoseMatchingUtility* m_poseMatchingUtility;   // +128
};

// Sets the default matching: blend at full speed, switch after 0.2 seconds, no bones chosen yet.
// src: PC_PDB_2019 0x1419bc160
hkbPoseMatchingGenerator::hkbPoseMatchingGenerator() :
    m_blendSpeed(1.0f), m_minSpeedToSwitch(0.2f), m_minSwitchTimeNoError(0.2f), m_minSwitchTimeFullError(0.0f),
    m_startPlayingEventId(-1), m_startMatchingEventId(-1), m_rootBoneIndex(-1), m_otherBoneIndex(-1),
    m_anotherBoneIndex(-1), m_pelvisIndex(-1), m_mode(MODE_MATCH), m_currentMatch(-1), m_bestMatch(-1),
    m_timeSinceBetterMatch(0.0f), m_error(0.0f), m_resetCurrentMatchLocalTime(false), m_poseMatchingUtility(0)
{
    m_worldFromModelRotation.setIdentity();
}
}   // namespace ns_hkbPoseMatchingGenerator_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419bc210  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:58
namespace ns_hkbPoseMatchingGenerator_ctor_2 {
extern uint8_t hkbPoseMatchingGenerator_vftable[];
extern void hkString_memCpy(uint64_t, uint64_t, uint64_t);
extern void hkbBlenderGenerator_ctor_2(void);

uint64_t * hkbPoseMatchingGenerator_ctor(uint64_t *self,int64_t gen)
{
  hkbBlenderGenerator_ctor_2();
  *(uint64_t *)((int64_t)self + 0x114) = 0xffffffffffffffff;
  *self = reinterpret_cast<uint64_t>(hkbPoseMatchingGenerator_vftable);
  *(uint64_t *)((int64_t)self + 0x11c) = 0;
  *(uint8_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_resetCurrentMatchLocalTime_m_bool = 0;
  self[0x25] = 0;
  hkString_memCpy((uint64_t)(self + 0x1c), (uint64_t)(gen + 0xe0), (uint64_t)(0x31));
  return self;
}
}   // namespace ns_hkbPoseMatchingGenerator_ctor_2

// @f4 0x1419bc280  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:66
namespace ns_hkbPoseMatchingGenerator_dtor {
extern const unsigned char hkbPoseMatchingGenerator_vftable[];  // hkbPoseMatchingGenerator vftable

// hkContainerHeapAllocator::s_alloc: the fifth vtable entry frees a block.
struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};
struct HeapAllocator
{
    AllocatorVTable* vtable;
};
extern HeapAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

struct Allocator
{
    AllocatorVtable* vtable;
};

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok growable array. // src: PDB 1.10.155
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkaPoseMatchingUtility
{
    hkArray m_candidatePoses;
};
struct hkbPoseMatchingGenerator
{
    const unsigned char* vftable;                   // 0x000
    char pad008[0x120];                             // 0x008
    hkaPoseMatchingUtility* m_poseMatchingUtility;  // 0x128
};

extern "C" void hkbBlenderGenerator_dtor(hkbPoseMatchingGenerator* self);  // hkbBlenderGenerator::~hkbBlenderGenerator

// hkbPoseMatchingGenerator::~hkbPoseMatchingGenerator  // src: PC_PDB_2019 0x1419bc280
// Restores the vftable, empties the candidate-pose array, returns its storage to
// the thread's heap, then destroys the base generator.
void hkbPoseMatchingGenerator_dtor(hkbPoseMatchingGenerator* self)
{
    hkaPoseMatchingUtility* utility = self->m_poseMatchingUtility;
    self->vftable = hkbPoseMatchingGenerator_vftable;

    if (utility != nullptr)
    {
        int capacityAndFlags = utility->m_candidatePoses.m_capacityAndFlags;
        utility->m_candidatePoses.m_size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, utility->m_candidatePoses.m_data,
                32 * (capacityAndFlags & 0x3fffffff));
        }
        utility->m_candidatePoses.m_data = nullptr;
        utility->m_candidatePoses.m_capacityAndFlags = (int)0x80000000;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, utility, 48);
    }

    return hkbBlenderGenerator_dtor(self);
}
}   // namespace ns_hkbPoseMatchingGenerator_dtor

// @f4 0x1419bc320  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:74
void hkbPoseMatchingGenerator_staticClass();

void hkbPoseMatchingGenerator_getClassType(void)
{
    hkbPoseMatchingGenerator_staticClass();
    return;
}

// @f4 0x1419bcab0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:369
void hkbPoseMatchingGenerator_updateInternal(void* self);
void hkbBlenderGenerator_update(void* self, void* arg, float value);

void hkbPoseMatchingGenerator_update(void* self, void* arg, float value)
{
    hkbPoseMatchingGenerator_updateInternal(self);
    hkbBlenderGenerator_update(self, arg, value);
}

// @f4 0x1419bcaf0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:378
void hkbPoseMatchingGenerator_handleEvent(int64_t self,uint64_t context,int *e)
{
  if (*e == ((fields::hkbPoseMatchingGenerator *)self)->m_startPlayingEventId) {
    *(uint8_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_mode_m_storage = 1;
    return;
  }
  if (*e == ((fields::hkbPoseMatchingGenerator *)self)->m_startMatchingEventId) {
    *(uint8_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_resetCurrentMatchLocalTime_m_bool = 1;
    *(uint8_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_mode_m_storage = 0;
  }
  return;
}

// @f4 0x1419bcb30  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:391
namespace ns_hkbPoseMatchingGenerator_deactivate {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x1419bcb30 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
void hkbBlenderGenerator_deactivate(uint8_t*, uint8_t*);

void hkbPoseMatchingGenerator_deactivate(uint8_t* self, uint8_t* context)
{
    uint64_t v0;
    uint64_t t0;
    uint32_t t1;
    uint32_t t2;
    uint64_t r3;
    hkbBlenderGenerator_deactivate(self, context);
    t0 = *(uint64_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_poseMatchingUtility;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0xc);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = 0;
        if (((int32_t)t1 >= 0)) {
            ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)((uint8_t*)(uint8_t*)t0), ((t1 & 0x3fffffff) * 32));
        }
        *(uint64_t*)((uint8_t*)(uint8_t*)t0) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0xc) = 0x80000000u;
        t2 = hkMemoryRouter_s_memoryRouter;
        r3 = TlsGetValue(t2);
        ((void (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r3 + 0x58)) + 0x10))(*(uint64_t*)((uint8_t*)(uint8_t*)r3 + 0x58), t0, 0x30);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_poseMatchingUtility = (uint64_t)0;
}
}   // namespace ns_hkbPoseMatchingGenerator_deactivate

// @f4 0x1419bcbd0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:400
namespace ns_hkbPoseMatchingGenerator_isValid {
// Havok behaviour-graph types; layouts and names from the 2019-10-20 PC build.
// src: PC_PDB_2019 0x1419bcbd0


class hkbCharacter;

class hkbBlenderGenerator
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;  // src: PC_PDB_2019 0x1418cbdc0

    char m_pad008[8];
};

template <class T>
struct hkRefPtr
{
    T* m_pntr;
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // 0x10
    char m_pad018[0xf0];
    short m_rootBoneIndex;     // 0x108 // src: PDB 1.10.155
    short m_otherBoneIndex;    // 0x10a // src: PDB 1.10.155
    short m_anotherBoneIndex;  // 0x10c // src: PDB 1.10.155
    short m_pelvisIndex;       // 0x10e // src: PDB 1.10.155
};

extern const char str_rootBoneIndex[];  // "rootBoneIndex"
extern const char str_otherBoneIndex[];  // "otherBoneIndex"
extern const char str_anotherBoneIndex[];  // "anotherBoneIndex"
extern const char str_pelvisIndex[];  // "pelvisIndex"
extern const char str_You_must_specify_all_four_bone_indices[];  // "You must specify all four bone indices."
extern const char str_You_must_specify_unique_bone_indices_for_2[];  // "You must specify unique bone indices for the pose matching bones."

// hkbPoseMatchingGenerator::isValid  // src: PC_PDB_2019 0x1419bcbd0
// Requires the base generator to be valid, all four bone indices to be set
// (directly or through the variable binding set) and the first three to be
// distinct when they are set directly.
bool hkbPoseMatchingGenerator_isValid(const hkbPoseMatchingGenerator* self, const hkbCharacter* character, hkStringPtr& errorString)
{
    if (!self->hkbBlenderGenerator::isValid(character, errorString))
        return false;

    hkbVariableBindingSet* bindingSet = self->m_variableBindingSet.m_pntr;

    bool hasRootBone = self->m_rootBoneIndex >= 0
        || bindingSet != nullptr && bindingSet->findBindingByMemberPath(str_rootBoneIndex) != nullptr;
    bool hasOtherBone = self->m_otherBoneIndex >= 0
        || bindingSet != nullptr && bindingSet->findBindingByMemberPath(str_otherBoneIndex) != nullptr;
    bool hasAnotherBone = self->m_anotherBoneIndex >= 0
        || bindingSet != nullptr && bindingSet->findBindingByMemberPath(str_anotherBoneIndex) != nullptr;
    bool hasPelvis = self->m_pelvisIndex >= 0
        || bindingSet != nullptr && bindingSet->findBindingByMemberPath(str_pelvisIndex) != nullptr;

    if (hasRootBone + hasOtherBone + hasAnotherBone + hasPelvis < 4)
    {
        errorString = str_You_must_specify_all_four_bone_indices;
        return false;
    }

    short rootBoneIndex = self->m_rootBoneIndex;
    if (rootBoneIndex < 0)
        return true;

    short otherBoneIndex = self->m_otherBoneIndex;
    if (otherBoneIndex < 0)
        return true;

    short anotherBoneIndex = self->m_anotherBoneIndex;
    if (anotherBoneIndex < 0
        || rootBoneIndex != otherBoneIndex && rootBoneIndex != anotherBoneIndex && otherBoneIndex != anotherBoneIndex)
        return true;

    errorString = str_You_must_specify_unique_bone_indices_for_2;
    return false;
}
}   // namespace ns_hkbPoseMatchingGenerator_isValid

// @f4 0x1419bcd50  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:484
namespace ns_hkbPoseMatchingGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbPoseMatchingGenerator_ctor(uint64_t, uint64_t);

void hkbPoseMatchingGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x130));
  if (value1 == 0) {
    return;
  }
  hkbPoseMatchingGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbPoseMatchingGenerator_cloneNode

// @f4 0x1419bcda0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:489
namespace ns_hkbPoseMatchingGenerator_getActiveEvents {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct EventMap {
    unsigned long long opaque;
};

struct hkbPoseMatchingGenerator {
    unsigned char pad00[0x100];      // +0x00 .. +0xff
    int m_startPlayingEventId;       // +0x100
};

extern void hkMapBase_insert_uint64(EventMap* activeEvents, const void* table,
                          long long index, int one);

// src: PC_PDB_2019 0x1419bcda0
void hkbPoseMatchingGenerator_getActiveEvents(const hkbPoseMatchingGenerator* self, EventMap* activeEvents)
{
    int raw = self->m_startPlayingEventId;
    if (raw < 0) {
        return;
    }
    long long index = raw;
    hkMapBase_insert_uint64(activeEvents, &hkContainerHeapAllocator_s_alloc, index, 1);
}
}   // namespace ns_hkbPoseMatchingGenerator_getActiveEvents

// @f4 0x1419bcdd0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.cpp:450
namespace ns_hkbPoseMatchingGenerator_updateSync {
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
class hkbGenerator;

class hkbGeneratorSyncInfo {
public:
  hkbGeneratorSyncInfo() throw();
  static void *operator new(size_t n) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  void setUnsyncable() {
    m_numSyncPoints = 0;
    m_duration = 0.0f;
    m_localTime = 0.0f;
    m_playbackSpeed = 1.0f;
    m_nativePlaybackSpeed = 1.0f;
    m_fraction = -1.0f;
  }
  char m_syncPoints[0x80];
  float m_duration, m_localTime, m_playbackSpeed;
  hkInt8 m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  char m_syncPointsOfInterval[0x10];
  float m_fraction;
  float m_nativePlaybackSpeed;
};

class hkbCharacter {
public:
  char state[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

extern hkbNode *hkbBehaviorGraph_getNodeClone(const hkbBehaviorGraph *self, hkbNode *nodeTemplate) throw();
extern void hkbBehaviorGraph_setActiveGeneratorLocalTime(hkbBehaviorGraph *self, const hkbContext &context, hkbGenerator *generatorTemplate,
                          float localTime) throw();

class hkbNode {
public:
  virtual void vslot();
  char m_nodeData[0x70];
};
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorSyncInfo *m_syncInfo;
};
struct hkbBlenderGeneratorChild {
  char m_pad[0x30];
  hkbGenerator *m_generator;
};
struct ChildInternalState {
  hkBool m_isActive, m_syncNextFrame;
};
class hkbBlenderGenerator : public hkbGenerator {
public:
  char m_pad[0x20];
  hkArray<hkbBlenderGeneratorChild *> m_children;
  hkArray<ChildInternalState> m_childInternalStates;
  virtual void updateSync(const hkbContext &context);
};
class hkbPoseMatchingGenerator : public hkbBlenderGenerator {
public:
  char m_pad2[0x50];
  hkInt8 m_mode;
  int m_currentMatch;
  int m_bestMatch;
  float m_timeSinceBetterMatch, m_error;
  hkBool m_resetCurrentMatchLocalTime;
  virtual void updateSync(const hkbContext &context);
};

// src: PC_PDB_2019 0x1419bcdd0
void hkbPoseMatchingGenerator::updateSync(const hkbContext &context) {
  if (m_mode == 1) {
    hkbBlenderGenerator::updateSync(context);
    return;
  }
  if (!m_syncInfo)
    m_syncInfo = new hkbGeneratorSyncInfo();
  m_syncInfo->setUnsyncable();
  hkbBehaviorGraph *rootBehavior = context.getRootBehavior();
  for (int i = 0; i < m_children.getSize(); i++) {
    if (m_childInternalStates[i].m_isActive) {
      hkbGenerator *const generator = m_children[i]->m_generator;
      hkbGenerator *clone = static_cast<hkbGenerator *>(hkbBehaviorGraph_getNodeClone(rootBehavior, generator));
      if (!clone->m_syncInfo)
        clone->m_syncInfo = new hkbGeneratorSyncInfo();
      hkbGeneratorSyncInfo *cloneSync = clone->m_syncInfo;
      cloneSync->setUnsyncable();
      cloneSync->m_playbackSpeed = 0.0f;
      if (i == m_currentMatch && m_resetCurrentMatchLocalTime) {
        hkbBehaviorGraph_setActiveGeneratorLocalTime(rootBehavior, context, m_children[i]->m_generator, 0.0f);
        m_resetCurrentMatchLocalTime = false;
      }
    }
  }
}
}   // namespace ns_hkbPoseMatchingGenerator_updateSync

// @f4 0x1419bd640  Havok/animation/animation/rig/hkaPoseMatchingUtility.h:22
namespace ns_hkaPoseMatchingUtility_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkaPoseMatchingUtility_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkaPoseMatchingUtility_operator_new

// @f4 0x1419bd670  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGenerator.h:28
namespace ns_hkbPoseMatchingGenerator_operator_new {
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

void hkbPoseMatchingGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbPoseMatchingGenerator_operator_new

// @f4 0x1419bd6a0  Havok/animation/animation/rig/hkaPoseMatchingUtility.h:22
namespace ns_hkaPoseMatchingUtility_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkaPoseMatchingUtility_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x30));
  }
  return;
}
}   // namespace ns_hkaPoseMatchingUtility_operator_delete

// @f4 0x1419bd6f0
namespace ns_hkaPoseMatchingUtility_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkaPoseMatchingUtility_scalar_deleting_dtor

// @f4 0x1419bd780  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.inl:33
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
// The SDK's constant tables have no names in the symbol map; bind them to their address placeholders.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// The table is declared inside namespace hkMath; give it C linkage so the placeholder name resolves.
namespace hkMath { extern "C" __declspec(align(16)) const int hkMath_hkSse_floatTwo[4]; }

class hkaSkeleton;


// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<int> m_bones;   // element type not needed here
};

// The game inlines getNumBones here (it is also emitted out of line).
inline hkInt16 hkbRagdollInterface::getNumBones() const
{
    return (hkInt16)getSkeleton()->m_bones.getSize();
}

// src: PC_PDB_2019 0x1419bd780
void hkbRagdollInterface::getPoseModelSpace(hkQsTransformf* poseModelSpaceOut, const hkQsTransformf& worldFromModel) const
{
    getPoseWorldSpace(poseModelSpaceOut);
    const int numBones = getNumBones();

    hkQsTransformf modelFromWorld;
    modelFromWorld.setInverse(worldFromModel);

    for (int i = 0; i < numBones; i++)
    {
        poseModelSpaceOut[i].setMul(modelFromWorld, poseModelSpaceOut[i]);
    }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
