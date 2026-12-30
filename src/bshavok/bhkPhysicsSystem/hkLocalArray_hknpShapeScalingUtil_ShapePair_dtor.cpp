#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;


class hknpShapeScalingUtil {
public:
    struct ShapePair {
        hkRefPtr<const hknpShape> m_originalShape;
        hkRefPtr<const hknpShape> m_scaledShape;
        ~ShapePair();
    };
};

template <>
__forceinline hkArray<hknpShapeScalingUtil::ShapePair>::~hkArray()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

private:
    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141d87d30
template <>
hkLocalArray<hknpShapeScalingUtil::ShapePair>::~hkLocalArray()
{
    if (m_localMemory == this->begin()) {
        this->clear();
    }
    const int bytes = m_initialCapacity * static_cast<int>(sizeof(*m_localMemory));
    hknpShapeScalingUtil::ShapePair* const localMemory = m_localMemory;
    hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router.stack().fastBlockFree(localMemory, (bytes + 127) & ~127);
}
