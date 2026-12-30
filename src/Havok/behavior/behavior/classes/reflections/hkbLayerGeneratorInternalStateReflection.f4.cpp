// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141de4f00
namespace ns_hkbLayerGeneratorInternalState_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkbLayerGeneratorLayerInternalState { uint64_t a, b; };
class __declspec(novtable) hkbLayerGeneratorInternalState : public hkReferencedObject {
public:
    virtual ~hkbLayerGeneratorInternalState();
    int m_numActiveLayers;                                                                    // 10
    int m_pad14;
    hkArray<hkbLayerGeneratorLayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;   // 18
};

// src: PC_PDB_2019 0x141de4f00
hkbLayerGeneratorInternalState::~hkbLayerGeneratorInternalState() {
}
}   // namespace ns_hkbLayerGeneratorInternalState_dtor

// @f4 0x141de4fc0
namespace ns_hkbLayerGeneratorInternalState_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141de4fc0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbLayerGenerator
{
public:
    struct LayerInternalState
    {
        uint8_t unk00[0x10];
    };
};

class __declspec(novtable) hkbLayerGeneratorInternalState : public hkReferencedObject
{
public:
    hkbLayerGeneratorInternalState() {}
    virtual ~hkbLayerGeneratorInternalState() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbLayerGeneratorInternalState) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }
    void operator delete(void*, void*) {}

    void* hkbLayerGeneratorInternalState_scalar_deleting_dtor(unsigned int auiFlags);

    int m_numActiveLayers;
    hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;
    bool m_initSync;
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hkbLayerGeneratorInternalState::hkbLayerGeneratorInternalState_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbLayerGeneratorInternalState::~hkbLayerGeneratorInternalState();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbLayerGeneratorInternalState_scalar_deleting_dtor
