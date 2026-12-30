#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

class hkMonitorStream;

// hkMonitorStream__m_instance, the thread-local slot of the monitor stream (not named in the shared map).
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses.
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_TIMER_BEGIN2( STREAM, NAME, OBJECT ) HK_TIMER_INTERN( STREAM, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT )

// winnt.h (Windows SDK)
typedef struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
	public:

		inline void enter() { EnterCriticalSection(&m_section); }
		inline void leave() { LeaveCriticalSection(&m_section); }

		CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkBitField.h, hkBitField.inl, hkLocalArray.h, only what this function uses.
struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray( int capacity )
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
			if( wasReallocated() != true )
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		T* m_localMemory;
		int m_initialCapacity;
};

template <class Storage>
struct hkBitFieldStorage
{
	public:

		__forceinline hkBitFieldStorage(int startBit, int numBits)
		:	m_words((numBits + 31 ) >> 5)
		,	m_numBits(numBits)
		{
			m_words.setSize((numBits + 31 ) >> 5);
		}

		__forceinline int getOffset() const	{	return 0;	}
		__forceinline int getSize() const		{	return m_numBits;	}

	public:

		Storage m_words;
		int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
	public:

		__forceinline hkBitFieldBase( int numBits, hkBitFieldValue::Initialized initialValue )
			:	m_storage(0, numBits)
		{
			assignAll(initialValue);
		}

		inline ~hkBitFieldBase() {}

		__forceinline void assignAll(int bitVal)
		{
			hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
		}

		__forceinline int getSize() const
		{
			return m_storage.getSize();
		}

		__forceinline int get(int index) const
		{
			const int wordIdx = (index >> 5) - m_storage.getOffset();
			return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
		}

		__forceinline void set(int index)
		{
			const int wordIdx = (index >> 5) - m_storage.getOffset();
			m_storage.m_words[wordIdx] |= (1 << (index & 31));
		}

	public:

		Storage m_storage;
};

typedef hkBitFieldStorage< hkLocalArray<hkUint32> > hkBitFieldLocalStorage;
typedef hkBitFieldBase< hkBitFieldLocalStorage > hkLocalBitField;

// Havok 2014.1 hkFreeListArray.h, hkFreeListArray.inl, only what this function uses.
template <typename T>
struct hkDefaultFreeListArrayOperations
{
	__forceinline static hkUint32 getNext(const T& element) { return (hkUint32&)element; }
};

template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	VALUE_TYPE m_pod;
};

template < typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS = hkDefaultFreeListArrayOperations<VALUE_TYPE> >
struct hkFreeListArray
{
	public:

		__forceinline hkFreeListArray() : m_firstFree(-1) {}
		__forceinline ~hkFreeListArray()
		{
			clear();
		}

		__forceinline void clear()
		{
			hkLocalBitField isElementFree(m_elements.getSize(), hkBitFieldValue::ZERO);
			while (m_firstFree != -1)
			{
				isElementFree.set(m_firstFree);
				m_firstFree = OPERATIONS::getNext((VALUE_TYPE&)m_elements[m_firstFree]);
			}

			for (int i = 0; i < isElementFree.getSize(); ++i)
			{
				if (!isElementFree.get(i))
				{
					((VALUE_TYPE&)m_elements[i]).~VALUE_TYPE();
				}
			}

			m_elements.clear();
		}

	protected:

		typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;

		hkArray<ElementAsPod> m_elements;
		hkInt32 m_firstFree;
};

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPrimitivesCollectionManager.h,
// hkcdPlanarGeometryPolygonCollection.h, hkcdPlanarEntity.h, hkcdPlanarGeometryPlanesCollection.h,
// hkcdPlanarGeometry.h, hkcdPlanarSolid.h, hkcdPlanarSolid.inl, hkcdPlanarCsgOperand.h, only what this function uses.
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:

			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				LOG_MAX_BLOCK_SIZE	= LogMaxN,
				LOG_MAX_DIVISIONS	= 5,
				MAX_DIVISIONS		= (1 << LOG_MAX_DIVISIONS),
				NUM_SECONDARY_BMPS	= LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,
				INVALID_BLOCK_ADDR	= 0,
			};

			__forceinline Collection() {}

			void clear();

		protected:

			hkArray<int> m_storage;
			hkUint32 m_primaryBitmap;
			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};

	template <class Coll>
	class CollectionManager : public hkReferencedObject
	{
		public:

			void getUnusedCollection(hkRefPtr<Coll>& collection);

		public:

			int m_maxSize;
			int m_lastReturnedCollectionId;
			hkArray< hkRefPtr<Coll> > m_collectionsArray;
			hkCriticalSection m_criticalSection;
	};
}

class hkcdConvexCellsTree3D;

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;

		hkcdPlanarGeometryPolygonCollection();
};


