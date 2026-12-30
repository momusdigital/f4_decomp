// src: Havok 2014.1.0 (hkcdPlanarSolid.h, hkcdPlanarSolid.inl, hkcdPlanarGeometry.h, hkcdPlanarGeometry.inl,
// hkcdPlanarEntity.h, hkcdPlanarGeometryPolygonCollection.h, hkcdPlanarGeometryPolygonCollection.inl,
// hkcdPlanarGeometryPrimitivesCollection.h, hkFreeListArray.h, hkFreeListArray.inl, hkMonitorStream.h,
// hkMonitorStream.inl, hkSort.h, hkSort.inl) for types and inline helpers; classifyPolygons body and hkcdBspImpl from Havok 2013.2 hkcdPlanarSolid.cpp; names PC_PDB_2019 0x141f2f9d0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

// --- hkMonitorStream (src: Havok 2014.1.0 hkMonitorStream.h, hkMonitorStream.inl) ---
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	typedef hkUint32 TimerValue;

	static __forceinline hkMonitorStream& getInstance()
	{
		return *hkMonitorStream_m_instance.getData();
	}

	__forceinline char* __cdecl getEnd() { return m_end.val(); }
	__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool __cdecl memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public hkMonitorStream::Command
	{
		TimerValue m_time0;
		TimerValue m_time1;
		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

#define HK_TIMER_BEGIN2(STREAM, NAME, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = "Tt" NAME; h->setTime(); (STREAM).setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Et"; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

// --- hkAlgorithm::quickSort (src: Havok 2014.1.0 hkSort.h:180,195, hkSort.inl:142) ---
namespace hkAlgorithm
{
	template<typename T, typename L>
	void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	template<typename T, typename L>
	__forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

// --- hkFreeListArray (src: Havok 2014.1.0 hkFreeListArray.h, hkFreeListArray.inl) ---
template <typename T>
struct hkDefaultFreeListArrayOperations
{
	__forceinline static void setEmpty(T& element, hkUint32 next) { (hkUint32&)element = next; }
	__forceinline static hkUint32 getNext(const T& element) { return (hkUint32&)element; }
};

template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;
	VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS = hkDefaultFreeListArrayOperations<VALUE_TYPE> >
struct hkFreeListArray
{
public:
	typedef hkFreeListArray<VALUE_TYPE, INDEX_TYPE, GROWTH, OPERATIONS> ThisType;

	__forceinline INDEX_TYPE allocate()
	{
		if (m_firstFree < 0)
		{
			grow();
		}

		hkUint32 elementIndex = m_firstFree;
		VALUE_TYPE& element = operator[](INDEX_TYPE(elementIndex));
		m_firstFree = OPERATIONS::getNext(element);
		::new (reinterpret_cast<hkPlacementNewArg*>(&element)) VALUE_TYPE();
		return INDEX_TYPE(elementIndex);
	}

	__forceinline void release(INDEX_TYPE index)
	{
		VALUE_TYPE& element = operator[](index);
		element.~VALUE_TYPE();
		OPERATIONS::setEmpty(element, m_firstFree);
		m_firstFree = index.value();
	}

	void grow(int growth = GROWTH);

	__forceinline const VALUE_TYPE& operator[](INDEX_TYPE index) const
	{
		return m_elements[index.value()].m_pod;
	}

	__forceinline VALUE_TYPE& operator[](INDEX_TYPE index)
	{
		return const_cast<VALUE_TYPE&>(const_cast<const ThisType&>(*this).operator[](index));
	}

protected:
	typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;
	hkArray<ElementAsPod> m_elements;
	hkInt32 m_firstFree;
};

// --- hkcdPlanarGeometryPrimitives::Collection (src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h) ---
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
	public:
		enum
		{
			LOG_MIN_BLOCK_SIZE = 2,
			LOG_MAX_BLOCK_SIZE = LogMaxN,
			MIN_BLOCK_SIZE     = (1 << LOG_MIN_BLOCK_SIZE),
			MAX_BLOCK_SIZE     = (1 << LOG_MAX_BLOCK_SIZE),
			LOG_MAX_DIVISIONS  = 5,
			MAX_DIVISIONS      = (1 << LOG_MAX_DIVISIONS),
			NUM_SECONDARY_BMPS = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,

			INVALID_BLOCK_ADDR = 0,

			END_PAYLOAD_BIT    = LogMaxN + 1,
			END_BLOCK_BIT      = END_PAYLOAD_BIT + 1,
			FREE_BLOCK_BIT     = END_BLOCK_BIT + 1,
			END_PAYLOAD_FLAG   = 1 << END_PAYLOAD_BIT,
			END_BLOCK_FLAG     = 1 << END_BLOCK_BIT,
			FREE_BLOCK_FLAG    = 1 << FREE_BLOCK_BIT,

			BLOCK_FLAGS_MASK   = (hkUint32)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK       = ~BLOCK_FLAGS_MASK,
		};

		hkUint32 blockAlloc(hkUint32& blockSize);
		void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

	protected:
		hkArray<int> m_storage;
		hkUint32 m_primaryBitmap;
		hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
		hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};
}

