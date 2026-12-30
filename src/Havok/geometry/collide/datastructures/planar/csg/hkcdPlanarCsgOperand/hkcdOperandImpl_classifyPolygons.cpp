// hkcdOperandImpl::classifyPolygons: sorts the input polygons by the plane they lie on (each plane, in each
// orientation, has its own solid), classifies every group against its solid and collects the inside pieces.
// Written after the Havok 2014.1.0 SDK headers; the polygon collection, geometry and solid types follow brief 019's
// 0x141fd96b0 text and the SDK.
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives
{
    // src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h
    template <int SizeBits>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            INVALID_BLOCK_ADDR = 0,
            END_PAYLOAD_BIT = SizeBits + 1,
            END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT,
            BLOCK_FLAGS_MASK = (hkUint32)(-1 << END_PAYLOAD_BIT),
            PAYLOAD_MASK = ~BLOCK_FLAGS_MASK,
        };

        __forceinline Collection() {}

        void clear();

    protected:
        hkArray<int> m_storage;
        hkUint32 m_primaryBitmap;
        hkUint32 m_secondaryBitmaps[26];
        hkUint32 m_freeBlocks[26][32];
    };
}

// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPolygonCollection.h and .inl
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;

    struct Polygon
    {
    public:
        __forceinline PlaneId getSupportPlaneId() const;

    protected:
        hkUint32 m_materialId;
        hkUint32 m_posCellId;
        hkUint32 m_negCellId;
        hkUint32 m_supportId;
    };

public:
    __forceinline const Polygon& getPolygon(PolygonId polyId) const;
};

__forceinline hkcdPlanarGeometryPolygonCollection::PlaneId hkcdPlanarGeometryPolygonCollection::Polygon::getSupportPlaneId() const
{
    return PlaneId(m_supportId & PAYLOAD_MASK);
}

__forceinline const hkcdPlanarGeometryPolygonCollection::Polygon& hkcdPlanarGeometryPolygonCollection::getPolygon(PolygonId polyId) const
{
    return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
}


// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometryPlanesCollection;

// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Geometry/hkcdPlanarGeometry.h and .inl
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;   // an hkReferencedObject holding an hkArray<hkVector4d> in the SDK

    __forceinline const Polygon& getPolygon(PolygonId polyId) const;

protected:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
};

__forceinline const hkcdPlanarGeometry::Polygon& hkcdPlanarGeometry::getPolygon(PolygonId polyId) const
{
    return m_polys->getPolygon(polyId);
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and .inl (the members used here)
template <class Storage>
struct hkBitFieldStorage
{
public:
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5),
          m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    __forceinline int getOffset() const { return 0; }
    __forceinline int getSize() const { return m_numBits; }

public:
    Storage m_words;
    int m_numBits;
};

typedef hkBitFieldStorage< hkLocalArray<hkUint32> > hkBitFieldLocalStorage;

struct hkBitFieldValue
{
    enum Initialized
    {
        ZERO = 0,
        ONE = 1
    };
};

template <class Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue);
    inline ~hkBitFieldBase();

    __forceinline void assignAll(int bitVal);
    __forceinline int getSize() const;
    __forceinline int get(int index) const;
    __forceinline void set(int index);

protected:
    Storage m_storage;
};

template <class Storage>
__forceinline hkBitFieldBase<Storage>::hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
    : m_storage(0, numBits)
{
    assignAll(initialValue);
}

