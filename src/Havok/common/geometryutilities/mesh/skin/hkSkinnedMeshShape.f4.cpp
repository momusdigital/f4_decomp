// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include "types/hkMeshShape.h"
#include "types/hkMeshSection.h"

// @f4 0x141f56e70  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:57
namespace ns_hkSkinnedMeshShape_dbgOut {
class hkMeshMaterial;
struct hkMeshBoneIndexMapping;

// Havok 2014.1 hkMeshVertexBuffer.h
struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	enum ComponentUsage
	{
		USAGE_NONE = 0,
		USAGE_POSITION = 1,
		USAGE_NORMAL,
		USAGE_COLOR,
		USAGE_TANGENT,
		USAGE_BINORMAL,
		USAGE_BLEND_MATRIX_INDEX,
		USAGE_BLEND_WEIGHTS,
		USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
		USAGE_TEX_COORD,
		USAGE_POINT_SIZE,
		USAGE_USER,
		USAGE_LAST
	};

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();

	int findElementIndex(ComponentUsage dataUsage, int subUsage) const;

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices
		{
			struct Buffer
			{
				void* m_start;
				int m_stride;
				struct hkVertexFormat::Element m_element;
			};

			struct Buffer m_buffers[hkVertexFormat::MAX_ELEMENTS];
			int m_numBuffers;
			int m_numVertices;
			bool m_isInterleaved;
		};
		struct LockInput
		{
			__forceinline LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(ACCESS_READ_WRITE) {}

			int m_startVertex;
			int m_numVertices;
			hkBool m_noWait;
			hkBool m_contiguousAccess;
			int m_lockFlags;
		};
		struct PartialLockInput;
		enum LockFlags { ACCESS_READ = 1, ACCESS_WRITE = 2, ACCESS_READ_WRITE = 3, ACCESS_WRITE_DISCARD = 4, ACCESS_ELEMENT_ARRAY = 8 };
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

// Havok 2014.1 hkMeshShape.h
struct hkMeshSection
{
	enum MeshSectionIndexType
	{
		INDEX_TYPE_NONE,
		INDEX_TYPE_UINT16,
		INDEX_TYPE_UINT32
	};

	enum PrimitiveType
	{
		PRIMITIVE_TYPE_UNKNOWN,
		PRIMITIVE_TYPE_POINT_LIST,
		PRIMITIVE_TYPE_LINE_LIST,
		PRIMITIVE_TYPE_TRIANGLE_LIST,
		PRIMITIVE_TYPE_TRIANGLE_STRIP
	};

	hkEnum<PrimitiveType,hkUint8> m_primitiveType;
	int m_numPrimitives;
	int m_numIndices;
	int m_vertexStartIndex;
	int m_transformIndex;
	hkEnum<MeshSectionIndexType,hkUint8> m_indexType;
	const void* m_indices;
	hkMeshVertexBuffer* m_vertexBuffer;
	hkMeshMaterial* m_material;
	const hkMeshBoneIndexMapping* m_boneMatrixMap;
	int m_sectionIndex;
};

class hkMeshShape : public hkReferencedObject
{
	public:
		enum AccessFlags
		{
			ACCESS_INDICES = 1,
			ACCESS_VERTEX_BUFFER = 2
		};

		virtual int getNumSections() const = 0;
		virtual void lockSection(int sectionIndex, hkUint8 accessFlags, hkMeshSection& sectionOut) const = 0;
		virtual void unlockSection(const hkMeshSection& section) const = 0;
};

// Havok 2014.1 hkSkinnedMeshShape.h
class hkSkinnedMeshShape : public hkReferencedObject
{
	public:

		struct BoneSetIdDiscriminant;
		typedef hkHandle<hkUint16, 0xFFFF, BoneSetIdDiscriminant> BoneSetId;

		struct BoneSet
		{
			hkUint16 m_boneBufferOffset;
			hkUint16 m_numBones;
		};

		struct BoneSection
		{
			BoneSection();

			hkRefPtr<hkMeshShape> m_meshBuffer;
			BoneSetId m_startBoneSetId;
			hkInt16 m_numBoneSets;
		};

		struct Part
		{
			int m_startVertex;
			int m_numVertices;
			int m_startIndex;
			int m_numIndices;
			BoneSetId m_boneSetId;
			hkUint16 m_meshSectionIndex;
			hkVector4 m_boundingSphere;
		};

