// Functions of Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include "havok_base.h"
#include "shared/hclFloatVectorAccessor.h"
#include "types/hclSimdVectorAccessor.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f8f340  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:29
namespace ns_hclTransitionConstraintInstanceData_ctor {

extern uint8_t hclTransitionConstraintInstanceData_vftable[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];
hkResult hkArrayUtil_reserve(void* alloc, void* arr, int reqCap, int elemSize) throw();

struct hkReferencedObject {
    void* vtable;
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;

    __forceinline void initBase() {
        m_memSizeAndFlags = 0xffff;
        m_referenceCount = 1;
    }
};

struct hkArrayFloat {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void init() {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }

    __forceinline void setSize(int n, float fill) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(float));
        }
        int oldSize = m_size;
        int count = n - oldSize;
        float* dst = m_data + oldSize;
        for (int i = 0; i < count; ++i) {
            dst[i] = fill;
        }
        m_size = n;
    }
};

struct hclSimClothInstance {
    uint8_t pad0[0x20];
    int m_numParticles;
};

struct hclTransitionConstraintSet;

struct hclTransitionConstraintInstanceData : public hkReferencedObject {
    hkArrayFloat m_maxDistance;
    int m_state;
    float m_time;
    const hclTransitionConstraintSet* m_owner;

    hclTransitionConstraintInstanceData* hclTransitionConstraintInstanceData_ctor(const hclSimClothInstance* simClothInstance, const hclTransitionConstraintSet* owner);
};

hclTransitionConstraintInstanceData* hclTransitionConstraintInstanceData::hclTransitionConstraintInstanceData_ctor(const hclSimClothInstance* simClothInstance, const hclTransitionConstraintSet* owner)
{
    initBase();
    ((void**)this)[0] = hclTransitionConstraintInstanceData_vftable;
    m_maxDistance.init();
    m_owner = owner;
    m_maxDistance.setSize(simClothInstance->m_numParticles, 3.40282e38f);
    m_state = 0;
    m_time = 0.0f;
    return this;
}
}   // namespace ns_hclTransitionConstraintInstanceData_ctor

// @f4 0x141f8f400  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:44
namespace ns_hclTransitionConstraintInstanceData_transitionToAnimation {
// Sets the owner's state to 2 (+0x20; +0x24 = 0) and refills its value array (+0x10) up to its size with HK_REAL_MAX, using
// the container allocator. src: Havok (hkArray<T>::setSize(n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;


// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Owner
{
    void Reset();

    char unk00[0x10];
    LocalHkArrayBase<float> values;   // 10
    int32_t state;                        // 20
    int32_t stateData;                    // 24
};

void Owner::Reset()
{
    state = 2;
    stateData = 0;
    values._setSize(hkContainerHeapAllocator_s_alloc, values.m_size, 3.40282e+38f);
}
}   // namespace ns_hclTransitionConstraintInstanceData_transitionToAnimation

// @f4 0x141f8f4a0  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:53
namespace ns_hclTransitionConstraintInstanceData_forceSimulate {
// Resets the owner's state (+0x20, +0x24 = 0) and refills its value array (+0x10) up to its size with HK_REAL_MAX, using
// the container allocator. src: Havok (hkArray<T>::setSize(n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;


// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Owner
{
    void Reset();

    char unk00[0x10];
    LocalHkArrayBase<float> values;   // 10
    int32_t state;                        // 20
    int32_t stateData;                    // 24
};

void Owner::Reset()
{
    state = 0;
    stateData = 0;
    values._setSize(hkContainerHeapAllocator_s_alloc, values.m_size, 3.40282e+38f);
}
}   // namespace ns_hclTransitionConstraintInstanceData_forceSimulate

// @f4 0x141f8f530  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:62
namespace ns_hclTransitionConstraintInstanceData_forceAnimate {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

class hclTransitionConstraintSet;

class hclTransitionConstraintInstanceData : public hkReferencedObject
{
public:
    enum State
    {
        ACTIVE_START,
        ACTIVE_ANIMATE,
        ACTIVE_FADE_IN,
        ACTIVE_FADE_OUT
    };

    void forceAnimate();

