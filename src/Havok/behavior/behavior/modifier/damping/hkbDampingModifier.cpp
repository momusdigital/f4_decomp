// Functions of Havok/behavior/behavior/modifier/damping/hkbDampingModifier in the original source (src: PDB 1.10.155).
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
#include "fields/hkbDampingModifier.h"

// @f4 0x141ece9d0  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.cpp:28
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbDampingModifier_ctor {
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
    HKB_NODE_TYPE_DAMPING_MODIFIER = 0x47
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

// Smooths a value or a vector with a PID controller.  src: PC_PDB_2019 (class name, field names and types of 0x141ece9d0)
class hkbDampingModifier : public hkbModifier {
public:
    hkbDampingModifier();

    float m_kP;                       // +58
    float m_kI;                       // +5C
    float m_kD;                       // +60
    hkBool m_enableScalarDamping;     // +64
    hkBool m_enableVectorDamping;     // +65
    float m_rawValue;                 // +68
    float m_dampedValue;              // +6C
    hkVector4f m_rawVector;           // +70
    hkVector4f m_dampedVector;        // +80
    hkVector4f m_vecErrorSum;         // +90
    hkVector4f m_vecPreviousError;    // +A0
    float m_errorSum;                 // +B0
    float m_previousError;            // +B4
};

// Sets the default gains for scalar damping; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ece9d0
hkbDampingModifier::hkbDampingModifier() :
    hkbModifier(HKB_NODE_TYPE_DAMPING_MODIFIER), m_kP(0.2f), m_kI(0.015f), m_kD(-0.1f), m_enableScalarDamping(true),
    m_enableVectorDamping(false), m_rawValue(0.0f), m_dampedValue(0.0f), m_rawVector(g_vectorfConstants_2_m128_f32_0),
    m_dampedVector(g_vectorfConstants_2_m128_f32_0), m_vecErrorSum(g_vectorfConstants_2_m128_f32_0), m_vecPreviousError(g_vectorfConstants_2_m128_f32_0), m_errorSum(0.0f),
    m_previousError(0.0f)
{
    m_userData |= 1;
}
}   // namespace ns_hkbDampingModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecea70  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.cpp:40
namespace ns_hkbDampingModifier_ctor_2 {
struct hkbDampingModifier;
struct Object2;

struct hkbDampingModifier
{
    uint8_t pad0[0x50];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x13];
    int m6c; // +0x6c
    uint8_t pad70[0x10];
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    void* mb0; // +0xb0
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbDampingModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor(void*, void*);

void* hkbDampingModifier_ctor(Object2* apArg1, hkbDampingModifier* that)
{
    hkbNode_ctor(apArg1, that);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = that->m_enable_m_bool;
    apArg1->m0 = hkbDampingModifier_vftable;
    apArg1->m90 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->ma0)[0] = g_vectorfConstants_2_m128_f32_0;
    apArg1->m30 |= 1;
    apArg1->mb0 = 0;
    hkString_memCpy(&apArg1->m58, &that->m58, 0x28);
    apArg1->m80 = _mm_setzero_ps();
    apArg1->m6c = 0;
    return apArg1;
}
}   // namespace ns_hkbDampingModifier_ctor_2

// @f4 0x141eceb10  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.cpp:66
namespace ns_hkbDampingModifier_activate {
struct hkbDampingModifier
{
    uint8_t unk00[0x6c];
    uint32_t m_dampedValue;
    uint8_t unk70[0x10];
    __m128 unk80;
    __m128 unk90;
    __m128 unka0;
    uint64_t unkb0;
};

void hkbDampingModifier_activate(hkbDampingModifier* object)
{
    object->m_dampedValue = 0;
    object->unkb0 = 0;
    object->unk80 = _mm_setzero_ps();
    object->unk90 = _mm_setzero_ps();
    object->unka0 = _mm_setzero_ps();
}
}   // namespace ns_hkbDampingModifier_activate

// @f4 0x141eceb40  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.cpp:81
namespace ns_hkbDampingModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbDampingModifier_ctor(uint64_t, uint64_t);

void hkbDampingModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xc0));
  if (value1 == 0) {
    return;
  }
  hkbDampingModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbDampingModifier_cloneNode

// @f4 0x141eceb90  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.cpp:86
void hkbDampingModifierUtils_modifyInternal();

void hkbDampingModifier_modify(void)
{
    hkbDampingModifierUtils_modifyInternal();
    return;
}

// @f4 0x141eceba0  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.cpp:54
namespace ns_hkbDampingModifier_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141eceba0
// src: RTTI (hkbDampingModifier constructor)

struct hkFinishLoadedObjectFlag
{
    int flag;
};

extern "C" {
    void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
    extern const void* const hkbDampingModifier_vftable[];
}

struct hkbDampingModifier
{
    const void* vtable;
    char unk08[0x3b];
    uint8_t m_type;
    uint64_t m_nodeInfo;
};

hkbDampingModifier* hkbDampingModifier_ctor_hkFinishLoadedObjectFlag(hkbDampingModifier* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag);
    self->vtable = hkbDampingModifier_vftable;
    if (flag.flag != 0)
        self->m_type = 0x47;
    *(uint64_t *)&((fields::hkbDampingModifier *)self)->m_userData |= 1;
    return self;
}
}   // namespace ns_hkbDampingModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecebf0  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.h:25
namespace ns_hkbDampingModifier_operator_new {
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

void hkbDampingModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDampingModifier_operator_new

// @f4 0x141ecec20  Havok/behavior/behavior/modifier/damping/hkbDampingModifier.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDampingModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ecec70
namespace ns_hkbDampingModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbDampingModifier_scalar_deleting_dtor
