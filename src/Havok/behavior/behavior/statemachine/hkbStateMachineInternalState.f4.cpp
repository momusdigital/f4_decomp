// Functions of Havok/behavior/behavior/statemachine/hkbStateMachineInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1419a3df0
namespace ns_hkbStateMachineInternalState_dtor {
// src: PC_PDB_2019 0x1419a3df0


extern "C" char hkContainerHeapAllocator_s_alloc[];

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

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

namespace hkbStateMachine {
    struct ActiveTransitionInfo {
        uint8_t b[0x28];
        ~ActiveTransitionInfo();
    };
}

struct Elem24 {
    uint8_t b[24];
};

class __declspec(novtable) hkbStateMachineInternalState : public hkReferencedObject {
public:
    virtual ~hkbStateMachineInternalState();
    hkObjArray<hkbStateMachine::ActiveTransitionInfo> m_unk10; // +0x10
    hkPodArray<uint8_t> m_unk20;                               // +0x20
    hkPodArray<uint8_t> m_unk30;                               // +0x30
    hkPodArray<Elem24> m_unk40;                                // +0x40
};

hkbStateMachineInternalState::~hkbStateMachineInternalState() {
}
}   // namespace ns_hkbStateMachineInternalState_dtor