    hkArray<hkReal> m_maxDistance;
    State m_state;
    hkReal m_time;
    const hclTransitionConstraintSet* m_owner;
};

// src: PC_PDB_2019 0x141f8f530
void hclTransitionConstraintInstanceData::forceAnimate()
{
    const int numParticles = m_maxDistance.getSize();
    m_state = ACTIVE_ANIMATE;
    m_time = 0.0f;
    m_maxDistance._setSize(hkContainerHeapAllocator_s_alloc, numParticles, 3.40282e+38f);
}
}   // namespace ns_hclTransitionConstraintInstanceData_forceAnimate

// @f4 0x141f8f610  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:106
namespace ns_hclTransitionConstraintSet_ctor_hclTransitionConstraintSetCpu {
extern "C" void hclConstraintSet_ctor_hclConstraintSetType(void* self, uint32_t size);

struct hclTransitionConstraintSet {
    void** vftable;
    uint8_t unk08[0x18];
    void* m_perParticleData_m_data;
    uint32_t m_perParticleData_m_size;
    uint32_t m_perParticleData_m_capacityAndFlags;
};

extern "C" void* hclTransitionConstraintSet_vftable;

extern "C" hclTransitionConstraintSet* hclTransitionConstraintSet_ctor(hclTransitionConstraintSet* self)
{
    void** vtbl = &hclTransitionConstraintSet_vftable;
    hclConstraintSet_ctor_hclConstraintSetType(self, HCL_CONSTRAINTSET_TRANSITION);
    self->vftable = vtbl;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->m_perParticleData_m_capacityAndFlags = 0x80000000U;
    self->m_perParticleData_m_data = nullptr;
    self->m_perParticleData_m_size = 0;
    return self;
}
}   // namespace ns_hclTransitionConstraintSet_ctor_hclTransitionConstraintSetCpu

// @f4 0x141f8f650  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:110
namespace ns_hclTransitionConstraintSet_dtor {
struct HavokAllocator;
struct HavokAllocatorDispatch {
    void (*allocationOperations[4])();
    void (*FreeBuffer)(HavokAllocator* allocator, void* data, int32_t bytes);
};

struct HavokAllocator {
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hclTransitionConstraintSet_vftable[];

struct PerParticle {
    void* source;
    void* destination;
};

struct TransitionArray {
    PerParticle* values;
    int32_t size;
    int32_t capacityAndFlags;

    void Release() {
        const int32_t storage = capacityAndFlags;
        size = 0;
        if (storage >= 0) {
            const int32_t capacity = storage & 0x3fffffff;
            hkContainerHeapAllocator_s_alloc.dispatch->FreeBuffer(&hkContainerHeapAllocator_s_alloc, values, capacity * sizeof(*values));
        }
        values = 0;
        capacityAndFlags = INT32_MIN;
    }
};

struct hclTransitionConstraintSet {
    const void* dispatch;
    uint16_t memoryFlags;
    int16_t references;
    void* m_name;
    uint32_t m_type;
    uint32_t constraintCapacity;
    TransitionArray transitions;
    void hclTransitionConstraintSet_dtor();
};

extern void hclConstraintSet_dtor(hclTransitionConstraintSet* set);

void hclTransitionConstraintSet::hclTransitionConstraintSet_dtor() {
    dispatch = hclTransitionConstraintSet_vftable;
    transitions.Release();
    hclConstraintSet_dtor(this);
}
}   // namespace ns_hclTransitionConstraintSet_dtor

// @f4 0x141f8f6c0  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:114
namespace ns_hclTransitionConstraintSet_createInstanceData {
class hclSimClothInstance;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* heap;
};

struct ConstraintSetState;
class hclTransitionConstraintSet;

// The constructor of the 0x30-byte state object, called on raw memory.
ConstraintSetState* hclTransitionConstraintInstanceData_ctor(ConstraintSetState* memory, void* context, hclTransitionConstraintSet* owner);

// A cloth constraint set that blends between two states.  src: RTTI (the class owning this virtual function)
class hclTransitionConstraintSet {
public:
    ConstraintSetState* createInstanceData(void* context);
};

// Creates the set's state object for the given context on the calling thread's heap; null when out of memory.
ConstraintSetState* hclTransitionConstraintSet::createInstanceData(void* simClothInstance)
{
    void* memory = hkMemoryRouter::getInstance().heap->blockAlloc(0x30);
    if (memory) {
        return hclTransitionConstraintInstanceData_ctor(static_cast<ConstraintSetState*>(memory), simClothInstance, this);
    }
    return 0;
}
}   // namespace ns_hclTransitionConstraintSet_createInstanceData

