// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/hkLocalFrame.h"

// @f4 0x141d91480  bshavok/bhkUtilFunctions.cpp:1566
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_TGenerateCombinedShape {
#define HKVOLATILE_SPECIAL_MEMBERS

extern const char BSTScatterTableKernel_deadbeef_MaterialData[];

class hknpShape;
class hknpCompositeShape;
class hknpCompressedMeshShape;
class hknpCompressedMeshShapeCinfo;
class hknpDefaultCompressedMeshShapeCinfo;
class hkRefCountedProperties;
class hknpBSMaterial;
struct hknpBSMaterialProperties;
struct hknpBodyCinfo;
struct hknpShapeInstance;
struct hkGeometry;


// src: PC_PDB_2019 struct BSTObjectArenaScrapAlignAlloc<16> (size 8)
template <int Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 class BSTObjectArena (pHead at 0x8, ppTail at 0x10, pCurr at 0x18, pAvail at 0x20,
//      pCurrAddPos at 0x28, pCurrHeadPos at 0x30, Size at 0x38; Page size 0xc08 for hknpBodyCinfo)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(T* apPos, Page* apPage)
            : pCurrPos(apPos)
            , pCurrPage(apPage)
        {
        }
        Iterator(const Iterator& arOther)
            : pCurrPos(arOther.pCurrPos)
            , pCurrPage(arOther.pCurrPage)
        {
        }

        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                {
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
                }
            }
            return *this;
        }

        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End() const
    {
        T* pEnd = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pEnd >= PageEndT(pCurr))
        {
            if (pCurr->pNext)
            {
                pEnd = reinterpret_cast<T*>(pCurr->pNext->cBuffer);
            }
        }
        return Iterator(pEnd, 0);
    }

    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    static const char* PageEnd(const Page* apPage) { return apPage->cBuffer + sizeof(T) * N; }
    static const T* PageEndT(const Page* apPage) { return reinterpret_cast<const T*>(apPage->cBuffer + sizeof(T) * N); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;

    hkGeometry() {}
    virtual ~hkGeometry();
};

class hkRefCountedProperties
{
public:
    enum ReferenceCountHandling
    {
        REFERENCE_COUNT_INCREMENT = 0,
        REFERENCE_COUNT_IGNORE = 1
    };

    struct Entry
    {
        hkReferencedObject* m_object;
        unsigned short m_key;
        unsigned short m_flags;
    };

    __forceinline void* __cdecl operator new(hk_size_t)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkRefCountedProperties));
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRefCountedProperties));
        }
    }

    hkRefCountedProperties();
    ~hkRefCountedProperties();

    inline void addProperty(unsigned short key, hkReferencedObject* object)
    {
        addPropertyInternal(key, object, REFERENCE_COUNT_INCREMENT);
    }

protected:
    void addPropertyInternal(unsigned short key, hkReferencedObject* object, ReferenceCountHandling handling);

    hkArray<Entry, hkContainerHeapAllocator> m_entries;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    inline void setProperty(unsigned short key, hkReferencedObject* object)
    {
        if (!m_properties)
        {
            m_properties = new hkRefCountedProperties();
        }
        m_properties->addProperty(key, object);
    }

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned long long m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char m_pad28[8];
};

class hknpCompositeShape : public hknpShape
{
public:
    unsigned char m_edgeWeldingMap[0x28];
    unsigned int m_shapeTagCodecInfo;
    unsigned int m_pad5c;
};

class hknpCompressedMeshShapeCinfo
{
public:
    hknpCompressedMeshShapeCinfo();
    virtual ~hknpCompressedMeshShapeCinfo() {}

