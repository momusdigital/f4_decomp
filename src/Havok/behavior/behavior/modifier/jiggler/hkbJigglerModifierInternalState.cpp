// Functions of Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcc140  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifierInternalState.cpp:16
namespace ns_hkbJigglerModifier_createInternalState {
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



struct hkVector4f
{
    float m_quad[4];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkbJigglerModifierInternalState : public hkReferencedObject
{
public:
    hkbJigglerModifierInternalState()
    {
    }

    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;
    unsigned char m_padding30_38[0x38 - 0x30];
};

class hkbJigglerModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcc140
hkReferencedObject* hkbJigglerModifier::createInternalState()
{
    hkbJigglerModifierInternalState* state = new hkbJigglerModifierInternalState();
    return state;
}
}   // namespace ns_hkbJigglerModifier_createInternalState

// @f4 0x141fcc1b0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifierInternalState.cpp:21
namespace ns_hkbJigglerModifier_getInternalState {
// src: PC_PDB_2019 0x141fcc1b0

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];



template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void copyFrom(const hkArray& other) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < other.m_size) {
            if (m_capacityAndFlags >= 0) {
                ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(T));
            }
            int bytes = other.m_size * (int)sizeof(T);
            m_data = (T*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(bytes);
            m_capacityAndFlags = bytes / (int)sizeof(T);
        }
        int n = other.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = other.m_data;
        for (int i = 0; i < n; ++i) {
            dst[i].m_quad = src[i].m_quad;
        }
    }
};


class hkbJigglerModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    int m_timeStep;
    bool m_isActive;
};

class hkbJigglerModifier {
public:
    virtual void getInternalState(hkReferencedObject& internalState) const;

    unsigned char m_f08[0x68];
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    int m_timeStep;
    bool m_isActive;
};

void hkbJigglerModifier::getInternalState(hkReferencedObject& internalStateOut) const {
    hkbJigglerModifierInternalState& dst = (hkbJigglerModifierInternalState&)internalStateOut;
    dst.m_currentVelocitiesWS.copyFrom(m_currentVelocitiesWS);
    dst.m_currentPositions.copyFrom(m_currentPositions);
    dst.m_timeStep = m_timeStep;
    dst.m_isActive = m_isActive;
}
}   // namespace ns_hkbJigglerModifier_getInternalState

// @f4 0x141fcc320  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifierInternalState.cpp:31
namespace ns_hkbJigglerModifier_setInternalState {
// src: PC_PDB_2019 0x141fcc320

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];


struct hkVector4f {
    __m128 m_quad;
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void copy(const hkArray& other) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < other.m_size) {
            hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
            if (m_capacityAndFlags >= 0) {
                alloc->bufFree(m_data, cap * (int)sizeof(T));
            }
            int bytes = other.m_size * (int)sizeof(T);
            m_data = (T*)alloc->bufAlloc(bytes);
            m_capacityAndFlags = bytes / (int)sizeof(T);
        }
        int n = other.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = other.m_data;
        for (int i = 0; i < n; ++i) {
            dst[i].m_quad = src[i].m_quad;
        }
    }
};


class hkbJigglerModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkVector4f> m_f10;
    hkArray<hkVector4f> m_f20;
    int m_timeStep;
    unsigned char m_initNextModify_m_bool;
};

class hkbJigglerModifier {
public:
    virtual ~hkbJigglerModifier();
    virtual void setInternalState(const hkReferencedObject& state);

    unsigned char m_f08[0x68];
    hkArray<hkVector4f> m_f70;
    hkArray<hkVector4f> m_f80;
    int m_timeStep;
    unsigned char m_initNextModify_m_bool;
};

void hkbJigglerModifier::setInternalState(const hkReferencedObject& internalStateIn) {
    const hkbJigglerModifierInternalState& s = (const hkbJigglerModifierInternalState&)internalStateIn;
    m_f70.copy(s.m_f10);
    m_f80.copy(s.m_f20);
    m_timeStep = s.m_timeStep;
    m_initNextModify_m_bool = s.m_initNextModify_m_bool;
}
}   // namespace ns_hkbJigglerModifier_setInternalState

// @f4 0x141fcc4d0  Havok/behavior/behavior/modifier/jiggler/hkbJigglerModifierInternalState.h:24
namespace ns_hkbJigglerModifierInternalState_operator_new {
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

void hkbJigglerModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbJigglerModifierInternalState_operator_new
