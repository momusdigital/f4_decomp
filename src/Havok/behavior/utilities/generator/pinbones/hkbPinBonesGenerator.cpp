// Functions of Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/ChildInfo.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/Vector4.h"
#include "shared/hkObj.h"
#include "fields/hkbPinBonesGenerator.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141f51b00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbPinBonesGenerator(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141f51b20  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkbPinBonesGenerator(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141f51b50  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:21
namespace ns_hkbPinBonesGenerator_ctor {
class hkbNode_ctor_hkbNodeType_ {
public:
    explicit hkbNode_ctor_hkbNodeType_(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};


// src: RTTI.
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode_ctor_hkbNodeType_ {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_ctor_hkbNodeType_(nodeType), output(0) {}
private:
    hkbGeneratorPartitionInfo generatorState;
    hkbGeneratorSyncInfo* output;
    unsigned char generatorPadding[8];
};

struct PinBonesFields {
    PinBonesFields() throw() : m_referenceFrameGenerator(0), m_pinnedGenerator(0), m_boneIndices(0) {}
    void* m_referenceFrameGenerator;    // 0x88
    void* m_pinnedGenerator;            // 0x90
    void* m_boneIndices;                // 0x98
};

struct Fraction {
    Fraction() throw() : value(1.0f) {}
    float value;                        // 0xa0
};

// src: RTTI.
class hkbPinBonesGenerator : public hkbGenerator {
public:
    hkbPinBonesGenerator();
private:
    PinBonesFields m_fields;
    float m_fraction;
};

// src: PC_PDB_2019 0x141f51b50
hkbPinBonesGenerator::hkbPinBonesGenerator()
    : hkbGenerator(0xd)
{
    m_fraction = 1.0f;
}
}   // namespace ns_hkbPinBonesGenerator_ctor

// @f4 0x141f51de0  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:57
namespace ns_hkbPinBonesGenerator_dtor {


class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    char pad[0x88 - 0x10];
};
class hkbBoneIndexArray : public hkReferencedObject {};

class hkbPinBonesGenerator : public hkbGenerator {
public:
    virtual ~hkbPinBonesGenerator() throw();
    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;
    hkRefPtr<hkbGenerator> m_pinnedGenerator;
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;
    float m_fraction;
};

hkbPinBonesGenerator::~hkbPinBonesGenerator() throw()
{
}
}   // namespace ns_hkbPinBonesGenerator_dtor

// @f4 0x141f51f00  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:61
namespace ns_hkbPinBonesGenerator_collectBindables {
struct hkbBindableCollector;
struct hkbPinBonesGenerator;
struct hkbBoneIndexArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbPinBonesGenerator
{
    uint8_t pad0[0x98];
    hkbBoneIndexArray* m_boneIndices; // +0x98
};

struct hkbBoneIndexArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbPinBonesGenerator_collectBindables(hkbPinBonesGenerator* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_boneIndices != 0)
    {
        apArg1->m_boneIndices->collectBindables(&collector);
    }
}
}   // namespace ns_hkbPinBonesGenerator_collectBindables

// @f4 0x141f51f50  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:73
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

struct Node {
    uint8_t pad00[0x88];
    void* m_childB;
    void* m_childA;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the pin-bones generator's two child nodes.
// src: PC_PDB_2019 0x141f51f50
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if (m_childA != 0 && m_childB != 0) {
        childrenInfo.m_childInfos->setSize(2);
        childrenInfo.m_childInfos->m_data[0].m_node = m_childA;
        childrenInfo.m_childInfos->m_data[1].m_node = m_childB;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}

// @f4 0x141f52060  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:91
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbPinBonesGenerator_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  if (*(int64_t *)&((fields::hkbPinBonesGenerator *)self)->m_referenceFrameGenerator_m_pntr == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must specify a reference frame generator."));
    return 0;
  }
  if (*(int64_t *)&((fields::hkbPinBonesGenerator *)self)->m_pinnedGenerator_m_pntr == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must specify a pinnedGenerator."));
    return 0;
  }
  return 1;
}

// @f4 0x141f520c0  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:108
namespace ns_hkbPinBonesGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbPinBonesGenerator_ctor(uint64_t, uint64_t);

void hkbPinBonesGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa8));
  if (value1 == 0) {
    return;
  }
  hkbPinBonesGenerator_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbPinBonesGenerator_cloneNode