    float m_convexRadius;
    hkBool m_mergeCoplanarTriangles;
    float m_mergeCoplanarTrianglesTolerance;
    hkBool m_flagInteriorTriangles;
    float m_triangleDegeneracyTolerance;
    float m_maxConvexShapeError;
    hkBool m_preserveVertexOrder;
    hkBool m_optimizeForSpeed;
    hkArray<unsigned int, hkContainerHeapAllocator>* m_triangleIndexToShapeKeyMap;
    hkArray<unsigned char, hkContainerHeapAllocator>* m_triangleIndexToVertexOrderMap;
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    hknpDefaultCompressedMeshShapeCinfo(const hkGeometry* geometry, const hknpShapeInstance* convexShapes, int numConvexShapes)
        : hknpCompressedMeshShapeCinfo()
        , m_geometry(geometry)
        , m_convexShapes(convexShapes)
        , m_numConvexShapes(numConvexShapes)
    {
    }

    virtual ~hknpDefaultCompressedMeshShapeCinfo() {}

    const hkGeometry* m_geometry;
    const hknpShapeInstance* m_convexShapes;
    int m_numConvexShapes;
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo& cinfo);
    virtual ~hknpCompressedMeshShape();

    hknpCompressedMeshShapeData* m_data;
    unsigned char m_quadIsFlat[0x18];
    unsigned char m_triangleIsInterior[0x18];
    int m_numTriangles;
    int m_numConvexShapes;
};

class hknpBSMaterial : public hkReferencedObject
{
public:
    hknpBSMaterial()
        : m_uiFilterInfo(0)
        , m_uiMaterialCRC(0)
    {
    }
    virtual ~hknpBSMaterial();

    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
};

struct hknpBSMaterialProperties : public hkReferencedObject
{
    hknpBSMaterialProperties() {}
    virtual ~hknpBSMaterialProperties();

    hkArray<hknpBSMaterial, hkContainerHeapAllocator> m_MaterialA;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    unsigned int m_reservedBodyId;
    unsigned int m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    int m_flags;
    float m_collisionLookAheadDistance;
    const char* m_name;
    unsigned long long m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkLocalFrame* m_localFrame;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};

template <typename Key, typename Value>
struct BSTScatterTableDefaultKVStorage
{
    Key KeyValue;
    Value MappedValue;

    const Key& QKey() const { return KeyValue; }
    const Value& QValue() const { return MappedValue; }
};

template <typename Key, typename Value>
struct BSTScatterTableEntry : public BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableTraitsEmpty {};
struct BSTScatterTableHashPolicyEmpty {};
struct BSTHashMapTraitsEmpty {};

template <typename Key, typename Value>
class BSTScatterTableKernel : public BSTScatterTableTraitsEmpty, public BSTScatterTableHashPolicyEmpty
{
public:
    typedef BSTScatterTableEntry<Key, Value> EntryType;

    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pTerminator(reinterpret_cast<EntryType*>(const_cast<char*>(BSTScatterTableKernel_deadbeef_MaterialData)))
    {
    }

    static EntryType* GetOccupied(EntryType* pCurr, const EntryType* pEnd)
    {
        while (pCurr < pEnd && !pCurr->pNext)
        {
            ++pCurr;
        }
        return pCurr;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

class BSTScatterTableScrapAllocatorBase
{
public:
    BSTScatterTableScrapAllocatorBase()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {
    }

private:
    ScrapHeap* pThreadScrapHeap;
};

template <typename Key, typename Value>
class BSTScatterTableBase : protected BSTScatterTableKernel<Key, Value>, public BSTScatterTableScrapAllocatorBase
{
public:
    typedef BSTScatterTableEntry<Key, Value> EntryType;

    struct ConstIterator
    {
        EntryType* pCurr;
        const EntryType* pEnd;

        ConstIterator()
            : pCurr(0)
            , pEnd(0)
        {
        }

        ConstIterator(EntryType* curr, const EntryType* end)
            : pCurr(curr)
            , pEnd(end)
        {
        }

        bool operator!=(const ConstIterator& other) const
        {
            return pCurr != other.pCurr;
        }

        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }

        const EntryType& operator*() const
        {
            return *pCurr;
        }
    };

    static bool AtEmpty(const EntryType* pCurr, const EntryType* pEnd)
    {
        return pCurr < pEnd && !pCurr->pNext;
    }

    BSTScatterTableBase()
        : pTable(0)
    {
    }

    unsigned int QCountImpl() const
    {
        return this->uiSize - this->uiFree;
    }

    ConstIterator BeginImpl() const
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCurr = pTable;
            while (AtEmpty(pCurr, pEnd))
            {
                ++pCurr;
            }
        }
        return ConstIterator(pCurr, pEnd);
    }

    ConstIterator EndImpl() const
    {
        EntryType* pEnd = pTable ? (pTable + this->uiSize) : 0;
        return ConstIterator(pEnd, pEnd);
    }