// @f4 0x141f8f720  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:299
unsigned char* hclTransitionConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f8f730  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:305
class hclTransitionConstraintSet;

unsigned int hclTransitionConstraintSet_spuElfsSupported(const hclTransitionConstraintSet*)
{
    return 0x1u;
}

// @f4 0x141f8f740  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:311
namespace ns_hclTransitionConstraintSet_getBufferUsage {
// getBufferUsage: hclTransitionConstraintSet, virtual function slot 7.
struct PerParticle {
    uint16_t a;
    uint16_t index;
    uint8_t pad[12];
};

void hclBufferUsageTracker_flagVertexRead(void* target, int value, int index, int zero);

class hclTransitionConstraintSet {
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createInstanceData();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void getBufferUsage(void* target);

    char pad8[0x18];
    PerParticle* entries;
    int count;
    char pad2c[0x14];
    int value;
};

void hclTransitionConstraintSet::getBufferUsage(void* tracker)
{
    for (int i = 0; i < count; ++i) {
        hclBufferUsageTracker_flagVertexRead(tracker, value, entries[i].index, 0);
    }
}
}   // namespace ns_hclTransitionConstraintSet_getBufferUsage

// @f4 0x141f8f7b0  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:121
namespace ns_hclTransitionConstraintSet_apply {
class hclBuffer
{
public:
    char pad00[0x20];
    uint32_t m_flags;               // 0x20
    char pad24[0xdc];
    int m_bufferIdx;                // 0x100
};

class hclSimClothInstance
{
public:
    struct ConstraintInstanceData
    {
        int m_constraintOrigin;
        void* m_data;
    };
    char pad00[0xb0];
    ConstraintInstanceData* m_constraintInstanceDatas;   // 0xb0
    int m_constraintInstanceDatasSize;                   // 0xb8
};

class hclClothInstance
{
public:
    char pad00[0x30];
    hclBuffer** m_buffers;          // 0x30
    int m_buffersSize;
};


class hclConstraintSet
{
public:
    class EmptyFunctor {};
    class PreserveVelocityFunctor {};
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createInstanceData();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void getBufferUsage();
    virtual void getTransformSetUsage();
    char pad08[0x18];
};

class hclTransitionConstraintSet : public hclConstraintSet
{
public:
    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;
    char pad20[0x20];
    int m_referenceMeshBufferIdx;  // 0x40
private:
    template <typename A, typename F>
    void applyConstraintSetGeneric(hclSimClothInstance* sim, const hclBuffer& buf, void* data, float stiffness) const;
};

// src: PC_PDB_2019 0x141f8f7b0
void hclTransitionConstraintSet::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
    const hclBuffer* ref = clothInstance->m_buffers[m_referenceMeshBufferIdx];
    const hclBuffer& buffer = *clothInstance->m_buffers[ref->m_bufferIdx];

    void* data = 0;
    for (int i = 0; i < simClothInstance->m_constraintInstanceDatasSize; i++)
    {
        if (simClothInstance->m_constraintInstanceDatas[i].m_constraintOrigin == index)
        {
            data = simClothInstance->m_constraintInstanceDatas[i].m_data;
            break;
        }
    }

    if (buffer.m_flags & 1)
    {
        if (preserveVelocity)
            applyConstraintSetGeneric<hclSimdVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(simClothInstance, buffer, data, constraintStiffness);
        else
            applyConstraintSetGeneric<hclSimdVectorAccessor, hclConstraintSet::EmptyFunctor>(simClothInstance, buffer, data, constraintStiffness);
    }
    else
    {
        if (preserveVelocity)
            applyConstraintSetGeneric<hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(simClothInstance, buffer, data, constraintStiffness);
        else
            applyConstraintSetGeneric<hclFloatVectorAccessor, hclConstraintSet::EmptyFunctor>(simClothInstance, buffer, data, constraintStiffness);
    }
}
}   // namespace ns_hclTransitionConstraintSet_apply

