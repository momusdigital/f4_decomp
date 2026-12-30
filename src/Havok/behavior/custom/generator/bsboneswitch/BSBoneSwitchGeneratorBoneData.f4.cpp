// Functions of Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f621d0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData.cpp:36
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_BSBoneSwitchGeneratorBoneData_ctor {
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

// One generator of a bone switch and the bones it drives.  src: PC_PDB_2019 (class name, field names and types)
class BSBoneSwitchGeneratorBoneData : public hkbBindable {
private:
    // src: PC_PDB_2019 0x141f621d0
    BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData& arToCopy);
public:
    hkbGenerator* m_pGenerator;                     // +30
    hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;   // +38
};

// Copies the bone data; weights with bindings get their own copy.  src: PC_PDB_2019 0x141f621d0
BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData& arToCopy) :
    hkbBindable(arToCopy), m_pGenerator(arToCopy.m_pGenerator)
{
    m_pGenerator->addReference();
    if (arToCopy.m_spBoneWeight) {
        if (!arToCopy.m_spBoneWeight->m_variableBindingSet)
            m_spBoneWeight = arToCopy.m_spBoneWeight;
        else
            m_spBoneWeight.setAndDontIncrementRefCount(new hkbBoneWeightArray(*arToCopy.m_spBoneWeight));
    }
}
}   // namespace ns_BSBoneSwitchGeneratorBoneData_ctor
#pragma pop_macro("HK_FORCE_INLINE")