private:
    EntryType* pTable;
};

template <typename Key, typename Value>
class BSTScrapHashMap : public BSTHashMapTraitsEmpty, private BSTScatterTableBase<Key, Value>
{
public:
    typedef typename BSTScatterTableBase<Key, Value>::ConstIterator ConstIterator;

    BSTScrapHashMap() {}

    unsigned int QCount() const
    {
        return this->QCountImpl();
    }

    ConstIterator begin() const
    {
        return this->BeginImpl();
    }

    ConstIterator end() const
    {
        return this->EndImpl();
    }
};

namespace
{
    struct MaterialData
    {
        unsigned int FilterInfo;
        unsigned int MaterialCRC;

        MaterialData() {}
        MaterialData(const hknpBodyCinfo& info)
            : FilterInfo(info.m_collisionFilterInfo)
            , MaterialCRC(static_cast<unsigned int>(info.m_shape->m_userData))
        {
        }
    };

    struct CombinedData
    {
        hkGeometry Geometry;
        hkArray<hknpShapeInstance, hkContainerHeapAllocator> ConvexShapesA;
        BSTScrapHashMap<MaterialData, unsigned short> MaterialMap;

        CombinedData() {}
        ~CombinedData();

        void AddShape(const hknpShape* shape, const hkTransformf& transform, unsigned int filterInfo, MaterialData material);
    };
}

// `anonymous namespace'::TGenerateCombinedShape<BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>>  // src: PC_PDB_2019 0x141d91480
hknpCompressedMeshShape* TGenerateCombinedShape(const BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>& bodies, hkVector4f& arCombinedBodyPosOUT)
{
    hknpCompressedMeshShape* shape = 0;

    hkAabb combinedBodyAabb;
    combinedBodyAabb.setEmpty();
    for (const hknpBodyCinfo& info : bodies)
    {
        hkTransformf bodyTransf(info.m_orientation, info.m_position);
        hkAabb bodyAabb;
        info.m_shape->calcAabb(bodyTransf, bodyAabb);
        combinedBodyAabb.includeAabb(bodyAabb);
    }

    combinedBodyAabb.getCenter(arCombinedBodyPosOUT);

    CombinedData combinedData;
    for (const hknpBodyCinfo& info : bodies)
    {
        hkVector4f pos;
        pos.setSub(info.m_position, arCombinedBodyPosOUT);
        hkTransformf bodyTransf(info.m_orientation, pos);
        combinedData.AddShape(info.m_shape, bodyTransf, info.m_collisionFilterInfo, MaterialData(info));
    }

    if (!combinedData.Geometry.m_triangles.isEmpty() || !combinedData.ConvexShapesA.isEmpty())
    {
        hknpDefaultCompressedMeshShapeCinfo combinedMeshInfo(
            &combinedData.Geometry,
            combinedData.ConvexShapesA.begin(),
            combinedData.ConvexShapesA.getSize());
        shape = new hknpCompressedMeshShape(combinedMeshInfo);

        hknpBSMaterialProperties* matProps = new hknpBSMaterialProperties();
        matProps->m_MaterialA.setSize(combinedData.MaterialMap.QCount());

        for (const auto& entry : combinedData.MaterialMap)
        {
            const unsigned short index = entry.QValue();
            matProps->m_MaterialA[index].m_uiFilterInfo = entry.QKey().FilterInfo;
            matProps->m_MaterialA[index].m_uiMaterialCRC = entry.QKey().MaterialCRC;
        }

        shape->setProperty(0xf601, matProps);
        matProps->removeReference();
    }

    return shape;
}
}   // namespace ns_TGenerateCombinedShape
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")

