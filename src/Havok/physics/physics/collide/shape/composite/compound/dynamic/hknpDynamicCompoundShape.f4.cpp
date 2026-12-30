// Functions of Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpSparseCompactMap.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hkGeometry.h"
#include "types/hknpShapeInstanceIdDiscriminant.h"
#include "shared/hkSignal.h"
#include "types/hkSignal0.h"

// @f4 0x14165c4a0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:17
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpDynamicCompoundShape_ctor_hknpCompoundShapeCinfo {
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
struct __declspec(align(16)) hknpShapeInstance {
public:
    // A free slot of the instance list is marked by its flag and holds the next free index.  src: reasoned
    static HK_FORCE_INLINE bool isEmpty(const hknpShapeInstance& instance) { return instance.m_isEmpty != 0; }
    static HK_FORCE_INLINE int getNext(const hknpShapeInstance& instance) { return instance.m_nextFree; }
    // src: PC_PDB_2019 (bound name)
    hknpShapeInstance(const hknpShapeInstance& other);

    hkTransformf m_transform;               // +00
    hkVector4f m_scale;                     // +40
    hkRefPtr<const hknpShape> m_shape;      // +50
    unsigned char pad58[0x4];
    int m_nextFree;                         // +5C
    unsigned char m_isEmpty;                // +60
    unsigned char pad61[0x1f];
};
struct hknpShapeInstanceIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
// The settings a compound shape is made from.  src: PC_PDB_2019 (struct, field names and types)
struct hknpCompoundShapeCinfo {
    const hknpShapeInstance* m_instances;       // +00
    int m_numInstances;                         // +08
    int m_capacity;                             // +0C
    bool m_isMutable;                           // +10
    const hknpShape::MassConfig* m_massConfig;  // +18
    hknpShapeInstanceId* m_instanceIdsOut;      // +20
};
// An array whose free slots are reused.  src: modding community (Havok headers)
template <class T, class INDEX, int GROWTH, class OPS>
class hkFreeListArray {
public:
    HK_FORCE_INLINE hkFreeListArray() : m_firstFree(-1) {}
    // src: PC_PDB_2019 (bound name)
    void grow(int growBy);
    // Puts a copy of t in the first free slot and gives back its index.  src: modding community (Havok headers)
    HK_FORCE_INLINE INDEX allocate(const T& t)
    {
        if (m_firstFree < 0)
            grow(GROWTH);
        const int index = m_firstFree;
        T& element = m_elements[static_cast<short>(index)];
        m_firstFree = OPS::getNext(element);
        new (&element) T(t);
        INDEX id;
        id.m_value = static_cast<short>(index);
        return id;
    }
    // Destroys the elements in use.  src: modding community (Havok headers)
    HK_FORCE_INLINE ~hkFreeListArray()
    {
        for (int i = 0; i < m_elements.getSize(); i++) {
            if (!OPS::isEmpty(m_elements[i])) {
                m_elements[i].~T();
            }
        }
        m_elements.m_size = 0;
    }
    hkArray<T> m_elements;    // +00
    int m_firstFree;          // +10
};
// A shape made of transformed instances of other shapes.  src: PC_PDB_2019 0x14165b140 (class, field names and
// types)
class hknpCompoundShape : public hknpCompositeShape {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompoundShape();
protected:
    // src: PC_PDB_2019 (bound name)
    hknpCompoundShape(const hknpCompoundShapeCinfo& cinfo);
public:

    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> m_instances;    // +60
    hkAabb m_aabb;                          // +80
    hkBool m_isMutable;                     // +A0
    hknpShapeSignals m_mutationSignals;     // +A8
};

// Havok's small math helpers.  src: modding community (Havok headers)
namespace hkMath {
template <typename T>
HK_FORCE_INLINE T max2(T a, T b) { return a > b ? a : b; }
}
class hknpDynamicCompoundShapeData;
// A compound shape whose instances can be changed.  src: PC_PDB_2019 0x14165c4a0 (class, field name and type)
class hknpDynamicCompoundShape : public hknpCompoundShape {
public:
    // src: PC_PDB_2019 (bound name)
    hknpDynamicCompoundShape(const hknpCompoundShapeCinfo& cinfo);
    // src: PC_PDB_2019 (bound name)
    virtual bool updateAabb();
protected:
    // src: PC_PDB_2019 (bound name)
    void buildBoundingVolume();
public:
    hknpDynamicCompoundShapeData* m_boundingVolumeData;    // +C0
};

// Marks the shape as changeable, builds the bounding volume and box, then the mass properties when a mass configuration is given.
// src: PC_PDB_2019 0x14165c4a0
hknpDynamicCompoundShape::hknpDynamicCompoundShape(const hknpCompoundShapeCinfo& cinfo)
    : hknpCompoundShape(cinfo), m_boundingVolumeData(0)
{
    m_isMutable = true;
    buildBoundingVolume();
    hknpDynamicCompoundShape::updateAabb();
    if (cinfo.m_massConfig) {
        setMassProperties(*cinfo.m_massConfig);
    }
}
}   // namespace ns_hknpDynamicCompoundShape_ctor_hknpCompoundShapeCinfo
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165cf30  Havok/common/base/container/freelistarray/hkfreelistarray.inl:106
namespace ns_hkFreeListArray_allocate_hknpDynamicCompoundShape {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;
typedef uint8_t hkUint8;

class hkString
{
public:
    // hkString::memSet
    static void memSet(void* dst, int c, int n);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void setInt24W(int value) { reinterpret_cast<int*>(&m_quad)[3] = value | 0x3f000000; }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// The identity transform (Havok's g_vectorfConstants rows 1000/0100/0010/0001)
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

// (1,1,1,1) (Havok's g_vectorfConstants[HK_QUADREAL_1])
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;



struct hknpShapeInstance
{
    enum
    {
        DEFAULT_FLAGS = 0x40
    };

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hknpShapeInstance() : m_transform(g_vectorfConstants_29_m128_f32_0), m_scale(g_vectorfConstants_3_m128_f32_0)
    {
        m_shapeTag = 0xffff;
        m_destructionTag = 0xffff;
        m_transform.m_rotation.m_col0.setInt24W(DEFAULT_FLAGS);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }

    // Free-list link of a released instance: kept in the padding.
    static int getNext(const hknpShapeInstance& instance) { return *reinterpret_cast<const int*>(instance.m_padding); }

    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};





template<typename T>
struct hkFreeListArrayElement
{
    T m_element;
};

template<typename ELEMENT, typename INDEX, int MINIMUM_GROWTH, typename OPERATIONS>
struct hkFreeListArray
{
    ELEMENT& operator[](INDEX index) { return m_elements[index.value()].m_element; }

    void grow(int growth);

    // Takes the first free slot (growing the array when there is none) and default-constructs an element in it.
    // src: PC_PDB_2019 0x14165cf30
    INDEX allocate()
    {
        if (m_firstFree < 0)
            grow(MINIMUM_GROWTH);
        const int index = m_firstFree;
        ELEMENT& element = (*this)[INDEX(index)];
        m_firstFree = OPERATIONS::getNext(element);
        ::new (static_cast<void*>(&element)) ELEMENT();
        return INDEX(index);
    }

    hkArray<hkFreeListArrayElement<ELEMENT>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template hknpShapeInstanceId hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>::allocate();
}   // namespace ns_hkFreeListArray_allocate_hknpDynamicCompoundShape