		virtual ~hkSkinnedMeshShape();
		virtual int getNumBoneSections() const = 0;
		virtual void getBoneSection(int boneSectionIndex, BoneSection& boneSectionOut) const = 0;
		virtual void getBoneSet(BoneSetId boneSetId, BoneSet& boneSetOut) const = 0;
		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
		virtual int getNumParts() const = 0;
		virtual void getPart(int partIndex, Part& partOut) const = 0;
		virtual void dbgOut() const;
};

// src: PC_PDB_2019 0x141f56e70
void hkSkinnedMeshShape::dbgOut() const
{
	hkStringBuf strb;
	const int numBoneSections = getNumBoneSections();
	const int numParts = getNumParts();

	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "---------------------------------------------------";
		hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 62);
	}
	strb.printf("Num bone sections: %d. Num parts: %d.", numBoneSections, numParts);
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << strb;
		hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 64);
	}

	for (int bsi = 0; bsi < numBoneSections; bsi++)
	{
		BoneSection boneSection;
		getBoneSection(bsi, boneSection);
		hkArray<hkVector4> positions;
		const hkMeshShape* mesh = boneSection.m_meshBuffer;

		strb.printf("Bone section %d. Start boneSet %d, numBoneSets %d. Num sections %d", bsi, boneSection.m_startBoneSetId.m_value, boneSection.m_numBoneSets, mesh->getNumSections());
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << strb;
			hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 75);
		}

		for (int pi = 0; pi < numParts; pi++)
		{
			Part part;
			getPart(pi, part);

			if (part.m_boneSetId >= boneSection.m_startBoneSetId && part.m_boneSetId.m_value < boneSection.m_startBoneSetId.m_value + boneSection.m_numBoneSets)
			{
				hkMeshSection subMesh;
				mesh->lockSection(part.m_meshSectionIndex, hkMeshShape::ACCESS_INDICES | hkMeshShape::ACCESS_VERTEX_BUFFER, subMesh);

				strb.printf("Part %d. BoneSet %d. Sub-mesh %d. Start vertex %d. NumVerts %d. Start Index %d. NumIndices %d.", pi, part.m_boneSetId.m_value, part.m_meshSectionIndex, part.m_startVertex, part.m_numVertices, part.m_startIndex, part.m_numIndices);
				{
					char reportBuf[512];
					hkErrStream ostr(reportBuf, sizeof(reportBuf));
					ostr << strb;
					hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 90);
				}

				{
					hkMeshVertexBuffer::LockInput lockInput;
					hkMeshVertexBuffer* vb = subMesh.m_vertexBuffer;
					lockInput.m_startVertex = part.m_startVertex;
					lockInput.m_numVertices = part.m_numVertices;
					lockInput.m_lockFlags = hkMeshVertexBuffer::ACCESS_READ;

					hkMeshVertexBuffer::LockedVertices lockedVerts;
					vb->lock(lockInput, lockedVerts);

					hkVertexFormat vfmt;
					vb->getVertexFormat(vfmt);
					const int posIdx = vfmt.findElementIndex(hkVertexFormat::USAGE_POSITION, 0);

					positions.setSize(part.m_numVertices);
					{
						hkArray<hkFloat32>::Temp va;
						va.setSize(part.m_numVertices * 4);
						vb->getElementVectorArray(lockedVerts, posIdx, va.begin());

						int i;

						for (i = 0; i < part.m_numVertices; i++)
						{
							positions[i].load<4, HK_IO_NATIVE_ALIGNED>(&va[i * 4]);
						}

						for (i = 0; i < part.m_numVertices; i++)
						{
							hkVector4 v = positions[i];
							strb.printf("Vtx %d.\t(%f, %f, %f)", part.m_startVertex + i, v(0), v(1), v(2));
							{
								char reportBuf[512];
								hkErrStream ostr(reportBuf, sizeof(reportBuf));
								ostr << strb;
								hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 118);
							}
						}
					}

					vb->unlock(lockedVerts);
				}

				if (subMesh.m_indexType == hkMeshSection::INDEX_TYPE_UINT16)
				{
					const hkInt16* indices = (const hkInt16*)subMesh.m_indices;
					for (int i = 0; i < part.m_numIndices; i += 3)
					{
						const hkInt16* tri = indices + part.m_startIndex + i;
						strb.printf("Tri (%d, %d, %d).", tri[0], tri[1], tri[2]);
						{
							char reportBuf[512];
							hkErrStream ostr(reportBuf, sizeof(reportBuf));
							ostr << strb;
							hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 136);
						}
					}
				}
				else if (subMesh.m_indexType == hkMeshSection::INDEX_TYPE_UINT32)
				{
					const hkUint32* indices = (const hkUint32*)subMesh.m_indices;
					for (int i = 0; i < part.m_numIndices; i += 3)
					{
						const hkUint32* tri = indices + part.m_startIndex + i;
						strb.printf("Tri (%d, %d, %d).", tri[0], tri[1], tri[2]);
						{
							char reportBuf[512];
							hkErrStream ostr(reportBuf, sizeof(reportBuf));
							ostr << strb;
							hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 148);
						}
					}
				}

				mesh->unlockSection(subMesh);
			}
		}
	}
}
}   // namespace ns_hkSkinnedMeshShape_dbgOut