// @f4 0x141d91a30  bshavok/bhkUtilFunctions.cpp:1566
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace ns_TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo {
#define HKVOLATILE_SPECIAL_MEMBERS

extern const char BSTScatterTableKernel_deadbeef_MaterialData[];

class hknpShape;
class hknpCompositeShape;
class hknpCompressedMeshShape;
class hknpCompressedMeshShapeCinfo;
class hknpDefaultCompressedMeshShapeCinfo;
class hkRefCountedProperties;
class hknpBSMaterial;
struct hknpBSMaterialProperties;
struct hknpBodyCinfo;
struct hknpShapeInstance;
struct hkGeometry;

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;

    hkGeometry() {}
    virtual ~hkGeometry();
};

class hkRefCountedProperties
{
public:
    enum ReferenceCountHandling
    {
        REFERENCE_COUNT_INCREMENT = 0,
        REFERENCE_COUNT_IGNORE = 1
    };

    struct Entry
    {
        hkReferencedObject* m_object;
        unsigned short m_key;
        unsigned short m_flags;
    };

    __forceinline void* __cdecl operator new(hk_size_t)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkRefCountedProperties));
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRefCountedProperties));
        }
    }

    hkRefCountedProperties();
    ~hkRefCountedProperties();

    inline void addProperty(unsigned short key, hkReferencedObject* object)
    {
        addPropertyInternal(key, object, REFERENCE_COUNT_INCREMENT);
    }

protected:
    void addPropertyInternal(unsigned short key, hkReferencedObject* object, ReferenceCountHandling handling);

    hkArray<Entry, hkContainerHeapAllocator> m_entries;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    inline void setProperty(unsigned short key, hkReferencedObject* object)
    {
        if (!m_properties)
        {
            m_properties = new hkRefCountedProperties();
        }
        m_properties->addProperty(key, object);
    }

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned long long m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char m_pad28[8];
};

class hknpCompositeShape : public hknpShape
{
public:
    unsigned char m_edgeWeldingMap[0x28];
    unsigned int m_shapeTagCodecInfo;
    unsigned int m_pad5c;
};

class hknpCompressedMeshShapeCinfo
{
public:
    hknpCompressedMeshShapeCinfo();
    virtual ~hknpCompressedMeshShapeCinfo() {}

    float m_convexRadius;
    hkBool m_mergeCoplanarTriangles;
    float m_mergeCoplanarTrianglesTolerance;
    hkBool m_flagInteriorTriangles;
    float m_triangleDegeneracyTolerance;
    float m_maxConvexShapeError;
    hkBool m_preserveVertexOrder;
    hkBool m_optimizeForSpeed;
    hkArray<unsigned int, hkContainerHeapAllocator>* m_triangleIndexToShapeKeyMap;
    hkArray<unsigned char, hkContainerHeapAllocator>* m_triangleIndexToVertexOrderMap;
};

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    hknpDefaultCompressedMeshShapeCinfo(const hkGeometry* geometry, const hknpShapeInstance* convexShapes, int numConvexShapes)
        : hknpCompressedMeshShapeCinfo()
        , m_geometry(geometry)
        , m_convexShapes(convexShapes)
        , m_numConvexShapes(numConvexShapes)
    {
    }

    virtual ~hknpDefaultCompressedMeshShapeCinfo() {}

    const hkGeometry* m_geometry;
    const hknpShapeInstance* m_convexShapes;
    int m_numConvexShapes;
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo& cinfo);
    virtual ~hknpCompressedMeshShape();

    hknpCompressedMeshShapeData* m_data;
    unsigned char m_quadIsFlat[0x18];
    unsigned char m_triangleIsInterior[0x18];
    int m_numTriangles;
    int m_numConvexShapes;
};