// @f4 0x141f8f880  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:144
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclFloatVectorAccessor_EmptyFunctor {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" {
    extern uint32_t hkMonitorStream_m_instance;
    extern const char str_Et[];
}

class ClothMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct ClothMonitorTimerCmd {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class ClothMonitorFrameInfo {
public:
    ClothMonitorStream* m_stream;
    __forceinline explicit ClothMonitorFrameInfo(const char* name)
    {
        ClothMonitorStream* stream = static_cast<ClothMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        m_stream = stream;
        if (stream->m_end < stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(stream->m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void finish()
    {
        char* end = m_stream->m_end;
        if (end < m_stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(end);
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_stream->m_end = end + 16;
        }
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

struct hclSimdVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclSimdVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        return *reinterpret_cast<const hkVector4f*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + static_cast<size_t>(index) * m_buffer->m_stride);
    }
};

struct hclFloatVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclFloatVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        const char* base = static_cast<const char*>(m_buffer->m_bufferStart);
        const float* pos = reinterpret_cast<const float*>(base + index * m_buffer->m_stride);
        hkVector4f v;
        v.load<4, HK_IO_BYTE_ALIGNED>(pos);
        return v;
    }
};

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject {
public:
    class EmptyFunctor {
    public:
        __forceinline EmptyFunctor(hclSimClothInstance*, uint16_t) {}
        __forceinline void update(hkVector4fParameter) {}
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, uint32_t> m_type;
};

class hclTransitionConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
        float m_toAnimDelay;
        float m_toSimDelay;
        float m_toSimMaxDistance;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        int32_t m_state;
        float m_transitionTimer;
    };

private:
    template <typename VECTOR_ACCESSOR, typename FUNCTOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData, float constraintStiffness) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toAnimPlusDelayPeriod;
    float m_toSimPeriod;
    float m_toSimPlusDelayPeriod;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f8f880
template <>
void hclTransitionConstraintSet::applyConstraintSetGeneric<hclFloatVectorAccessor, hclConstraintSet::EmptyFunctor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData,
    float constraintStiffness) const
{
    Runtime* runtime = static_cast<Runtime*>(constraintData);
    int32_t state = runtime->m_state;
    if (state == 0) {
        return;
    }
    if (!(constraintStiffness > 0.0f) && (state == 2 || state == 3)) {
        return;
    }

    ClothMonitorFrameInfo timer("TtTransition Constraints");

    float elapsed = runtime->m_transitionTimer;
    int32_t numParticles = m_perParticleData.getSize();
    hclFloatVectorAccessor refPositions(referenceBuffer.m_positions);

    switch (state) {
    case 1:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t partIdx = p.m_particleIndex;
            hclConstraintSet::EmptyFunctor pv(simClothInstance, partIdx);
            int vertex = p.m_referenceVertex;
            hkVector4f refLocal = refPositions.getVector(vertex);
            hkVector4f& refWorld = simClothInstance->m_particlePositions[partIdx];
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            pv.update(simClothInstance->m_particlePositions[partIdx]);
        }
        break;

    case 2:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f partPos = simClothInstance->m_particlePositions[partIdx];
            hclConstraintSet::EmptyFunctor pv(simClothInstance, partIdx);

            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            hkVector4f diff;
            diff.setSub(partPos, refWorld);
            float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

            float t = elapsed - p.m_toAnimDelay;
            if (!(t > 0.0f)) {
                runtime->m_referenceDistances[partIdx] = dist;
            } else if (t >= m_toAnimPeriod) {
                simClothInstance->m_particlePositions[partIdx] = refWorld;
            } else {
                float maxDist = (1.0f - (1.0f / m_toAnimPeriod) * t) * runtime->m_referenceDistances[partIdx] * (1.0f / constraintStiffness);
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    hkVector4f newPos;
                    newPos.setAddMul(partPos, diff, s);
                    simClothInstance->m_particlePositions[partIdx] = newPos;
                    pv.update(newPos);
                }
            }
        }
        break;

    case 3:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            float t = elapsed - p.m_toSimDelay;

            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            if (!(t > 0.0f)) {
                simClothInstance->m_particlePositions[partIdx] = refWorld;
            } else {
                if (t >= m_toSimPeriod) {
                    break;
                }
                hkVector4f& partPos = simClothInstance->m_particlePositions[partIdx];
                hclConstraintSet::EmptyFunctor pv(simClothInstance, partIdx);

                hkVector4f diff;
                diff.setSub(partPos, refWorld);
                float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

                float invStiff = 1.0f / constraintStiffness;
                float maxDist = (1.0f / m_toSimPeriod) * t * p.m_toSimMaxDistance * invStiff;
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    partPos.addMul(s, diff);
                    pv.update(partPos);
                }
            }
        }
        break;

    default:
        break;
    }

    timer.finish();
}

}   // namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclFloatVectorAccessor_EmptyFunctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f8fd00  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSetCpu.cpp:144
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclFloatVectorAccessor_PreserveVelocityFunctor {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" {
    extern uint32_t hkMonitorStream_m_instance;
    extern const char str_Et[];
}

class ClothMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct ClothMonitorTimerCmd {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class ClothMonitorFrameInfo {
public:
    ClothMonitorStream* m_stream;
    inline explicit ClothMonitorFrameInfo(const char* name)
    {
        ClothMonitorStream* stream = static_cast<ClothMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        m_stream = stream;
        if (stream->m_end < stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(stream->m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    inline void finish()
    {
        char* end = m_stream->m_end;
        if (end < m_stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(end);
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_stream->m_end = end + 16;
        }
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

struct hclFloatVectorAccessor {
    const hclVectorBuffer* m_buffer;
    inline explicit hclFloatVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    inline hkVector4f getVector(uint16_t index) const
    {
        hkVector4f v;
        v.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + index * m_buffer->m_stride));
        return v;
    }
};

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject {
public:
    class PreserveVelocityFunctor {
    public:
        hkVector4f& m_prevPos;
        hkVector4f m_delta;

        inline PreserveVelocityFunctor(hclSimClothInstance* inst, uint16_t pIdx, hkVector4fParameter curPos)
            : m_prevPos(inst->m_particlePositionsPrevious[pIdx])
        {
            m_delta.setSub(curPos, m_prevPos);
        }
        inline void update(hkVector4fParameter newPos)
        {
            m_prevPos.setSub(newPos, m_delta);
        }
    };

    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, uint32_t> m_type;
};

class hclTransitionConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
        float m_toAnimDelay;
        float m_toSimDelay;
        float m_toSimMaxDistance;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        int32_t m_state;
        float m_transitionTimer;
    };

private:
    template <typename VECTOR_ACCESSOR, typename FUNCTOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData, float constraintStiffness) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toAnimPlusDelayPeriod;
    float m_toSimPeriod;
    float m_toSimPlusDelayPeriod;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f8fd00
template <>
void hclTransitionConstraintSet::applyConstraintSetGeneric<hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData,
    float constraintStiffness) const
{
    Runtime* runtime = static_cast<Runtime*>(constraintData);
    int32_t state = runtime->m_state;
    if (state == 0) {
        return;
    }
    if (!(constraintStiffness > 0.0f) && (state == 2 || state == 3)) {
        return;
    }

    ClothMonitorFrameInfo timer("TtTransition Constraints");

    float elapsed = runtime->m_transitionTimer;
    int32_t numParticles = m_perParticleData.getSize();
    hclFloatVectorAccessor refPositions(referenceBuffer.m_positions);

    switch (state) {
    case 1:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t partIdx = p.m_particleIndex;
            uint16_t refIdx = p.m_referenceVertex;
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[partIdx] = refWorld;
        }
        break;

    case 2:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f& partPos = simClothInstance->m_particlePositions[partIdx];
            hclConstraintSet::PreserveVelocityFunctor pv(simClothInstance, partIdx, partPos);

            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            hkVector4f diff;
            diff.setSub(partPos, refWorld);
            float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

            float t = elapsed - p.m_toAnimDelay;
            if (!(t > 0.0f)) {
                runtime->m_referenceDistances[partIdx] = dist;
            } else if (t >= m_toAnimPeriod) {
                partPos = refWorld;
            } else {
                float maxDist = (1.0f - (1.0f / m_toAnimPeriod) * t) * runtime->m_referenceDistances[partIdx] * (1.0f / constraintStiffness);
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    partPos.addMul(s, diff);
                    pv.update(partPos);
                }
            }
        }
        break;

    case 3:
        for (int32_t i = 0; i < numParticles; ++i) {
            const PerParticle& p = m_perParticleData[i];
            uint16_t refIdx = p.m_referenceVertex;
            uint16_t partIdx = p.m_particleIndex;
            float t = elapsed - p.m_toSimDelay;

            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);

            if (!(t > 0.0f)) {
                simClothInstance->m_particlePositions[partIdx] = refWorld;
            } else {
                if (t >= m_toSimPeriod) {
                    break;
                }
                hkVector4f& partPos = simClothInstance->m_particlePositions[partIdx];
                hclConstraintSet::PreserveVelocityFunctor pv(simClothInstance, partIdx, partPos);

                hkVector4f diff;
                diff.setSub(partPos, refWorld);
                float dist = diff.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal();

                float invStiff = 1.0f / constraintStiffness;
                float maxDist = (1.0f / m_toSimPeriod) * t * p.m_toSimMaxDistance * invStiff;
                if (dist > maxDist) {
                    float scale = (maxDist - dist) / dist;
                    hkVector4f s;
                    s.setAll(scale);
                    partPos.addMul(s, diff);
                    pv.update(partPos);
                }
            }
        }
        break;

    default:
        break;
    }

    timer.finish();
}
}   // namespace ns_hclTransitionConstraintSet_applyConstraintSetGeneric_hclFloatVectorAccessor_PreserveVelocityFunctor
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f90af0
namespace ns_hclTransitionConstraintInstanceData_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hclTransitionConstraintInstanceData {
    const void* const* vtable;
    uint64_t unk08;
    void* m_maxDistance_m_data;
    uint32_t m_maxDistance_m_size;
    int32_t m_maxDistance_m_capacityAndFlags;
};