// @f4 0x141f57640  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:163
namespace ns_hkSkinnedMeshShape_computeBoneSectionMapping {
struct hkMeshBoneIndexMapping {
    hkArray<short> m_mapping;
};
class hkSkinnedMeshShape : public hkReferencedObject {
public:
    struct BoneSetIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> BoneSetId;
    struct BoneSection {
        hkRefPtr<hkMeshShape> m_meshBuffer;
        BoneSetId m_startBoneSetId;
        short m_numBoneSets;
        BoneSection();
    };
    virtual int getNumBoneSections() const = 0;
    virtual void getBoneSection(int index, BoneSection &section) const = 0;
    struct BoneSet;
    virtual void getBoneSet(BoneSetId, BoneSet &) const = 0;
    virtual void getBoneSetBones(BoneSetId boneSet, hkArray<short> &bones) const = 0;
    void computeBoneSectionMapping(int boneSectionIdx, hkMeshBoneIndexMapping &mappingOut) const;
};
struct hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;
    hkBitField(int count) : m_words((count + 31) >> 5), m_numBits(count) {}
    void clear(int count) {
        m_words.setSize((count + 31) >> 5);
        unsigned *words = m_words.begin();
        for (int i = m_words.getSize() - 1; i >= 0; --i)
            *words++ = 0;
    }
    void set(int bit) { m_words[bit >> 5] |= 1u << (bit & 31); }
    bool get(int bit) const { return ((m_words[bit >> 5] >> (bit & 31)) & 1) != 0; }
};
// src: PC_PDB_2019 0x141f57640
void hkSkinnedMeshShape::computeBoneSectionMapping(int boneSectionIdx, hkMeshBoneIndexMapping &mappingOut) const {
    BoneSection section;
    getBoneSection(boneSectionIdx, section);
    short minBone = 32767, maxBone = 0;
    hkArray<short> bones;
    for (short i = 0; i < section.m_numBoneSets; ++i) {
        getBoneSetBones(BoneSetId(section.m_startBoneSetId.value() + i), bones);
        for (int j = bones.getSize()-1; j >= 0; --j) {
            minBone = hkMath::min2(minBone, bones[j]);
            maxBone = hkMath::max2(maxBone, bones[j]);
        }
    }
    int count = maxBone - minBone + 1;
    hkBitField usedBones(count);
    usedBones.clear(count);
    for (short i = 0; i < section.m_numBoneSets; ++i) {
        getBoneSetBones(BoneSetId(section.m_startBoneSetId.value() + i), bones);
        for (int j = bones.getSize()-1; j >= 0; --j)
            usedBones.set(bones[j] - minBone);
    }
    for (int i = 0; i < usedBones.m_numBits; ++i)
        if (usedBones.get(i))
            mappingOut.m_mapping.pushBack(static_cast<short>(minBone + i));
}
}   // namespace ns_hkSkinnedMeshShape_computeBoneSectionMapping

// @f4 0x141f57950  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:217
namespace ns_hkSkinnedMeshShape_computeMeshSectionMappings {


// Havok 2014.1 hkIndexedTransformSet.h
struct hkMeshBoneIndexMapping
{
	hkArray<hkInt16> m_mapping;
	hkMeshBoneIndexMapping(){}
};

// Havok 2014.1 hkSkinnedMeshShape.h
class hkSkinnedMeshShape : public hkReferencedObject
{
	public:

		struct BoneSetIdDiscriminant;
		typedef hkHandle<hkUint16, 0xFFFF, BoneSetIdDiscriminant> BoneSetId;

		struct BoneSet
		{
			hkUint16 m_boneBufferOffset;
			hkUint16 m_numBones;
		};

		struct BoneSection
		{
			BoneSection();

			hkRefPtr<hkMeshShape> m_meshBuffer;
			BoneSetId m_startBoneSetId;
			hkInt16 m_numBoneSets;
		};

		struct Part
		{
			int m_startVertex;
			int m_numVertices;
			int m_startIndex;
			int m_numIndices;
			BoneSetId m_boneSetId;
			hkUint16 m_meshSectionIndex;
			hkVector4 m_boundingSphere;
		};

		virtual ~hkSkinnedMeshShape();
		virtual int getNumBoneSections() const = 0;
		virtual void getBoneSection(int boneSectionIndex, BoneSection& boneSectionOut) const = 0;
		virtual void getBoneSet(BoneSetId boneSetId, BoneSet& boneSetOut) const = 0;
		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
		virtual int getNumParts() const = 0;
		virtual void getPart(int partIndex, Part& partOut) const = 0;

		void computeBoneSectionMapping(int boneSectionIdx, hkMeshBoneIndexMapping& mappingOut) const;
		void computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping>& boneSectionMappingsOut, hkArray<hkUint16>& perSectionBoneMappingIndicesOut);
};