class hknpBSMaterial : public hkReferencedObject
{
public:
    hknpBSMaterial()
        : m_uiFilterInfo(0)
        , m_uiMaterialCRC(0)
    {
    }
    virtual ~hknpBSMaterial();

    unsigned int m_uiFilterInfo;
    unsigned int m_uiMaterialCRC;
};

struct hknpBSMaterialProperties : public hkReferencedObject
{
    hknpBSMaterialProperties() {}
    virtual ~hknpBSMaterialProperties();

    hkArray<hknpBSMaterial, hkContainerHeapAllocator> m_MaterialA;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    unsigned int m_reservedBodyId;
    unsigned int m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    int m_flags;
    float m_collisionLookAheadDistance;
    const char* m_name;
    unsigned long long m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkLocalFrame* m_localFrame;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};

template <typename Key, typename Value>
struct BSTScatterTableDefaultKVStorage
{
    Key KeyValue;
    Value MappedValue;

    const Key& QKey() const { return KeyValue; }
    const Value& QValue() const { return MappedValue; }
};

template <typename Key, typename Value>
struct BSTScatterTableEntry : public BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableTraitsEmpty {};
struct BSTScatterTableHashPolicyEmpty {};
struct BSTHashMapTraitsEmpty {};

template <typename Key, typename Value>
class BSTScatterTableKernel : public BSTScatterTableTraitsEmpty, public BSTScatterTableHashPolicyEmpty
{
public:
    typedef BSTScatterTableEntry<Key, Value> EntryType;

    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pTerminator(reinterpret_cast<EntryType*>(const_cast<char*>(BSTScatterTableKernel_deadbeef_MaterialData)))
    {
    }

    static EntryType* GetOccupied(EntryType* pCurr, const EntryType* pEnd)
    {
        while (pCurr < pEnd && !pCurr->pNext)
        {
            ++pCurr;
        }
        return pCurr;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

class BSTScatterTableScrapAllocatorBase
{
public:
    BSTScatterTableScrapAllocatorBase()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {
    }

private:
    ScrapHeap* pThreadScrapHeap;
};

template <typename Key, typename Value>
class BSTScatterTableBase : protected BSTScatterTableKernel<Key, Value>, public BSTScatterTableScrapAllocatorBase
{
public:
    typedef BSTScatterTableEntry<Key, Value> EntryType;

    struct ConstIterator
    {
        EntryType* pCurr;
        const EntryType* pEnd;

        ConstIterator()
            : pCurr(0)
            , pEnd(0)
        {
        }

        ConstIterator(EntryType* curr, const EntryType* end)
            : pCurr(curr)
            , pEnd(end)
        {
        }

        bool operator!=(const ConstIterator& other) const
        {
            return pCurr != other.pCurr;
        }

        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }

        const EntryType& operator*() const
        {
            return *pCurr;
        }
    };

    static bool AtEmpty(const EntryType* pCurr, const EntryType* pEnd)
    {
        return pCurr < pEnd && !pCurr->pNext;
    }

    BSTScatterTableBase()
        : pTable(0)
    {
    }

    unsigned int QCountImpl() const
    {
        return this->uiSize - this->uiFree;
    }

    ConstIterator BeginImpl() const
    {
        EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCurr = pTable;
            while (AtEmpty(pCurr, pEnd))
            {
                ++pCurr;
            }
        }
        return ConstIterator(pCurr, pEnd);
    }

