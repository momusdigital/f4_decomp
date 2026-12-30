// Functions of Havok/behavior/utilities/physics/hkbRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkLocalFrame.h"

// @f4 0x1418a7320  Havok/behavior/utilities/physics/hkbRagdollUtils.cpp:130
namespace ns_hkbRagdollUtils_setAnimationSkeletonClone {
static __forceinline void *hkAllocateThread(size_t);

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

    static void *operator new(size_t size)
    {
        return hkAllocateThread(size);
    }
    static void operator delete(void *);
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
    __forceinline void setAndDontIncrementRefCount(T *pointer)
    {
        if (m_ptr && m_ptr != pointer)
            m_ptr->removeReference();
        m_ptr = pointer;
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
            destination[index] = source[index];
        }
    }

  protected:
    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<true>)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < other.m_size)
        {
            if (m_capacityAndFlags >= 0)
                allocator.bufFree(m_data, capacity * sizeof(T));
            int bytes = other.m_size * static_cast<int>(sizeof(T));
            m_data = static_cast<T *>(allocator.bufAlloc(bytes));
            m_capacityAndFlags = bytes / static_cast<int>(sizeof(T));
        }
        m_size = other.m_size;
        copy(m_data, other.m_data, m_size);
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

extern DWORD hkMemoryRouter_s_memoryRouter;
class hkMemoryRouter
{
  public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator *m_temp;
    hkMemoryAllocator *m_heap;
    hkMemoryAllocator *m_debug;
    hkMemoryAllocator *m_solver;
    void *m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter &getInstance()
    {
        return *static_cast<hkMemoryRouter *>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator &heap()
    {
        return *m_heap;
    }
};
static_assert(sizeof(hkMemoryRouter) == 128, "router layout");
static __forceinline void *hkAllocateThread(size_t bytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(bytes));
}

