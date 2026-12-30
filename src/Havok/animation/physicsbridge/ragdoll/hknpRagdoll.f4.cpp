// Functions of Havok/animation/physicsbridge/ragdoll/hknpRagdoll in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "hknpCollisionTypes.h"
#include "types/hkClass.h"
#include "types/hkLocalFrame.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"

// @f4 0x1418db4d0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:53
namespace ns_hknpRagdollData_copyPhysicsSystemData {
class hkMemoryAllocator
{
  public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void *bufAlloc(int &) = 0;
    virtual void bufFree(void *, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator &get(const void *);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator &hkContainerHeapAllocator::get(const void *)
{
    return *reinterpret_cast<hkMemoryAllocator *>(&hkContainerHeapAllocator_s_alloc);
}


enum hkResultEnum
{
    HK_SUCCESS,
    HK_FAILURE
};

struct hkResult
{
    __forceinline hkResult()
    {
    }
    __forceinline hkResult(hkResultEnum result) : m_enum(result)
    {
    }
    int m_enum;
};

namespace hkTrait
{
template <bool Value> struct TraitBool
{
};
} // namespace hkTrait

template <class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template <> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template <> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator &, void *, int, int);
    static void _reserveMore(hkMemoryAllocator &, void *, int);
    template <class T> static __forceinline void destruct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void construct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void destruct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template <class T> static __forceinline void construct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template <class T>
    static __forceinline void constructWithArray(T *destination, int count, const T *source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};


class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
  public:
    __forceinline virtual ~hkReferencedObject()
    {
    }
    virtual const hkClass *getClassType() const;

  protected:
    virtual void deleteThisReferencedObject() const;

