// Functions of Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"

// @f4 0x1419ac2c0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState.cpp:16
// src: PC_PDB_2019 0x1419ac2c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;






class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    unsigned char m_pad0[0x40 - sizeof(hkReferencedObject)];
    hkArray<unsigned char> m_echos;
    unsigned char m_pad1[0x70 - 0x40 - sizeof(hkArray<unsigned char>)];

    hkbClipGeneratorInternalState() {}
    virtual ~hkbClipGeneratorInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbClipGenerator : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbClipGenerator::createInternalState()
{
    return new hkbClipGeneratorInternalState();
}

// @f4 0x1419ac320  Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState.cpp:21
namespace ns_hkbClipGenerator_getInternalState {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ClipEchoAllocator
{
    __forceinline hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkbGenerator : public hkReferencedObject
{
    unsigned char m_generatorData[0x78];
};

class hkbClipGenerator : public hkbGenerator
{
public:
    struct Echo
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        __declspec(align(16)) float m_values[4];
    };

    virtual void getInternalState(hkReferencedObject& internalStateOut) const;

private:
    unsigned char m_clipConfiguration[0x78];
    hkQsTransformf m_extractedMotion;
    hkArray<Echo, ClipEchoAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

class hkbClipGeneratorInternalState : public hkReferencedObject
{
public:
    hkQsTransformf m_extractedMotion;
    hkArray<hkbClipGenerator::Echo, ClipEchoAllocator> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1419ac320
void hkbClipGenerator::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbClipGeneratorInternalState& state = static_cast<hkbClipGeneratorInternalState&>(internalStateOut);
    state.m_extractedMotion = m_extractedMotion;
    state.m_echos = m_echos;
    state.m_localTime = m_localTime;
    state.m_time = m_time;
    state.m_previousUserControlledTimeFraction = m_previousUserControlledTimeFraction;
    state.m_bufferSize = m_bufferSize;
    state.m_atEnd = m_atEnd;
    state.m_ignoreStartTime = m_ignoreStartTime;
    state.m_pingPongBackward = m_pingPongBackward;
}
}   // namespace ns_hkbClipGenerator_getInternalState

// @f4 0x1419ac570  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbClipGenerator_Echo {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkbClipGenerator {
public:
    struct Echo {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& reqNumInOut)
{
    int n = reqNumInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(n);
    reqNumInOut = n / (int)sizeof(T);
    return p;
}

template hkbClipGenerator::Echo* hkMemoryAllocator::_bufAlloc<hkbClipGenerator::Echo>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbClipGenerator_Echo

// @f4 0x1419ac5f0
namespace ns_hkbClipGeneratorInternalState_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkbClipGeneratorInternalState {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* m_echos_m_data;
    uint32_t m_echos_m_size;
    int32_t m_echos_m_capacityAndFlags;
};

void hkbClipGeneratorInternalState_dtor(hkbClipGeneratorInternalState* buffer)
{
    int32_t count = buffer->m_echos_m_capacityAndFlags;
    buffer->m_echos_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_echos_m_data, bytes);
    }
    buffer->m_echos_m_data = 0;
    buffer->m_echos_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkbClipGeneratorInternalState_dtor

// @f4 0x1419ac650  Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState.h:24
namespace ns_hkbClipGeneratorInternalState_operator_new {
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

void hkbClipGeneratorInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbClipGeneratorInternalState_operator_new

// @f4 0x1419ac680  Havok/behavior/behavior/generator/clip/hkbClipGeneratorInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbClipGeneratorInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419ac6d0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

namespace hkbClipGenerator
{
struct __declspec(align(16)) Echo
{
    float m_data[4];
};
}


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419ac6d0
template <>
hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>&
hkArray<hkbClipGenerator::Echo, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(hkbClipGenerator::Echo)));

        int numBytes = a.m_size * static_cast<int>(sizeof(hkbClipGenerator::Echo));
        m_data = static_cast<hkbClipGenerator::Echo*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbClipGenerator::Echo));
    }

    const int count = a.m_size;
    m_size = count;
    hkbClipGenerator::Echo* dest = m_data;
    const hkbClipGenerator::Echo* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_operator_assign

// @f4 0x1419ac860  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbClipGenerator_Echo_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};


struct hkbClipGenerator { struct __declspec(align(16)) Echo { __m128 v; }; };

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
hkArrayBase<hkbClipGenerator::Echo>& hkArrayBase<hkbClipGenerator::Echo>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbClipGenerator::Echo>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkbClipGenerator::Echo)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkbClipGenerator::Echo));
        m_data = static_cast<hkbClipGenerator::Echo*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkbClipGenerator::Echo));
    }
    int n = a.m_size;
    m_size = n;
    hkbClipGenerator::Echo* dst = m_data;
    const hkbClipGenerator::Echo* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_copyFromArray
