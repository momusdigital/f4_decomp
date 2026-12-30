// Functions of Havok/cloth/cloth/simcloth/hclSimClothData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include "shared/hclCollidable.h"
#include "shared/hclConstraintSet.h"
#include "types/hclAction.h"

// @f4 0x141ec1880  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:69
class hclSimClothPose;

class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
        float m_collisionTolerance;
        unsigned int m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
        OverridableSimulationInfo();
    };
    struct ParticleData {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
        ParticleData();
    };
    struct CollidableTransformMap {
        int m_transformSetIndex;
        hkArray<unsigned int,hkContainerHeapAllocator> m_transformIndices;
        hkArray<hkMatrix4f,hkContainerHeapAllocator> m_offsets;
        CollidableTransformMap();
    };
    struct LandscapeCollisionData {
        float m_landscapeRadius;
        hkBool m_enableStuckParticleDetection;
        float m_stuckParticlesStretchFactorSq;
        hkBool m_pinchDetectionEnabled;
        char m_pinchDetectionPriority;
        float m_pinchDetectionRadius;
        LandscapeCollisionData();
    };
    struct TransferMotionData {
        unsigned int m_transformSetIndex;
        unsigned int m_transformIndex;
        hkBool m_transferTranslationMotion;
        float m_minTranslationSpeed;
        float m_maxTranslationSpeed;
        float m_minTranslationBlend;
        float m_maxTranslationBlend;
        hkBool m_transferRotationMotion;
        float m_minRotationSpeed;
        float m_maxRotationSpeed;
        float m_minRotationBlend;
        float m_maxRotationBlend;
        TransferMotionData();
    };
    struct CollidablePinchingData {
        hkBool m_pinchDetectionEnabled;
        char m_pinchDetectionPriority;
        float m_pinchDetectionRadius;
    };
    hclSimClothData(const char *name, int numParticles);
    virtual ~hclSimClothData();
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<ParticleData,hkContainerHeapAllocator> m_particleDatas;
    hkArray<unsigned short,hkContainerHeapAllocator> m_fixedParticles;
    hkArray<unsigned short,hkContainerHeapAllocator> m_triangleIndices;
    hkArray<unsigned char,hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    hkArray<hclCollidable const *,hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<hclConstraintSet const *,hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<hclConstraintSet const *,hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<hclSimClothPose const *,hkContainerHeapAllocator> m_simClothPoses;
    hkArray<hclAction const *,hkContainerHeapAllocator> m_actions;
    hkArray<unsigned int,hkContainerHeapAllocator> m_staticCollisionMasks;
    hkArray<hkBool,hkContainerHeapAllocator> m_perParticlePinchDetectionEnabledFlags;
    hkArray<CollidablePinchingData,hkContainerHeapAllocator> m_collidablePinchingDatas;
    unsigned short m_minPinchedParticleIndex;
    unsigned short m_maxPinchedParticleIndex;
    unsigned int m_maxCollisionPairs;
    float m_maxParticleRadius;
    LandscapeCollisionData m_landscapeCollisionData;
    unsigned int m_numLandscapeCollidableParticles;
    hkBool m_doNormals;
    TransferMotionData m_transferMotionData;
};

// src: PC_PDB_2019 0x141ec1880
hclSimClothData::hclSimClothData(const char *name, int numParticles)
    : m_name(name), m_totalMass(0.0f), m_maxCollisionPairs(0),
      m_numLandscapeCollidableParticles(0), m_doNormals(false)
{
    m_particleDatas.setSize(numParticles);
    m_staticCollisionMasks.setSize(numParticles, 0);
    m_perParticlePinchDetectionEnabledFlags.setSize(numParticles, false);
}

// @f4 0x141ec1b40  Havok/cloth/cloth/simcloth/hclSimClothData.cpp:76
namespace ns_hclSimClothData_dtor {
// hclSimClothData::~hclSimClothData (src: RTTI vtable name stored first). Releases the
// referenced objects held in five pointer arrays, then the member arrays are freed.

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char hkContainerHeapAllocator_s_alloc[];

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

struct Vector16 {
    float v[4];
};

struct Block64 {
    float v[16];
};

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

class hclSimClothData : public hkReferencedObject {
public:
    virtual ~hclSimClothData();

    uint8_t unk10[0x20];
    hkStringPtr name;                 // +0x30
    HkArray<Vector16> array38;                    // +0x38
    HkArray<uint16_t> array48;                    // +0x48
    HkArray<uint16_t> array58;                    // +0x58
    HkArray<uint8_t> array68;                     // +0x68
    uint8_t unk78[0x10];
    HkArray<uint32_t> array88;                    // +0x88
    HkArray<Block64> array98;                     // +0x98
    HkArray<hkReferencedObject*> objectsA8;       // +0xa8
    HkArray<hkReferencedObject*> objectsB8;       // +0xb8
    HkArray<hkReferencedObject*> objectsC8;       // +0xc8
    HkArray<hkReferencedObject*> objectsD8;       // +0xd8
    HkArray<hkReferencedObject*> objectsE8;       // +0xe8
    HkArray<uint32_t> arrayF8;                    // +0xf8
    HkArray<uint8_t> array108;                    // +0x108
    HkArray<uint64_t> array118;                   // +0x118
};

hclSimClothData::~hclSimClothData()
{
    for (int i = 0; i < objectsB8.size; ++i)
        RemoveReference(objectsB8.data[i]);
    for (int i = 0; i < objectsD8.size; ++i)
        RemoveReference(objectsD8.data[i]);
    for (int i = 0; i < objectsA8.size; ++i)
        RemoveReference(objectsA8.data[i]);
    for (int i = 0; i < objectsE8.size; ++i)
        RemoveReference(objectsE8.data[i]);
    for (int i = 0; i < objectsC8.size; ++i)
        RemoveReference(objectsC8.data[i]);
}
}   // namespace ns_hclSimClothData_dtor

// @f4 0x141ec2f30  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hclSimClothData_ParticleData_setSize {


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
    // src: PC_PDB_2019 0x141ec2f30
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


class hclSimClothData
{
public:
    struct ParticleData
    {
        ParticleData();

        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

template void hkArrayBase<hclSimClothData::ParticleData>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hclSimClothData_ParticleData_setSize