template <class Storage>
inline hkBitFieldBase<Storage>::~hkBitFieldBase()
{
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::assignAll(int bitVal)
{
    hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::getSize() const
{
    return m_storage.getSize();
}

template <class Storage>
__forceinline int hkBitFieldBase<Storage>::get(int index) const
{
    const int wordIdx = (index >> 5) - m_storage.getOffset();
    return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::set(int index)
{
    const int wordIdx = (index >> 5) - m_storage.getOffset();
    m_storage.m_words[wordIdx] |= (1 << (index & 31));
}

typedef hkBitFieldBase<hkBitFieldLocalStorage> hkLocalBitField;

// src: Havok 2014.1.0 SDK, Common/Base/Container/FreeListArray/hkFreeListArray.h and .inl (the members used here)
template <typename T>
struct hkDefaultFreeListArrayOperations
{
    __forceinline static void setEmpty(T& element, hkUint32 next) { (hkUint32&)element = next; }
    __forceinline static hkUint32 getNext(const T& element) { return (hkUint32&)element; }
};

template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
    VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename ID_TYPE, int GROWTH, typename OPERATIONS = hkDefaultFreeListArrayOperations<VALUE_TYPE> >
struct hkFreeListArray
{
public:
    __forceinline hkFreeListArray();
    __forceinline ~hkFreeListArray();

    __forceinline void clear();

private:
    typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;

    // Checks at compile time whether OPERATIONS has a static hkBool32 isEmpty(const VALUE_TYPE&)
    class OperationsImplementIsEmpty
    {
    protected:
        typedef char Yes;
        typedef long No;

        template <typename T, T> struct TypeCheck;

        typedef hkBool32 (__cdecl *IsEmptyPtr)(const VALUE_TYPE&);

        template <typename T> static Yes HasIsEmpty(TypeCheck< IsEmptyPtr, &T::isEmpty >*);
        template <typename T> static No HasIsEmpty(...);

    public:
        enum { VALUE = (sizeof(HasIsEmpty<OPERATIONS>(0)) == sizeof(Yes)) };
    };

    typedef hkTrait::TraitBool<true> CanCheckForEmpty;
    typedef hkTrait::TraitBool<false> CanNotCheckForEmpty;

    __forceinline void _clear(CanCheckForEmpty notUsed);
    __forceinline void _clear(CanNotCheckForEmpty notUsed);

protected:
    hkArray<ElementAsPod> m_elements;
    hkInt32 m_firstFree;
};

template <typename VALUE_TYPE, typename ID_TYPE, int GROWTH, typename OPERATIONS>
__forceinline hkFreeListArray<VALUE_TYPE, ID_TYPE, GROWTH, OPERATIONS>::hkFreeListArray() : m_firstFree(-1)
{
}

template <typename VALUE_TYPE, typename ID_TYPE, int GROWTH, typename OPERATIONS>
__forceinline hkFreeListArray<VALUE_TYPE, ID_TYPE, GROWTH, OPERATIONS>::~hkFreeListArray()
{
    clear();
}

template <typename VALUE_TYPE, typename ID_TYPE, int GROWTH, typename OPERATIONS>
__forceinline void hkFreeListArray<VALUE_TYPE, ID_TYPE, GROWTH, OPERATIONS>::clear()
{
    hkTrait::TraitBool<OperationsImplementIsEmpty::VALUE> hasIsEmpty;
    _clear(hasIsEmpty);
}

template <typename VALUE_TYPE, typename ID_TYPE, int GROWTH, typename OPERATIONS>
__forceinline void hkFreeListArray<VALUE_TYPE, ID_TYPE, GROWTH, OPERATIONS>::_clear(CanNotCheckForEmpty notUsed)
{
    // Walk the free list, marking the free elements
    hkLocalBitField isElementFree(m_elements.getSize(), hkBitFieldValue::ZERO);
    while (m_firstFree != -1)
    {
        isElementFree.set(m_firstFree);
        m_firstFree = OPERATIONS::getNext((VALUE_TYPE&)m_elements[m_firstFree]);
    }

    // Destroy the elements in use
    for (int i = 0; i < isElementFree.getSize(); ++i)
    {
        if (!isElementFree.get(i))
        {
            ((VALUE_TYPE&)m_elements[i]).~VALUE_TYPE();
        }
    }

    m_elements.clear();
}

// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Solid/hkcdPlanarSolid.h and .inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

    struct NodeIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
    struct NodeStorage;

    struct ArraySlot
    {
        __forceinline ArraySlot() {}

        hkUint32 m_offset;
        hkUint32 m_size;
    };

    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFFU, ArrayIdDiscriminant> ArrayId;

    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
    {
    public:
        __forceinline ArrayMgr();

    protected:
        hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
    };

public:
    __forceinline void classifyPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn,
                                        hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr* arrayMgr = 0) const;

    __forceinline const NodeId getRootNodeId() const;

protected:
    void classifyPolygons(hkcdPlanarGeometry& polySoup, NodeId nodeId,
                          const hkArray<PolygonId>& polygonsIn,
                          hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr& arrayMgr) const;

protected:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const PlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

__forceinline const hkcdPlanarSolid::NodeId hkcdPlanarSolid::getRootNodeId() const
{
    return m_rootNodeId;
}

__forceinline hkcdPlanarSolid::ArrayMgr::ArrayMgr()
{
    clear();
}

__forceinline void hkcdPlanarSolid::classifyPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn,
                                                     hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr* arrayMgr) const
{
    if (arrayMgr == 0)
    {
        ArrayMgr localArrayMgr;
        classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, localArrayMgr);
    }
    else
    {
        classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, *arrayMgr);
    }
}

typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

// hkcdOperandImpl::classifyPolygons, file-static in the original (src: PC_PDB_2019 0x141effd50)
void hkcdOperandImpl_classifyPolygons(hkcdPlanarGeometry& geomIn, const hkArray< hkRefPtr<hkcdPlanarSolid> >& BSPsIn,
                   const hkArray<PolygonId>& polyIdsIn, hkArray<PolygonId>& polyIdsOnBoundaryOut)
{
    // Sort the polygons by their support plane: one group per plane and orientation
    const int numBSPs = BSPsIn.getSize();
    hkArray< hkArray<PolygonId> > inputPlaneIdToPolyIds;
    inputPlaneIdToPolyIds.setSize(numBSPs);
    for (int k = polyIdsIn.getSize() - 1; k >= 0; k--)
    {
        const PlaneId supportId = geomIn.getPolygon(polyIdsIn[k]).getSupportPlaneId();
        const int planeId = supportId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
        const int groupIndex = 2 * planeId + ((supportId.value() != planeId) ? 1 : 0);
        inputPlaneIdToPolyIds[groupIndex].pushBack(polyIdsIn[k]);
    }

    // Classify every group against its solid and keep the inside pieces
    polyIdsOnBoundaryOut.setSize(0);
    for (int k = 0; k < numBSPs; k++)
    {
        const hkArray<PolygonId>& groupPolyIds = inputPlaneIdToPolyIds[k];
        const hkcdPlanarSolid* bsp = BSPsIn[k];
        if (groupPolyIds.getSize() && bsp)
        {
            hkArray<PolygonId> inPolyIds;
            hkArray<PolygonId> outPolyIds;
            hkArray<PolygonId> boundPolyIds;
            bsp->classifyPolygons(geomIn, groupPolyIds, inPolyIds, boundPolyIds, outPolyIds);
            polyIdsOnBoundaryOut.append(inPolyIds);
        }
    }
}
