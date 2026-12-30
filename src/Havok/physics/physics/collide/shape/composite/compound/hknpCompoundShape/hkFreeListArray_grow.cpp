#define g_vectorfConstants g_vectorfConstants_2
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    union {
        hkUint8 m_padding[30];
        struct { hkUint32 m_next; hkUint8 m_isFree; } m_freeSlot;
    };

    hknpShapeInstance() : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),
        m_shape(0), m_shapeTag(0xffff), m_destructionTag(0xffff) {
        m_transform.getColumn(0).setInt24W(64);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    static void setEmpty(hknpShapeInstance& slot, hkUint32 next) {
        new (reinterpret_cast<hkPlacementNewArg*>(&slot)) hknpShapeInstance;
        slot.m_freeSlot.m_isFree = 0xff;
        slot.m_freeSlot.m_next = next;
    }
};

template<class T> struct hkFreeListArrayElement { hkUint8 m_storage[sizeof(T)]; };

template<class T, class Id, int Growth, class Ops>
class hkFreeListArray {
    hkArray<hkFreeListArrayElement<T> > m_elements;
    int m_firstFree;
public:
    void grow(int growth);
};

// src: symbol map 0x14165c110
template<class T, class Id, int Growth, class Ops>
void hkFreeListArray<T, Id, Growth, Ops>::grow(int growth) {
    int oldSize = m_elements.getSize();
    int newSize = hkMath::max2(oldSize + growth, oldSize ? oldSize * 2 : 1);
    growth = newSize - oldSize;
    m_elements.reserveExactly(newSize);
    m_elements.expandByUnchecked(growth);
    const int last = newSize - 1;
    for (int i = oldSize; i <= last; ++i) {
        T& slot = *reinterpret_cast<T*>(m_elements[Id(i).value()].m_storage);
        Ops::setEmpty(slot, i < last ? i + 1 : m_firstFree);
    }
    m_firstFree = oldSize;
}

typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
template void hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>::grow(int);