    ConstIterator EndImpl() const
    {
        EntryType* pEnd = pTable ? (pTable + this->uiSize) : 0;
        return ConstIterator(pEnd, pEnd);
    }

private:
    EntryType* pTable;
};

template <typename Key, typename Value>
class BSTScrapHashMap : public BSTHashMapTraitsEmpty, private BSTScatterTableBase<Key, Value>
{
public:
    typedef typename BSTScatterTableBase<Key, Value>::ConstIterator ConstIterator;

    BSTScrapHashMap() {}

    unsigned int QCount() const
    {
        return this->QCountImpl();
    }

    ConstIterator begin() const
    {
        return this->BeginImpl();
    }

    ConstIterator end() const
    {
        return this->EndImpl();
    }
};

namespace
{
    struct MaterialData
    {
        unsigned int FilterInfo;
        unsigned int MaterialCRC;

        MaterialData() {}
        MaterialData(const hknpBodyCinfo& info)
            : FilterInfo(info.m_collisionFilterInfo)
            , MaterialCRC(static_cast<unsigned int>(info.m_shape->m_userData))
        {
        }
    };

    struct CombinedData
    {
        hkGeometry Geometry;
        hkArray<hknpShapeInstance, hkContainerHeapAllocator> ConvexShapesA;
        BSTScrapHashMap<MaterialData, unsigned short> MaterialMap;

        CombinedData() {}
        ~CombinedData();

        void AddShape(const hknpShape* shape, const hkTransformf& transform, unsigned int filterInfo, MaterialData material);
    };
}

// `anonymous namespace'::TGenerateCombinedShape<hkLocalArray<hknpBodyCinfo>>  // src: PC_PDB_2019 0x141d91a30
hknpCompressedMeshShape* TGenerateCombinedShape(const hkLocalArray<hknpBodyCinfo>& bodies, hkVector4f& arCombinedBodyPosOUT)
{
    hknpCompressedMeshShape* shape = 0;

    hkAabb combinedBodyAabb;
    combinedBodyAabb.setEmpty();
    for (const hknpBodyCinfo& info : bodies)
    {
        hkTransformf bodyTransf(info.m_orientation, info.m_position);
        hkAabb bodyAabb;
        info.m_shape->calcAabb(bodyTransf, bodyAabb);
        combinedBodyAabb.includeAabb(bodyAabb);
    }

    combinedBodyAabb.getCenter(arCombinedBodyPosOUT);

    CombinedData combinedData;
    for (const hknpBodyCinfo& info : bodies)
    {
        hkVector4f pos;
        pos.setSub(info.m_position, arCombinedBodyPosOUT);
        hkTransformf bodyTransf(info.m_orientation, pos);
        combinedData.AddShape(info.m_shape, bodyTransf, info.m_collisionFilterInfo, MaterialData(info));
    }

    if (!combinedData.Geometry.m_triangles.isEmpty() || !combinedData.ConvexShapesA.isEmpty())
    {
        hknpDefaultCompressedMeshShapeCinfo combinedMeshInfo(
            &combinedData.Geometry,
            combinedData.ConvexShapesA.begin(),
            combinedData.ConvexShapesA.getSize());
        shape = new hknpCompressedMeshShape(combinedMeshInfo);

        hknpBSMaterialProperties* matProps = new hknpBSMaterialProperties();
        matProps->m_MaterialA.setSize(combinedData.MaterialMap.QCount());

        for (const auto& entry : combinedData.MaterialMap)
        {
            const unsigned short index = entry.QValue();
            matProps->m_MaterialA[index].m_uiFilterInfo = entry.QKey().FilterInfo;
            matProps->m_MaterialA[index].m_uiMaterialCRC = entry.QKey().MaterialCRC;
        }

        shape->setProperty(0xf601, matProps);
        matProps->removeReference();
    }

    return shape;
}
}   // namespace ns_TGenerateCombinedShape_hkLocalArray_hknpBodyCinfo
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
