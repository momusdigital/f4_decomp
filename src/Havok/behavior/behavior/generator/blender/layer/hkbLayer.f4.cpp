// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ee9c40  Havok/behavior/behavior/generator/blender/layer/hkbLayer.cpp:39
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbLayer_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // A copy starts with one reference and no recorded size.  src: reasoned
    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkbBindable(const hkbBindable& other) :
        hkReferencedObject(other), m_variableBindingSet(other.m_variableBindingSet), m_areBindablesCached(false),
        m_hasEnableChanges(false)
    {
    }
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    hkArray<hkbBindable*> m_cachedBindables;               // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkReferencedObject {
};
// A weight for every bone.  src: modding community (Buffout 4 PDB)
class hkbBoneWeightArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneWeightArray(const hkbBoneWeightArray& other);
    uint8_t m_boneWeights[0x10];
};

// One layer of a layer generator.  src: PC_PDB_2019 (class name, field names and types)
class hkbLayer : public hkbBindable {
public:
    // src: PC_PDB_2019 0x141ee9c40
    hkbLayer(const hkbLayer& layer);

    hkbGenerator* m_generator;                    // +30
    float m_weight;                               // +38
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;   // +40
    float m_fadeInDuration;                       // +48
    float m_fadeOutDuration;                      // +4C
    int m_onEventId;                              // +50
    int m_offEventId;                             // +54
    hkBool m_onByDefault;                         // +58
    hkBool m_useMotion;                           // +59
    hkBool m_forceFullFadeDurations;                // +5A
};

// Copies the layer; weights with bindings get their own copy.  src: PC_PDB_2019 0x141ee9c40
hkbLayer::hkbLayer(const hkbLayer& layer) :
    hkbBindable(layer), m_generator(layer.m_generator), m_weight(layer.m_weight),
    m_fadeInDuration(layer.m_fadeInDuration), m_fadeOutDuration(layer.m_fadeOutDuration),
    m_onEventId(layer.m_onEventId), m_offEventId(layer.m_offEventId), m_onByDefault(layer.m_onByDefault),
    m_useMotion(layer.m_useMotion), m_forceFullFadeDurations(layer.m_forceFullFadeDurations)
{
    m_generator->addReference();
    if (layer.m_boneWeights) {
        if (!layer.m_boneWeights->m_variableBindingSet)
            m_boneWeights = layer.m_boneWeights;
        else
            m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray(*layer.m_boneWeights));
    }
}
}   // namespace ns_hkbLayer_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")