  public:
    union {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
    {
    }

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }
};

template <class T> class hkRefPtr
{
  public:
    T *m_ptr;
    __forceinline hkRefPtr() : m_ptr(0)
    {
    }
    __forceinline hkRefPtr(const hkRefPtr &other)
    {
        if (other.m_ptr)
            other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T *operator->() const
    {
        return m_ptr;
    }
    __forceinline T *val() const
    {
        return m_ptr;
    }

    __forceinline void operator=(const hkRefPtr &other)
    {
        if (other.m_ptr)
            other.m_ptr->addReference();
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = other.m_ptr;
    }
    __forceinline void operator=(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template <class T> class hkArrayBase
{
  public:
    T *m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T *data, int size, int capacity)
        : m_data(data), m_size(size), m_capacityAndFlags(capacity)
    {
    }

    __forceinline hkResult _reserve(hkMemoryAllocator &allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator &allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator &allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator &, const T *, int);

    __forceinline T *begin()
    {
        return m_data;
    }
    __forceinline const T *begin() const
    {
        return m_data;
    }
    __forceinline int getSize() const
    {
        return m_size;
    }
    __forceinline T &operator[](int index)
    {
        return m_data[index];
    }
    __forceinline const T &operator[](int index) const
    {
        return m_data[index];
    }

    static __forceinline void copy(T *destination, const T *source, int count)
    {
        for (int index = 0; index < count; ++index)
        {
            T &item = destination[index];
            const T &other = source[index];
            item = other;
        }
    }

  protected:
    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize)
            commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray : public hkArrayBase<T>
{
  public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000)
    {
    }
    __forceinline void pushBack(const T &value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        this->m_data[this->m_size++] = value;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray &operator=(const hkArray &other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};

class hkStringPtr
{
  public:
    const char *m_stringAndFlags;
    ~hkStringPtr();
    hkStringPtr &operator=(const hkStringPtr &);
};
class __declspec(align(16)) hkVector4f
{
  public:
    __m128 m_quad;
    __forceinline hkVector4f &operator=(const hkVector4f &other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};
class hkQuaternionf
{
  public:
    hkVector4f m_vec;
};
class hknpMotionPropertiesIdBaseDiscriminant
{
};
class hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
};
struct hknpBodyId
{
    unsigned int m_value;
};
struct hknpMotionId
{
    unsigned int m_value;
};
struct hknpBodyQualityId
{
    unsigned short m_value;
};
struct hknpMaterialId
{
    unsigned short m_value;
};
class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};
class hkpConstraintData : public hkReferencedObject
{
};
class hkaSkeleton : public hkReferencedObject
{
};

class hknpMaterial
{
  public:
    hkStringPtr m_name;
    // The remaining parameters are handled by the out-of-line copy operations.
    unsigned char m_materialParameters[72];
    hknpMaterial(const hknpMaterial &);
    hknpMaterial &operator=(const hknpMaterial &);
};
class hknpMotionProperties
{
  public:
    // Opaque aligned motion-property parameters.
    __m128 m_motionParameters[4];
};
class hknpMotionCinfo
{
  public:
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
};
struct hknpBodyCinfo
{
    hknpShape *m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned int m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    size_t m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
    hknpBodyCinfo(const hknpBodyCinfo &);
    hknpBodyCinfo &operator=(const hknpBodyCinfo &);
};
class hknpConstraintCinfo
{
  public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned char m_constraintFlags;
    hknpConstraintCinfo &operator=(const hknpConstraintCinfo &);
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    hkStringPtr m_name;
};
class hknpRagdollData : public hknpPhysicsSystemData
{
  public:
    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int> m_boneToBodyMap;
    void copyPhysicsSystemData(const hknpPhysicsSystemData *system);
};

// src: PC_PDB_2019 0x1418db4d0
void hknpRagdollData::copyPhysicsSystemData(const hknpPhysicsSystemData *system)
{
    {
        const auto &source = system->m_materials;
        m_materials = source;
    }
    m_motionProperties = system->m_motionProperties;
    m_motionCinfos = system->m_motionCinfos;
    m_bodyCinfos = system->m_bodyCinfos;
    m_constraintCinfos = system->m_constraintCinfos;
    m_referencedObjects = system->m_referencedObjects;
    m_name = system->m_name;
}

static_assert(sizeof(hkReferencedObject) == 16, "hkReferencedObject layout");
static_assert(sizeof(hkStringPtr) == 8, "hkStringPtr layout");
static_assert(sizeof(hkVector4f) == 16, "hkVector4f layout");
static_assert(sizeof(hkQuaternionf) == 16, "hkQuaternionf layout");
static_assert(sizeof(hknpMaterial) == 80, "hknpMaterial layout");
static_assert(sizeof(hknpMotionProperties) == 64, "hknpMotionProperties layout");
static_assert(sizeof(hknpMotionCinfo) == 112, "hknpMotionCinfo layout");
static_assert(sizeof(hknpBodyCinfo) == 96, "hknpBodyCinfo layout");
static_assert(sizeof(hknpConstraintCinfo) == 24, "hknpConstraintCinfo layout");
static_assert(sizeof(hknpPhysicsSystemData) == 120, "hknpPhysicsSystemData layout");
static_assert(sizeof(hknpRagdollData) == 144, "hknpRagdollData layout");
static_assert(offsetof(hknpMotionCinfo, m_motionPropertiesId) == 0, "hknpMotionCinfo m_motionPropertiesId offset");
static_assert(offsetof(hknpMotionCinfo, m_enableDeactivation) == 2, "hknpMotionCinfo m_enableDeactivation offset");
static_assert(offsetof(hknpMotionCinfo, m_inverseMass) == 4, "hknpMotionCinfo m_inverseMass offset");
static_assert(offsetof(hknpMotionCinfo, m_massFactor) == 8, "hknpMotionCinfo m_massFactor offset");
static_assert(offsetof(hknpMotionCinfo, m_maxLinearAccelerationDistancePerStep) == 12,
              "hknpMotionCinfo m_maxLinearAccelerationDistancePerStep offset");
static_assert(offsetof(hknpMotionCinfo, m_maxRotationToPreventTunneling) == 16,
              "hknpMotionCinfo m_maxRotationToPreventTunneling offset");
static_assert(offsetof(hknpMotionCinfo, m_inverseInertiaLocal) == 32, "hknpMotionCinfo m_inverseInertiaLocal offset");
static_assert(offsetof(hknpMotionCinfo, m_centerOfMassWorld) == 48, "hknpMotionCinfo m_centerOfMassWorld offset");
static_assert(offsetof(hknpMotionCinfo, m_orientation) == 64, "hknpMotionCinfo m_orientation offset");
static_assert(offsetof(hknpMotionCinfo, m_linearVelocity) == 80, "hknpMotionCinfo m_linearVelocity offset");
static_assert(offsetof(hknpMotionCinfo, m_angularVelocity) == 96, "hknpMotionCinfo m_angularVelocity offset");
static_assert(offsetof(hknpBodyCinfo, m_shape) == 0, "hknpBodyCinfo m_shape offset");
static_assert(offsetof(hknpBodyCinfo, m_reservedBodyId) == 8, "hknpBodyCinfo m_reservedBodyId offset");
static_assert(offsetof(hknpBodyCinfo, m_motionId) == 12, "hknpBodyCinfo m_motionId offset");
static_assert(offsetof(hknpBodyCinfo, m_qualityId) == 16, "hknpBodyCinfo m_qualityId offset");
static_assert(offsetof(hknpBodyCinfo, m_materialId) == 18, "hknpBodyCinfo m_materialId offset");
static_assert(offsetof(hknpBodyCinfo, m_collisionFilterInfo) == 20, "hknpBodyCinfo m_collisionFilterInfo offset");
static_assert(offsetof(hknpBodyCinfo, m_flags) == 24, "hknpBodyCinfo m_flags offset");
static_assert(offsetof(hknpBodyCinfo, m_collisionLookAheadDistance) == 28,
              "hknpBodyCinfo m_collisionLookAheadDistance offset");
static_assert(offsetof(hknpBodyCinfo, m_name) == 32, "hknpBodyCinfo m_name offset");
static_assert(offsetof(hknpBodyCinfo, m_userData) == 40, "hknpBodyCinfo m_userData offset");
static_assert(offsetof(hknpBodyCinfo, m_position) == 48, "hknpBodyCinfo m_position offset");
static_assert(offsetof(hknpBodyCinfo, m_orientation) == 64, "hknpBodyCinfo m_orientation offset");
static_assert(offsetof(hknpBodyCinfo, m_spuFlags) == 80, "hknpBodyCinfo m_spuFlags offset");
static_assert(offsetof(hknpBodyCinfo, m_localFrame) == 88, "hknpBodyCinfo m_localFrame offset");
static_assert(offsetof(hknpConstraintCinfo, m_constraintData) == 0, "hknpConstraintCinfo m_constraintData offset");
static_assert(offsetof(hknpConstraintCinfo, m_bodyA) == 8, "hknpConstraintCinfo m_bodyA offset");
static_assert(offsetof(hknpConstraintCinfo, m_bodyB) == 12, "hknpConstraintCinfo m_bodyB offset");
static_assert(offsetof(hknpConstraintCinfo, m_constraintFlags) == 16, "hknpConstraintCinfo m_constraintFlags offset");
static_assert(offsetof(hknpRagdollData, m_skeleton) == 120, "hknpRagdollData m_skeleton offset");
static_assert(offsetof(hknpRagdollData, m_boneToBodyMap) == 128, "hknpRagdollData m_boneToBodyMap offset");
static_assert(offsetof(hknpPhysicsSystemData, m_materials) == 16, "hknpPhysicsSystemData m_materials offset");
static_assert(offsetof(hknpPhysicsSystemData, m_motionProperties) == 32,
              "hknpPhysicsSystemData m_motionProperties offset");
static_assert(offsetof(hknpPhysicsSystemData, m_motionCinfos) == 48, "hknpPhysicsSystemData m_motionCinfos offset");
static_assert(offsetof(hknpPhysicsSystemData, m_bodyCinfos) == 64, "hknpPhysicsSystemData m_bodyCinfos offset");
static_assert(offsetof(hknpPhysicsSystemData, m_constraintCinfos) == 80,
              "hknpPhysicsSystemData m_constraintCinfos offset");
static_assert(offsetof(hknpPhysicsSystemData, m_referencedObjects) == 96,
              "hknpPhysicsSystemData m_referencedObjects offset");
static_assert(offsetof(hknpPhysicsSystemData, m_name) == 112, "hknpPhysicsSystemData m_name offset");
}   // namespace ns_hknpRagdollData_copyPhysicsSystemData

// @f4 0x1418dbef0  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:107
namespace ns_hknpRagdoll_ctor {
// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
};

// Havok 2014.1 hknpWorld.h
class hknpWorld
{
public:
	enum AdditionMode {};
	enum AdditionFlagsEnum {};
	typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;
};

// Havok 2014.1 hknpPhysicsSystemData.h (members as listed in the hknp version patches)
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	hkArray<void*> m_materials;
	hkArray<void*> m_motionProperties;
	hkArray<void*> m_motionCinfos;
	hkArray<void*> m_bodyCinfos;
	hkArray<void*> m_constraintCinfos;
	hkArray<hkReferencedObject*> m_referencedObjects;
	const char* m_name;
};

// Havok 2014.1 hknpPhysicsSystem.h
class hknpPhysicsSystem : public hkReferencedObject
{
public:
	enum Flags {};