// --- hkcdPlanarGeometryPolygonCollection (src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h/.inl) ---
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
	struct VertexIdDiscriminant {};
	typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Polygon
	{
		friend class hkcdPlanarGeometryPolygonCollection;

		__forceinline hkUint32 getMaterialId() const
		{
			return m_matId & PAYLOAD_MASK;
		}

	protected:
		hkUint32 m_matId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
	}
};

// --- hkcdPlanarEntity / hkcdPlanarGeometry (src: Havok 2014.1.0 hkcdPlanarEntity.h, hkcdPlanarGeometry.h/.inl) ---
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane            Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId          PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon   Polygon;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPredicates::Orientation      Orientation;
	typedef hkcdPlanarGeometryPlanesCollection             PlanesCollection;

	virtual void extractGeometry(class hkGeometry& geomOut) const {}

protected:
	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	struct VertexStorage;

	hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
	void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return m_polys->getPolygon(polyId);
	}

protected:
	hkRefPtr<PlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

// --- hkcdPlanarSolid (src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl) ---
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
	struct Node;
	struct NodeIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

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

	enum NodeTypes
	{
		NODE_TYPE_INTERNAL = 0x0,
		NODE_TYPE_IN       = 0x1,
		NODE_TYPE_OUT      = 0x2,
		NODE_TYPE_UNKNOWN  = 0x3,
		NODE_TYPE_INVALID  = 0x4,
		NODE_TYPE_FREE     = 0xF,
	};

	struct Node
	{
		NodeId m_parent;
		NodeId m_left;
		NodeId m_right;
		NodeId m_nextFreeNodeId;
		PlaneId m_planeId;
		hkUint32 m_data;
		hkUint32 m_typeAndFlags;
	};

	struct ArraySlot
	{
		hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

		__forceinline ArraySlot() {}

		hkUint32 m_offset;
		hkUint32 m_size;
	};

	struct ArrayIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, ArrayIdDiscriminant> ArrayId;

	struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
	{
	public:
		__forceinline ArrayId allocArraySlot()
		{
			const ArrayId aid = m_arrays.allocate();
			ArraySlot& slot = m_arrays[aid];
			slot.m_offset = 0;
			slot.m_size = 0;
			return aid;
		}

		__forceinline ArraySlot& getArraySlot(ArrayId aid)
		{
			return m_arrays[aid];
		}

		__forceinline PolygonId getPolygonId(ArrayId aid, int k)
		{
			return PolygonId(m_storage[getArraySlot(aid).m_offset + k] & PAYLOAD_MASK);
		}

		__forceinline void allocArrayStorage(ArrayId arraySlot, const PolygonId* __restrict srcPolyIds, int numPolygons)
		{
			ArraySlot& arrayElement = m_arrays[arraySlot];
			hkUint32 allocSize = hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, numPolygons);
			arrayElement.m_offset = blockAlloc(allocSize);
			arrayElement.m_size = numPolygons;

			int* ptr = &m_storage[arrayElement.m_offset];
			for (int k = numPolygons - 1; k >= 0; k--)
			{
				ptr[k] = (ptr[k] & BLOCK_FLAGS_MASK) | (srcPolyIds[k].value() & PAYLOAD_MASK);
			}
			ptr[numPolygons - 1] |= END_PAYLOAD_FLAG;
		}

		__forceinline void allocArrayStorage(ArrayId arraySlot, const hkArray<PolygonId>& srcPolyIds)
		{
			allocArrayStorage(arraySlot, srcPolyIds.begin(), srcPolyIds.getSize());
		}

		__forceinline void freeArray(ArrayId arraySlot)
		{
			ArraySlot& arrayElement = m_arrays[arraySlot];
			if (arrayElement.m_offset)
			{
				blockFree(arrayElement.m_offset, arrayElement.m_size);
			}
			m_arrays.release(arraySlot);
		}

	protected:
		hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
	};

	__forceinline const Node& getNode(NodeId nodeId) const
	{
		return m_nodes->getNode(nodeId);
	}

