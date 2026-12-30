// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141fcd4b0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorInternalState.cpp:16
namespace ns_hkbLayerGenerator_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return threadMemory->m_allocator->allocate(numBytes);
}


struct hkbLayerGenerator_LayerInternalState;

struct hkLayerInternalStates
{
    hkbLayerGenerator_LayerInternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkLayerInternalStates()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

class hkbLayerGeneratorInternalState : public hkReferencedObject
{
public:
    hkbLayerGeneratorInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
    hkLayerInternalStates m_layerInternalStates;
    unsigned char m_padding28_30[0x30 - 0x28];
};

class hkbLayerGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcd4b0
hkReferencedObject* hkbLayerGenerator::createInternalState()
{
    hkbLayerGeneratorInternalState* state = new hkbLayerGeneratorInternalState();
    return state;
}
}   // namespace ns_hkbLayerGenerator_createInternalState

// @f4 0x141fcd510  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorInternalState.cpp:21
namespace ns_hkbLayerGenerator_getInternalState {
class Allocator;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int32_t* size);
    virtual void bufFree(void* block, uint32_t size);
};

struct Item {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct hkbLayerGenerator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t m_layers_m_data;
    uint64_t unk90;
    uint32_t unk98;
    uint32_t m_numActiveLayers;
    void* m_layerInternalStates_m_data;
    int32_t count;
    uint32_t m_layerInternalStates_m_capacityAndFlags;
    uint8_t flag;
};

struct Dest {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* data;
    int32_t count;
    int32_t capacity;
    uint8_t flag;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkbLayerGenerator_getInternalState(const hkbLayerGenerator* source, Dest* internalStateOut)
{
    internalStateOut->unk10 = source->m_numActiveLayers;

    int32_t capacity = internalStateOut->capacity;
    int32_t masked = capacity & 0x3fffffff;
    if (masked < source->count) {
        if (capacity >= 0)
            GlobalAllocator()->bufFree(internalStateOut->data, (uint32_t)masked * 16);

        int32_t bytes = source->count * 16;
        internalStateOut->data = GlobalAllocator()->bufAlloc(&bytes);
        internalStateOut->capacity = bytes / 16;
    }

    int32_t count = source->count;
    internalStateOut->count = count;
    Item* dst = (Item*)internalStateOut->data;
    Item* src = (Item*)source->m_layerInternalStates_m_data;
    for (int32_t i = 0; i < count; ++i)
        dst[i] = src[i];
    internalStateOut->flag = source->flag;
}
}   // namespace ns_hkbLayerGenerator_getInternalState

// @f4 0x141fcd700  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbLayerGenerator_LayerInternalState {
class hkbLayerGenerator {
public:
    struct LayerInternalState {
        float m_weight;
        float m_timeElapsed;
        float m_onFraction;
        signed char m_fadingState;
        uint8_t m_useMotion;
        uint8_t m_syncNextFrame;
        uint8_t m_isActive;
    };
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x141fcd700
template <typename TYPE>
TYPE* hkMemoryAllocator::_bufAlloc(int& reqNumInOut) {
    int n = reqNumInOut * static_cast<int>(sizeof(TYPE));
    void* p = bufAlloc(n);
    reqNumInOut = n / static_cast<int>(sizeof(TYPE));
    return static_cast<TYPE*>(p);
}

template hkbLayerGenerator::LayerInternalState* hkMemoryAllocator::_bufAlloc<hkbLayerGenerator::LayerInternalState>(int& reqNumInOut);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbLayerGenerator_LayerInternalState

// @f4 0x141fcd780  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorInternalState.h:24
namespace ns_hkbLayerGeneratorInternalState_operator_new {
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

void hkbLayerGeneratorInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbLayerGeneratorInternalState_operator_new

// @f4 0x141fcd7b0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbLayerGenerator {
class Allocator;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ItemList {
    Item* data;
    uint32_t size;
    uint32_t capacity;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

ItemList* hkArray_operator_assign_hkbLayerGenerator(ItemList* dest, ItemList* a)
{
    uint32_t capacity = dest->capacity;
    uint32_t used = capacity & 0x3fffffff;

    if ((int)used < (int)a->size) {
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(dest->data, used * 16);

        uint32_t allocSize = a->size * 16;
        dest->data = (Item*)GlobalAllocator()->Allocate(&allocSize);
        dest->capacity = (int)allocSize / 16;
    }

    int count = (int)a->size;
    dest->size = (uint32_t)count;
    Item* src = a->data;
    Item* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace ns_hkArray_operator_assign_hkbLayerGenerator

// @f4 0x141fcd8c0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};


struct hkbLayerGenerator { struct LayerInternalState { uint32_t a; uint32_t b; uint32_t c; uint32_t d; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkbLayerGenerator::LayerInternalState>& hkArrayBase<hkbLayerGenerator::LayerInternalState>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbLayerGenerator::LayerInternalState>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState));
        m_data = static_cast<hkbLayerGenerator::LayerInternalState*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbLayerGenerator::LayerInternalState));
    }
    int n = a.m_size;
    m_size = n;
    hkbLayerGenerator::LayerInternalState* dst = m_data;
    const hkbLayerGenerator::LayerInternalState* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_copyFromArray
