#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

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
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPolygonCollection.h,
// hkcdConvexCellsCollection.h, hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarSolid.h, hkcdPlanarGeometry.h,
// hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, hkcdPlanarCsgOperand.h, only what this function uses.

namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:

			enum
			{
				INVALID_BLOCK_ADDR	= 0,
			};

		protected:

			hkArray<int> m_storage;
	};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct CellIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;

		struct Cell
		{
			protected:

				hkUint32 m_userData;
				hkUint32 m_flags;
		};
};


class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:

		enum Bounds
		{
			BOUND_POS_X	= 0,
			BOUND_NEG_X	= 1,
			BOUND_POS_Y	= 2,
			BOUND_NEG_Y	= 3,
			BOUND_POS_Z	= 4,
			BOUND_NEG_Z	= 5,
			NUM_BOUNDS	= 6,
		};
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage;

		hkcdPlanarSolid(const hkcdPlanarSolid& other);

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		struct VertexStorage;

		hkcdPlanarGeometry(const hkcdPlanarGeometry& other);

	protected:

		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		hkcdConvexCellsTree3D(const hkcdConvexCellsTree3D& other);

	protected:

		PolygonId m_boundingPolys[hkcdPlanarGeometryPlanesCollection::NUM_BOUNDS];
		bool m_buildCellConnectivity;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:

		struct GeomSource
		{
			hkRefPtr<hkcdPlanarGeometry> m_geometry;
			hkInt32 m_materialOffset;
			hkInt32 m_numMaterialIds;
			hkBool32 m_flipPolygons;
		};

		void copyData(const hkcdPlanarCsgOperand& operandSrc, bool copySolid, bool copyRegions, bool copyGeometry = false, bool copySources = false);

	protected:

		hkRefPtr<hkcdPlanarGeometry> m_geometry;
		hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
		hkRefPtr<hkcdPlanarSolid> m_solid;
		hkArray<GeomSource> m_geomSources;
		hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// Clones the solid, regions and geometries of another operand into this one, and optionally appends its geometry sources.
// src: PC_PDB_2019 0x141efe130
void hkcdPlanarCsgOperand::copyData(const hkcdPlanarCsgOperand& operandSrc, bool copySolid, bool copyRegions, bool copyGeometry, bool copySources)
{
	HK_TIMER_BEGIN("Clone operand", 0);

	HK_TIMER_BEGIN("Clone solid", 0);
	if ( copySolid && operandSrc.m_solid )
	{
		hkcdPlanarSolid* solid = new hkcdPlanarSolid(*operandSrc.m_solid);
		m_solid = solid;
		solid->removeReference();
	}
	HK_TIMER_END();

	HK_TIMER_BEGIN("Clone regions", 0);
	if ( copyRegions && operandSrc.m_regions )
	{
		hkcdConvexCellsTree3D* regions = new hkcdConvexCellsTree3D(*operandSrc.m_regions);
		m_regions = regions;
		regions->removeReference();
	}
	HK_TIMER_END();

	HK_TIMER_BEGIN("Clone planar geom", 0);
	if ( copyGeometry && operandSrc.m_geometry )
	{
		hkcdPlanarGeometry* geom = new hkcdPlanarGeometry(*operandSrc.m_geometry);
		m_geometry = geom;
		geom->removeReference();
	}
	HK_TIMER_END();

	HK_TIMER_BEGIN("Clone planar geom 2", 0);
	if ( operandSrc.m_danglingGeometry )
	{
		hkcdPlanarGeometry* geom = new hkcdPlanarGeometry(*operandSrc.m_danglingGeometry);
		m_danglingGeometry = geom;
		geom->removeReference();
	}
	HK_TIMER_END();

	if ( copySources )
	{
		m_geomSources.append(operandSrc.m_geomSources);

		// Make the sources that used the source geometry use our copy
		if ( copyGeometry && operandSrc.m_geometry )
		{
			const int numSources = m_geomSources.getSize();
			for (int k = 0; k < numSources; k++)
			{
				if ( m_geomSources[k].m_geometry == operandSrc.m_geometry )
				{
					m_geomSources[k].m_geometry = m_geometry;
				}
			}
		}
	}

	HK_TIMER_END();
}