	hknpPhysicsSystem(const hknpPhysicsSystemData* data, hknpWorld* world, const hkTransform& transform,
		hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags, Flags flags);
	virtual ~hknpPhysicsSystem();

	hkRefPtr<const hknpPhysicsSystemData> m_data;
	hknpWorld* m_world;
	hkArray<hkUint32> m_bodyIds;
	hkArray<void*> m_constraints;
};

// Havok 2014.1 hknpRagdollData.h
class hknpRagdollData : public hknpPhysicsSystemData
{
public:
	hkRefPtr<const hkaSkeleton> m_skeleton;
	hkArray<int> m_boneToBodyMap;
};

// Havok 2014.1 hknpRagdoll.h
class hknpRagdoll : public hknpPhysicsSystem
{
public:
	hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransform& transform,
		hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags, hknpPhysicsSystem::Flags flags);
	virtual ~hknpRagdoll();

	hkRefPtr<const hkaSkeleton> m_skeleton;
	hkArray<int> m_boneToBodyMap;
};

// src: PC_PDB_2019 0x1418dbef0
hknpRagdoll::hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransform& transform,
	hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags, hknpPhysicsSystem::Flags flags)
	: hknpPhysicsSystem(data, world, transform, additionMode, additionFlags, flags)
	, m_skeleton(data->m_skeleton)
{
	m_boneToBodyMap = data->m_boneToBodyMap;
}
}   // namespace ns_hknpRagdoll_ctor