// src: PC_PDB_2019 0x141f57950
void hkSkinnedMeshShape::computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping>& boneSectionMappingsOut, hkArray<hkUint16>& perSectionBoneMappingIndicesOut)
{
	const int numBoneSections = getNumBoneSections();
	boneSectionMappingsOut.setSize(numBoneSections);

	hkArray<const hkMeshShape*> allMeshShapes;
	allMeshShapes.setSize(numBoneSections);
	hkArray<int> meshSectionBaseIdx;
	meshSectionBaseIdx.setSize(numBoneSections);

	int numSections = 0;
	for (int i = 0; i < numBoneSections; i++)
	{
		computeBoneSectionMapping(i, boneSectionMappingsOut[i]);

		BoneSection boneSection;
		getBoneSection(i, boneSection);
		const hkMeshShape* meshShape = boneSection.m_meshBuffer;
		allMeshShapes[i] = meshShape;

		int j = i - 1;
		for (; j >= 0; j--)
		{
			if (allMeshShapes[j] == meshShape)
			{
				break;
			}
		}

		if (j >= 0)
		{
			meshSectionBaseIdx[i] = meshSectionBaseIdx[j];
		}
		else
		{
			meshSectionBaseIdx[i] = numSections;
			numSections += meshShape->getNumSections();
		}
	}

	perSectionBoneMappingIndicesOut.setSize(numSections, 0xFFFF);

	for (int p = getNumParts() - 1; p >= 0; p--)
	{
		Part part;
		getPart(p, part);
		const BoneSetId boneSetId = part.m_boneSetId;

		int s = numBoneSections - 1;
		for (; s >= 0; s--)
		{
			BoneSection boneSection;
			getBoneSection(s, boneSection);
			const hkInt16 d = (hkInt16)(boneSetId.m_value - boneSection.m_startBoneSetId.m_value);
			if (d >= 0 && d < boneSection.m_numBoneSets)
			{
				break;
			}
		}

		perSectionBoneMappingIndicesOut[meshSectionBaseIdx[s] + part.m_meshSectionIndex] = (hkUint16)s;
	}
}
}   // namespace ns_hkSkinnedMeshShape_computeMeshSectionMappings

// @f4 0x141f57dd0  Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape.cpp:289
namespace ns_hkStorageSkinnedMeshShape_ctor_hkSkinnedMeshShape {
// src: PC_PDB_2019 0x141f57dd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkSkinnedMeshShape
{
public:
    hkSkinnedMeshShape();
    virtual ~hkSkinnedMeshShape();
    uint8_t pad08[0x8];
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHe_c902
{
    hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHe_c902() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSkinnedMeshShape_BoneSection_hkContain_6d68
{
    hkArray_hkSkinnedMeshShape_BoneSection_hkContain_6d68() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSkinnedMeshShape_Part_hkContainerHeapA_825a
{
    hkArray_hkSkinnedMeshShape_Part_hkContainerHeapA_825a() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};


class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    hkStorageSkinnedMeshShape();

    hkArray_short_hkContainerHeapAllocator m_bonesBuffer;   // 10 hkArray<short,hkContainerHeapAllocator>
    hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHe_c902 m_boneSets;   // 20 hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>
    hkArray_hkSkinnedMeshShape_BoneSection_hkContain_6d68 m_boneSections;   // 30 hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>
    hkArray_hkSkinnedMeshShape_Part_hkContainerHeapA_825a m_parts;   // 40 hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>
    hkStringPtr m_name;   // 50
};

hkStorageSkinnedMeshShape::hkStorageSkinnedMeshShape()
    : hkSkinnedMeshShape(), m_bonesBuffer(), m_boneSets(), m_boneSections(), m_parts(), m_name(0)
{
}
}   // namespace ns_hkStorageSkinnedMeshShape_ctor_hkSkinnedMeshShape

// @f4 0x141f59230  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_expandOne {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141f59230
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshShape;


class hkSkinnedMeshShape
{
public:
    struct BoneSection
    {
        BoneSection();

        hkRefPtr<hkMeshShape> m_meshBuffer;
        short                 m_startBoneSetId;
        short                 m_numBoneSets;
    };
};

template hkSkinnedMeshShape::BoneSection& hkArrayBase<hkSkinnedMeshShape::BoneSection>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_expandOne

// @f4 0x141f59710  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkSkinnedMeshShape {
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        BoneSection();
        void* m_meshBuffer;
        unsigned short m_startBoneSetId;
        short m_numBoneSets;
    };
};

template <typename T, typename A>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f59710
template <>
hkSkinnedMeshShape::BoneSection& hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(*(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc, this, sizeof(hkSkinnedMeshShape::BoneSection));
    new (m_data + m_size) hkSkinnedMeshShape::BoneSection();
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkSkinnedMeshShape
