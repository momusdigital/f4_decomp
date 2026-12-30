// Functions of Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141ebbde0  Havok/cloth/internal/cloth/operator/meshbonedeform/hclMeshBoneDeformOperatorCpu.cpp:106
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char str_Et[];      // "Et", timer end marker
extern const char str_TtMesh_Bone_Deform[];      // "TtMesh Bone Deform", timer begin marker
extern unsigned int hkMonitorStream_m_instance;      // TLS slot of the monitor stream

// A monitor stream: the events written between begin and end of a timer.  // src: reasoned
struct hkMonitorEvent
{
	const char* m_command;      // 0x00
	unsigned int m_ticks;       // 0x08
	unsigned int m_pad;         // 0x0c
};

struct hkMonitorStream
{
	char* m_begin;              // 0x00
	hkMonitorEvent* m_current;  // 0x08
	char* m_bufferEnd;          // 0x10
	hkMonitorEvent* m_end;      // 0x18
};

// An array whose storage lives on the Havok stack allocator for the lifetime of the object.  // src: reasoned
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray( int capacity )
		:	hkArray<T, hkContainerHeapAllocator>( hkFinishLoadedObjectFlag() ),
			m_initialCapacity( capacity )
	{
		this->m_data = hkAllocateStack<T>( capacity, "hkLocalArray" );
		this->m_size = 0;
		this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline ~hkLocalArray()
	{
		hkDeallocateStack<T>( m_localMemory, m_initialCapacity );
	}

	T* m_localMemory;
	int m_initialCapacity;
};


// src: PDB 1.10.155
class hclTriangleBuffer
{
public:
	const void* m_bufferStart;      // 0x00
	unsigned int m_numElements;     // 0x08
	unsigned __int8 m_stride;       // 0x0c
	hkBool m_use16BitsIndices;      // 0x0d
};

// src: PDB 1.10.155
class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;        // 0x10
	hclTriangleBuffer m_triangles;      // 0x28
	hclVectorBuffer m_normals;          // 0x38
	hclVectorBuffer m_tangents;         // 0x50
	hclVectorBuffer m_biTangents;       // 0x68
	hkMatrix4f m_worldFromMesh;         // 0x80
	hkMatrix4f m_meshFromWorld;         // 0xc0
	unsigned int m_currentShadowIndex;  // 0x100
};

// src: PDB 1.10.155
class hclTransformSet : public hkReferencedObject
{
public:
	hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;          // 0x10
	hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;   // 0x28
};


// src: PDB 1.10.155
class hclMeshBoneDeformOperator : public hclOperator
{
public:
	struct TriangleBonePair
	{
		hkMatrix4f m_localBoneTransform;    // 0x00
		hkFloat32 m_weight;                 // 0x40
		hkUint16 m_triangleIndex;           // 0x44
	};

	void executeCpu( hclBuffer const& inputMesh, hclTransformSet& outputTransformSet ) const;

private:
	void _buildTriangleTransforms( hclBuffer const& inputMesh, hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms ) const;

public:
	unsigned int m_inputBufferIdx;                                                 // 0x20
	unsigned int m_outputTransformSetIdx;                                           // 0x24
	hkArray<TriangleBonePair, hkContainerHeapAllocator> m_triangleBonePairs;        // 0x28
	hkArray<hkUint16, hkContainerHeapAllocator> m_triangleBoneStartForBone;          // 0x38
};

extern const char hkVector4fComparison_maskToComparison_40_hclMeshBoneDeformOperatorCpu[];      // "TtBuild Triangle Transforms", timer begin marker

// Q14: stand-in body of the same-unit callee, defined so the caller sees that it only writes the array's elements
void hclMeshBoneDeformOperator::_buildTriangleTransforms( hclBuffer const& inputMesh, hkArray<hkMatrix4f, hkContainerHeapAllocator>& triangleTransforms ) const
{
	hkMonitorStream* beginStream = static_cast<hkMonitorStream*>( TlsGetValue( hkMonitorStream_m_instance ) );
	hkMonitorEvent* beginEvent = beginStream->m_current;
	if ( beginEvent < beginStream->m_end )
	{
		beginEvent->m_command = hkVector4fComparison_maskToComparison_40_hclMeshBoneDeformOperatorCpu;
		beginEvent->m_ticks = static_cast<unsigned int>( __rdtsc() );
		beginStream->m_current = beginEvent + 1;
	}

	const hkVector4f* positions = static_cast<const hkVector4f*>( inputMesh.m_positions.m_bufferStart );
	const hkUint16* triangle = static_cast<const hkUint16*>( inputMesh.m_triangles.m_bufferStart );
	const unsigned int numTriangles = inputMesh.m_triangles.m_numElements;
	for ( unsigned int i = 0; i < numTriangles; ++i, triangle += 3 )
	{
		const hkVector4f& v0 = positions[ triangle[ 0 ] ];
		const hkVector4f& v1 = positions[ triangle[ 1 ] ];
		const hkVector4f& v2 = positions[ triangle[ 2 ] ];
		hkVector4f centre;
		centre.setAdd( v0, v1 );
		centre.add( v2 );
		centre.mul( hkVector4f::getConstant<HK_QUADREAL_INV_3>() );
		hkMatrix4f& transform = triangleTransforms[ i ];
		hkVector4f edge0; edge0.setSub( v0, centre );
		hkVector4f edge1; edge1.setSub( v1, centre );
		transform.setColumn<3>( centre );
		transform.setColumn<0>( edge0 );
		transform.setColumn<1>( edge1 );
		hkVector4f normal; normal.setCross( edge0, edge1 );
		transform.setColumn<2>( normal );
		transform.resetFourthRow();
	}

	hkMonitorStream* endStream = static_cast<hkMonitorStream*>( TlsGetValue( hkMonitorStream_m_instance ) );
	hkMonitorEvent* endEvent = endStream->m_current;
	if ( endEvent < endStream->m_end )
	{
		endEvent->m_command = str_Et;
		endEvent->m_ticks = static_cast<unsigned int>( __rdtsc() );
		endStream->m_current = endEvent + 1;
	}
}