// @f4 0x1418dc640  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.cpp:191
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpRagdoll_setPoseModelSpace {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};
class hkaSkeletonUtils {
public:
  static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *,
                                 int, hkVector4f &);
};
struct hknpActivationBehavior {
  enum Enum { ZERO_VELOCITY_THRESHOLD, ACTIVATE };
};
struct hknpWorld {
  void setBodyTransform(hknpBodyId, const hkTransformf &, hknpActivationBehavior::Enum);
  void setBodyLinearVelocity(hknpBodyId, const hkVector4f &);
  void setBodyAngularVelocity(hknpBodyId, const hkVector4f &);
  char m_header[16];
  struct BodyManager {
    hknpWorld *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
};
class hknpPhysicsSystemData;
class hknpRagdoll : public hkReferencedObject {
public:
  const hknpPhysicsSystemData* m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<unsigned> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  hknpBodyId getBodyId(int bone) const {
    int index = m_boneToBodyMap[bone];
    return index != -1 ? hknpBodyId(m_bodyIds[index].value())
                       : hknpBodyId(0x7fffffff);
  }
  void setPoseModelSpace(const hkQsTransformf *, const hkQsTransformf &);
};

// src: PC_PDB_2019 0x1418dc640
void hknpRagdoll::setPoseModelSpace(const hkQsTransformf *poseModelSpaceIn,
                                    const hkQsTransformf &worldFromModel) {
  const int numBones = m_skeleton->m_bones.getSize();
  for (int i = 0; i < numBones; ++i) {
    hknpBodyId bodyId = getBodyId(i);
    if (bodyId.isValid()) {
      hkQsTransformf worldFromBone;
      worldFromBone.setMul(worldFromModel, poseModelSpaceIn[i]);
      worldFromBone.m_rotation.normalize();
      hkTransformf bodyTransform;
      worldFromBone.copyToTransformNoScale(bodyTransform);
      m_world->setBodyTransform(bodyId, bodyTransform,
                                hknpActivationBehavior::ACTIVATE);
      hkStringBuf buf;
      m_world->setBodyLinearVelocity(bodyId, hkVector4f::getZero());
      m_world->setBodyAngularVelocity(bodyId, hkVector4f::getZero());
    }
  }
}
}   // namespace ns_hknpRagdoll_setPoseModelSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418dd090  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hknpBodyCinfo {