class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

		__forceinline int getNumPlanes() const { return m_planes.getSize(); }

	protected:

		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		struct VertexStorage;

		hkcdPlanarGeometry(PlanesCollection* planesCollection, int initialPolyCapacity = 0, hkcdPlanarEntityDebugger* debugger = 0);
		hkcdPlanarGeometry(PlanesCollection* planesCollection, hkcdPlanarGeometryPolygonCollection* polygonCollection, hkcdPlanarEntityDebugger* debugger = 0);

		void appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, const hkArray<PolygonId>& srcPolygonIds, bool flipWinding, hkArray<PolygonId>& dstPolygonIds, int materialOffset = 0);

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const
			{
				return m_storage[nodeId.value()];
			}

			protected:

				hkArray<Node> m_storage;
				NodeId m_firstFreeNodeId;
		};

		struct ArraySlot
		{
			hkUint32 m_offset;
			hkUint32 m_size;
		};

		struct ArrayIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, ArrayIdDiscriminant> ArrayId;

		struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
		{
			public:

				__forceinline ArrayMgr()
				{
					clear();
				}

				__forceinline void reset()
				{
					clear();
					m_arrays.clear();
				}

			protected:

				hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
		};

		__forceinline void classifyPolygons(	hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn,
												hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr* arrayMgr = 0) const
		{
			if ( arrayMgr == 0 )
			{
				ArrayMgr localArrayMgr;
				classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, localArrayMgr);
			}
			else
			{
				classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, *arrayMgr);
			}
		}

		void classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn, hkArray<PolygonId>& insideOrBoundPolyIds, ArrayMgr* arrayMgr = 0);

		int computeNumNodesWithLabel(hkUint32 label) const;

		__forceinline const Node& getNode(NodeId nodeId) const	{	return m_nodes->getNode(nodeId);	}

		__forceinline bool isValid() const
		{
			return m_rootNodeId.isValid();
		}

		__forceinline bool isEmpty() const
		{
			return (isValid() && getNodeLabel(m_rootNodeId) == NODE_TYPE_OUT);
		}

		__forceinline const NodeId getRootNodeId() const
		{
			return m_rootNodeId;
		}

		__forceinline NodeTypes getNodeLabel(NodeId nodeId) const
		{
			const Node& node = getNode(nodeId);
			return (hkcdPlanarSolid::NodeTypes)node.m_typeAndFlags;
		}

	protected:

		void classifyPolygons(	hkcdPlanarGeometry& polySoup, NodeId nodeId,
								const hkArray<PolygonId>& polygonsIn,
								hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr& arrayMgr) const;

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollectionManager.inl
template <class Coll>
void hkcdPlanarGeometryPrimitives::CollectionManager<Coll>::getUnusedCollection(hkRefPtr<Coll>& collection)
{
	m_criticalSection.enter();

	// Loop until we find a free collection
	if ( m_lastReturnedCollectionId >= 0 )
	{
		int nbSearches			= 0;
		const int nbColls		= m_collectionsArray.getSize();
		while ( m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1 && nbSearches < nbColls )
		{
			nbSearches++;
			m_lastReturnedCollectionId++;
			if ( m_lastReturnedCollectionId >= nbColls - 1 )
			{
				m_lastReturnedCollectionId = 0;
			}
		}
	}

	if ( m_lastReturnedCollectionId < 0 || m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1 )
	{
		// No more free collection, allocate a new one
		if ( m_collectionsArray.getSize() > m_maxSize )
		{
			// Maximum size reached
			collection.setAndDontIncrementRefCount(new Coll());
			m_criticalSection.leave();
			return;
		}
		m_collectionsArray.expandOne();
		m_lastReturnedCollectionId = m_collectionsArray.getSize() - 1;
		m_collectionsArray[m_lastReturnedCollectionId].setAndDontIncrementRefCount(new Coll());
	}

	collection = m_collectionsArray[m_lastReturnedCollectionId];

	m_criticalSection.leave();

	collection->clear();
}

class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> PolyCollManager;
		typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarSolid::ArrayMgr> ArrayCollManager;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		struct GeomSource
		{
			public:

				GeomSource(const hkcdPlanarCsgOperand& operand, const int nbMatIds);
				~GeomSource();

			public:

				hkRefPtr<hkcdPlanarGeometry> m_geometry;
				hkInt32 m_materialOffset;
				hkInt32 m_numMaterialIds;
				hkBool32 m_flipPolygons;
		};

		__forceinline PlanesCollection* accessPlanesCollection()
		{
			const hkcdPlanarGeometryPlanesCollection* planesCol = getPlanesCollection();
			return const_cast<hkcdPlanarGeometryPlanesCollection*>(planesCol);
		}
		const PlanesCollection* getPlanesCollection() const;

		void buildGeometryFrom2GeomSources(PolyCollManager* polysCollManager, ArrayCollManager* arraysCollManager, hkcdPlanarSolid* cutoutSolid, int numMat);

		void createGeometryFromGeometrySource(int geomSourceId, hkcdPlanarGeometry* geomDest, hkUint32 maxPlaneIdValue, hkArray<PolygonId>& polyIds, hkArray<int>& remapTable);

		GeomSource* addGeometrySource(const GeomSource& geomSource);

		__forceinline void removeGeometrySources()
		{
			m_geomSources.clearAndDeallocate();
		}

	protected:

		hkRefPtr<hkcdPlanarGeometry> m_geometry;
		hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
		hkRefPtr<hkcdPlanarSolid> m_solid;
		hkArray<GeomSource> m_geomSources;
		hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// Builds the operand geometry from its two sources: the polygons of the first source inside the cutout solid,
