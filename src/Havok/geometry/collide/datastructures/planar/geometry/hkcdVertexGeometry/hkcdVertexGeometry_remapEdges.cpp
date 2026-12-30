#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPrimitivesCollection.inl, only what this function uses
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:

			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
				INVALID_BLOCK_ADDR	= 0,
				END_PAYLOAD_BIT		= LogMaxN			+ 1,
				END_BLOCK_BIT		= END_PAYLOAD_BIT	+ 1,
				FREE_BLOCK_BIT		= END_BLOCK_BIT		+ 1,
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
				FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,
				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

		protected:

			struct Block
			{
				__forceinline int isAllocated() const { return !isFree(); }

				__forceinline int isFree() const
				{
					const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
					return f;
				}

				__forceinline hkUint32 getSize() const
				{
					return m_size;
				}

				hkUint32 m_prevBlockAddr;
				hkUint32 m_nextBlockAddr;
				hkUint32 m_size;
				hkUint32 m_endTerminator;
			};

		protected:

			__forceinline const Block* getFreeBlock(hkUint32 polyId) const
			{
				return reinterpret_cast<const Block*>(&m_storage[polyId]);
			}

			__forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const
			{
				const hkUint32 maxAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;

				do
				{
					const Block* block = getFreeBlock(blockAddr);
					if ( block->isAllocated() )
					{
						while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
					}
					else
					{
						const hkUint32 blockSize = block->getSize();
						blockAddr += blockSize;
					}
				} while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

				return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
			}

		protected:

			hkArray<int> m_storage;
	};
}

class hkcdPlanarGeometryPlanesCollection;


// Havok 2014.1 hkcdVertexGeometry.h, hkcdVertexGeometry.inl, only what this function uses
class hkcdVertexGeometry : public hkcdPlanarEntity
{
	public:

		struct Vertex;
		struct Line;
		struct Edge;

		enum EdgeIdConstants
		{
			NUM_BITS_EDGE_ID	= 28,
			FLIPPED_EDGE_BIT	= NUM_BITS_EDGE_ID,
			FLIPPED_EDGE_FLAG	= 1 << FLIPPED_EDGE_BIT,
			INVALID_EDGE_ID		= (1 << NUM_BITS_EDGE_ID) - 1,
			EDGE_ID_MASK		= ~(-1 << (FLIPPED_EDGE_BIT + 1)),
		};

		struct EdgeIdDiscriminant;
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, EdgeIdDiscriminant> EdgeId;

		class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
		{
			public:

				struct VPolygonIdDiscriminant;
				typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, VPolygonIdDiscriminant> VPolygonId;
		};

		struct VPolygon
		{
			public:

				enum
				{
					MATERIAL_ID_OFFSET		= 0,
					USER_DATA_OFFSET		= 1,
					BOUNDARY_EDGES_OFFSET	= 2,
				};

				__forceinline EdgeId getBoundaryEdgeId(int i) const
				{
					return EdgeId((&m_userData)[1 + i] & VPolygonCollectionBase::PAYLOAD_MASK);
				}

				__forceinline void setBoundaryEdgeId(int i, EdgeId pid)
				{
					hkUint32& p = (&m_userData)[1 + i];
					p = (p & VPolygonCollectionBase::BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & VPolygonCollectionBase::PAYLOAD_MASK);
				}

			protected:

				hkUint32 m_materialId;
				hkUint32 m_userData;
		};

		struct VPolygonCollection : public VPolygonCollectionBase
		{
			__forceinline VPolygon& accessPolygon(VPolygonId polyId)
			{
				return *reinterpret_cast<VPolygon*>(&m_storage[polyId.value()]);
			}

			__forceinline VPolygonId getFirstPolygonId() const
			{
				return getNextPolygonId(VPolygonId(INVALID_BLOCK_ADDR));
			}

			__forceinline VPolygonId getNextPolygonId(VPolygonId polyId) const
			{
				return VPolygonId(getNextAllocatedAddress(polyId.valueUnchecked()));
			}

			__forceinline int getNumBoundaryEdges(VPolygonId polyId) const
			{
				const int* planes = &m_storage[polyId.value() + VPolygon::USER_DATA_OFFSET];

				int count = 0;
				while ( !(planes[count++] & END_PAYLOAD_FLAG) ) {}
				return count - 1;
			}
		};

		typedef VPolygonCollection::VPolygonId VPolygonId;

		void remapEdges(const hkArray<int>& remapTable);

	protected:

		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkArray<Vertex> m_vertices;
		hkArray<Line> m_lines;
		hkArray<Edge> m_edges;
		VPolygonCollection m_polys;
};

// src: PC_PDB_2019 0x141fe1df0
void hkcdVertexGeometry::remapEdges(const hkArray<int>& remapTable)
{
	for (VPolygonId vPolyId = m_polys.getFirstPolygonId(); vPolyId.isValid(); vPolyId = m_polys.getNextPolygonId(vPolyId))
	{
		VPolygon& vPoly = m_polys.accessPolygon(vPolyId);
		const int numEdges = m_polys.getNumBoundaryEdges(vPolyId);

		for (int k = numEdges - 1; k >= 0; k--)
		{
			const int edgeId = vPoly.getBoundaryEdgeId(k).value();
			const int newEdgeId = remapTable[edgeId & (~FLIPPED_EDGE_FLAG)] | (edgeId & (~INVALID_EDGE_ID));
			vPoly.setBoundaryEdgeId(k, EdgeId(newEdgeId));
		}
	}
}
