// Functions of Havok/physics/physics/collide/shape/composite/lod/hknpLodShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpSparseCompactMap.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkSignal.h"
#include "types/hkSignal0.h"
#include "types/hkGeometry.h"

// @f4 0x141f92990  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.cpp:19
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpLodShape_ctor_hkArray {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// A signal whose callbacks take one argument.  src: modding community (Buffout 4 PDB)
template <class P0>
class hkSignal1 : public hkSignal {
};
// The base of every physics shape.  src: modding community (Buffout 4 PDB)
class hknpShapeKeyMask;
struct hknpShapeSignals;
class hkcdVertex;
class hkTransformf;
struct hknpCdBody;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpSolverInfo;
namespace hkcdGsk { struct Cache; }
struct hknpShapeType { enum Enum {}; };
template <class T> class hkBlockStream { public: class Writer; };
// Mass properties packed into fewer bits.  src: modding community (Buffout 4 PDB); fields not needed here
class hkCompressedMassProperties {
public:
    // src: PC_PDB_2019 (bound name)
    void pack(const hkDiagonalizedMassProperties& dmp);
    unsigned char pad00[0x20];
};
// The mass properties a shape keeps as a property.  src: modding community (Buffout 4 PDB)
class hknpShapeMassProperties : public hkReferencedObject {
public:
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    hkCompressedMassProperties m_compressedMassProperties;    // +10
};
// Counted objects kept under 16-bit keys.  src: modding community (Buffout 4 PDB)
class hkRefCountedProperties {
public:
    // How adding a property treats its reference count.  src: modding community (Havok headers)
    enum ReferenceCountHandling { REFERENCE_COUNT_INCREMENT = 0 };
    // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    hkRefCountedProperties();
    // src: PC_PDB_2019 (bound name)
    hkReferencedObject* accessProperty(unsigned short propertyKey) const;
    // Adds a property and takes a reference to it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void addProperty(unsigned short propertyKey, hkReferencedObject* propertyObject)
    {
        addPropertyInternal(propertyKey, propertyObject, REFERENCE_COUNT_INCREMENT);
    }
protected:
    // src: PC_PDB_2019 (bound name)
    void addPropertyInternal(unsigned short propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);
public:
    hkArray<void*> m_entries;
};
// The keys of the shape properties.  src: modding community (Havok headers)
struct hknpShapePropertyKeys {
    enum Enum { MASS_PROPERTIES = 0xf100 };
};
// The base of every physics shape.  src: modding community (Buffout 4 PDB); virtual functions src: PC_PDB_2019
// (bound names, in vtable order)
class hknpShape : public hkReferencedObject {
public:
    // How a shape's mass is worked out.  src: PC_PDB_2019 (type name); fields not needed here
    struct MassConfig;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct BuildSurfaceGeometryConfig;

    // src: PC_PDB_2019 (bound name)
    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* svOut) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceIndex, hkVector4f& planeOut, hkcdVertex* const vertexBuffer) const;
    virtual int getSupportingFace(const hkVector4f& surfacePoint, const hkVector4f& direction, const hkcdGsk::Cache* gskCache, bool useB, unsigned int faceIdHint, hkVector4f& planeOut, int& vertexIdOut) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float maxDistance, int vertexIdOffset, hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeyBuffer, int bufferCapacity, unsigned int startKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const unsigned int* shapeKeys, int numShapeKeys, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const hknpPointQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* aabbOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hkArray<unsigned int>* hits, hkAabb* aabbOut) const;