protected:
	void classifyPolygons(
		hkcdPlanarGeometry& polySoup,
		NodeId nodeId,
		const hkArray<PolygonId>& polygonsIn,
		hkArray<PolygonId>& insidePieces,
		hkArray<PolygonId>& boundaryPieces,
		hkArray<PolygonId>& outsidePieces,
		ArrayMgr& arrayMgr) const;

protected:
	hkRefPtr<NodeStorage> m_nodes;
	hkRefPtr<const PlanesCollection> m_planes;
	NodeId m_rootNodeId;
};

// src: Havok 2013.2 hkcdPlanarSolid.cpp:774 (hkcdBspImpl)
namespace hkcdBspImpl
{
	/// Polygon category
	enum PolyId
	{
		POLYS_IN	= 0,
		POLYS_ON	= 1,
		POLYS_OUT	= 2,
	};

	/// Job, i.e. classifyPolygons stack entry
	struct Job
	{
		public:

			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			typedef hkcdPlanarSolid::NodeId NodeId;

		public:

			/// Sets the job as a classify job. It takes one array as input and produces 3 arrays as output, one for each inside / outside / on boundary polygons.
			__forceinline void setClassify(NodeId nodeId, hkcdPlanarSolid::ArrayId inPolys, const hkcdPlanarSolid::ArrayId (&outPolys)[3])
			{
				m_nodeId				= nodeId;
				input()					= inPolys;
				outputs<POLYS_IN>()		= outPolys[POLYS_IN];
				outputs<POLYS_ON>()		= outPolys[POLYS_ON];
				outputs<POLYS_OUT>()	= outPolys[POLYS_OUT];
			}

			/// Sets the job as a merge job. It takes 3 arrays as input and produces one merged array as output.
			__forceinline void setMerge(hkcdPlanarSolid::ArrayId inPolysA, hkcdPlanarSolid::ArrayId inPolysB, hkcdPlanarSolid::ArrayId inPolysC, hkcdPlanarSolid::ArrayId outPolys)
			{
				m_nodeId			= NodeId::invalid();
				output()			= outPolys;
				inputs<POLYS_IN>()	= inPolysA;
				inputs<POLYS_ON>()	= inPolysB;
				inputs<POLYS_OUT>()	= inPolysC;
			}

		public:

			// Accessors for a classify job
			__forceinline hkcdPlanarSolid::ArrayId& input()	{	return m_arrays[0];		}
			template <PolyId T>
			__forceinline hkcdPlanarSolid::ArrayId& outputs()	{	return m_arrays[1 + T];	}

			// Accessors for a merge job
			template <PolyId T>
			__forceinline hkcdPlanarSolid::ArrayId& inputs()	{	return m_arrays[T];		}
			__forceinline hkcdPlanarSolid::ArrayId& output()	{	return m_arrays[3];		}

		public:

			NodeId m_nodeId;						///< The Bsp tree node Id.
			hkcdPlanarSolid::ArrayId m_arrays[4];	///< The inputs / outputs.
	};

	struct MatPoly
	{
		hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

		hkUint32 m_matId;
		hkcdPlanarGeometry::PolygonId m_polyId;
	};
}

// hkcdBspImpl::MatPoly::less, taken by address as the sort predicate
extern hkBool32 __cdecl hkcdBspImpl_MatPoly_less(const hkcdBspImpl::MatPoly& a, const hkcdBspImpl::MatPoly& b);

