// Functions of Havok/cloth/cloth/cloth/hclClothInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include "types/hclTransformSet.h"
#include "types/hclAction.h"

// @f4 0x141ddc030  Havok/cloth/cloth/cloth/hclClothInstance.cpp:35
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkTransformf;
class hclSimClothInstance;
class hclBuffer;
class hclSimClothData;

class hclSimClothData
{
public:
    hclSimClothInstance* createInstance(const hkTransformf& transform) const;
};

class hclClothData : public hkReferencedObject
{
public:
    char m_pad0[8];
    hkArray<const hclSimClothData*, hkContainerHeapAllocator> m_simClothDatas;
    hkArray<void*, hkContainerHeapAllocator> m_bufferDefinitions;
    hkArray<void*, hkContainerHeapAllocator> m_transformSetDefinitions;
};

class hclClothInstance : public hkReferencedObject
{
public:
    hclClothInstance(const hclClothData* clothData, unsigned int currentState, const hkTransformf& initTransform);

    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

// src: PC_PDB_2019 0x141ddc030
hclClothInstance::hclClothInstance(const hclClothData* clothData, unsigned int currentState, const hkTransformf& initTransform)
    : m_clothData(clothData), m_currentState(currentState), m_stateTiming(-1.0f)
{
    m_clothData->addReference();
    m_buffers.setSize(clothData->m_bufferDefinitions.getSize(), 0);
    m_transformSets.setSize(clothData->m_transformSetDefinitions.getSize(), 0);
    for (int i = 0; i < clothData->m_simClothDatas.getSize(); ++i)
    {
        hclSimClothInstance* instance = clothData->m_simClothDatas[i]->createInstance(initTransform);
        m_simClothInstances.pushBack(instance);
    }
}

// @f4 0x141ddc230  Havok/cloth/cloth/cloth/hclClothInstance.cpp:54
namespace ns_hclClothInstance_dtor {
extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}


struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hclClothData : public hkReferencedObject {};
class hclSimClothInstance : public hkReferencedObject {};
class hclBuffer : public hkReferencedObject {};

// src: PC_PDB_2019 0x141ddc230
class hclClothInstance : public hkReferencedObject {
public:
    virtual ~hclClothInstance();

    const hclClothData* m_clothData;
    uint32_t m_currentState;
    float m_stateTiming;
    hkPodArray<hclSimClothInstance*> m_simClothInstances;
    hkPodArray<hclBuffer*> m_buffers;
    hkPodArray<hclTransformSet*> m_transformSets;
    hkPodArray<const hclAction*> m_actions;
};

// src: PC_PDB_2019 0x141ddc230
hclClothInstance::~hclClothInstance() {
    m_clothData->removeReference();
    for (int i = 0; i < m_buffers.m_size; ++i) {
        if (m_buffers.m_data[i]) {
            m_buffers.m_data[i]->removeReference();
        }
    }
    for (int i = 0; i < m_simClothInstances.m_size; ++i) {
        if (m_simClothInstances.m_data[i]) {
            m_simClothInstances.m_data[i]->removeReference();
        }
    }
    for (int i = 0; i < m_actions.m_size; ++i) {
        m_actions.m_data[i]->removeReference();
    }
    for (int i = 0; i < m_transformSets.m_size; ++i) {
        if (m_transformSets.m_data[i]) {
            m_transformSets.m_data[i]->removeReference();
        }
    }
}
}   // namespace ns_hclClothInstance_dtor

// @f4 0x141ddc510  Havok/cloth/cloth/cloth/hclClothInstance.cpp:111
namespace ns_hclClothInstance_setCurrentState {
struct SimClothInstance {
    char pad0[0x50];
    hkAabb m_aabb0; // +0x50
    hkAabb m_aabb1; // +0x70
    hkAabb m_aabb2; // +0x90
};

class hclClothInstance {
public:
    char pad0[0x18];
    hkUint32 m_currentState; // +0x18
    hkArray<SimClothInstance*> m_simClothInstances; // +0x20

    void getActiveSimClothIndices(hkUint32 stateIdx, hkArray<hkUint32>& out) const;
    void setCurrentState(hkUint32 stateIndex);
};

void hclClothInstance::setCurrentState(hkUint32 state) {
    if (state != m_currentState) {
        {
            hkArray<hkUint32> previousStateSimCloths;
            getActiveSimClothIndices(m_currentState, previousStateSimCloths);
            hkArray<hkUint32> newStateSimCloths;
            getActiveSimClothIndices(state, newStateSimCloths);

            for (int i = 0; i < newStateSimCloths.getSize(); ++i) {
                bool found = false;
                for (int j = 0; j < previousStateSimCloths.getSize(); ++j) {
                    if (newStateSimCloths[i] == previousStateSimCloths[j]) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    m_simClothInstances[i]->m_aabb0.setEmpty();
                    m_simClothInstances[i]->m_aabb1.setEmpty();
                    m_simClothInstances[i]->m_aabb2.setEmpty();
                }
            }
        }
        m_currentState = state;
    }
}
}   // namespace ns_hclClothInstance_setCurrentState

