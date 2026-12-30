// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbWorldFromModelModeData.h"

// @f4 0x141ef19b0  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:30
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbPoweredRagdollControlsModifier_ctor_2 {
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
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};
// A weight for every bone.  src: modding community (Buffout 4 PDB)
class hkbBoneWeightArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneWeightArray(const hkbBoneWeightArray& other);
    uint8_t m_boneWeights[0x10];
};
// The gains of the powered-ragdoll motors.  src: PC_PDB_2019 (struct name); layout src: reasoned
struct hkbPoweredRagdollControlData {
    hkVector4f m_data[2];
};

// Drives the ragdoll's motors towards the animation.  src: PC_PDB_2019 (class name, field names and types)
class hkbPoweredRagdollControlsModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ef19b0
    hkbPoweredRagdollControlsModifier(const hkbPoweredRagdollControlsModifier& mod);

    hkbPoweredRagdollControlData m_controlData;          // +60
    hkRefPtr<hkbBoneIndexArray> m_bones;                 // +80
    hkbWorldFromModelModeData m_worldFromModelModeData;  // +88
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;          // +90
    float m_animationBlendFraction;                      // +98
};

// Copies the modifier; bone lists with bindings get their own copy.  src: PC_PDB_2019 0x141ef19b0
hkbPoweredRagdollControlsModifier::hkbPoweredRagdollControlsModifier(const hkbPoweredRagdollControlsModifier& mod) :
    hkbModifier(mod), m_controlData(mod.m_controlData), m_animationBlendFraction(mod.m_animationBlendFraction)
{
    m_userData |= 1;
    m_worldFromModelModeData = mod.m_worldFromModelModeData;
    if (mod.m_boneWeights) {
        if (!mod.m_boneWeights->m_variableBindingSet)
            m_boneWeights = mod.m_boneWeights;
        else
            m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray(*mod.m_boneWeights));
    }
    if (mod.m_bones) {
        if (!mod.m_bones->m_variableBindingSet)
            m_bones = mod.m_bones;
        else
            m_bones.setAndDontIncrementRefCount(new hkbBoneIndexArray(*mod.m_bones));
    }
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")
