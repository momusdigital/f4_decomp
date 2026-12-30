// Functions of Havok/physics/physics/dynamics/motion/hknpMotionCinfo in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/HashSlot.h"
#include "hknpCollisionTypes.h"

// @f4 0x1417225a0  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:49
namespace ns_hknpMotionCinfo_ctor {
struct hknpMotionCinfo;

struct hknpMotionCinfo
{
    unsigned short m_motionPropertiesId;
    unsigned char m_enableDeactivation;
    uint8_t pad3[0x1];
    int m_inverseMass;
    int m_massFactor;
    int m_maxLinearAccelerationDistancePerStep;
    int m_maxRotationToPreventTunneling;
    uint8_t pad14[0xc];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
};

extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;

hknpMotionCinfo* hknpMotionCinfo_ctor(hknpMotionCinfo* apArg1)
{
    apArg1->m_motionPropertiesId = 0xffff;
    (&apArg1->m_enableDeactivation)[0] = 1;
    apArg1->m_inverseMass = 0x3f800000;
    apArg1->m_massFactor = 0x3f800000;
    __m128 value1 = g_vectorfConstants_3_m128_f32_0;
    apArg1->m_maxLinearAccelerationDistancePerStep = 0x5f7ffff0;
    apArg1->m_maxRotationToPreventTunneling = 0x5f7ffff0;
    apArg1->m20 = value1;
    apArg1->m30 = _mm_setzero_ps();
    __m128 value2 = g_vectorfConstants_32_m128_f32_0;
    apArg1->m50 = _mm_setzero_ps();
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m40 = value2;
    return apArg1;
}
}   // namespace ns_hknpMotionCinfo_ctor

// @f4 0x1417233b0  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:78
namespace ns_hknpMotionCinfo_setBoxInertia {

struct hknpMotionCinfo
{
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;

    void setBoxInertia(const hkVector4f& halfExtents, float mass);
};

// src: PC_PDB_2019 0x1417233b0
void hknpMotionCinfo::setBoxInertia(const hkVector4f& halfExtents, float mass)
{
    const float factor = mass * (1.0f / 3.0f);
    const float x = halfExtents(0);
    const float y = halfExtents(1);
    const float z = halfExtents(2);
    hkVector4f inertia;
    inertia.set(factor * (y*y + z*z), factor * (x*x + z*z), factor * (x*x + y*y), 1.0f);
    m_inverseInertiaLocal.setReciprocal(inertia);
    m_inverseInertiaLocal.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    m_inverseMass = 1.0f / mass;
}
}   // namespace ns_hknpMotionCinfo_setBoxInertia

// @f4 0x141723460  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:64
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatHigh")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpMotionCinfo_setOrientationAndInertiaLocal {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatHigh xmm_5f7ffff05f7ffff05f7ffff05f7ffff0
#undef hkSse_floatThree
#undef hkSse_floatHalf
#undef hkSse_floatHigh

struct hknpMotionCinfo
{
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;

    void setOrientationAndInertiaLocal(const hkQuaternionf& bodyOrientation, const hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x141723460
void hknpMotionCinfo::setOrientationAndInertiaLocal(const hkQuaternionf& bodyOrientation,
                                                  const hkMatrix3f& inertia)
{
    hkRotationf eigenVec;
    hkVector4f eigenVal;
    inertia.diagonalizeSymmetricApproximation(eigenVec, eigenVal, 10);
    hkVector4f inverseInertia;
    inverseInertia.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(eigenVal);
    inverseInertia.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    m_inverseInertiaLocal = inverseInertia;
    hkQuaternionf bodyQmotion;
    bodyQmotion.set(eigenVec);
    bodyQmotion.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_orientation.setMul(bodyOrientation, bodyQmotion);
}


}   // namespace ns_hknpMotionCinfo_setOrientationAndInertiaLocal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatHigh")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1417235c0  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:17
struct Object2 {
    uint8_t unk00[0x40];
};

struct Setup {
    uint32_t unk00;
    float unk04;
    float unk08;
};

struct Holder;

struct Found {
    uint8_t unk00[0x10];
    Object2 location;
};

struct Object {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8(Setup* setup, Object2* result) = 0;

    uint8_t unk08data[0x18];
    Holder* holder;
};

extern "C" {
extern float real_3fc00000;
extern float real_bf800000;

Found* hkRefCountedProperties_accessProperty(Holder* holder, uint32_t code);
void hkCompressedMassProperties_unpack_hkMassProperties(Object2* location, void* arg);
void hkDiagonalizedMassProperties_unpack(Object2* result, void* arg);
}

void getOrBuildMassProperties(Object* object, void* arg)
{
    Holder* holder = object->holder;
    Found* found;
    if (holder == 0)
        goto useDefault;
    found = hkRefCountedProperties_accessProperty(holder, 0xf100);
    if (found == 0)
        goto useDefault;
    return hkCompressedMassProperties_unpack_hkMassProperties(&found->location, arg);

useDefault:
    {
        Setup input;
        input.unk08 = real_bf800000;
        input.unk04 = real_3fc00000;
        input.unk00 = 0;

        Object2 result;
        object->unkd8(&input, &result);
        hkDiagonalizedMassProperties_unpack(&result, arg);
    }
}

// @f4 0x141723910  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkMassElement_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x90);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141723960  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMassElement_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141723960
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}




// hkVector4f constants (1,0,0,0), (0,1,0,0), (0,0,1,0) in the game's data.
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;




struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template void hkArrayBase<hkMassElement>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkMassElement_setSize

// @f4 0x141723a50  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141723a50
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};



// hkVector4f constants (1,0,0,0), (0,1,0,0), (0,0,1,0) in the game's data.
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;




struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template void hkArray<hkMassElement, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_setSize
