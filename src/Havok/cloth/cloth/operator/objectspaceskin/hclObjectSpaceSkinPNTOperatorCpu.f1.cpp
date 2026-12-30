// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141e971d0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNT_PackedBlockData_FloatComponent {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e971d0

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setMul(xb, m.getColumn<0>());
				t0.addMul(yb, m.getColumn<1>());
				m_component.setAddMul(t0, m.getColumn<2>(), zb);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		const hclVectorBuffer& m_vectorBuffer;

		__forceinline IgnoreComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}
		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& data) { m_currentPacked->unpack(data.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const OneBlendEntryBlock& block = *current1BlendBlock; // Q14: one-blend block/local locals chosen for the bytes
	const LocalBlock& localBlock = *currentBlendValues;
	BlockData posBlock(localBlock.m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(&localBlock));
	BlockData normBlock(LocalBlock::getNormal(&localBlock));
	BlockData tanBlock(LocalBlock::getTangent(&localBlock));
	const hkUint16* boneIndices = block.m_boneIndices;

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = block.m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockPNT,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNT_PackedBlockData_FloatComponent

// @f4 0x141e97f00  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e97f00

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				hkVector4f result; // Q14: result temporary chosen for the bytes
				m.transformDirection(m_component, result);
				m_component = result;
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;
		hkPadSpu<hkUint16> m_startVertex;
		hkPadSpu<hkUint16> m_batchSize;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16 startVertex, hkUint16 batchSize)
			: m_vectorBuffer(vecBuf), m_startVertex(startVertex), m_batchSize(batchSize)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride);
			hkVector4f v = data.m_component;
			v.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		const hclVectorBuffer& m_vectorBuffer;

		__forceinline IgnoreComponent(const hclVectorBuffer& vecBuf, hkUint16, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}
		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { m_currentPacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { m_currentPacked->unpack(data.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const OneBlendEntryBlock& block = *current1BlendBlock; // Q14: one-blend block/local/pointer locals chosen for the bytes (VN entry count)
	const LocalBlock& localBlock = *currentBlendValues;
	BlockData posBlock(localBlock.m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(&localBlock));
	BlockData normBlock(LocalBlock::getNormal(&localBlock));
	BlockData tanBlock(LocalBlock::getTangent(&localBlock));
	const hkUint16* __restrict boneIndices = block.m_boneIndices;
	const hkUint16* __restrict vertexIndices = block.m_vertexIndices;
	const hkMatrix4f* __restrict matrices = compositeMatrices; // Q14: hand-shaped local (HK_RESTRICT style), chosen for the bytes

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = vertexIndices[v];
		const hkMatrix4f& blendMatrix = matrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.load<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockPNT,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141e98b90  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTO {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e98b90

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, const hkUint16&, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* const& currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { m_currentPacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { m_currentPacked->unpack(data.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockPNT,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNT_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTO

// @f4 0x141e9a5e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e9a5e0

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), vertexIndex * buffer.m_stride);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};

	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		const hclVectorBuffer& m_vectorBuffer;

		__forceinline IgnoreComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_FloatComponent

// @f4 0x141e9b200  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e9b200

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;
		hkPadSpu<hkUint16> m_startVertex;
		hkPadSpu<hkUint16> m_batchSize;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16 startVertex, hkUint16 batchSize)
			: m_vectorBuffer(vecBuf), m_startVertex(startVertex), m_batchSize(batchSize)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = hkAddByteOffset(static_cast<hkVector4f*>(buffer.m_bufferStart), offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};

	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		const hclVectorBuffer& m_vectorBuffer;

		__forceinline IgnoreComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNT_UnpackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141e9bd90  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e9bd90

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, const hkUint16&, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, const hkUint16&)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};

	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		const hclVectorBuffer& m_vectorBuffer;

		__forceinline IgnoreComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* const& currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { m_currentUnpacked++; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkUint16 boneIndex = *boneIndices;
		const hkMatrix4f& blendMatrix = compositeMatrices[boneIndex];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 2:
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(scale);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp;
			tmp.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp);
			break;
		}
		case 4:
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(scale);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
			break;
		}
		case 3:
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(scale);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu

// @f4 0x141e9c970  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141e9c970

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + static_cast<hkUlong>(vertexIndex) * buffer.m_stride);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};

	struct IgnoreComponent : public BaseComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		const hclVectorBuffer& m_vectorBuffer;

		__forceinline IgnoreComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* const& currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
	};


}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNT*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTOperatorCpu_2