protected:
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& cdBody, int currentLod) const;
public:
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;
    virtual void checkConsistency() const;

    // Builds the mass properties from the configuration and keeps them.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setMassProperties(const MassConfig& massConfig)
    {
        hkDiagonalizedMassProperties massProperties;
        buildMassProperties(massConfig, massProperties);
        setMassProperties(massProperties);
    }
    // Packs the mass properties into the shape's mass property, adding one when there is none.  src: modding
    // community (Havok headers)
    HK_FORCE_INLINE void setMassProperties(const hkDiagonalizedMassProperties& massProperties)
    {
        hkReferencedObject* existing = !m_properties ? 0 : m_properties->accessProperty(hknpShapePropertyKeys::MASS_PROPERTIES);
        hknpShapeMassProperties* props = existing ? static_cast<hknpShapeMassProperties*>(existing) : new hknpShapeMassProperties();
        props->m_compressedMassProperties.pack(massProperties);
        setProperty(hknpShapePropertyKeys::MASS_PROPERTIES, props);
        if (!existing) {
            props->removeReference();
        }
    }
    // Keeps a property, making the property set when there is none.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setProperty(unsigned short key, hkReferencedObject* propertyObject)
    {
        if (!m_properties) {
            m_properties = new hkRefCountedProperties();
        }
        m_properties->addProperty(key, propertyObject);
    }

    unsigned short m_flags;                   // +10
    unsigned char m_numShapeKeyBits;          // +12
    unsigned char pad13[0xd];
    hkRefCountedProperties* m_properties;     // +20
    unsigned char pad28[0x8];
};
// A shape made of child shapes.  src: modding community (Buffout 4 PDB); fields not needed here
class hknpCompositeShape : public hknpShape {
public:
    // src: PC_PDB_2019 (bound name)
    hknpCompositeShape();
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;    // +30
    unsigned char pad58[0x8];
};
// The signals a shape fires when it changes.  src: PC_PDB_2019 (class name); field names src: reasoned
struct hknpShapeSignals {
    hkSignal1<const hknpShape*> m_shapeMutated;    // +00
    hkSignal0 m_shapeDestroyed;                    // +08
};
// The vector of HK_REAL_MAX in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 g_vectorfConstants_33_m128_f32_0;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// One child of a compound shape.  src: modding community (Buffout 4 PDB); the empty flag's name src: reasoned
// The identity transform, from Havok's constant table.  src: reasoned
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
// Bit tricks Havok's math library offers.  src: modding community (Havok headers)
namespace hkMath {
    // Sets every bit below the highest set bit.  src: reasoned
    HK_FORCE_INLINE unsigned int smearBitsRight(unsigned int x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return x;
    }
    // Counts the set bits with SSE byte sums.  src: modding community (Havok headers)
    HK_FORCE_INLINE int countBitsSet(unsigned int x)
    {
        const __m128i m1 = _mm_set1_epi8(0x55);
        const __m128i m2 = _mm_set1_epi8(0x33);
        const __m128i m4 = _mm_set1_epi8(0x0f);
        __m128i v = _mm_cvtsi32_si128((int)x);
        v = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(v, 1), m1), _mm_and_si128(v, m1));
        v = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(v, 2), m2), _mm_and_si128(v, m2));
        v = _mm_and_si128(_mm_add_epi8(_mm_srli_epi16(v, 4), v), m4);
        v = _mm_sad_epu8(v, _mm_setzero_si128());
        v = _mm_add_epi32(_mm_shuffle_epi32(v, 0x4e), v);
        return _mm_cvtsi128_si32(v);
    }
}
// A shape with several levels of detail, one shape for each.  src: PC_PDB_2019 0x141f92990 (class, fields)
class hknpLodShape : public hknpCompositeShape {
public:
    // When a level of detail is used.  src: PC_PDB_2019 (type name); field names src: reasoned
    struct LevelOfDetailInfo {
        float m_maxDistance;
        float m_maxShrink;
    };
    // src: PC_PDB_2019 (bound name)
    hknpLodShape(const hkArray<hknpShape*, hkContainerHeapAllocator>& shapes, const hkArray<LevelOfDetailInfo, hkContainerHeapAllocator>& infos);

    int m_numLevelsOfDetail;                   // +60
    LevelOfDetailInfo m_infos[8];              // +64
    const hknpShape* m_shapes[8];              // +A8
    unsigned int m_shapesMemorySizes[8];       // +E8
    int m_indexCurrentShapeOnSpu;              // +108
    const hknpShape* m_currentShapePpuAddress; // +110
    hkAabb m_maximumAabb;                      // +120
};

// Keeps the shapes and their level-of-detail settings, sizes the shape keys for the number of levels, and grows the
// box to contain every level's shape.  src: PC_PDB_2019 0x141f92990
hknpLodShape::hknpLodShape(const hkArray<hknpShape*, hkContainerHeapAllocator>& shapes, const hkArray<LevelOfDetailInfo, hkContainerHeapAllocator>& infos)
{
    const int numLevels = shapes.getSize();
    m_numLevelsOfDetail = numLevels;
    m_numShapeKeyBits = (unsigned char)hkMath::countBitsSet(hkMath::smearBitsRight(numLevels));
    m_maximumAabb.setEmpty();
    for (int i = 0; i < numLevels; i++) {
        m_shapes[i] = shapes[i];
        m_infos[i] = infos[i];
        hkAabb lodAabb;
        m_shapes[i]->calcAabb(g_vectorfConstants_29_m128_f32_0, lodAabb);
        m_maximumAabb.includeAabb(lodAabb);
    }
}
}   // namespace ns_hknpLodShape_ctor_hkArray
#pragma pop_macro("HK_FORCE_INLINE")
