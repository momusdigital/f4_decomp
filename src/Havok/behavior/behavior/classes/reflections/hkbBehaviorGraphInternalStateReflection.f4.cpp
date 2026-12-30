// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ddfdc0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphInternalStateReflection.cpp:144
namespace ns_finishLoadedObjecthkbNodeInternalStateInfo {
// src: REASONED 0x141ddfdc0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbNodeInternalStateInfo
{
public:
    virtual ~hkbNodeInternalStateInfo();

    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

private:
    unsigned char m_reserved[16];
    hkStringPtr m_name;
};

void finishLoadedObjecthkbNodeInternalStateInfo(void* p, bool finishing)
{
    if (p)
        new (p) hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkbNodeInternalStateInfo

// @f4 0x141ddfef0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphInternalState.h:28
namespace ns_hkbNodeInternalStateInfo_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ddfef0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag);

    uint8_t m_syncInfo[0x8];   // 10 hkRefPtr<hkbReferencedGeneratorSyncInfo>
    hkStringPtr m_name;   // 18
    uint8_t m_internalState[0x8];   // 20 hkRefPtr<hkReferencedObject>
    unsigned short m_nodeId;   // 28
    uint8_t m_hasActivateBeenCalled[0x1];   // 2A hkBool
    uint8_t m_isModifierEnabled[0x5];   // 2B hkBool
};

hkbNodeInternalStateInfo::hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace ns_hkbNodeInternalStateInfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de0000
namespace ns_hkbBehaviorGraphInternalState_dtor {
// src: PC_PDB_2019 0x141de0000


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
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

class __declspec(novtable) hkbBehaviorGraphInternalState : public hkReferencedObject {
public:
    virtual ~hkbBehaviorGraphInternalState();
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk20;              // +0x20
};

hkbBehaviorGraphInternalState::~hkbBehaviorGraphInternalState() {
}
}   // namespace ns_hkbBehaviorGraphInternalState_dtor