void hclTransitionConstraintInstanceData_dtor(hclTransitionConstraintInstanceData* buffer)
{
    int32_t count = buffer->m_maxDistance_m_capacityAndFlags;
    buffer->m_maxDistance_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_maxDistance_m_data, bytes);
    }
    buffer->m_maxDistance_m_data = 0;
    buffer->m_maxDistance_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hclTransitionConstraintInstanceData_dtor

// @f4 0x141f90b50  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSet.h:28
namespace ns_hclTransitionConstraintInstanceData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclTransitionConstraintInstanceData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclTransitionConstraintInstanceData_operator_new

// @f4 0x141f90b80  Havok/cloth/cloth/constraint/transition/hclTransitionConstraintSet.h:28
namespace ns_hclTransitionConstraintInstanceData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot that holds the current thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter
{
    uint8_t stack[0x50];  // embedded LIFO allocator
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

struct hkReferencedObject
{
    const void* const* vtable;
    uint16_t referenceCount;
    uint16_t memSizeAndFlags;  // 0xffff when the size is not recorded
};

// Class operator delete: hand the block back to the thread's heap allocator, using the recorded
// object size when there is one and the size passed by the compiler otherwise.
void hclTransitionConstraintInstanceData_operator_delete(void* p, size_t nbytes)
{
    const hkReferencedObject* object = static_cast<const hkReferencedObject*>(p);
    int numBytes = static_cast<int>(nbytes);
    if (object->memSizeAndFlags != 0xffff)
        numBytes = object->memSizeAndFlags;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->blockFree(p, numBytes);
}
}   // namespace ns_hclTransitionConstraintInstanceData_operator_delete

// @f4 0x141f90be0
namespace ns_hclTransitionConstraintInstanceData_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};extern void* hkBaseObject_vftable[];struct hclTransitionConstraintInstanceData{void* vtable;unsigned short field08,size;unsigned field0c;ArrayStorage array;void* field20;void* field28;hclTransitionConstraintInstanceData* hclTransitionConstraintInstanceData_scalar_deleting_dtor(unsigned);};hclTransitionConstraintInstanceData* hclTransitionConstraintInstanceData::hclTransitionConstraintInstanceData_scalar_deleting_dtor(unsigned flags){array.release(4);vtable=hkBaseObject_vftable;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclTransitionConstraintInstanceData_scalar_deleting_dtor