// src: Havok 2013.2 hkcdPlanarSolid.cpp:846
//	Subtracts the solid from the given polygon and returns a list of polygons outside / on the boundary of the solid
void hkcdPlanarSolid::classifyPolygons(	hkcdPlanarGeometry& polySoup, NodeId rootNodeId, const hkArray<PolygonId>& origPolygonsIn,
										hkArray<PolygonId>& insidePolygonsOut, hkArray<PolygonId>& boundaryPolygonsOut, hkArray<PolygonId>& outsidePolygonsOut, ArrayMgr& polyStorage) const
{
	typedef hkcdBspImpl::Job			Job;

	hkMonitorStream& timerStream = hkMonitorStream::getInstance();

	// Early-out if no polygons provided
	if ( !origPolygonsIn.getSize() )
	{
		insidePolygonsOut.setSize(0);
		outsidePolygonsOut.setSize(0);
		boundaryPolygonsOut.setSize(0);
		return;
	}

	HK_TIMER_BEGIN2(timerStream, "Inits", 0);
	hkArray<Job> jobStack;
	jobStack.reserve(64);

	// Allocate outputs and push root node on the stack
	const ArrayId aidPolys[3]	= { polyStorage.allocArraySlot(), polyStorage.allocArraySlot(), polyStorage.allocArraySlot() };
	const ArrayId nullPolys		= polyStorage.allocArraySlot();
	{
		Job& job = jobStack.expandOne();
		job.setClassify(rootNodeId, polyStorage.allocArraySlot(), aidPolys);
		polyStorage.allocArrayStorage(job.input(), origPolygonsIn);
	}
	HK_TIMER_END()

	hkArray<PolygonId> tempPolys[3];
	while ( jobStack.getSize() )
	{
		// Pop last job on the stack
		Job job;
		{
			const int jobIdx = jobStack.getSize() - 1;
			job = jobStack[jobIdx];
			jobStack.removeAt(jobIdx);
		}

		// Process it
		if ( job.m_nodeId.isValid() )
		{
			// CLASSIFY job. Get current node
			const NodeId nodeId			= job.m_nodeId;
			// Q14: the 2013.2 text reads (*m_nodes)[nodeId]; this build's NodeStorage is the 2014.1 one, read through its getNode
			const Node& bspNode			= getNode(nodeId);
			const ArrayId jobInput		= job.input();
			const ArraySlot inputPolys	= polyStorage.getArraySlot(jobInput);

			switch ( bspNode.m_typeAndFlags )
			{
			case NODE_TYPE_OUT:	{	polyStorage.getArraySlot(job.outputs<hkcdBspImpl::POLYS_OUT>())	= inputPolys;	}	continue;
			case NODE_TYPE_IN:	{	polyStorage.getArraySlot(job.outputs<hkcdBspImpl::POLYS_IN>())	= inputPolys;	}	continue;
			default:	break;	// Internal node, recurse!
			}

			// Classify our polygons w.r.t. the node splitting plane
			const PlaneId splitPlaneId	= bspNode.m_planeId;
			tempPolys[hkcdBspImpl::POLYS_IN].setSize(0);
			tempPolys[hkcdBspImpl::POLYS_ON].setSize(0);
			tempPolys[hkcdBspImpl::POLYS_OUT].setSize(0);

			HK_TIMER_BEGIN2(timerStream, "Predicates", 0);
			for (int k = (int)inputPolys.m_size - 1; k >= 0; k--)
			{
				const PolygonId polyId	= polyStorage.getPolygonId(jobInput, k);
				const Orientation ori	= polySoup.classify(polyId, splitPlaneId);

				switch ( ori )
				{
				case hkcdPlanarGeometryPredicates::IN_FRONT_OF:	tempPolys[hkcdBspImpl::POLYS_OUT].pushBack(polyId);	break;
				case hkcdPlanarGeometryPredicates::BEHIND:		tempPolys[hkcdBspImpl::POLYS_IN].pushBack(polyId);	break;
				case hkcdPlanarGeometryPredicates::INTERSECT:
					{
						// We need to split the polygon into 2 parts
						PolygonId splitInside, splitOutside;
						polySoup.split(polyId, splitPlaneId, splitInside, splitOutside);

						tempPolys[hkcdBspImpl::POLYS_IN].pushBack(splitInside);
						tempPolys[hkcdBspImpl::POLYS_OUT].pushBack(splitOutside);
					}
					break;
				default:
					{
						tempPolys[hkcdBspImpl::POLYS_ON].pushBack(polyId);
					}
					break;
				}
			}
			HK_TIMER_END();

			// Free input
			polyStorage.freeArray(jobInput);

			// Allocate output arrays
			const ArrayId polys_L[3]		= { polyStorage.allocArraySlot(), polyStorage.allocArraySlot(), polyStorage.allocArraySlot() };
			const ArrayId polys_R[3]		= { polyStorage.allocArraySlot(), polyStorage.allocArraySlot(), polyStorage.allocArraySlot() };
			const ArrayId coplanar_L[3]		= { polyStorage.allocArraySlot(), polyStorage.allocArraySlot(), polyStorage.allocArraySlot() };
			const ArrayId coplanar_InL[3]	= { polyStorage.allocArraySlot(), polyStorage.allocArraySlot(), polyStorage.allocArraySlot() };
			const ArrayId coplanar_OutL[3]	= { polyStorage.allocArraySlot(), polyStorage.allocArraySlot(), polyStorage.allocArraySlot() };

			// Merge all into the job outputs
			if ( inputPolys.m_size )
			{
				// Merge coplanar polygons
				const ArrayId tempMergedArrayA = polyStorage.allocArraySlot();
				const ArrayId tempMergedArrayB = polyStorage.allocArraySlot();
				Job* jobs = jobStack.expandBy(5);

				jobs[0].setMerge(polys_L[hkcdBspImpl::POLYS_IN], polys_R[hkcdBspImpl::POLYS_IN], coplanar_InL[hkcdBspImpl::POLYS_IN], job.outputs<hkcdBspImpl::POLYS_IN>());
				jobs[1].setMerge(polys_L[hkcdBspImpl::POLYS_OUT], polys_R[hkcdBspImpl::POLYS_OUT], coplanar_OutL[hkcdBspImpl::POLYS_OUT], job.outputs<hkcdBspImpl::POLYS_OUT>());
				jobs[2].setMerge(tempMergedArrayA, tempMergedArrayB, nullPolys, job.outputs<hkcdBspImpl::POLYS_ON>());
				jobs[3].setMerge(polys_L[hkcdBspImpl::POLYS_ON], polys_R[hkcdBspImpl::POLYS_ON], coplanar_InL[hkcdBspImpl::POLYS_OUT], tempMergedArrayA);
				jobs[4].setMerge(coplanar_InL[hkcdBspImpl::POLYS_ON], coplanar_OutL[hkcdBspImpl::POLYS_ON], coplanar_OutL[hkcdBspImpl::POLYS_IN], tempMergedArrayB);
			}

			// Recurse on left
			if ( tempPolys[hkcdBspImpl::POLYS_IN].getSize() )
			{
				Job& jLeft = jobStack.expandOne();
				jLeft.setClassify(bspNode.m_left, polyStorage.allocArraySlot(), polys_L);
				polyStorage.allocArrayStorage(jLeft.input(), tempPolys[hkcdBspImpl::POLYS_IN]);
			}

			// Recurse on right
			if ( tempPolys[hkcdBspImpl::POLYS_OUT].getSize() )
			{
				Job& jRight = jobStack.expandOne();
				jRight.setClassify(bspNode.m_right, polyStorage.allocArraySlot(), polys_R);
				polyStorage.allocArrayStorage(jRight.input(), tempPolys[hkcdBspImpl::POLYS_OUT]);
			}

			// Recurse on coplanar
			if ( tempPolys[hkcdBspImpl::POLYS_ON].getSize() )
			{
				Job* jobs = jobStack.expandBy(3);
				jobs[0].setClassify(bspNode.m_right, coplanar_L[hkcdBspImpl::POLYS_IN], coplanar_InL);
				jobs[1].setClassify(bspNode.m_right, coplanar_L[hkcdBspImpl::POLYS_OUT], coplanar_OutL);
				jobs[2].setClassify(bspNode.m_left, polyStorage.allocArraySlot(), coplanar_L);
				polyStorage.allocArrayStorage(jobs[2].input(), tempPolys[hkcdBspImpl::POLYS_ON]);
			}
		}
		else
		{
			// Merge
			const ArrayId srcIdA	= job.inputs<hkcdBspImpl::POLYS_IN>();
			const ArrayId srcIdB	= job.inputs<hkcdBspImpl::POLYS_ON>();
			const ArrayId srcIdC	= job.inputs<hkcdBspImpl::POLYS_OUT>();

			const int numPolysA		= polyStorage.getArraySlot(srcIdA).m_size;
			const int numPolysB		= polyStorage.getArraySlot(srcIdB).m_size;
			const int numPolysC		= polyStorage.getArraySlot(srcIdC).m_size;
			const int numMerged		= numPolysA + numPolysB + numPolysC;

			hkArray<PolygonId>& mergedPolys = tempPolys[0];
			mergedPolys.setSize(numMerged);
			if ( numMerged )
			{
				PolygonId* __restrict ptr = &mergedPolys[0];
				for (int si = numPolysA - 1; si >= 0; si--)	{	ptr[si]	= polyStorage.getPolygonId(srcIdA, si);	}	ptr += numPolysA;
				for (int si = numPolysB - 1; si >= 0; si--)	{	ptr[si] = polyStorage.getPolygonId(srcIdB, si);	}	ptr += numPolysB;
				for (int si = numPolysC - 1; si >= 0; si--)	{	ptr[si] = polyStorage.getPolygonId(srcIdC, si);}
			}

			// Free inputs
			if ( srcIdA != nullPolys )	{	polyStorage.freeArray(srcIdA);	}
			if ( srcIdB != nullPolys )	{	polyStorage.freeArray(srcIdB);	}
			if ( srcIdC != nullPolys )	{	polyStorage.freeArray(srcIdC);	}

			// Write output
			if ( numMerged )
			{
				polyStorage.allocArrayStorage(job.output(), mergedPolys);
			}
		}
	}

	// Copy results to the caller arrays
	{
		const int numPolysIn	= polyStorage.getArraySlot(aidPolys[hkcdBspImpl::POLYS_IN]).m_size;
		const int numPolysOut	= polyStorage.getArraySlot(aidPolys[hkcdBspImpl::POLYS_OUT]).m_size;
		const int numPolysOn	= polyStorage.getArraySlot(aidPolys[hkcdBspImpl::POLYS_ON]).m_size;

		insidePolygonsOut.setSize(numPolysIn);
		outsidePolygonsOut.setSize(numPolysOut);
		boundaryPolygonsOut.setSize(numPolysOn);

		for (int si = numPolysIn - 1; si >= 0; si--)	{	insidePolygonsOut[si]	= polyStorage.getPolygonId(aidPolys[hkcdBspImpl::POLYS_IN], si);	}
		for (int si = numPolysOut - 1; si >= 0; si--)	{	outsidePolygonsOut[si]	= polyStorage.getPolygonId(aidPolys[hkcdBspImpl::POLYS_OUT], si);	}
		for (int si = numPolysOn - 1; si >= 0; si--)	{	boundaryPolygonsOut[si]	= polyStorage.getPolygonId(aidPolys[hkcdBspImpl::POLYS_ON], si);	}
	}

	// Try simplifying the results by replacing cut polygons with the original ones when possible
	HK_TIMER_BEGIN2(timerStream, "PolysRestore", 0);
	{
		typedef hkcdBspImpl::MatPoly	MatPoly;

		// Collect all material ids from the original geometry
		const int numOrigPolys = origPolygonsIn.getSize();
		hkArray<MatPoly> origMatToPoly;
		const int NB_TABLES = 3;
		PolygonId* inTables[NB_TABLES];
		MatPoly* outTables[NB_TABLES];
		hkArray<PolygonId>* outArrays[NB_TABLES];

		int inTableSizes[NB_TABLES];
		origMatToPoly.setSize(numOrigPolys);
		hkArray<MatPoly> inMatToPoly;						hkArray<MatPoly> outMatToPoly;					hkArray<MatPoly> boundMatToPoly;
		inTables[0] = boundaryPolygonsOut.begin();			inTables[1] = insidePolygonsOut.begin();		inTables[2] = outsidePolygonsOut.begin();
		inTableSizes[0] = boundaryPolygonsOut.getSize();	inTableSizes[1] = insidePolygonsOut.getSize();	inTableSizes[2] = outsidePolygonsOut.getSize();
		boundMatToPoly.setSize(inTableSizes[0]);			inMatToPoly.setSize(inTableSizes[1]);			outMatToPoly.setSize(inTableSizes[2]);
		outTables[0] = boundMatToPoly.begin();				outTables[1] = inMatToPoly.begin();				outTables[2] = outMatToPoly.begin();
		outArrays[0] = &boundaryPolygonsOut;				outArrays[1] = &insidePolygonsOut;				outArrays[2] = &outsidePolygonsOut;

		// Fill all the MatPoly structures
		for (int k = origPolygonsIn.getSize() - 1 ; k >= 0 ; k--)
		{
			PolygonId pId = origPolygonsIn[k];
			const Polygon& poly = polySoup.getPolygon(pId);
			origMatToPoly[k].m_polyId = pId;
			origMatToPoly[k].m_matId = poly.getMaterialId();
		}

		for (int i = 0 ; i < NB_TABLES ; i++)
		{
			for (int k = 0 ; k < inTableSizes[i] ; k++)
			{
				outTables[i][k].m_polyId	= (*outArrays[i])[k];
				const Polygon& poly		= polySoup.getPolygon(outTables[i][k].m_polyId);
				outTables[i][k].m_matId	= poly.getMaterialId();
			}
		}

		boundaryPolygonsOut.clear();
		insidePolygonsOut.clear();
		outsidePolygonsOut.clear();

		// Sort all the results by material, and initialize variables for sweeping
		// Q14: hkSort is the 2013.2 macro for hkAlgorithm::quickSort; MatPoly::less is the out-of-line hkcdBspImpl_MatPoly_less
		hkAlgorithm::quickSort(origMatToPoly.begin(), origMatToPoly.getSize(), hkcdBspImpl_MatPoly_less);
		int cursorPos[NB_TABLES];
		int cursorOriginal = 0;
		bool tableFinished[NB_TABLES];
		bool sweepingFinished = true;
		int maxTableSize = 0;
		for (int i = 0 ; i < NB_TABLES ; i++)
		{
			hkAlgorithm::quickSort(outTables[i], inTableSizes[i], hkcdBspImpl_MatPoly_less);
			cursorPos[i]		= 0;
			tableFinished[i]	= cursorPos[i] >= inTableSizes[i];
			sweepingFinished	= sweepingFinished && tableFinished[i];
			maxTableSize		= hkMath::max2(maxTableSize, inTableSizes[i]);
		}

		// Sweep the three arrays and try to replace group of polygons of the same material with original ones
		while ( !sweepingFinished )
		{
			// Get the smallest value at cursor index
			int ixMin = -1;
			for (int t = 0 ; t < NB_TABLES ; t++)
			{
				if ( !tableFinished[t] )
				{
					ixMin = t;
					break;
				}
			}

			for (int t = 0 ; t < NB_TABLES ; t++)
			{
				ixMin = ( !tableFinished[t] && (outTables[t][cursorPos[t]].m_matId < outTables[ixMin][cursorPos[ixMin]].m_matId) ) ? t : ixMin;
			}
			const hkUint32 cMat = outTables[ixMin][cursorPos[ixMin]].m_matId;

			// Move the cursor of the original array to reach the material
			while ( origMatToPoly[cursorOriginal].m_matId != cMat )
			{
				cursorOriginal++;
			}

			// See if the corresponding material is material isolated in only one part
			bool isolated		= true;
			for (int t = 0 ; t < NB_TABLES ; t++)
			{
				if ( tableFinished[t] )
				{
					continue;
				}

				if ( (t != ixMin) && (cMat == outTables[t][cursorPos[t]].m_matId) )
				{
					// found another array containing same material: material is not isolated
					isolated = false;
					break;
				}
			}

			if ( isolated )
			{
				// isolated material, all the cut polygons can be replaced by the original ones!
				while ( (cursorOriginal < numOrigPolys) && (origMatToPoly[cursorOriginal].m_matId == cMat) )
				{
					outArrays[ixMin]->pushBack(origMatToPoly[cursorOriginal].m_polyId);
					cursorOriginal++;
				}
			}

			// Update all cursors and finish state
			sweepingFinished = true;
			for (int t = 0 ; t < NB_TABLES ; t++)
			{
				if ( tableFinished[t] )
				{
					continue;
				}

				while ( (cursorPos[t] < inTableSizes[t]) && (outTables[t][cursorPos[t]].m_matId == cMat) )
				{
					if ( !isolated )
					{
						outArrays[t]->pushBack(outTables[t][cursorPos[t]].m_polyId);
					}
					cursorPos[t]++;
				}
				tableFinished[t]	= cursorPos[t] >= inTableSizes[t];
				sweepingFinished	= sweepingFinished && tableFinished[t];
			}
		}
	}
	HK_TIMER_END();
}