// src: PC_PDB_2019 0x141ebbde0
void hclMeshBoneDeformOperator::executeCpu( hclBuffer const& inputMesh, hclTransformSet& outputTransformSet ) const
{
	hkMonitorStream* beginStream = static_cast<hkMonitorStream*>( TlsGetValue( hkMonitorStream_m_instance ) );
	hkMonitorEvent* beginEvent = beginStream->m_current;
	if ( beginEvent < beginStream->m_end )
	{
		beginEvent->m_command = str_TtMesh_Bone_Deform;
		beginEvent->m_ticks = static_cast<unsigned int>( __rdtsc() );
		beginStream->m_current = beginEvent + 1;
	}

	const unsigned int numTriangles = inputMesh.m_triangles.m_numElements;
	const unsigned int numTransforms = static_cast<unsigned int>( outputTransformSet.m_transforms.getSize() );
	if ( numTriangles == 0 )
		return;

	hkLocalArray<hkMatrix4f> triangleTransforms( numTriangles );
	triangleTransforms.setSizeUnchecked( numTriangles );
	_buildTriangleTransforms( inputMesh, triangleTransforms );

	const hkMatrix4f* triangleTransform = triangleTransforms.begin();
	for ( unsigned int boneIndex = 0; boneIndex < numTransforms; ++boneIndex )
	{
		const int startIndex = m_triangleBoneStartForBone[ boneIndex ];
		const int endIndex = m_triangleBoneStartForBone[ boneIndex + 1 ];
		const int numPairs = endIndex - startIndex;
		if ( numPairs > 0 )
		{
			const TriangleBonePair* pair = &m_triangleBonePairs[ startIndex ];
			hkMatrix4f blended;
			blended.setZero();
			for ( int i = 0; i < numPairs; ++i, ++pair )
			{
				hkMath::prefetch128( pair + 1 );

				hkMatrix4f boneTransform;
				boneTransform.setMulAffine( triangleTransform[ pair->m_triangleIndex ], pair->m_localBoneTransform );
				boneTransform.mul( pair->m_weight );
				blended.add( boneTransform );
			}

			hkVector4f translation = blended.getColumn<3>();
			// Q14: the z column's permutation is shared by both cross products, named once
			hkVector4f zPermuted;
			zPermuted.setPermutation<hkVectorPermutation::YZXW>( blended.getColumn<2>() );
			hkVector4f yAxis;
			{
				hkVector4f xPermuted;
				xPermuted.setPermutation<hkVectorPermutation::YZXW>( blended.getColumn<0>() );
				hkVector4f cross0;
				cross0.setMul( blended.getColumn<2>(), xPermuted );
				hkVector4f cross1;
				cross1.setMul( blended.getColumn<0>(), zPermuted );
				hkVector4f difference;
				difference.setSub( cross0, cross1 );
				yAxis.setPermutation<hkVectorPermutation::YZXW>( difference );
			}
			hkVector4f xAxis;
			{
				hkVector4f yPermuted;
				yPermuted.setPermutation<hkVectorPermutation::YZXW>( yAxis );
				hkVector4f cross0;
				cross0.setMul( yAxis, zPermuted );
				hkVector4f cross1;
				cross1.setMul( blended.getColumn<2>(), yPermuted );
				hkVector4f difference;
				difference.setSub( cross0, cross1 );
				xAxis.setPermutation<hkVectorPermutation::YZXW>( difference );
			}
			hkVector4f zAxis = blended.getColumn<2>();
			zAxis.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
			yAxis.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
			xAxis.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
			hkMatrix4f& outTransform = outputTransformSet.m_transforms[ boneIndex ];
			outTransform.setColumn<3>( translation );
			outTransform.setColumn<2>( zAxis );
			outTransform.setColumn<1>( yAxis );
			outTransform.setColumn<0>( xAxis );
			outputTransformSet.m_transforms[ boneIndex ].resetFourthRow();
		}
	}

	hkMonitorStream* endStream = static_cast<hkMonitorStream*>( TlsGetValue( hkMonitorStream_m_instance ) );
	hkMonitorEvent* endEvent = endStream->m_current;
	if ( endEvent < endStream->m_end )
	{
		endEvent->m_command = str_Et;
		endEvent->m_ticks = static_cast<unsigned int>( __rdtsc() );
		endStream->m_current = endEvent + 1;
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