class hkStringPtr
{
  public:
    const char *m_stringAndFlags;
    hkStringPtr();
    hkStringPtr(const hkStringPtr &);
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
class hkQsTransformf
{
  public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
template <> struct hkIsPodType<float>
{
    typedef hkTrait::TraitBool<true> type;
};
template <> struct hkIsPodType<hkQsTransformf>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkaBone
{
  public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    hkaBone()
    {
    }
    __forceinline hkaBone(const hkaBone &other)
    {
        *this = other;
    }
    __forceinline hkaBone &operator=(const hkaBone &other)
    {
        if (this != &other)
        {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
};
class hkaSkeleton : public hkReferencedObject
{
  public:
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;
        LocalFrameOnBone &operator=(const LocalFrameOnBone &);
    };
    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
    __forceinline hkaSkeleton(const hkaSkeleton &other)
    {
        m_name = other.m_name;
        m_parentIndices = other.m_parentIndices;
        m_bones = other.m_bones;
        m_referencePose = other.m_referencePose;
        m_referenceFloats = other.m_referenceFloats;
        m_floatSlots = other.m_floatSlots;
        m_localFrames = other.m_localFrames;
        m_partitions = other.m_partitions;
    }
    virtual ~hkaSkeleton();
};
struct hkaSkeletonMapperData
{
    hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
};
class hkaSkeletonMapper : public hkReferencedObject
{
  public:
    hkaSkeletonMapperData m_mapping;
};
class hkbCharacterData;
class hkbCharacterSetup : public hkReferencedObject
{
  public:
    hkArray<hkRefPtr<hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper, m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbCharacterData> m_data;
    void setUnscaledSkeleton(const hkaSkeleton *);
};
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbCharacter : public hkReferencedObject
{
  public:
    hkArray<hkbCharacter *> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface *m_spatialQueryInterface;
    hkbWorld *m_world;
    hkArray<hkaBoneAttachment *> m_boneAttachments;
    hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    hkbProjectAssetManager *m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
    void setAssetManager(hkbProjectAssetManager *);
    void clearLuaState();
    virtual ~hkbCharacter();
};
static_assert(sizeof(hkbCharacter) == 216, "character size");

class hkbRagdollUtils
{
  public:
    static void setAnimationSkeletonClone(hkbCharacter *character, const hkaSkeleton *animationSkeleton);
};
// src: PC_PDB_2019 0x1418a7320
void hkbRagdollUtils::setAnimationSkeletonClone(hkbCharacter *character, const hkaSkeleton *animationSkeleton)
{
    character->m_setup->setUnscaledSkeleton(animationSkeleton);
    if (!animationSkeleton)
    {
        character->m_setup->m_animationSkeleton = 0;
        return;
    }
    hkbCharacterSetup *setup = character->m_setup.val();
    hkaSkeleton *skeleton = new hkaSkeleton(*animationSkeleton);
    setup->m_animationSkeleton.setAndDontIncrementRefCount(skeleton);
    hkaSkeletonMapper *ragdollToAnimation = setup->m_ragdollToAnimationSkeletonMapper.val();
    if (character->m_ragdollInterface.val())
    {
        hkaSkeletonMapper *animationToRagdoll = setup->m_animationToRagdollSkeletonMapper.val();
        animationToRagdoll->m_mapping.m_skeletonA = skeleton;
        ragdollToAnimation->m_mapping.m_skeletonB = skeleton;
    }
}
static_assert(offsetof(hkbCharacter, m_nearbyCharacters) == 16, "m_nearbyCharacters offset");
static_assert(offsetof(hkbCharacter, m_userData) == 32, "m_userData offset");
static_assert(offsetof(hkbCharacter, m_currentLod) == 40, "m_currentLod offset");
static_assert(offsetof(hkbCharacter, m_numTracksInLod) == 42, "m_numTracksInLod offset");
static_assert(offsetof(hkbCharacter, m_generatorOutput) == 48, "m_generatorOutput offset");
static_assert(offsetof(hkbCharacter, m_name) == 56, "m_name offset");
static_assert(offsetof(hkbCharacter, m_ragdollDriver) == 64, "m_ragdollDriver offset");
static_assert(offsetof(hkbCharacter, m_ragdollInterface) == 72, "m_ragdollInterface offset");
static_assert(offsetof(hkbCharacter, m_characterControllerDriver) == 80, "m_characterControllerDriver offset");
static_assert(offsetof(hkbCharacter, m_footIkDriver) == 88, "m_footIkDriver offset");
static_assert(offsetof(hkbCharacter, m_handIkDriver) == 96, "m_handIkDriver offset");
static_assert(offsetof(hkbCharacter, m_dockingDriver) == 104, "m_dockingDriver offset");
static_assert(offsetof(hkbCharacter, m_aiControlDriver) == 112, "m_aiControlDriver offset");
static_assert(offsetof(hkbCharacter, m_setup) == 120, "m_setup offset");
static_assert(offsetof(hkbCharacter, m_behaviorGraph) == 128, "m_behaviorGraph offset");
static_assert(offsetof(hkbCharacter, m_projectData) == 136, "m_projectData offset");
static_assert(offsetof(hkbCharacter, m_animationBindingSet) == 144, "m_animationBindingSet offset");
static_assert(offsetof(hkbCharacter, m_spatialQueryInterface) == 152, "m_spatialQueryInterface offset");
static_assert(offsetof(hkbCharacter, m_world) == 160, "m_world offset");
static_assert(offsetof(hkbCharacter, m_boneAttachments) == 168, "m_boneAttachments offset");
static_assert(offsetof(hkbCharacter, m_eventQueue) == 184, "m_eventQueue offset");
static_assert(offsetof(hkbCharacter, m_characterLuaState) == 192, "m_characterLuaState offset");
static_assert(offsetof(hkbCharacter, m_assetManager) == 200, "m_assetManager offset");
static_assert(offsetof(hkbCharacter, m_capabilities) == 208, "m_capabilities offset");
static_assert(offsetof(hkbCharacter, m_effectiveCapabilities) == 212, "m_effectiveCapabilities offset");
static_assert(offsetof(hkaSkeleton, m_name) == 16, "m_name offset");
static_assert(offsetof(hkaSkeleton, m_parentIndices) == 24, "m_parentIndices offset");
static_assert(offsetof(hkaSkeleton, m_bones) == 40, "m_bones offset");
static_assert(offsetof(hkaSkeleton, m_referencePose) == 56, "m_referencePose offset");
static_assert(offsetof(hkaSkeleton, m_referenceFloats) == 72, "m_referenceFloats offset");
static_assert(offsetof(hkaSkeleton, m_floatSlots) == 88, "m_floatSlots offset");
static_assert(offsetof(hkaSkeleton, m_localFrames) == 104, "m_localFrames offset");
static_assert(offsetof(hkaSkeleton, m_partitions) == 120, "m_partitions offset");
static_assert(sizeof(hkReferencedObject) == 16, "hkReferencedObject layout");
static_assert(sizeof(hkStringPtr) == 8, "hkStringPtr layout");
static_assert(sizeof(hkBool) == 1, "hkBool layout");
static_assert(sizeof(hkQsTransformf) == 48, "hkQsTransformf layout");
static_assert(sizeof(hkaBone) == 16, "hkaBone layout");
static_assert(sizeof(hkaSkeleton::LocalFrameOnBone) == 16, "hkaSkeleton::LocalFrameOnBone layout");
static_assert(sizeof(hkaSkeleton::Partition) == 16, "hkaSkeleton::Partition layout");
static_assert(sizeof(hkaSkeleton) == 136, "hkaSkeleton layout");
static_assert(sizeof(hkMemoryRouter) == 128, "hkMemoryRouter layout");
static_assert(offsetof(hkbCharacterSetup, m_animationSkeleton) == 32, "m_animationSkeleton offset");
static_assert(offsetof(hkbCharacterSetup, m_ragdollToAnimationSkeletonMapper) == 40,
              "m_ragdollToAnimationSkeletonMapper offset");
static_assert(offsetof(hkbCharacterSetup, m_animationToRagdollSkeletonMapper) == 48,
              "m_animationToRagdollSkeletonMapper offset");
static_assert(offsetof(hkaSkeletonMapper, m_mapping) == 16, "m_mapping offset");
static_assert(offsetof(hkaSkeletonMapperData, m_skeletonA) == 0, "m_skeletonA offset");
static_assert(offsetof(hkaSkeletonMapperData, m_skeletonB) == 8, "m_skeletonB offset");
}   // namespace ns_hkbRagdollUtils_setAnimationSkeletonClone