// @f4 0x141f52990  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:183
namespace ns_hkbPinBonesGenerator_updateSync {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbContext;
struct hkbCharacter;
struct hkbPinBonesGenerator;
struct Object4;
struct hkMemoryAllocator;
struct Object6;
struct hkbGeneratorSyncInfo;

class hkbBehaviorGraph;
struct hkbContext
{
    hkbCharacter* m_character; // +0x0
    hkbBehaviorGraph* m_rootBehavior; // +0x8
};

struct hkbCharacter
{
    uint8_t pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph; // +0x80
};

class hkbGenerator;
struct hkbPinBonesGenerator
{
    void updateSync(const hkbContext& context);
    uint8_t pad0[0x78];
    hkbGeneratorSyncInfo* m_syncInfo; // +0x78
    uint8_t pad80[0x10];
    hkbGenerator* m_pinnedGenerator_m_pntr; // +0x90
};

struct Object4
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

struct Object6
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

struct hkbGeneratorSyncInfo
{
    uint8_t pad0[0x8e];
    unsigned char m_isMirrored; // +0x8e
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
Object6* hkbBehaviorGraph_getNodeClone(void*, void*);
void* hkbGeneratorSyncInfo_ctor(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141f52990
void hkbPinBonesGenerator::updateSync(const hkbContext& context)
{
    void* value = context.m_rootBehavior;
    if (context.m_rootBehavior == 0)
    {
        value = context.m_character->m_behaviorGraph;
    }
    if (this->m_syncInfo == 0)
    {
        Object4* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* result2 = result->m58->blockAlloc(0xa8);
        void* value5 = result2;
        if (result2 != 0)
        {
            void* result3 = hkbGeneratorSyncInfo_ctor(result2);
            value5 = result3;
        }
        this->m_syncInfo = (hkbGeneratorSyncInfo*)value5;
    }
    hkbGeneratorSyncInfo* value6 = this->m_syncInfo;
    Object6* result4 = (Object6*)(hkbBehaviorGraph_getNodeClone(value, this->m_pinnedGenerator_m_pntr));
    hkString_memCpy(value6, result4->m78, 0xa8);
    value6->m_isMirrored = 0;
}
}   // namespace ns_hkbPinBonesGenerator_updateSync

// @f4 0x141f52a30  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:192
void hkbPinBonesGenerator_computePartitionInfo(int64_t self,int64_t *activeChildren)
{
  int64_t value1;

  value1 = *(int64_t *)(*activeChildren + 8);
  *(uint32_t *)(self + 0x50) = *(uint32_t *)(value1 + 0x50);
  *(uint32_t *)(self + 0x54) = *(uint32_t *)(value1 + 0x54);
  *(uint32_t *)(self + 0x58) = *(uint32_t *)(value1 + 0x58);
  *(uint32_t *)(self + 0x5c) = *(uint32_t *)(value1 + 0x5c);
  *(uint32_t *)(self + 0x60) = *(uint32_t *)(value1 + 0x60);
  *(uint32_t *)(self + 100) = *(uint32_t *)(value1 + 100);
  *(uint32_t *)(self + 0x68) = *(uint32_t *)(value1 + 0x68);
  *(uint32_t *)(self + 0x6c) = *(uint32_t *)(value1 + 0x6c);
  *(uint32_t *)(self + 0x70) = *(uint32_t *)(value1 + 0x70);
  *(uint32_t *)(self + 0x74) = *(uint32_t *)(value1 + 0x74);
  return;
}

// @f4 0x141f52a80  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.cpp:48
namespace ns_hkbPinBonesGenerator_ctor_hkFinishLoadedObjectFlag {

class hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbNode_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};


// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_ctor_hkFinishLoadedObjectFlag_(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbBoneIndexArray;
class hkbPinBonesGenerator : public hkbGenerator
{
public:
    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    hkbGenerator* m_referenceFrameGenerator;    // 0x88
    hkbGenerator* m_pinnedGenerator;            // 0x90
    hkbBoneIndexArray* m_boneIndices;                // 0x98
    float m_fraction;                   // 0xa0
};

// src: PC_PDB_2019 0x141f52a80
hkbPinBonesGenerator::hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xd;
}
}   // namespace ns_hkbPinBonesGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f52ad0  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.h:22
namespace ns_hkbPinBonesGenerator_operator_new {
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

void hkbPinBonesGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbPinBonesGenerator_operator_new

// @f4 0x141f52b00  Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbPinBonesGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f52b50
namespace ns_hkbPinBonesGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbPinBonesGenerator_dtor(void* self);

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
    hkbPinBonesGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPinBonesGenerator_scalar_deleting_dtor
