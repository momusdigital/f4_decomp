// Functions of Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "havok_base.h"

// @f4 0x141ece700  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.cpp:20
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbComputeRotationToTargetModifier_ctor {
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
    HKB_NODE_TYPE_COMPUTE_ROTATION_TO_TARGET_MODIFIER = 0x46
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
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
// Entry of Havok's vector constant table: the identity rotation (0, 0, 0, 1).  src: reasoned (value read from the
// game's data; the symbol map has no name for it)
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    HK_FORCE_INLINE hkQuaternionf(const hkVector4f& v) : m_vec(v) {}
    hkVector4f m_vec;
};

// Computes the rotation that turns a facing direction toward a target.
// src: PC_PDB_2019 (class name, field names and types of 0x141ece700)
class hkbComputeRotationToTargetModifier : public hkbModifier {
public:
    hkbComputeRotationToTargetModifier();

    hkQuaternionf m_rotationOut;            // +60
    hkVector4f m_targetPosition;            // +70
    hkVector4f m_currentPosition;           // +80
    hkQuaternionf m_currentRotation;        // +90
    hkVector4f m_localAxisOfRotation;       // +A0
    hkVector4f m_localFacingDirection;      // +B0
    hkBool m_resultIsDelta;                 // +C0
};

// Sets no rotation, positions at the origin, turning about +Z and facing +X.
// src: PC_PDB_2019 0x141ece700
hkbComputeRotationToTargetModifier::hkbComputeRotationToTargetModifier() :
    hkbModifier(HKB_NODE_TYPE_COMPUTE_ROTATION_TO_TARGET_MODIFIER), m_rotationOut(g_vectorfConstants_32_m128_f32_0),
    m_targetPosition(g_vectorfConstants_2_m128_f32_0), m_currentPosition(g_vectorfConstants_2_m128_f32_0), m_currentRotation(g_vectorfConstants_32_m128_f32_0),
    m_resultIsDelta(false)
{
    m_localAxisOfRotation.m_quad = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    m_localFacingDirection.m_quad = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace ns_hkbComputeRotationToTargetModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ece790  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.cpp:34
namespace ns_hkbComputeRotationToTargetModifier_ctor_2 {
struct hkbComputeRotationToTargetModifier;
struct Object2;

struct hkbComputeRotationToTargetModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char m_resultIsDelta_m_bool; // +0xc0
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
};


extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbComputeRotationToTargetModifier_vftable[];
void hkbNode_ctor(void*, void*);

void* hkbComputeRotationToTargetModifier_ctor(hkbComputeRotationToTargetModifier* apThis, Object2* mod)
{
    hkbNode_ctor(apThis, mod);
    apThis->m0 = hkbModifier_vftable;
    apThis->m_enable_m_bool = mod->m50;
    apThis->m0 = hkbComputeRotationToTargetModifier_vftable;
    apThis->m60 = mod->m60;
    apThis->m70 = mod->m70;
    apThis->m80 = mod->m80;
    apThis->m90 = mod->m90;
    apThis->ma0 = mod->ma0;
    apThis->mb0 = mod->mb0;
    apThis->m_resultIsDelta_m_bool = mod->mc0;
    return apThis;
}
}   // namespace ns_hkbComputeRotationToTargetModifier_ctor_2

// @f4 0x141ece830  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.cpp:47
namespace ns_hkbComputeRotationToTargetModifier_activate {
extern __m128 g_vectorfConstants_32_m128_f32_0;

struct hkbComputeRotationToTargetModifier
{
    uint8_t unk00[0x60];
    __m128 field60;
};

void hkbComputeRotationToTargetModifier_activate(hkbComputeRotationToTargetModifier* object)
{
    object->field60 = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkbComputeRotationToTargetModifier_activate

// @f4 0x141ece850  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.cpp:53
namespace ns_hkbComputeRotationToTargetModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbComputeRotationToTargetModifier_ctor(uint64_t, uint64_t);

void hkbComputeRotationToTargetModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  hkbComputeRotationToTargetModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbComputeRotationToTargetModifier_cloneNode

// @f4 0x141ece8a0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.cpp:58
void hkbComputeRotationToTargetModifierUtils_modifyInternal();

void hkbComputeRotationToTargetModifier_modify(void)
{
    hkbComputeRotationToTargetModifierUtils_modifyInternal();
    return;
}

// @f4 0x141ece8b0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.cpp:39
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbComputeRotationToTargetModifier : public hkbModifier {
public:
  virtual ~hkbComputeRotationToTargetModifier();
  hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag f);
};
hkbComputeRotationToTargetModifier::hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x46;
}

// @f4 0x141ece8f0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.h:24
namespace ns_hkbComputeRotationToTargetModifier_operator_new {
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

void hkbComputeRotationToTargetModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbComputeRotationToTargetModifier_operator_new

// @f4 0x141ece920  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifier.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbComputeRotationToTargetModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ece970
namespace ns_hkbComputeRotationToTargetModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeRotationToTargetModifier_scalar_deleting_dtor