class hkLocalFrame : public hkReferencedObject
{
};

typedef unsigned char hknpBodyQualityId;
typedef unsigned short hknpMaterialId;
__declspec(align(16)) struct hkVector4f
{
    __m128 m_quad;
};
__declspec(align(16)) struct hkQuaternionf
{
    __m128 m_quad;
};
struct hkSpuFlags
{
    unsigned char m_flags;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    uint64_t m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkSpuFlags m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418dd090
template <>
void hkArrayUtil::constructWithArray<hknpBodyCinfo>(
    hknpBodyCinfo* t, int n, const hknpBodyCinfo* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hknpBodyCinfo(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hknpBodyCinfo

// @f4 0x1418dd5c0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_operator_assign {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return p;
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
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

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy[i]);
    }

protected:
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::constructWithArray(p, size, a.m_data);
    }

    __forceinline ~hkArray()
    {
        hkArrayBase<T>::destruct(this->m_data, this->m_size);
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Assigns a's elements (see hkArrayBase::copyFromArray).
    // src: PC_PDB_2019 0x1418dd5c0
    hkArray& operator=(const hkArray& a)
    {
        this->copyFromArray(Allocator::get(this), a, hkTrait::TraitBool<false>());
        return *this;
    }
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};





class hkUFloat8
{
public:
    hkUint8 m_value;
};


struct hknpMotionIdDiscriminant;
struct hknpBodyQualityIdDiscriminant;





typedef hkFlags<int, hkUint32> hknpCollisionFlags;


struct hknpBodyCinfo
{
    hknpBodyCinfo(const hknpBodyCinfo& other);
    hknpBodyCinfo& operator=(const hknpBodyCinfo& other);

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template hkArray<hknpBodyCinfo, hkContainerHeapAllocator>& hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::operator=(const hkArray<hknpBodyCinfo, hkContainerHeapAllocator>& a);
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_operator_assign

// @f4 0x1418de1b0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hknpBodyCinfo_copyFromArray {
class hkMemoryAllocator {};


struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};




namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct hknpBodyCinfo {
    uint8_t unk00[0x20];
    hkStringPtr m_name;
    uint8_t unk28[0x30];
    hkRefPtr<hkReferencedObject> m_shape;
    hknpBodyCinfo(const hknpBodyCinfo& other);
    hknpBodyCinfo& operator=(const hknpBodyCinfo& other);
};

// src: PC_PDB_2019 0x1418de1b0
template <>
hkArrayBase<hknpBodyCinfo>&
hkArrayBase<hknpBodyCinfo>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hknpBodyCinfo>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hknpBodyCinfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hknpBodyCinfo_copyFromArray