// plus the polygons of the second source on the boundary of this solid.
// src: PC_PDB_2019 0x141efcbe0
void hkcdPlanarCsgOperand::buildGeometryFrom2GeomSources(PolyCollManager* polysCollManager, ArrayCollManager* arraysCollManager, hkcdPlanarSolid* cutoutSolid, int numMat)
{
	hkMonitorStream& timerStream = hkMonitorStream::getInstance();
	HK_TIMER_BEGIN2(timerStream, "BuildGeometry", 0);

	const int maxPlaneId = getPlanesCollection()->getNumPlanes();
	hkRefPtr<hkcdPlanarGeometry> geom;
	geom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(accessPlanesCollection(), 0, 0));

	hkArray<PolygonId> tmpPolyIds;
	hkArray<PolygonId> srcPolyIds;
	hkArray<PolygonId> cutoutPolyIds;
	hkArray<PolygonId> insidePolyIds;
	hkArray<PolygonId> boundaryPolyIds;
	hkArray<PolygonId> outsidePolyIds;

	if ( m_solid->isValid() && !m_solid->isEmpty() )
	{
		HK_TIMER_BEGIN2(timerStream, "SelectPlanesAndPolys", 0);
		hkArray<int> remapTable;
		hkRefPtr<hkcdPlanarGeometry> geomA;
		hkRefPtr<hkcdPlanarGeometry> geomB;
		{
			hkRefPtr<hkcdPlanarGeometryPolygonCollection> polysColl;

			polysCollManager->getUnusedCollection(polysColl);
			geomA.setAndDontIncrementRefCount(new hkcdPlanarGeometry(accessPlanesCollection(), polysColl, 0));
			createGeometryFromGeometrySource(0, geomA, maxPlaneId, srcPolyIds, remapTable);

			polysCollManager->getUnusedCollection(polysColl);
			geomB.setAndDontIncrementRefCount(new hkcdPlanarGeometry(accessPlanesCollection(), polysColl, 0));
			createGeometryFromGeometrySource(1, geomB, maxPlaneId, cutoutPolyIds, remapTable);
		}
		HK_TIMER_END();

		HK_TIMER_BEGIN2(timerStream, "Classify1", 0);
		hkRefPtr<hkcdPlanarSolid::ArrayMgr> arrayMgr;
		if ( cutoutSolid->computeNumNodesWithLabel(hkcdPlanarSolid::NODE_TYPE_IN) == 1 )
		{
			cutoutSolid->classifyInsideOrBoundaryPolygons(*geomA, srcPolyIds, insidePolyIds, 0);
		}
		else
		{
			arraysCollManager->getUnusedCollection(arrayMgr);
			arrayMgr->reset();
			cutoutSolid->classifyPolygons(*geomA, srcPolyIds, insidePolyIds, boundaryPolyIds, outsidePolyIds, arrayMgr);
		}
		HK_TIMER_END();

		HK_TIMER_BEGIN2(timerStream, "AppendPolys", 0);
		geom->appendGeometryPolygons(*geomA, insidePolyIds, false, tmpPolyIds, 0);
		HK_TIMER_END();

		HK_TIMER_BEGIN2(timerStream, "Classify2", 0);
		if ( m_solid->computeNumNodesWithLabel(hkcdPlanarSolid::NODE_TYPE_IN) == 1 )
		{
			m_solid->classifyInsideOrBoundaryPolygons(*geomB, cutoutPolyIds, boundaryPolyIds, 0);
		}
		else
		{
			if ( !arrayMgr )
			{
				arraysCollManager->getUnusedCollection(arrayMgr);
			}
			arrayMgr->reset();
			m_solid->classifyPolygons(*geomB, cutoutPolyIds, insidePolyIds, boundaryPolyIds, outsidePolyIds, arrayMgr);
		}
		HK_TIMER_END();

		HK_TIMER_BEGIN2(timerStream, "AppendPolys", 0);
		geom->appendGeometryPolygons(*geomB, boundaryPolyIds, false, tmpPolyIds, 0);
		HK_TIMER_END();
	}

	m_geometry = geom;
	removeGeometrySources();
	GeomSource gSource(*this, numMat);
	addGeometrySource(gSource);

	HK_TIMER_END();
}