// @f4 0x141ddca30  Havok/cloth/cloth/cloth/hclClothInstance.cpp:192
namespace ns_hclClothInstance_getAabb {
struct hclSimClothData {
    char pad0[0x148];
    hkUint32 m_numCollidables; // +0x148
};

class hclSimClothInstance {
public:
    char pad0[0x10];
    hclSimClothData* m_data; // +0x10
    char pad18[0x38];
    hkAabb m_particlesAabb;  // +0x50
    hkAabb m_aabb1;          // +0x70
    hkAabb m_aabb2;          // +0x90

    void updateParticlesAabb();
    void updateAabbs();
};

class hclClothInstance {
public:
    char pad0[0x18];
    hkUint32 m_currentState; // +0x18
    hkArray<hclSimClothInstance*> m_simClothInstances; // +0x20

    void getActiveSimClothIndices(hkUint32 stateIdx, hkArray<hkUint32>& out) const;
    hkBool getAabb(hkAabb& outAabb, int mode) const;
};

hkBool hclClothInstance::getAabb(hkAabb& aabbOut, int type) const {
    aabbOut.setEmpty();
    hkArray<hkUint32> activeSimCloths;
    getActiveSimClothIndices(m_currentState, activeSimCloths);
    if (activeSimCloths.getSize() == 0) {
        return false;
    }
    for (int i = 0; i < activeSimCloths.getSize(); ++i) {
        hclSimClothInstance* sci = m_simClothInstances[activeSimCloths[i]];
        switch (type) {
        case 0:
            if (!sci->m_particlesAabb.isValid()) {
                sci->updateParticlesAabb();
            }
            aabbOut.includeAabb(sci->m_particlesAabb);
            break;
        case 1:
            if (!sci->m_aabb1.isValid()) {
                sci->updateAabbs();
            }
            aabbOut.includeAabb(sci->m_aabb1);
            break;
        case 2:
            if (sci->m_data->m_numCollidables > 0) {
                if (!sci->m_aabb2.isValid()) {
                    sci->updateAabbs();
                }
                aabbOut.includeAabb(sci->m_aabb2);
            }
            break;
        }
    }
    return true;
}
}   // namespace ns_hclClothInstance_getAabb

// @f4 0x141ddcbf0  Havok/cloth/cloth/cloth/hclClothInstance.cpp:251


extern const char str_Invalid_runtime_buffer_doesn_t_match_exp[];
extern "C" void hkError_messageWarning(unsigned int id, const char* message, const char* source, int line);

struct ConstraintFields {
    char m_bytes[0xc];
};

struct ConstraintEntry {
    int m_target;
    ConstraintFields m_fields;
};

struct BufferBlock {
    char m_pad0[0x28];
    ConstraintEntry* m_entries;  // 0x28
    int m_count;                 // 0x30
};

class ClothConstraint {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual bool* check(bool* scratch, void* context, ConstraintFields* fields) = 0;
};

struct ClothData {
    char m_pad0[0x28];
    ClothConstraint** m_constraints; // 0x28
    char m_pad1[0x28];               // 0x30
    BufferBlock** m_blocks;          // 0x58
};

struct ClothInstance {
    char m_pad0[0x10];
    ClothData* m_data;        // 0x10
    int m_blockIndex;         // 0x18
    char m_pad1[0x14];        // 0x1c
    void** m_table;           // 0x30
};

// hclClothInstance_checkInstanceValidity: reports whether the runtime buffer of a cloth instance matches
// the expected constraint layout.  src: string "Invalid runtime buffer - doesn't
// match expected layout." and "Cloth\\hclClothInstance.cpp" in the executable.
bool* hclClothInstance_checkInstanceValidity(ClothInstance* self, bool& valid)
{
    BufferBlock* block = self->m_data->m_blocks[self->m_blockIndex];
    for (int i = 0; i < block->m_count; ++i) {
        int target = block->m_entries[i].m_target;
        void* context = self->m_table[target];
        ClothConstraint* constraint = self->m_data->m_constraints[target];
        bool scratch;
        ConstraintFields* fields = &block->m_entries[i].m_fields;
        bool* result = constraint->check(&scratch, context, fields);
        if (*result == false) {
            {
                char buffer[0x200];
                hkErrStream stream(buffer, 0x200);
                stream << str_Invalid_runtime_buffer_doesn_t_match_exp;
                hkError_messageWarning(0xabbab123u, buffer, "Cloth\\hclClothInstance.cpp", 0x11a);
            }
            valid = false;
            return &valid;
        }
    }
    valid = true;
    return &valid;
}
